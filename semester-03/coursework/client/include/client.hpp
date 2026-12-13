#ifndef CLIENT_HPP
#define CLIENT_HPP

#include <QTcpSocket>
#include <QObject>
#include <QJsonObject>
#include <QJsonDocument>
#include <QTimer>
#include <QQueue>
#include <QMutex>
#include <QWaitCondition>

class Client : public QObject {
    Q_OBJECT

public:
    explicit Client(QObject* parent = nullptr);
    ~Client();

    bool connectToServer(const QString& host = "localhost", quint16 port = 8080);
    void disconnectFromServer();
    bool isConnected() const;
    QString getUsername() const { return username_; }

    void registerUser(const QString& username, const QString& password);
    void login(const QString& username, const QString& password);
    void createChat();
    void joinChat(const QString& secretCode);
    void leaveChat(const QString& chatId);
    void deleteChat(const QString& chatId);
    void listChats();
    void listMembers(const QString& chatId);
    void sendMessage(const QString& chatId, const QString& content);
    void deleteMessage(const QString& messageId);
    void listMessages(const QString& chatId);

signals:
    void connected();
    void disconnected();
    void error(const QString& message);
    void responseReceived(const QJsonObject& response);

private slots:
    void onSocketConnected();
    void onSocketDisconnected();
    void onSocketError(QAbstractSocket::SocketError error);
    void onReadyRead();
    void onTimeout();

private:
    void sendRequest(const QJsonObject& request);
    QJsonObject waitForResponse(int timeoutMs = 5000);
    uint32_t readUint32BigEndian(const QByteArray& data, int offset);
    QByteArray writeUint32BigEndian(uint32_t value);

    QTcpSocket* socket_;
    QString username_;
    QQueue<QJsonObject> responseQueue_;
    QMutex queueMutex_;
    QWaitCondition responseCondition_;
    QTimer* timeoutTimer_;
    bool waitingForResponse_;
};

#endif // CLIENT_HPP
