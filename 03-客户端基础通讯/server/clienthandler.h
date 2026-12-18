#ifndef CLIENTHANDLER_H
#define CLIENTHANDLER_H

#include <QObject>
#include <QTcpSocket>
#include <QByteArray>

class ClientHandler : public QObject
{
    Q_OBJECT
public:
    explicit ClientHandler(QTcpSocket *socket, QObject *parent = nullptr);
    ~ClientHandler();

    void sendText(const QString &text);
    void closeLater();

signals:
    void textReceived(const QString &line, ClientHandler *handler);
    void disconnected(ClientHandler *handler);
    void logMessage(const QString &line);

private slots:
    void onReadyRead();
    void onDisconnected();
    void writeText(const QString &text);
    void doClose();

private:
    QTcpSocket *m_socket = nullptr;
    QByteArray m_buffer;
};

#endif
