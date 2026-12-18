#include "clienthandler.h"

#include <QJsonDocument>
#include <QJsonObject>

ClientHandler::ClientHandler(QTcpSocket *socket, QObject *parent)
    : QObject(parent), m_socket(socket)
{
    m_socket->setParent(this);
    connect(m_socket, &QTcpSocket::readyRead,
            this, &ClientHandler::onReadyRead);
    connect(m_socket, &QTcpSocket::disconnected,
            this, &ClientHandler::onDisconnected);
}

ClientHandler::~ClientHandler()
{
    if (m_socket)
        m_socket->deleteLater();
}

void ClientHandler::onReadyRead()
{
    m_buffer.append(m_socket->readAll());

    while (m_buffer.contains('\n')) {
        int idx = m_buffer.indexOf('\n');
        QByteArray line = m_buffer.left(idx).trimmed();
        m_buffer = m_buffer.mid(idx + 1);
        if (line.isEmpty())
            continue;

        QJsonParseError err;
        QJsonDocument doc = QJsonDocument::fromJson(line, &err);
        if (err.error != QJsonParseError::NoError || !doc.isObject()) {
            emit logMessage("忽略无法解析的消息：" + QString::fromUtf8(line));
            continue;
        }
        emit jsonReceived(doc.object(), this);
    }
}

void ClientHandler::sendJson(const QJsonObject &json)
{
    QMetaObject::invokeMethod(this, "writeJson", Qt::QueuedConnection,
                              Q_ARG(QJsonObject, json));
}

void ClientHandler::closeLater()
{
    QMetaObject::invokeMethod(this, "doClose", Qt::QueuedConnection);
}

void ClientHandler::writeJson(const QJsonObject &json)
{
    if (m_socket && m_socket->isWritable()) {
        m_socket->write(QJsonDocument(json).toJson(QJsonDocument::Compact) + '\n');
        m_socket->flush();
    }
}

void ClientHandler::doClose()
{
    if (m_socket)
        m_socket->close();
}

void ClientHandler::onDisconnected()
{
    emit disconnected(this);
}
