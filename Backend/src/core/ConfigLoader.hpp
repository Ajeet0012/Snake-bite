#pragma once

#include <string>
#include <unordered_map>
#include <memory>
#include <fstream>
#include <sstream>

namespace snakebite {
namespace core {

class ConfigLoader {
public:
    static ConfigLoader& getInstance();
    
    bool loadFromFile(const std::string& config_path);
    bool loadFromString(const std::string& config_content);
    
    std::string getString(const std::string& key, const std::string& default_value = "") const;
    int getInt(const std::string& key, int default_value = 0) const;
    float getFloat(const std::string& key, float default_value = 0.0f) const;
    bool getBool(const std::string& key, bool default_value = false) const;
    
    bool hasKey(const std::string& key) const;
    void setValue(const std::string& key, const std::string& value);
    
    void clear();

private:
    ConfigLoader() = default;
    ~ConfigLoader() = default;
    ConfigLoader(const ConfigLoader&) = delete;
    ConfigLoader& operator=(const ConfigLoader&) = delete;
    
    std::unordered_map<std::string, std::string> config_map_;
    mutable std::mutex mutex_;
};

} // namespace core
} // namespace snakebite

