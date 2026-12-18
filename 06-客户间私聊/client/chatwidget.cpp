#include "chatwidget.h"

#include <QTextEdit>
#include <QListWidget>
#include <QLineEdit>
#include <QPushButton>
#include <QLabel>
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QHostAddress>
#include <QJsonDocument>
#include <QJsonObject>
#include <QJsonArray>
#include <QMessageBox>

ChatWidget::ChatWidget(QWidget *parent) : QWidget(parent)
{
    setWindowTitle("聊天室");

    auto *title = new QLabel("我的聊天室", this);
    title->setStyleSheet("background:#16a085;color:white;font-size:18px;padding:10px;");

    chatView = new QTextEdit(this);
    chatView->setReadOnly(true);
    userList = new QListWidget(this);
    userList->setMaximumWidth(140);

    inputEdit = new QLineEdit(this);
    inputEdit->setPlaceholderText("输入消息，@昵称 表示私聊");
    btnSend = new QPushButton("发送", this);
    btnExit = new QPushButton("退出", this);

    connect(btnSend, &QPushButton::clicked, this, &ChatWidget::onSend);
    connect(btnExit, &QPushButton::clicked, this, &ChatWidget::onExit);
    connect(inputEdit, &QLineEdit::returnPressed, this, &ChatWidget::onSend);

    auto *mid = new QHBoxLayout();
    mid->addWidget(chatView);
    mid->addWidget(userList);

    auto *bottom = new QHBoxLayout();
    bottom->addWidget(inputEdit);
    bottom->addWidget(btnSend);
    bottom->addWidget(btnExit);

    auto *layout = new QVBoxLayout(this);
    layout->addWidget(title);
    layout->addLayout(mid);
    layout->addLayout(bottom);
}

void ChatWidget::loginToServer(const QString &ip, const QString &nickname)
{
    m_nickname = nickname;
    if (socket) {
        socket->deleteLater();
        socket = nullptr;
    }
    socket = new QTcpSocket(this);
    connect(socket, &QTcpSocket::connected, this, &ChatWidget::onConnected);
    connect(socket, &QTcpSocket::disconnected, this, &ChatWidget::onDisconnected);
    connect(socket, static_cast<void(QTcpSocket::*)(QAbstractSocket::SocketError)>(&QTcpSocket::error),
            this, &ChatWidget::onError);
    connect(socket, &QTcpSocket::readyRead, this, &ChatWidget::onReadyRead);

    socket->connectToHost(QHostAddress(ip), 8888);
}

void ChatWidget::onConnected()
{
    QJsonObject login;
    login["type"] = "login";
    login["username"] = m_nickname;
    socket->write(QJsonDocument(login).toJson(QJsonDocument::Compact) + '\n');
    appendMessage("已连接到服务器");
}

void ChatWidget::onReadyRead()
{
    m_buffer.append(socket->readAll());
    while (m_buffer.contains('\n')) {
        int idx = m_buffer.indexOf('\n');
        QByteArray line = m_buffer.left(idx).trimmed();
        m_buffer = m_buffer.mid(idx + 1);
        if (line.isEmpty())
            continue;

        QJsonParseError err;
        QJsonDocument doc = QJsonDocument::fromJson(line, &err);
        if (err.error != QJsonParseError::NoError || !doc.isObject())
            continue;
        handleJson(doc.object());
    }
}

void ChatWidget::handleJson(const QJsonObject &json)
{
    QString type = json.value("type").toString();
    if (type == "message") {
        QString sender = json.value("sender").toString();
        QString text = json.value("text").toString();
        appendMessage(QString("%1 : %2").arg(sender, text));
    } else if (type == "private") {
        QString sender = json.value("sender").toString();
        QString text = json.value("text").toString();
        appendMessage(QString("私聊 %1 : %2").arg(sender, text));
    } else if (type == "newuser") {
        appendMessage(QString("%1 加入了聊天室").arg(json.value("username").toString()));
    } else if (type == "leave") {
        appendMessage(QString("%1 离开了聊天室").arg(json.value("username").toString()));
    } else if (type == "userlist") {
        userList->clear();
        QJsonArray arr = json.value("userlist").toArray();
        for (const QJsonValue &v : arr) {
            QString name = v.toString();
            if (name == m_nickname)
                name += "*";
            userList->addItem(name);
        }
    }
}

void ChatWidget::onSend()
{
    QString text = inputEdit->text().trimmed();
    if (text.isEmpty())
        return;
    if (!socket || socket->state() != QAbstractSocket::ConnectedState) {
        QMessageBox::warning(this, "提示", "尚未连接到服务器");
        return;
    }

    QString recipient;
    QString content = text;
    if (text.startsWith("@")) {
        int sp = text.indexOf(' ');
        if (sp > 1) {
            recipient = text.mid(1, sp - 1);
            content = text.mid(sp + 1).trimmed();
        }
    }

    QJsonObject msg;
    if (!recipient.isEmpty() && !content.isEmpty()) {
        msg["type"] = "private";
        msg["to"] = recipient;
        msg["text"] = content;
        appendMessage(QString("私信给 %1 : %2").arg(recipient, content));
    } else {
        msg["type"] = "message";
        msg["text"] = content;
        appendMessage(QString("%1 : %2").arg(m_nickname, content));
    }
    socket->write(QJsonDocument(msg).toJson(QJsonDocument::Compact) + '\n');
    inputEdit->clear();
}

void ChatWidget::onExit()
{
    if (socket && socket->state() == QAbstractSocket::ConnectedState) {
        QJsonObject logout;
        logout["type"] = "logout";
        socket->write(QJsonDocument(logout).toJson(QJsonDocument::Compact) + '\n');
        socket->flush();
    }
    if (socket)
        socket->close();
    emit backToLogin();
}

void ChatWidget::onDisconnected()
{
    appendMessage("与服务器断开连接");
    emit backToLogin();
}

void ChatWidget::onError()
{
    if (socket->state() == QAbstractSocket::UnconnectedState) {
        QMessageBox::warning(this, "连接失败", socket->errorString());
        emit backToLogin();
    }
}

void ChatWidget::appendMessage(const QString &line)
{
    chatView->append(line);
}
