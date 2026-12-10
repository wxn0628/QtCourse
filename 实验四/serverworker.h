#ifndef SERVERWORKER_H
#define SERVERWORKER_H

#include <QObject>
#include <QJsonObject>
#include <QString>

class QTcpSocket;

class ServerWorker : public QObject
{
    Q_OBJECT
public:
    explicit ServerWorker(QObject *parent = nullptr);
    ~ServerWorker() override;

    bool setSocketDescriptor(qintptr socketDescriptor);
    QString userName() const;
    void setUserName(const QString &userName);
    void sendJson(const QJsonObject &obj);

signals:
    void jsonReceived(const QJsonObject &doc);
    void logMessage(const QString &message);
    void disconnectedFromClient();

public slots:
    void sendMessage(const QString &text);
    void closeConnection();

private slots:
    void onReadyRead();

private:
    QTcpSocket *m_serverSocket = nullptr;
    QString m_userName;
};

#endif // SERVERWORKER_H
