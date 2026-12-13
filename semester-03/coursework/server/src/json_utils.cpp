#include "../include/json_utils.hpp"
#include <sstream>
#include <iomanip>

std::string JsonUtils::escape_json(const std::string& str) {
    std::ostringstream o;
    for (char c : str) {
        switch (c) {
            case '"': o << "\\\""; break;
            case '\\': o << "\\\\"; break;
            case '\b': o << "\\b"; break;
            case '\f': o << "\\f"; break;
            case '\n': o << "\\n"; break;
            case '\r': o << "\\r"; break;
            case '\t': o << "\\t"; break;
            default:
                if ('\x00' <= c && c <= '\x1f') {
                    o << "\\u" << std::hex << std::setw(4) << std::setfill('0') << (int)c;
                } else {
                    o << c;
                }
        }
    }
    return o.str();
}

std::string JsonUtils::unescape_json(const std::string& str) {
    std::ostringstream o;
    for (size_t i = 0; i < str.length(); ++i) {
        if (str[i] == '\\' && i + 1 < str.length()) {
            switch (str[i + 1]) {
                case '"': o << '"'; ++i; break;
                case '\\': o << '\\'; ++i; break;
                case '/': o << '/'; ++i; break;
                case 'b': o << '\b'; ++i; break;
                case 'f': o << '\f'; ++i; break;
                case 'n': o << '\n'; ++i; break;
                case 'r': o << '\r'; ++i; break;
                case 't': o << '\t'; ++i; break;
                case 'u':
                    if (i + 5 < str.length()) {
                        std::string hex = str.substr(i + 2, 4);
                        int code = std::stoi(hex, nullptr, 16);
                        o << (char)code;
                        i += 5;
                    }
                    break;
                default: o << str[i]; break;
            }
        } else {
            o << str[i];
        }
    }
    return o.str();
}

std::string JsonUtils::create_response(const std::string& type, bool success, const std::map<std::string, std::string>& data) {
    std::ostringstream json;
    json << "{\"type\":\"" << type << "\",\"success\":" << (success ? "true" : "false");

    if (!data.empty()) {
        json << ",\"data\":{";
        bool first = true;
        for (const auto& pair : data) {
            if (!first) json << ",";
            json << "\"" << escape_json(pair.first) << "\":\"" << escape_json(pair.second) << "\"";
            first = false;
        }
        json << "}";
    }

    json << "}";
    return json.str();
}

std::string JsonUtils::create_error(const std::string& message) {
    std::ostringstream json;
    json << "{\"type\":\"error\",\"success\":false,\"message\":\"" << escape_json(message) << "\"}";
    return json.str();
}

std::map<std::string, std::string> JsonUtils::parse_request(const std::string& json) {
    std::map<std::string, std::string> result;

    size_t pos = 0;
    while ((pos = json.find('"', pos)) != std::string::npos) {
        size_t key_start = pos + 1;
        size_t key_end = json.find('"', key_start);
        if (key_end == std::string::npos) break;

        std::string key = json.substr(key_start, key_end - key_start);
        pos = key_end + 1;

        while (pos < json.length() && (json[pos] == ' ' || json[pos] == ':')) pos++;

        if (pos >= json.length()) break;

        std::string value;
        if (json[pos] == '"') {
            size_t value_start = pos + 1;
            size_t value_end = json.find('"', value_start);
            if (value_end == std::string::npos) break;
            value = json.substr(value_start, value_end - value_start);
            value = unescape_json(value);
            pos = value_end + 1;
        } else if (json[pos] == '{') {
            int brace_count = 1;
            size_t obj_start = pos;
            pos++;
            while (pos < json.length() && brace_count > 0) {
                if (json[pos] == '{') brace_count++;
                else if (json[pos] == '}') brace_count--;
                pos++;
            }
            value = json.substr(obj_start, pos - obj_start);
        } else {
            size_t value_start = pos;
            while (pos < json.length() && json[pos] != ',' && json[pos] != '}') pos++;
            value = json.substr(value_start, pos - value_start);
            while (!value.empty() && value.back() == ' ') value.pop_back();
        }

        result[key] = value;

        while (pos < json.length() && (json[pos] == ' ' || json[pos] == ',')) pos++;
    }

    return result;
}
