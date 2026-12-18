#ifndef CLIENTHANDLER_H
#define CLIENTHANDLER_H

#include <QObject>
#include <QTcpSocket>
#include <QJsonObject>
#include <QByteArray>

class ClientHandler : public QObject
{
    Q_OBJECT
public:
    explicit ClientHandler(QTcpSocket *socket, QObject *parent = nullptr);
    ~ClientHandler();

    QString nickname() const { return m_nickname; }
    void setNickname(const QString &n) { m_nickname = n; }
    void sendJson(const QJsonObject &json);
    void closeLater();

signals:
    void jsonReceived(const QJsonObject &json, ClientHandler *handler);
    void disconnected(ClientHandler *handler);
    void logMessage(const QString &line);

private slots:
    void onReadyRead();
    void onDisconnected();
    void writeJson(const QJsonObject &json);
    void doClose();

private:
    QTcpSocket *m_socket = nullptr;
    QString m_nickname;
    QByteArray m_buffer;
};

#endif
