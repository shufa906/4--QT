#include "loginwidget.h"

#include <QLineEdit>
#include <QPushButton>
#include <QLabel>
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QMessageBox>

LoginWidget::LoginWidget(QWidget *parent) : QWidget(parent)
{
    auto *title = new QLabel("聊天室登录", this);
    title->setAlignment(Qt::AlignCenter);
    title->setStyleSheet("background:#16a085;color:white;font-size:20px;padding:14px;");

    ipEdit = new QLineEdit("127.0.0.1", this);
    nickEdit = new QLineEdit(this);
    nickEdit->setPlaceholderText("输入昵称");

    auto *btn = new QPushButton("登录聊天室", this);
    connect(btn, &QPushButton::clicked, this, &LoginWidget::onLogin);

    auto *row1 = new QHBoxLayout();
    row1->addWidget(new QLabel("服务器IP地址："));
    row1->addWidget(ipEdit);

    auto *row2 = new QHBoxLayout();
    row2->addWidget(new QLabel("昵称："));
    row2->addWidget(nickEdit);

    auto *form = new QVBoxLayout();
    form->addLayout(row1);
    form->addLayout(row2);
    form->addWidget(btn);

    auto *box = new QVBoxLayout(this);
    box->addWidget(title);
    box->addStretch();
    box->addLayout(form);
    box->addStretch();
}

void LoginWidget::onLogin()
{
    QString ip = ipEdit->text().trimmed();
    QString nick = nickEdit->text().trimmed();
    if (ip.isEmpty() || nick.isEmpty()) {
        QMessageBox::warning(this, "提示", "IP 和昵称不能为空");
        return;
    }
    emit connectRequested(ip, nick);
}
