#include "clienthandler.h"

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
        emit textReceived(QString::fromUtf8(line), this);
    }
}

void ClientHandler::sendText(const QString &text)
{
    QMetaObject::invokeMethod(this, "writeText", Qt::QueuedConnection,
                              Q_ARG(QString, text));
}

void ClientHandler::closeLater()
{
    QMetaObject::invokeMethod(this, "doClose", Qt::QueuedConnection);
}

void ClientHandler::writeText(const QString &text)
{
    if (m_socket && m_socket->isWritable()) {
        m_socket->write(text.toUtf8() + '\n');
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
