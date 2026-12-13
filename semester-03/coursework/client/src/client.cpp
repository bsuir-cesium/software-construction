#include "../include/client.hpp"
#include <QHostAddress>

Client::Client(QObject* parent)
    : QObject(parent)
    , socket_(new QTcpSocket(this))
    , timeoutTimer_(new QTimer(this))
    , waitingForResponse_(false)
{
    timeoutTimer_->setSingleShot(true);
    connect(timeoutTimer_, &QTimer::timeout, this, &Client::onTimeout);
    connect(socket_, &QTcpSocket::connected, this, &Client::onSocketConnected);
    connect(socket_, &QTcpSocket::disconnected, this, &Client::onSocketDisconnected);
    connect(socket_, QOverload<QAbstractSocket::SocketError>::of(&QAbstractSocket::errorOccurred),
            this, &Client::onSocketError);
    connect(socket_, &QTcpSocket::readyRead, this, &Client::onReadyRead);
}

Client::~Client() {
    disconnectFromServer();
}

bool Client::connectToServer(const QString& host, quint16 port) {
    socket_->connectToHost(host, port);
    return socket_->waitForConnected(3000);
}

void Client::disconnectFromServer() {
    if (socket_->state() == QAbstractSocket::ConnectedState ||
        socket_->state() == QAbstractSocket::ConnectingState) {
        socket_->disconnectFromHost();
        if (socket_->state() != QAbstractSocket::UnconnectedState) {
            socket_->waitForDisconnected(1000);
        }
        socket_->abort();
    }
    username_.clear();
}

bool Client::isConnected() const {
    return socket_->state() == QAbstractSocket::ConnectedState;
}

void Client::registerUser(const QString& username, const QString& password) {
    QJsonObject request;
    request["action"] = "register";
    request["username"] = username;
    request["password"] = password;
    sendRequest(request);
}

void Client::login(const QString& username, const QString& password) {
    QJsonObject request;
    request["action"] = "login";
    request["username"] = username;
    request["password"] = password;
    sendRequest(request);
}

void Client::createChat() {
    QJsonObject request;
    request["action"] = "create_chat";
    sendRequest(request);
}

void Client::joinChat(const QString& secretCode) {
    QJsonObject request;
    request["action"] = "join_chat";
    request["secret_code"] = secretCode;
    sendRequest(request);
}

void Client::leaveChat(const QString& chatId) {
    QJsonObject request;
    request["action"] = "leave_chat";
    request["chat_id"] = chatId;
    sendRequest(request);
}

void Client::deleteChat(const QString& chatId) {
    QJsonObject request;
    request["action"] = "delete_chat";
    request["chat_id"] = chatId;
    sendRequest(request);
}

void Client::listChats() {
    QJsonObject request;
    request["action"] = "list_chats";
    sendRequest(request);
}

void Client::listMembers(const QString& chatId) {
    QJsonObject request;
    request["action"] = "list_members";
    request["chat_id"] = chatId;
    sendRequest(request);
}

void Client::sendMessage(const QString& chatId, const QString& content) {
    QJsonObject request;
    request["action"] = "send_message";
    request["chat_id"] = chatId;
    request["content"] = content;
    sendRequest(request);
}

void Client::deleteMessage(const QString& messageId) {
    QJsonObject request;
    request["action"] = "delete_message";
    request["message_id"] = messageId;
    sendRequest(request);
}

void Client::listMessages(const QString& chatId) {
    QJsonObject request;
    request["action"] = "list_messages";
    request["chat_id"] = chatId;
    sendRequest(request);
}

void Client::sendRequest(const QJsonObject& request) {
    if (!isConnected()) {
        emit error("Not connected to server");
        return;
    }

    QJsonDocument doc(request);
    QByteArray jsonData = doc.toJson(QJsonDocument::Compact);
    QByteArray lengthBytes = writeUint32BigEndian(jsonData.size());

    socket_->write(lengthBytes);
    socket_->write(jsonData);
    socket_->flush();
}

void Client::onSocketConnected() {
    emit connected();
}

void Client::onSocketDisconnected() {
    username_.clear();
    emit disconnected();
}

void Client::onSocketError(QAbstractSocket::SocketError error) {
    Q_UNUSED(error);
    emit this->error(socket_->errorString());
}

void Client::onReadyRead() {
    while (socket_->bytesAvailable() >= 4) {
        QByteArray lengthBytes = socket_->read(4);
        if (lengthBytes.size() != 4) {
            break;
        }

        uint32_t messageLength = readUint32BigEndian(lengthBytes, 0);

        if (messageLength > 10 * 1024 * 1024) {
            emit error("Message too large");
            socket_->readAll();
            break;
        }

        while (socket_->bytesAvailable() < messageLength) {
            if (!socket_->waitForReadyRead(3000)) {
                emit error("Timeout waiting for message data");
                return;
            }
        }

        QByteArray jsonData = socket_->read(messageLength);
        QJsonParseError parseError;
        QJsonDocument doc = QJsonDocument::fromJson(jsonData, &parseError);

        if (parseError.error != QJsonParseError::NoError) {
            emit error("Failed to parse server response: " + parseError.errorString());
            continue;
        }

        QJsonObject response = doc.object();

        if (response["type"].toString() == "login" && response["success"].toBool()) {
            QJsonObject data = response["data"].toObject();
            username_ = data["username"].toString();
        }

        QMutexLocker locker(&queueMutex_);
        responseQueue_.enqueue(response);
        responseCondition_.wakeAll();
        emit responseReceived(response);
    }
}

void Client::onTimeout() {
    QMutexLocker locker(&queueMutex_);
    if (waitingForResponse_) {
        waitingForResponse_ = false;
        responseCondition_.wakeAll();
    }
}

QJsonObject Client::waitForResponse(int timeoutMs) {
    QMutexLocker locker(&queueMutex_);
    waitingForResponse_ = true;
    timeoutTimer_->start(timeoutMs);

    while (responseQueue_.isEmpty() && waitingForResponse_) {
        responseCondition_.wait(&queueMutex_);
    }

    timeoutTimer_->stop();
    waitingForResponse_ = false;

    if (responseQueue_.isEmpty()) {
        return QJsonObject();
    }

    return responseQueue_.dequeue();
}

uint32_t Client::readUint32BigEndian(const QByteArray& data, int offset) {
    uint32_t value = 0;
    value |= (static_cast<unsigned char>(data[offset]) << 24);
    value |= (static_cast<unsigned char>(data[offset + 1]) << 16);
    value |= (static_cast<unsigned char>(data[offset + 2]) << 8);
    value |= static_cast<unsigned char>(data[offset + 3]);
    return value;
}

QByteArray Client::writeUint32BigEndian(uint32_t value) {
    QByteArray bytes(4, 0);
    bytes[0] = (value >> 24) & 0xFF;
    bytes[1] = (value >> 16) & 0xFF;
    bytes[2] = (value >> 8) & 0xFF;
    bytes[3] = value & 0xFF;
    return bytes;
}
