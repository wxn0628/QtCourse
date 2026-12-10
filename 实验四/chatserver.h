#ifndef CHATSERVER_H
#define CHATSERVER_H

#include <QTcpServer>
#include <QJsonObject>
#include <QVector>

class ServerWorker;

class ChatServer : public QTcpServer
{
    Q_OBJECT
public:
    explicit ChatServer(QObject *parent = nullptr);
    ~ChatServer() override;

public slots:
    void stopServer();
    void broadcast(const QJsonObject &message, ServerWorker *exclude = nullptr);

signals:
    void logMessage(const QString &message);

protected:
    void incomingConnection(qintptr socketDescriptor) override;

private slots:
    void jsonReceived(ServerWorker *sender, const QJsonObject &doc);
    void userDisconnected(ServerWorker *sender);

private:
    QVector<ServerWorker *> m_clients;
};

#endif // CHATSERVER_H
