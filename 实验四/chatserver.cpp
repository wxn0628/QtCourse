#include "chatserver.h"
#include "serverworker.h"

#include <QJsonArray>
#include <QJsonDocument>
#include <QTimer>

ChatServer::ChatServer(QObject *parent)
    : QTcpServer(parent)
{
}

ChatServer::~ChatServer()
{
    stopServer();
}

void ChatServer::incomingConnection(qintptr socketDescriptor)
{
    ServerWorker *worker = new ServerWorker(this);
    if (!worker->setSocketDescriptor(socketDescriptor)) {
        emit logMessage(QStringLiteral("连接描述符设置失败，已丢弃该连接。"));
        worker->deleteLater();
        return;
    }
    m_clients.append(worker);
    connect(worker, &ServerWorker::logMessage,
            this, &ChatServer::logMessage);
    connect(worker, &ServerWorker::jsonReceived,
            this, [this, worker](const QJsonObject &doc) { jsonReceived(worker, doc); });
    connect(worker, &ServerWorker::disconnectedFromClient,
            this, [this, worker]() { userDisconnected(worker); });
    emit logMessage(QStringLiteral("有新的客户端连接，当前连接数：%1").arg(m_clients.size()));
}

void ChatServer::jsonReceived(ServerWorker *sender, const QJsonObject &doc)
{
    const QString type = doc.value(QStringLiteral("type")).toString();

    if (type == QStringLiteral("login")) {
        const QString name = doc.value(QStringLiteral("username")).toString().trimmed();
        if (name.isEmpty())
            return;

        for (ServerWorker *worker : m_clients) {
            if (worker != sender && worker->userName() == name) {
                QJsonObject error;
                error["type"] = QStringLiteral("error");
                error["text"] = QStringLiteral("昵称“%1”已被使用，请更换昵称后重试。").arg(name);
                sender->sendJson(error);
                emit logMessage(QStringLiteral("拒绝重复昵称：%1").arg(name));
                QTimer::singleShot(120, sender, &ServerWorker::closeConnection);
                return;
            }
        }

        sender->setUserName(name);
        emit logMessage(QStringLiteral("用户 [%1] 登录成功。").arg(name));

        QJsonArray users;
        for (ServerWorker *worker : m_clients) {
            if (!worker->userName().isEmpty())
                users.append(worker->userName());
        }
        QJsonObject list;
        list["type"] = QStringLiteral("user list");
        list["users"] = users;
        sender->sendJson(list);

        QJsonObject newUser;
        newUser["type"] = QStringLiteral("new user");
        newUser["username"] = name;
        broadcast(newUser, sender);
        return;
    }

    if (type == QStringLiteral("message")) {
        const QString name = sender->userName();
        const QString text = doc.value(QStringLiteral("text")).toString();
        if (name.isEmpty() || text.isEmpty())
            return;
        emit logMessage(QStringLiteral("[%1] %2").arg(name, text));
        QJsonObject obj;
        obj["type"] = QStringLiteral("message");
        obj["username"] = name;
        obj["text"] = text;
        broadcast(obj);
        return;
    }

    if (type == QStringLiteral("logout")) {
        userDisconnected(sender);
    }
}

void ChatServer::userDisconnected(ServerWorker *sender)
{
    if (!m_clients.contains(sender))
        return;
    const QString name = sender->userName();
    m_clients.removeAll(sender);
    emit logMessage(QStringLiteral("用户 [%1] 退出，当前连接数：%2").arg(name).arg(m_clients.size()));

    QJsonObject obj;
    obj["type"] = QStringLiteral("user left");
    obj["username"] = name;
    broadcast(obj);

    sender->deleteLater();
}

void ChatServer::broadcast(const QJsonObject &message, ServerWorker *exclude)
{
    for (ServerWorker *worker : m_clients) {
        if (worker != exclude)
            worker->sendJson(message);
    }
}

void ChatServer::stopServer()
{
    for (ServerWorker *worker : m_clients)
        worker->closeConnection();
    m_clients.clear();
    close();
}
