#include "../include/server.hpp"
#include "../include/client_handler.hpp"
#include "../include/connection_manager.hpp"
#include <unistd.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <iostream>
#include <csignal>
#include <cstring>
#include <cstdlib>

Server::Server(int port, const std::string& data_dir)
    : port_(port), server_socket_(-1), running_(false),
      storage_(std::make_unique<StorageManager>(data_dir)),
      connection_manager_(std::make_unique<ConnectionManager>()),
      handler_(std::make_unique<MessageHandler>(storage_.get(), connection_manager_.get())) {}

Server::~Server() {
    stop();
}

bool Server::setup_socket() {
    server_socket_ = socket(AF_INET, SOCK_STREAM, 0);
    if (server_socket_ < 0) {
        std::cerr << "Failed to create socket" << std::endl;
        return false;
    }

    int opt = 1;
    if (setsockopt(server_socket_, SOL_SOCKET, SO_REUSEADDR, &opt, sizeof(opt)) < 0) {
        std::cerr << "Failed to set socket options" << std::endl;
        close(server_socket_);
        return false;
    }

    struct sockaddr_in address;
    std::memset(&address, 0, sizeof(address));
    address.sin_family = AF_INET;
    address.sin_addr.s_addr = INADDR_ANY;
    address.sin_port = htons(port_);

    if (bind(server_socket_, (struct sockaddr*)&address, sizeof(address)) < 0) {
        std::cerr << "Failed to bind socket to port " << port_ << std::endl;
        close(server_socket_);
        return false;
    }

    if (listen(server_socket_, 10) < 0) {
        std::cerr << "Failed to listen on socket" << std::endl;
        close(server_socket_);
        return false;
    }

    return true;
}

bool Server::start() {
    if (!storage_->initialize()) {
        std::cerr << "Failed to initialize storage" << std::endl;
        return false;
    }

    if (!setup_socket()) {
        return false;
    }

    running_ = true;
    std::cout << "Server started on port " << port_ << std::endl;
    return true;
}

void Server::stop() {
    if (!running_) {
        return;
    }

    running_ = false;

    if (server_socket_ >= 0) {
        close(server_socket_);
        server_socket_ = -1;
    }

    cleanup_threads();

    if (storage_) {
        storage_->shutdown();
    }

    std::cout << "Server stopped" << std::endl;
}

void Server::accept_connections() {
    while (running_) {
        struct sockaddr_in client_address;
        socklen_t client_len = sizeof(client_address);

        int client_socket = accept(server_socket_, (struct sockaddr*)&client_address, &client_len);

        if (client_socket < 0) {
            if (running_) {
                std::cerr << "Failed to accept connection" << std::endl;
            }
            continue;
        }

        std::cout << "New client connected from " << inet_ntoa(client_address.sin_addr) << std::endl;

        ClientHandler* handler = new ClientHandler(client_socket, storage_.get(), handler_.get(), connection_manager_.get());
        std::thread client_thread([handler]() {
            handler->run();
            delete handler;
        });
        client_thread.detach();
    }
}

void Server::cleanup_threads() {
    for (auto& thread : threads_) {
        if (thread.joinable()) {
            thread.join();
        }
    }
    threads_.clear();
}

void Server::run() {
    if (!start()) {
        return;
    }

    accept_connections();
}
