#ifndef CONNECTION_MANAGER_HPP
#define CONNECTION_MANAGER_HPP

#include <string>
#include <map>
#include <mutex>
#include <vector>

class ClientHandler;

class ConnectionManager {
public:
    ConnectionManager();

    void register_client(const std::string& username, ClientHandler* handler);
    void unregister_client(const std::string& username);
    void unregister_handler(ClientHandler* handler);

    std::vector<ClientHandler*> get_online_members(const std::vector<std::string>& usernames);
    void notify_chat_members(const std::vector<std::string>& usernames, const std::string& message);

    bool is_client_online(const std::string& username) const;

private:
    mutable std::mutex mutex_;
    std::map<std::string, ClientHandler*> clients_;
};

#endif
