#ifndef USER_HPP
#define USER_HPP

#include <string>

struct User {
    std::string username;
    std::string password_hash;
    bool is_online;

    User() : is_online(false) {}
    User(const std::string& username, const std::string& password_hash)
        : username(username), password_hash(password_hash), is_online(false) {}
};

#endif
