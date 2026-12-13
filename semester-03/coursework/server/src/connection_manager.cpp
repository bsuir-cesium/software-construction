#include "../include/connection_manager.hpp"
#include "../include/client_handler.hpp"
#include <algorithm>

ConnectionManager::ConnectionManager() {}

void ConnectionManager::register_client(const std::string& username, ClientHandler* handler) {
    std::lock_guard<std::mutex> lock(mutex_);
    clients_[username] = handler;
}

void ConnectionManager::unregister_client(const std::string& username) {
    std::lock_guard<std::mutex> lock(mutex_);
    clients_.erase(username);
}

void ConnectionManager::unregister_handler(ClientHandler* handler) {
    std::lock_guard<std::mutex> lock(mutex_);
    for (auto it = clients_.begin(); it != clients_.end();) {
        if (it->second == handler) {
            it = clients_.erase(it);
        } else {
            ++it;
        }
    }
}

std::vector<ClientHandler*> ConnectionManager::get_online_members(const std::vector<std::string>& usernames) {
    std::lock_guard<std::mutex> lock(mutex_);
    std::vector<ClientHandler*> handlers;

    for (const auto& username : usernames) {
        auto it = clients_.find(username);
        if (it != clients_.end()) {
            handlers.push_back(it->second);
        }
    }

    return handlers;
}

void ConnectionManager::notify_chat_members(const std::vector<std::string>& usernames, const std::string& message) {
    std::vector<ClientHandler*> handlers = get_online_members(usernames);

    for (auto* handler : handlers) {
        if (handler) {
            handler->send_push_notification(message);
        }
    }
}

bool ConnectionManager::is_client_online(const std::string& username) const {
    std::lock_guard<std::mutex> lock(mutex_);
    return clients_.find(username) != clients_.end();
}
