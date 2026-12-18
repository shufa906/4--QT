#ifndef SERVERWINDOW_H
#define SERVERWINDOW_H

#include <QMainWindow>
#include <QTcpServer>
#include <QList>
#include <QJsonObject>

class ClientHandler;
class QPushButton;
class QTextEdit;
class QLabel;

class ServerWindow : public QMainWindow
{
    Q_OBJECT
public:
    explicit ServerWindow(QWidget *parent = nullptr);

private slots:
    void onToggleServer();
    void onNewConnection();
    void onJsonReceived(const QJsonObject &json, ClientHandler *handler);
    void onClientDisconnected(ClientHandler *handler);

private:
    void buildUi();
    void appendLog(const QString &line);
    void broadcast(const QJsonObject &json, ClientHandler *exclude = nullptr);
    void sendUserList();

    QTcpServer *tcpServer = nullptr;
    QList<ClientHandler *> clients;
    QPushButton *btnToggle;
    QTextEdit *logView;
    bool listening = false;
};

#endif
