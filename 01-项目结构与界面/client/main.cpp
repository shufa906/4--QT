#include <QApplication>
#include <QStackedWidget>
#include "loginwidget.h"
#include "chatwidget.h"

int main(int argc, char *argv[])
{
    QApplication a(argc, argv);
    QStackedWidget stack;

    LoginWidget login;
    ChatWidget chat;

    stack.addWidget(&login);
    stack.addWidget(&chat);
    stack.resize(640, 480);
    stack.show();
    return a.exec();
}
