#include "../include/storage_manager.hpp"
#include <fstream>
#include <sstream>
#include <algorithm>
#include <random>
#include <sys/stat.h>
#include <sys/types.h>

StorageManager::StorageManager(const std::string& data_dir) : data_dir_(data_dir) {}

StorageManager::~StorageManager() {
    shutdown();
}

bool StorageManager::initialize() {
    struct stat info;
    if (stat(data_dir_.c_str(), &info) != 0) {
        if (mkdir(data_dir_.c_str(), 0755) != 0) {
            return false;
        }
    }

    std::lock_guard<std::mutex> lock(mutex_);
    load_users();
    load_chats();
    load_messages();
    load_user_last_read();
    return true;
}

void StorageManager::shutdown() {
    std::lock_guard<std::mutex> lock(mutex_);
    save_users();
    save_chats();
    save_messages();
    save_user_last_read();
}

std::string StorageManager::get_users_file() const {
    return data_dir_ + "/users.json";
}

std::string StorageManager::get_chats_file() const {
    return data_dir_ + "/chats.json";
}

std::string StorageManager::get_messages_file() const {
    return data_dir_ + "/messages.json";
}

std::string StorageManager::get_last_read_file() const {
    return data_dir_ + "/last_read.json";
}

std::string StorageManager::generate_secret_code() {
    const std::string chars = "ABCDEFGHIJKLMNOPQRSTUVWXYZ0123456789";
    std::random_device rd;
    std::mt19937 gen(rd());
    std::uniform_int_distribution<> dis(0, chars.size() - 1);

    std::string code;
    for (int i = 0; i < 8; ++i) {
        code += chars[dis(gen)];
    }
    return code;
}

std::string StorageManager::generate_id() {
    std::random_device rd;
    std::mt19937 gen(rd());
    std::uniform_int_distribution<> dis(0, 15);

    std::stringstream ss;
    for (int i = 0; i < 32; ++i) {
        ss << std::hex << dis(gen);
    }
    return ss.str();
}

bool StorageManager::create_user(const std::string& username, const std::string& password_hash) {
    std::lock_guard<std::mutex> lock(mutex_);
    if (users_.find(username) != users_.end()) {
        return false;
    }
    users_[username] = User(username, password_hash);
    save_users();
    return true;
}

User* StorageManager::get_user(const std::string& username) {
    std::lock_guard<std::mutex> lock(mutex_);
    auto it = users_.find(username);
    if (it != users_.end()) {
        return &it->second;
    }
    return nullptr;
}

bool StorageManager::authenticate_user(const std::string& username, const std::string& password_hash) {
    std::lock_guard<std::mutex> lock(mutex_);
    auto it = users_.find(username);
    if (it != users_.end() && it->second.password_hash == password_hash) {
        return true;
    }
    return false;
}

void StorageManager::set_user_online(const std::string& username, bool online) {
    std::lock_guard<std::mutex> lock(mutex_);
    auto it = users_.find(username);
    if (it != users_.end()) {
        it->second.is_online = online;
        save_users();
    }
}

std::vector<User> StorageManager::get_all_users() {
    std::lock_guard<std::mutex> lock(mutex_);
    std::vector<User> result;
    for (const auto& pair : users_) {
        result.push_back(pair.second);
    }
    return result;
}

std::string StorageManager::create_chat(const std::string& creator_username, const std::string& secret_code) {
    std::lock_guard<std::mutex> lock(mutex_);
    std::string chat_id = generate_id();
    Chat chat(creator_username);
    chat.chat_id = chat_id;
    chat.secret_code = secret_code.empty() ? generate_secret_code() : secret_code;
    chat.add_member(creator_username);

    chats_[chat_id] = chat;
    chat_code_to_id_[chat.secret_code] = chat_id;
    save_chats();
    return chat_id;
}

Chat* StorageManager::get_chat(const std::string& chat_id) {
    std::lock_guard<std::mutex> lock(mutex_);
    auto it = chats_.find(chat_id);
    if (it != chats_.end()) {
        return &it->second;
    }
    return nullptr;
}

Chat* StorageManager::get_chat_by_code(const std::string& secret_code) {
    std::lock_guard<std::mutex> lock(mutex_);
    auto code_it = chat_code_to_id_.find(secret_code);
    if (code_it != chat_code_to_id_.end()) {
        auto chat_it = chats_.find(code_it->second);
        if (chat_it != chats_.end()) {
            return &chat_it->second;
        }
    }
    return nullptr;
}

bool StorageManager::add_member_to_chat(const std::string& chat_id, const std::string& username) {
    std::lock_guard<std::mutex> lock(mutex_);
    auto it = chats_.find(chat_id);
    if (it != chats_.end()) {
        it->second.add_member(username);
        save_chats();
        return true;
    }
    return false;
}

bool StorageManager::remove_member_from_chat(const std::string& chat_id, const std::string& username) {
    std::lock_guard<std::mutex> lock(mutex_);
    auto it = chats_.find(chat_id);
    if (it != chats_.end()) {
        it->second.remove_member(username);
        save_chats();
        return true;
    }
    return false;
}

bool StorageManager::delete_chat(const std::string& chat_id, const std::string& requester_username) {
    std::lock_guard<std::mutex> lock(mutex_);
    auto it = chats_.find(chat_id);
    if (it != chats_.end() && it->second.is_creator(requester_username)) {
        chat_code_to_id_.erase(it->second.secret_code);
        chats_.erase(it);
        save_chats();
        return true;
    }
    return false;
}

std::vector<Chat> StorageManager::get_user_chats(const std::string& username) {
    std::lock_guard<std::mutex> lock(mutex_);
    std::vector<Chat> result;
    for (const auto& pair : chats_) {
        if (pair.second.is_member(username)) {
            result.push_back(pair.second);
        }
    }
    return result;
}

std::vector<std::string> StorageManager::get_chat_members(const std::string& chat_id) {
    std::lock_guard<std::mutex> lock(mutex_);
    auto it = chats_.find(chat_id);
    if (it != chats_.end()) {
        return std::vector<std::string>(it->second.members.begin(), it->second.members.end());
    }
    return {};
}

std::string StorageManager::create_message(const std::string& chat_id, const std::string& sender_username, const std::string& content) {
    std::lock_guard<std::mutex> lock(mutex_);
    std::string message_id = generate_id();
    Message msg(chat_id, sender_username, content);
    msg.message_id = message_id;
    messages_[message_id] = msg;
    save_messages();
    return message_id;
}

Message* StorageManager::get_message(const std::string& message_id) {
    std::lock_guard<std::mutex> lock(mutex_);
    auto it = messages_.find(message_id);
    if (it != messages_.end()) {
        return &it->second;
    }
    return nullptr;
}

bool StorageManager::delete_message(const std::string& message_id, const std::string& requester_username) {
    std::lock_guard<std::mutex> lock(mutex_);
    auto it = messages_.find(message_id);
    if (it != messages_.end() && it->second.sender_username == requester_username) {
        it->second.is_deleted = true;
        it->second.content = "[deleted]";
        save_messages();
        return true;
    }
    return false;
}

std::vector<Message> StorageManager::get_chat_messages(const std::string& chat_id) {
    std::lock_guard<std::mutex> lock(mutex_);
    std::vector<Message> result;
    for (const auto& pair : messages_) {
        if (pair.second.chat_id == chat_id && !pair.second.is_deleted) {
            result.push_back(pair.second);
        }
    }
    std::sort(result.begin(), result.end(), [](const Message& a, const Message& b) {
        return a.timestamp < b.timestamp;
    });
    return result;
}

std::vector<Message> StorageManager::get_unread_messages(const std::string& username, const std::string& chat_id, std::time_t last_read) {
    std::lock_guard<std::mutex> lock(mutex_);
    std::vector<Message> result;
    for (const auto& pair : messages_) {
        if (pair.second.chat_id == chat_id &&
            !pair.second.is_deleted &&
            pair.second.timestamp > last_read &&
            pair.second.sender_username != username) {
            result.push_back(pair.second);
        }
    }
    std::sort(result.begin(), result.end(), [](const Message& a, const Message& b) {
        return a.timestamp < b.timestamp;
    });
    return result;
}

void StorageManager::load_users() {
    std::ifstream file(get_users_file());
    if (!file.is_open()) return;

    std::string line;
    while (std::getline(file, line)) {
        if (line.empty()) continue;
        std::istringstream iss(line);
        std::string username, password_hash, online_str;
        if (std::getline(iss, username, '|') &&
            std::getline(iss, password_hash, '|') &&
            std::getline(iss, online_str)) {
            User user(username, password_hash);
            user.is_online = (online_str == "1");
            users_[username] = user;
        }
    }
}

void StorageManager::save_users() {
    std::ofstream file(get_users_file());
    if (!file.is_open()) return;

    for (const auto& pair : users_) {
        file << pair.second.username << "|"
             << pair.second.password_hash << "|"
             << (pair.second.is_online ? "1" : "0") << "\n";
    }
}

void StorageManager::load_chats() {
    std::ifstream file(get_chats_file());
    if (!file.is_open()) return;

    std::string line;
    while (std::getline(file, line)) {
        if (line.empty()) continue;
        std::istringstream iss(line);
        std::string chat_id, secret_code, creator, created_at_str, members_str;

        if (std::getline(iss, chat_id, '|') &&
            std::getline(iss, secret_code, '|') &&
            std::getline(iss, creator, '|') &&
            std::getline(iss, created_at_str, '|') &&
            std::getline(iss, members_str)) {

            Chat chat(creator);
            chat.chat_id = chat_id;
            chat.secret_code = secret_code;
            chat.created_at = std::stol(created_at_str);

            std::istringstream members_stream(members_str);
            std::string member;
            while (std::getline(members_stream, member, ',')) {
                if (!member.empty()) {
                    chat.add_member(member);
                }
            }

            chats_[chat_id] = chat;
            chat_code_to_id_[secret_code] = chat_id;
        }
    }
}

void StorageManager::save_chats() {
    std::ofstream file(get_chats_file());
    if (!file.is_open()) return;

    for (const auto& pair : chats_) {
        file << pair.second.chat_id << "|"
             << pair.second.secret_code << "|"
             << pair.second.creator_username << "|"
             << pair.second.created_at << "|";

        bool first = true;
        for (const auto& member : pair.second.members) {
            if (!first) file << ",";
            file << member;
            first = false;
        }
        file << "\n";
    }
}

void StorageManager::load_messages() {
    std::ifstream file(get_messages_file());
    if (!file.is_open()) return;

    std::string line;
    while (std::getline(file, line)) {
        if (line.empty()) continue;

        size_t pos = line.find('|');
        if (pos == std::string::npos) continue;

        std::string message_id = line.substr(0, pos);
        std::string rest = line.substr(pos + 1);

        std::istringstream iss(rest);
        std::string chat_id, sender, timestamp_str, deleted_str, content;

        if (std::getline(iss, chat_id, '|') &&
            std::getline(iss, sender, '|') &&
            std::getline(iss, timestamp_str, '|') &&
            std::getline(iss, deleted_str, '|')) {

            std::getline(iss, content);

            Message msg;
            msg.message_id = message_id;
            msg.chat_id = chat_id;
            msg.sender_username = sender;
            msg.timestamp = std::stol(timestamp_str);
            msg.is_deleted = (deleted_str == "1");
            msg.content = content;

            messages_[message_id] = msg;
        }
    }
}

void StorageManager::save_messages() {
    std::ofstream file(get_messages_file());
    if (!file.is_open()) return;

    for (const auto& pair : messages_) {
        file << pair.second.message_id << "|"
             << pair.second.chat_id << "|"
             << pair.second.sender_username << "|"
             << pair.second.timestamp << "|"
             << (pair.second.is_deleted ? "1" : "0") << "|"
             << pair.second.content << "\n";
    }
}

void StorageManager::load_user_last_read() {
    std::ifstream file(get_last_read_file());
    if (!file.is_open()) return;

    std::string line;
    while (std::getline(file, line)) {
        if (line.empty()) continue;
        size_t pos = line.find('|');
        if (pos == std::string::npos) continue;

        std::string key = line.substr(0, pos);
        std::string timestamp_str = line.substr(pos + 1);
        user_last_read_[key] = std::stol(timestamp_str);
    }
}

void StorageManager::save_user_last_read() {
    std::ofstream file(get_last_read_file());
    if (!file.is_open()) return;

    for (const auto& pair : user_last_read_) {
        file << pair.first << "|" << pair.second << "\n";
    }
}
