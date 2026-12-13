#include "../include/message_handler.hpp"
#include "../include/json_utils.hpp"
#include "../include/chat.hpp"
#include "../include/message.hpp"
#include "../include/connection_manager.hpp"
#include <sstream>
#include <map>
#include <ctime>
#ifdef __linux__
#include <crypt.h>
#else
#include <unistd.h>
#endif

MessageHandler::MessageHandler(StorageManager* storage, ConnectionManager* connection_manager)
    : storage_(storage), connection_manager_(connection_manager) {}

std::string MessageHandler::hash_password(const std::string& password) {
#ifdef __linux__
    char* hash = crypt(password.c_str(), "$6$");
    return hash ? std::string(hash) : password;
#else
    return password;
#endif
}

bool MessageHandler::require_authentication(Session* session) {
    return session && session->is_authenticated;
}

std::string MessageHandler::handle_request(Session* session, const std::string& json_request) {
    auto params = JsonUtils::parse_request(json_request);

    if (params.find("action") == params.end()) {
        return JsonUtils::create_error("Missing action field");
    }

    std::string action = params["action"];

    if (action == "register") {
        return handle_register(params);
    } else if (action == "login") {
        return handle_login(session, params);
    } else if (!require_authentication(session)) {
        return JsonUtils::create_error("Authentication required");
    }

    if (action == "create_chat") {
        return handle_create_chat(session, params);
    } else if (action == "join_chat") {
        return handle_join_chat(session, params);
    } else if (action == "leave_chat") {
        return handle_leave_chat(session, params);
    } else if (action == "delete_chat") {
        return handle_delete_chat(session, params);
    } else if (action == "list_chats") {
        return handle_list_chats(session, params);
    } else if (action == "list_members") {
        return handle_list_members(session, params);
    } else if (action == "send_message") {
        return handle_send_message(session, params);
    } else if (action == "delete_message") {
        return handle_delete_message(session, params);
    } else if (action == "list_messages") {
        return handle_list_messages(session, params);
    } else {
        return JsonUtils::create_error("Unknown action: " + action);
    }
}

std::string MessageHandler::handle_register(const std::map<std::string, std::string>& params) {
    if (params.find("username") == params.end() || params.find("password") == params.end()) {
        return JsonUtils::create_error("Missing username or password");
    }

    std::string username = params.at("username");
    std::string password = params.at("password");

    if (username.empty() || password.empty()) {
        return JsonUtils::create_error("Username and password cannot be empty");
    }

    std::string password_hash = hash_password(password);

    if (storage_->create_user(username, password_hash)) {
        std::map<std::string, std::string> data;
        data["username"] = username;
        return JsonUtils::create_response("register", true, data);
    } else {
        return JsonUtils::create_error("Username already exists");
    }
}

std::string MessageHandler::handle_login(Session* session, const std::map<std::string, std::string>& params) {
    if (params.find("username") == params.end() || params.find("password") == params.end()) {
        return JsonUtils::create_error("Missing username or password");
    }

    std::string username = params.at("username");
    std::string password = params.at("password");

    User* user = storage_->get_user(username);
    if (!user) {
        return JsonUtils::create_error("Invalid username or password");
    }

#ifdef __linux__
    char* test_hash = crypt(password.c_str(), user->password_hash.c_str());
    if (!test_hash || user->password_hash != test_hash) {
        return JsonUtils::create_error("Invalid username or password");
    }
#else
    if (user->password_hash != password) {
        return JsonUtils::create_error("Invalid username or password");
    }
#endif

    session->user = *user;
    session->is_authenticated = true;
    storage_->set_user_online(username, true);

    std::map<std::string, std::string> data;
    data["username"] = username;

    return JsonUtils::create_response("login", true, data);
}

std::string MessageHandler::handle_create_chat(Session* session, const std::map<std::string, std::string>& params) {
    std::string chat_id = storage_->create_chat(session->user.username, "");

    Chat* chat = storage_->get_chat(chat_id);
    if (!chat) {
        return JsonUtils::create_error("Failed to create chat");
    }

    std::map<std::string, std::string> data;
    data["chat_id"] = chat_id;
    data["secret_code"] = chat->secret_code;
    return JsonUtils::create_response("create_chat", true, data);
}

std::string MessageHandler::handle_join_chat(Session* session, const std::map<std::string, std::string>& params) {
    if (params.find("secret_code") == params.end()) {
        return JsonUtils::create_error("Missing secret_code");
    }

    std::string secret_code = params.at("secret_code");
    Chat* chat = storage_->get_chat_by_code(secret_code);

    if (!chat) {
        return JsonUtils::create_error("Invalid secret code");
    }

    if (chat->is_member(session->user.username)) {
        return JsonUtils::create_error("Already a member of this chat");
    }

    if (storage_->add_member_to_chat(chat->chat_id, session->user.username)) {
        std::map<std::string, std::string> data;
        data["chat_id"] = chat->chat_id;
        return JsonUtils::create_response("join_chat", true, data);
    } else {
        return JsonUtils::create_error("Failed to join chat");
    }
}

std::string MessageHandler::handle_leave_chat(Session* session, const std::map<std::string, std::string>& params) {
    if (params.find("chat_id") == params.end()) {
        return JsonUtils::create_error("Missing chat_id");
    }

    std::string chat_id = params.at("chat_id");
    Chat* chat = storage_->get_chat(chat_id);

    if (!chat || !chat->is_member(session->user.username)) {
        return JsonUtils::create_error("Not a member of this chat");
    }

    if (chat->creator_username == session->user.username) {
        return JsonUtils::create_error("Chat creator cannot leave the chat. Use delete_chat instead.");
    }

    if (storage_->remove_member_from_chat(chat_id, session->user.username)) {
        if (connection_manager_) {
            notify_member_left(chat_id, session->user.username);
        }
        return JsonUtils::create_response("leave_chat", true);
    } else {
        return JsonUtils::create_error("Failed to leave chat");
    }
}

std::string MessageHandler::handle_delete_chat(Session* session, const std::map<std::string, std::string>& params) {
    if (params.find("chat_id") == params.end()) {
        return JsonUtils::create_error("Missing chat_id");
    }

    std::string chat_id = params.at("chat_id");

    if (storage_->delete_chat(chat_id, session->user.username)) {
        return JsonUtils::create_response("delete_chat", true);
    } else {
        return JsonUtils::create_error("Failed to delete chat or insufficient permissions");
    }
}

std::string MessageHandler::handle_list_chats(Session* session, const std::map<std::string, std::string>& params) {
    auto chats = storage_->get_user_chats(session->user.username);

    std::ostringstream json;
    json << "{\"type\":\"list_chats\",\"success\":true,\"chats\":[";

    bool first = true;
    for (const auto& chat : chats) {
        if (!first) json << ",";
        json << "{\"chat_id\":\"" << JsonUtils::escape_json(chat.chat_id) << "\","
             << "\"secret_code\":\"" << JsonUtils::escape_json(chat.secret_code) << "\","
             << "\"creator\":\"" << JsonUtils::escape_json(chat.creator_username) << "\","
             << "\"created_at\":" << chat.created_at << "}";
        first = false;
    }

    json << "]}";
    return json.str();
}

std::string MessageHandler::handle_list_members(Session* session, const std::map<std::string, std::string>& params) {
    if (params.find("chat_id") == params.end()) {
        return JsonUtils::create_error("Missing chat_id");
    }

    std::string chat_id = params.at("chat_id");
    Chat* chat = storage_->get_chat(chat_id);

    if (!chat || !chat->is_member(session->user.username)) {
        return JsonUtils::create_error("Not a member of this chat");
    }

    auto members = storage_->get_chat_members(chat_id);

    std::ostringstream json;
    json << "{\"type\":\"list_members\",\"success\":true,\"members\":[";

    bool first = true;
    for (const auto& member : members) {
        if (!first) json << ",";
        json << "\"" << JsonUtils::escape_json(member) << "\"";
        first = false;
    }

    json << "]}";
    return json.str();
}

std::string MessageHandler::handle_send_message(Session* session, const std::map<std::string, std::string>& params) {
    if (params.find("chat_id") == params.end() || params.find("content") == params.end()) {
        return JsonUtils::create_error("Missing chat_id or content");
    }

    std::string chat_id = params.at("chat_id");
    std::string content = params.at("content");

    Chat* chat = storage_->get_chat(chat_id);
    if (!chat || !chat->is_member(session->user.username)) {
        return JsonUtils::create_error("Not a member of this chat");
    }

    std::string message_id = storage_->create_message(chat_id, session->user.username, content);

    if (connection_manager_) {
        Message* msg = storage_->get_message(message_id);
        if (msg) {
            notify_new_message(chat_id, message_id, session->user.username, content, msg->timestamp);
        }
    }

    std::map<std::string, std::string> data;
    data["message_id"] = message_id;
    data["chat_id"] = chat_id;
    return JsonUtils::create_response("send_message", true, data);
}

std::string MessageHandler::handle_delete_message(Session* session, const std::map<std::string, std::string>& params) {
    if (params.find("message_id") == params.end()) {
        return JsonUtils::create_error("Missing message_id");
    }

    std::string message_id = params.at("message_id");

    Message* msg = storage_->get_message(message_id);
    std::string chat_id;
    if (msg) {
        chat_id = msg->chat_id;
    }

    if (storage_->delete_message(message_id, session->user.username)) {
        if (connection_manager_ && !chat_id.empty()) {
            notify_message_deleted(chat_id, message_id);
        }
        return JsonUtils::create_response("delete_message", true);
    } else {
        return JsonUtils::create_error("Failed to delete message or insufficient permissions");
    }
}

std::string MessageHandler::handle_list_messages(Session* session, const std::map<std::string, std::string>& params) {
    if (params.find("chat_id") == params.end()) {
        return JsonUtils::create_error("Missing chat_id");
    }

    std::string chat_id = params.at("chat_id");
    Chat* chat = storage_->get_chat(chat_id);

    if (!chat || !chat->is_member(session->user.username)) {
        return JsonUtils::create_error("Not a member of this chat");
    }

    auto messages = storage_->get_chat_messages(chat_id);

    std::ostringstream json;
    json << "{\"type\":\"list_messages\",\"success\":true,\"messages\":[";

    bool first = true;
    for (const auto& msg : messages) {
        if (!first) json << ",";
        json << "{\"message_id\":\"" << JsonUtils::escape_json(msg.message_id) << "\","
             << "\"sender\":\"" << JsonUtils::escape_json(msg.sender_username) << "\","
             << "\"content\":\"" << JsonUtils::escape_json(msg.content) << "\","
             << "\"timestamp\":" << msg.timestamp << "}";
        first = false;
    }

    json << "]}";
    return json.str();
}

void MessageHandler::notify_new_message(const std::string& chat_id, const std::string& message_id,
                                      const std::string& sender, const std::string& content, std::time_t timestamp) {
    if (!connection_manager_) {
        return;
    }

    auto members = storage_->get_chat_members(chat_id);

    std::ostringstream json;
    json << "{\"type\":\"new_message\",\"chat_id\":\"" << JsonUtils::escape_json(chat_id) << "\","
         << "\"message\":{"
         << "\"message_id\":\"" << JsonUtils::escape_json(message_id) << "\","
         << "\"sender\":\"" << JsonUtils::escape_json(sender) << "\","
         << "\"content\":\"" << JsonUtils::escape_json(content) << "\","
         << "\"timestamp\":" << timestamp << "}}";

    connection_manager_->notify_chat_members(members, json.str());
}

void MessageHandler::notify_message_deleted(const std::string& chat_id, const std::string& message_id) {
    if (!connection_manager_) {
        return;
    }

    auto members = storage_->get_chat_members(chat_id);

    std::ostringstream json;
    json << "{\"type\":\"message_deleted\",\"chat_id\":\"" << JsonUtils::escape_json(chat_id) << "\","
         << "\"message_id\":\"" << JsonUtils::escape_json(message_id) << "\"}";

    connection_manager_->notify_chat_members(members, json.str());
}

void MessageHandler::notify_member_left(const std::string& chat_id, const std::string& username) {
    if (!connection_manager_) {
        return;
    }

    auto members = storage_->get_chat_members(chat_id);

    std::ostringstream json;
    json << "{\"type\":\"member_left\",\"chat_id\":\"" << JsonUtils::escape_json(chat_id) << "\","
         << "\"username\":\"" << JsonUtils::escape_json(username) << "\"}";

    connection_manager_->notify_chat_members(members, json.str());
}
