#pragma once

#include <string>
#include <unordered_map>
#include <vector>

namespace snakegame {

/**
 * JsonParser - Simple JSON parsing utility
 */
class JsonParser {
public:
    static std::unordered_map<std::string, std::string> parseObject(const std::string& json);
    static std::vector<std::string> parseArray(const std::string& json);
    static std::string stringify(const std::unordered_map<std::string, std::string>& obj);
    
private:
    // TODO: Implement JSON parsing logic or use a library like nlohmann/json
};

} // namespace snakegame

