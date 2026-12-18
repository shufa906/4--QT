#include "serverwindow.h"

#include <QPushButton>
#include <QTextEdit>
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QLabel>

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
    listening = !listening;
    if (listening) {
        btnToggle->setText("停止服务器");
        appendLog("界面已就绪（本阶段尚未接入网络）");
    } else {
        btnToggle->setText("启动服务器");
        appendLog("服务器已停止");
    }
}
