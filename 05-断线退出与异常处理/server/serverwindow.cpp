#include "serverwindow.h"
#include "clienthandler.h"

#include <QPushButton>
#include <QTextEdit>
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QLabel>
#include <QHostAddress>
#include <QJsonDocument>
#include <QJsonObject>
#include <QJsonArray>
#include <QThread>

const quint16 PORT = 8888;

ServerWindow::ServerWindow(QWidget *parent)
    : QMainWindow(parent)
{
    buildUi();
    setWindowTitle("聊天室服务器");
    resize(520, 420);
}

void ServerWindow::buildUi()
{
    auto *central = new QWidget(this);
    auto *layout = new QVBoxLayout(central);

    auto *title = new QLabel("服务器日志", this);
    logView = new QTextEdit(this);
    logView->setReadOnly(true);

    btnToggle = new QPushButton("启动服务器", this);
    auto *bottom = new QHBoxLayout();
    bottom->addStretch();
    bottom->addWidget(btnToggle);

    layout->addWidget(title);
    layout->addWidget(logView);
    layout->addLayout(bottom);
    setCentralWidget(central);

    connect(btnToggle, &QPushButton::clicked, this, &ServerWindow::onToggleServer);
}

void ServerWindow::appendLog(const QString &line)
{
    logView->append(line);
}

void ServerWindow::onToggleServer()
{
    if (!listening) {
        tcpServer = new QTcpServer(this);
        connect(tcpServer, &QTcpServer::newConnection,
                this, &ServerWindow::onNewConnection);
        if (tcpServer->listen(QHostAddress::Any, PORT)) {
            listening = true;
            btnToggle->setText("停止服务器");
            appendLog(QString("服务器已启动，监听端口 %1").arg(PORT));
        } else {
            appendLog("启动失败：" + tcpServer->errorString());
        }
    } else {
        for (ClientHandler *h : clients)
            h->closeLater();
        clients.clear();
        tcpServer->close();
        listening = false;
        btnToggle->setText("启动服务器");
        appendLog("服务器已停止");
    }
}

void ServerWindow::onNewConnection()
{
    QTcpSocket *socket = tcpServer->nextPendingConnection();
    if (!socket)
        return;

    auto *handler = new ClientHandler(socket);
    auto *thread = new QThread();
    handler->moveToThread(thread);
    socket->moveToThread(thread);

    connect(thread, &QThread::finished, handler, &ClientHandler::deleteLater);
    connect(thread, &QThread::finished, thread, &QThread::deleteLater);

    connect(handler, &ClientHandler::jsonReceived,
            this, &ServerWindow::onJsonReceived);
    connect(handler, &ClientHandler::disconnected,
            this, &ServerWindow::onClientDisconnected);
    connect(handler, &ClientHandler::logMessage,
            this, &ServerWindow::appendLog);

    clients.append(handler);
    thread->start();
    appendLog(QString("新的用户连接上了（当前 %1 人）").arg(clients.size()));
}

void ServerWindow::onJsonReceived(const QJsonObject &json, ClientHandler *handler)
{
    QString type = json.value("type").toString();

    if (type == "login") {
        QString nick = json.value("username").toString();
        handler->setNickname(nick);
        appendLog(QString("JSON received { \"text\":\"%1\", \"type\":\"login\" }").arg(nick));

        QJsonObject newUser;
        newUser["type"] = "newuser";
        newUser["username"] = nick;
        broadcast(newUser, handler);

        sendUserList();
    } else if (type == "message") {
        QString text = json.value("text").toString();
        QJsonObject msg;
        msg["type"] = "message";
        msg["sender"] = handler->nickname();
        msg["text"] = text;
        appendLog(QString("JSON received { \"text\":\"%1\", \"type\":\"message\" }").arg(text));
        broadcast(msg, handler);
    } else if (type == "private") {
        QString to = json.value("to").toString();
        QString text = json.value("text").toString();
        for (ClientHandler *h : clients) {
            if (h->nickname() == to) {
                QJsonObject priv;
                priv["type"] = "private";
                priv["sender"] = handler->nickname();
                priv["text"] = text;
                h->sendJson(priv);
            }
        }
        appendLog(QString("private %1 -> %2 : %3").arg(handler->nickname(), to, text));
    } else if (type == "logout") {
        appendLog(QString("%1 主动退出").arg(handler->nickname()));
        onClientDisconnected(handler);
    }
}

void ServerWindow::onClientDisconnected(ClientHandler *handler)
{
    if (!clients.contains(handler))
        return;
    clients.removeAll(handler);

    QString nick = handler->nickname();
    if (!nick.isEmpty()) {
        QJsonObject leave;
        leave["type"] = "leave";
        leave["username"] = nick;
        broadcast(leave);
        sendUserList();
    }
    appendLog(QString("%1 断开连接（剩余 %2 人）")
                  .arg(nick.isEmpty() ? "匿名" : nick).arg(clients.size()));

    QThread *t = handler->thread();
    if (t && t->isRunning()) {
        t->quit();
        t->wait();
    }
}

void ServerWindow::broadcast(const QJsonObject &json, ClientHandler *exclude)
{
    for (ClientHandler *h : clients) {
        if (h != exclude)
            h->sendJson(json);
    }
    appendLog("broadcast -> " + QString::fromUtf8(
        QJsonDocument(json).toJson(QJsonDocument::Compact)));
}

void ServerWindow::sendUserList()
{
    QJsonArray arr;
    for (ClientHandler *h : clients)
        arr.append(h->nickname());

    QJsonObject obj;
    obj["type"] = "userlist";
    obj["userlist"] = arr;
    broadcast(obj);
}
