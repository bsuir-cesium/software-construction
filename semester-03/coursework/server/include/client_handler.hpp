#ifndef CLIENT_HANDLER_HPP
#define CLIENT_HANDLER_HPP

#include "session.hpp"
#include "message_handler.hpp"
#include "storage_manager.hpp"

class ConnectionManager;

class ClientHandler {
public:
    ClientHandler(int socket_fd, StorageManager* storage, MessageHandler* handler, ConnectionManager* connection_manager);
    ~ClientHandler();
    void run();
    bool send_push_notification(const std::string& message);

private:
    int socket_fd_;
    StorageManager* storage_;
    MessageHandler* handler_;
    ConnectionManager* connection_manager_;
    Session session_;

    void process_client();
    std::string read_message();
    bool send_message(const std::string& message);
    void handle_disconnect();
};

#endif
