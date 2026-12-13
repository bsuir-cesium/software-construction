#ifndef SERVER_HPP
#define SERVER_HPP

#include <string>
#include <thread>
#include <vector>
#include <memory>
#include <atomic>
#include <sys/socket.h>
#include <netinet/in.h>
#include "storage_manager.hpp"
#include "message_handler.hpp"
#include "connection_manager.hpp"

class Server {
public:
    Server(int port, const std::string& data_dir = "data");
    ~Server();

    bool start();
    void stop();
    void run();

private:
    int port_;
    int server_socket_;
    std::atomic<bool> running_;
    std::unique_ptr<StorageManager> storage_;
    std::unique_ptr<ConnectionManager> connection_manager_;
    std::unique_ptr<MessageHandler> handler_;
    std::vector<std::thread> threads_;

    bool setup_socket();
    void accept_connections();
    void cleanup_threads();
};

#endif
