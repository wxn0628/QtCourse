#include "serverworker.h"

#include <QDataStream>
#include <QJsonDocument>
#include <QTcpSocket>

ServerWorker::ServerWorker(QObject *parent)
    : QObject(parent), m_serverSocket(new QTcpSocket(this))
{
    connect(m_serverSocket, &QTcpSocket::readyRead,
            this, &ServerWorker::onReadyRead);
    connect(m_serverSocket, &QTcpSocket::disconnected,
            this, &ServerWorker::disconnectedFromClient);
}

ServerWorker::~ServerWorker()
{
}

bool ServerWorker::setSocketDescriptor(qintptr socketDescriptor)
{
    return m_serverSocket->setSocketDescriptor(socketDescriptor);
}

QString ServerWorker::userName() const
{
    return m_userName;
}

void ServerWorker::setUserName(const QString &userName)
{
    m_userName = userName;
}

void ServerWorker::sendJson(const QJsonObject &obj)
{
    if (m_serverSocket->state() != QTcpSocket::ConnectedState)
        return;
    QJsonDocument doc(obj);
    QByteArray data = doc.toJson(QJsonDocument::Compact);
    QDataStream out(m_serverSocket);
    out.setVersion(QDataStream::Qt_6_0);
    out << data;
}

void ServerWorker::sendMessage(const QString &text)
{
    QJsonObject obj;
    obj["type"] = QStringLiteral("message");
    obj["username"] = QStringLiteral("server");
    obj["text"] = text;
    sendJson(obj);
}

void ServerWorker::closeConnection()
{
    m_serverSocket->disconnectFromHost();
    m_serverSocket->waitForBytesWritten(200);
}

void ServerWorker::onReadyRead()
{
    QDataStream in(m_serverSocket);
    in.setVersion(QDataStream::Qt_6_0);
    while (m_serverSocket->bytesAvailable() > 0) {
        QByteArray data;
        in >> data;
        if (data.isEmpty())
            break;
        QJsonParseError error;
        QJsonDocument doc = QJsonDocument::fromJson(data, &error);
        if (error.error != QJsonParseError::NoError) {
            emit logMessage(QStringLiteral("JSON 解析失败：%1").arg(error.errorString()));
            continue;
        }
        emit jsonReceived(doc.object());
    }
}
