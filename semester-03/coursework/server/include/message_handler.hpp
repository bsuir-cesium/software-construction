#ifndef MESSAGE_HANDLER_HPP
#define MESSAGE_HANDLER_HPP

#include <string>
#include <map>
#include "storage_manager.hpp"
#include "session.hpp"

class ConnectionManager;

class MessageHandler {
public:
    explicit MessageHandler(StorageManager* storage, ConnectionManager* connection_manager = nullptr);

    std::string handle_request(Session* session, const std::string& json_request);

private:
    StorageManager* storage_;
    ConnectionManager* connection_manager_;

    std::string handle_register(const std::map<std::string, std::string>& params);
    std::string handle_login(Session* session, const std::map<std::string, std::string>& params);
    std::string handle_create_chat(Session* session, const std::map<std::string, std::string>& params);
    std::string handle_join_chat(Session* session, const std::map<std::string, std::string>& params);
    std::string handle_leave_chat(Session* session, const std::map<std::string, std::string>& params);
    std::string handle_delete_chat(Session* session, const std::map<std::string, std::string>& params);
    std::string handle_list_chats(Session* session, const std::map<std::string, std::string>& params);
    std::string handle_list_members(Session* session, const std::map<std::string, std::string>& params);
    std::string handle_send_message(Session* session, const std::map<std::string, std::string>& params);
    std::string handle_delete_message(Session* session, const std::map<std::string, std::string>& params);
    std::string handle_list_messages(Session* session, const std::map<std::string, std::string>& params);

    std::string hash_password(const std::string& password);
    bool require_authentication(Session* session);
    void notify_new_message(const std::string& chat_id, const std::string& message_id,
                           const std::string& sender, const std::string& content, std::time_t timestamp);
    void notify_message_deleted(const std::string& chat_id, const std::string& message_id);
    void notify_member_left(const std::string& chat_id, const std::string& username);
};

#endif
