#include "chatclient.h"

#include <QDataStream>
#include <QJsonDocument>
#include <QTcpSocket>

ChatClient::ChatClient(QObject *parent)
    : QObject(parent), m_clientSocket(new QTcpSocket(this))
{
    connect(m_clientSocket, &QTcpSocket::connected,
            this, &ChatClient::onSocketConnected);
    connect(m_clientSocket, &QTcpSocket::disconnected,
            this, &ChatClient::onSocketDisconnected);
    connect(m_clientSocket, &QTcpSocket::readyRead,
            this, &ChatClient::onReadyRead);
}

ChatClient::~ChatClient()
{
}

void ChatClient::connectToServer(const QString &address, quint16 port)
{
    m_clientSocket->abort();
    m_clientSocket->connectToHost(address, port);
}

void ChatClient::disconnectFromServer()
{
    if (m_clientSocket->state() != QTcpSocket::UnconnectedState)
        m_clientSocket->disconnectFromHost();
}

void ChatClient::sendMessage(const QString &type, const QString &text)
{
    QJsonObject obj;
    obj["type"] = type;
    obj["text"] = text;
    sendJson(obj);
}

void ChatClient::sendJson(const QJsonObject &obj)
{
    if (m_clientSocket->state() != QTcpSocket::ConnectedState)
        return;
    QJsonDocument doc(obj);
    QByteArray data = doc.toJson(QJsonDocument::Compact);
    QDataStream out(m_clientSocket);
    out.setVersion(QDataStream::Qt_6_0);
    out << data;
}

void ChatClient::onReadyRead()
{
    QDataStream in(m_clientSocket);
    in.setVersion(QDataStream::Qt_6_0);
    while (m_clientSocket->bytesAvailable() > 0) {
        QByteArray data;
        in >> data;
        if (data.isEmpty())
            break;
        QJsonParseError error;
        QJsonDocument doc = QJsonDocument::fromJson(data, &error);
        if (error.error != QJsonParseError::NoError) {
            emit logMessage(QString("JSON 解析失败：%1").arg(error.errorString()));
            continue;
        }
        emit jsonReceived(doc.object());
    }
}

void ChatClient::onSocketConnected()
{
    emit connectedToServer();
}

void ChatClient::onSocketDisconnected()
{
    emit disconnectedFromServer();
}
