#ifndef STORAGE_MANAGER_HPP
#define STORAGE_MANAGER_HPP

#include <string>
#include <vector>
#include <unordered_map>
#include <mutex>
#include "user.hpp"
#include "chat.hpp"
#include "message.hpp"

class StorageManager {
public:
    StorageManager(const std::string& data_dir = "data");
    ~StorageManager();

    bool initialize();
    void shutdown();

    // User operations
    bool create_user(const std::string& username, const std::string& password_hash);
    User* get_user(const std::string& username);
    bool authenticate_user(const std::string& username, const std::string& password_hash);
    void set_user_online(const std::string& username, bool online);
    std::vector<User> get_all_users();

    // Chat operations
    std::string create_chat(const std::string& creator_username, const std::string& secret_code);
    Chat* get_chat(const std::string& chat_id);
    Chat* get_chat_by_code(const std::string& secret_code);
    bool add_member_to_chat(const std::string& chat_id, const std::string& username);
    bool remove_member_from_chat(const std::string& chat_id, const std::string& username);
    bool delete_chat(const std::string& chat_id, const std::string& requester_username);
    std::vector<Chat> get_user_chats(const std::string& username);
    std::vector<std::string> get_chat_members(const std::string& chat_id);

    // Message operations
    std::string create_message(const std::string& chat_id, const std::string& sender_username, const std::string& content);
    Message* get_message(const std::string& message_id);
    bool delete_message(const std::string& message_id, const std::string& requester_username);
    std::vector<Message> get_chat_messages(const std::string& chat_id);
    std::vector<Message> get_unread_messages(const std::string& username, const std::string& chat_id, std::time_t last_read);

    // Utility
    std::string generate_secret_code();
    std::string generate_id();

private:
    std::string data_dir_;
    std::mutex mutex_;

    std::unordered_map<std::string, User> users_;
    std::unordered_map<std::string, Chat> chats_;
    std::unordered_map<std::string, Message> messages_;
    std::unordered_map<std::string, std::string> chat_code_to_id_;
    std::unordered_map<std::string, std::time_t> user_last_read_; // username+chat_id -> timestamp

    void load_users();
    void save_users();
    void load_chats();
    void save_chats();
    void load_messages();
    void save_messages();
    void load_user_last_read();
    void save_user_last_read();

    std::string get_users_file() const;
    std::string get_chats_file() const;
    std::string get_messages_file() const;
    std::string get_last_read_file() const;
};

#endif
