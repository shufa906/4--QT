#ifndef CHATWIDGET_H
#define CHATWIDGET_H

#include <QWidget>
#include <QTcpSocket>
#include <QByteArray>
#include <QJsonObject>

class QTextEdit;
class QListWidget;
class QLineEdit;
class QPushButton;
class QLabel;

class ChatWidget : public QWidget
{
    Q_OBJECT
public:
    explicit ChatWidget(QWidget *parent = nullptr);

public slots:
    void loginToServer(const QString &ip, const QString &nickname);

signals:
    void backToLogin();

private slots:
    void onConnected();
    void onDisconnected();
    void onError();
    void onReadyRead();
    void onSend();
    void onExit();

private:
    void appendMessage(const QString &line);
    void handleJson(const QJsonObject &json);

    QTcpSocket *socket = nullptr;
    QString m_nickname;
    QTextEdit *chatView;
    QListWidget *userList;
    QLineEdit *inputEdit;
    QPushButton *btnSend;
    QPushButton *btnExit;
    QByteArray m_buffer;
};

#endif
