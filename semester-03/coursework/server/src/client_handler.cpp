#include "../include/client_handler.hpp"
#include "../include/connection_manager.hpp"
#include <unistd.h>
#include <sys/socket.h>
#include <cstring>

ClientHandler::ClientHandler(int socket_fd, StorageManager* storage, MessageHandler* handler, ConnectionManager* connection_manager)
    : socket_fd_(socket_fd), storage_(storage), handler_(handler), connection_manager_(connection_manager), session_(socket_fd) {}

ClientHandler::~ClientHandler() {
    handle_disconnect();
}

void ClientHandler::run() {
    process_client();
}

void ClientHandler::process_client() {
    try {
        while (true) {
            std::string request = read_message();
            if (request.empty()) {
                break;
            }

            std::string response = handler_->handle_request(&session_, request);

            if (connection_manager_ && session_.is_authenticated) {
                if (response.find("\"type\":\"login\"") != std::string::npos &&
                    response.find("\"success\":true") != std::string::npos) {
                    connection_manager_->register_client(session_.user.username, this);
                }
            }

            if (!send_message(response)) {
                break;
            }
        }
    } catch (...) {
        // Handle exceptions
    }

    handle_disconnect();
}

std::string ClientHandler::read_message() {
    char buffer[4];
    ssize_t bytes_read = recv(socket_fd_, buffer, 4, 0);

    if (bytes_read <= 0) {
        return "";
    }

    if (bytes_read < 4) {
        return "";
    }

    uint32_t message_length = 0;
    message_length |= (static_cast<unsigned char>(buffer[0]) << 24);
    message_length |= (static_cast<unsigned char>(buffer[1]) << 16);
    message_length |= (static_cast<unsigned char>(buffer[2]) << 8);
    message_length |= static_cast<unsigned char>(buffer[3]);

    if (message_length > 1024 * 1024) {
        return "";
    }

    std::string message(message_length, '\0');
    bytes_read = recv(socket_fd_, &message[0], message_length, 0);

    if (bytes_read != static_cast<ssize_t>(message_length)) {
        return "";
    }

    return message;
}

bool ClientHandler::send_message(const std::string& message) {
    uint32_t message_length = message.length();
    char length_buffer[4];
    length_buffer[0] = (message_length >> 24) & 0xFF;
    length_buffer[1] = (message_length >> 16) & 0xFF;
    length_buffer[2] = (message_length >> 8) & 0xFF;
    length_buffer[3] = message_length & 0xFF;

    if (send(socket_fd_, length_buffer, 4, 0) != 4) {
        return false;
    }

    if (send(socket_fd_, message.c_str(), message_length, 0) != static_cast<ssize_t>(message_length)) {
        return false;
    }

    return true;
}

bool ClientHandler::send_push_notification(const std::string& message) {
    return send_message(message);
}

void ClientHandler::handle_disconnect() {
    if (session_.is_authenticated) {
        if (connection_manager_) {
            connection_manager_->unregister_client(session_.user.username);
        }
        storage_->set_user_online(session_.user.username, false);
    } else if (connection_manager_) {
        connection_manager_->unregister_handler(this);
    }
    close(socket_fd_);
}
