#include "chatwidget.h"

#include <QTextEdit>
#include <QListWidget>
#include <QLineEdit>
#include <QPushButton>
#include <QLabel>
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QHostAddress>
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
    connect(socket, &QTcpSocket::readyRead, this, &ChatWidget::onReadyRead);

    socket->connectToHost(QHostAddress(ip), 8888);
}

void ChatWidget::onConnected()
{
    socket->write(m_nickname.toUtf8() + '\n');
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
        appendMessage(QString::fromUtf8(line));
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
    socket->write(text.toUtf8() + '\n');
    inputEdit->clear();
}

void ChatWidget::onExit()
{
    if (socket)
        socket->close();
    emit backToLogin();
}

void ChatWidget::onDisconnected()
{
    appendMessage("与服务器断开连接");
    emit backToLogin();
}

void ChatWidget::appendMessage(const QString &line)
{
    chatView->append(line);
}
