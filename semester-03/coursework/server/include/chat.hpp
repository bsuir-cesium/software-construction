#ifndef CHAT_HPP
#define CHAT_HPP

#include <string>
#include <set>
#include <ctime>

struct Chat {
    std::string chat_id;
    std::string secret_code;
    std::string creator_username;
    std::set<std::string> members;
    std::time_t created_at;

    Chat() : created_at(std::time(nullptr)) {}
    Chat(const std::string& creator_username)
        : creator_username(creator_username), created_at(std::time(nullptr)) {}

    bool is_member(const std::string& username) const {
        return members.find(username) != members.end();
    }

    bool is_creator(const std::string& username) const {
        return creator_username == username;
    }

    void add_member(const std::string& username) {
        members.insert(username);
    }

    void remove_member(const std::string& username) {
        members.erase(username);
    }
};

#endif
