#ifndef MESSAGE_HPP
#define MESSAGE_HPP

#include <string>
#include <ctime>

struct Message {
    std::string message_id;
    std::string chat_id;
    std::string sender_username;
    std::string content;
    std::time_t timestamp;
    bool is_deleted;

    Message() : timestamp(std::time(nullptr)), is_deleted(false) {}
    Message(const std::string& chat_id, const std::string& sender_username, const std::string& content)
        : chat_id(chat_id), sender_username(sender_username), content(content),
          timestamp(std::time(nullptr)), is_deleted(false) {}
};

#endif
