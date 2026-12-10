#ifndef CHATCLIENT_H
#define CHATCLIENT_H

#include <QObject>
#include <QJsonObject>
#include <QString>

class QTcpSocket;
class QDataStream;

class ChatClient : public QObject
{
    Q_OBJECT
public:
    explicit ChatClient(QObject *parent = nullptr);
    ~ChatClient() override;

    void connectToServer(const QString &address, quint16 port);
    void disconnectFromServer();
    void sendMessage(const QString &type, const QString &text);
    void sendJson(const QJsonObject &obj);

signals:
    void connectedToServer();
    void disconnectedFromServer();
    void jsonReceived(const QJsonObject &doc);
    void logMessage(const QString &message);

private slots:
    void onReadyRead();
    void onSocketConnected();
    void onSocketDisconnected();

private:
    QTcpSocket *m_clientSocket = nullptr;
};

#endif // CHATCLIENT_H
