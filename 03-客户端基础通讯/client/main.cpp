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

    QObject::connect(&login, &LoginWidget::connectRequested,
                     &chat, &ChatWidget::loginToServer);
    QObject::connect(&login, &LoginWidget::connectRequested,
                     [&]() { stack.setCurrentWidget(&chat); });
    QObject::connect(&chat, &ChatWidget::backToLogin,
                     [&]() { stack.setCurrentWidget(&login); });

    stack.resize(640, 480);
    stack.show();
    return a.exec();
}
