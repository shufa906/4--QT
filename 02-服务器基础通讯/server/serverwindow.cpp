#include "serverwindow.h"
#include "clienthandler.h"

#include <QPushButton>
#include <QTextEdit>
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QLabel>
#include <QHostAddress>
#include <QThread>

const quint16 PORT = 8888;

ServerWindow::ServerWindow(QWidget *parent)
    : QMainWindow(parent)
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
    setWindowTitle("聊天室服务器");
    resize(520, 420);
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

    connect(handler, &ClientHandler::textReceived,
            this, &ServerWindow::onTextReceived);
    connect(handler, &ClientHandler::disconnected,
            this, &ServerWindow::onClientDisconnected);
    connect(handler, &ClientHandler::logMessage,
            this, &ServerWindow::appendLog);

    clients.append(handler);
    thread->start();
    appendLog(QString("新的用户连接上了（当前 %1 人）").arg(clients.size()));
}

void ServerWindow::onTextReceived(const QString &line, ClientHandler *handler)
{
    appendLog("收到：" + line);
    broadcast(line, handler);
}

void ServerWindow::onClientDisconnected(ClientHandler *handler)
{
    if (!clients.contains(handler))
        return;
    clients.removeAll(handler);
    appendLog(QString("客户端断开连接（剩余 %1 人）").arg(clients.size()));

    QThread *t = handler->thread();
    if (t && t->isRunning()) {
        t->quit();
        t->wait();
    }
}

void ServerWindow::broadcast(const QString &text, ClientHandler *exclude)
{
    for (ClientHandler *h : clients) {
        if (h != exclude)
            h->sendText(text);
    }
}
