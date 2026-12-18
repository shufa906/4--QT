#ifndef SERVERWINDOW_H
#define SERVERWINDOW_H

#include <QMainWindow>
#include <QTcpServer>
#include <QList>

class ClientHandler;
class QPushButton;
class QTextEdit;

class ServerWindow : public QMainWindow
{
    Q_OBJECT
public:
    explicit ServerWindow(QWidget *parent = nullptr);

private slots:
    void onToggleServer();
    void onNewConnection();
    void onTextReceived(const QString &line, ClientHandler *handler);
    void onClientDisconnected(ClientHandler *handler);

private:
    void appendLog(const QString &line);
    void broadcast(const QString &text, ClientHandler *exclude = nullptr);

    QTcpServer *tcpServer = nullptr;
    QList<ClientHandler *> clients;
    QPushButton *btnToggle;
    QTextEdit *logView;
    bool listening = false;
};

#endif
