#include "chatwidget.h"

#include <QTextEdit>
#include <QListWidget>
#include <QLineEdit>
#include <QPushButton>
#include <QLabel>
#include <QVBoxLayout>
#include <QHBoxLayout>

ChatWidget::ChatWidget(QWidget *parent) : QWidget(parent)
{
    setWindowTitle("聊天室");

    auto *title = new QLabel("我的聊天室", this);
    title->setStyleSheet("background:#16a085;color:white;font-size:18px;padding:10px;");

    auto *chatView = new QTextEdit(this);
    chatView->setReadOnly(true);
    auto *userList = new QListWidget(this);
    userList->setMaximumWidth(140);

    auto *inputEdit = new QLineEdit(this);
    auto *btnSend = new QPushButton("发送", this);
    auto *btnExit = new QPushButton("退出", this);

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
