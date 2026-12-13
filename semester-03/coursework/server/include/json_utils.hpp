#ifndef JSON_UTILS_HPP
#define JSON_UTILS_HPP

#include <string>
#include <map>

class JsonUtils {
public:
    static std::string create_response(const std::string& type, bool success, const std::map<std::string, std::string>& data = {});
    static std::string create_error(const std::string& message);
    static std::map<std::string, std::string> parse_request(const std::string& json);
    static std::string escape_json(const std::string& str);
    static std::string unescape_json(const std::string& str);
};

#endif
