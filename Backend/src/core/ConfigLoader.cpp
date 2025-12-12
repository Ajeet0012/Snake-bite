#include "core/ConfigLoader.hpp"
#include <algorithm>
#include <mutex>

namespace snakebite {
namespace core {

ConfigLoader& ConfigLoader::getInstance() {
    static ConfigLoader instance;
    return instance;
}

bool ConfigLoader::loadFromFile(const std::string& config_path) {
    std::ifstream file(config_path);
    if (!file.is_open()) {
        return false;
    }
    
    std::string content((std::istreambuf_iterator<char>(file)),
                        std::istreambuf_iterator<char>());
    file.close();
    
    return loadFromString(content);
}

bool ConfigLoader::loadFromString(const std::string& config_content) {
    std::lock_guard<std::mutex> lock(mutex_);
    config_map_.clear();
    
    std::istringstream stream(config_content);
    std::string line;
    
    while (std::getline(stream, line)) {
        // Remove comments
        size_t comment_pos = line.find('#');
        if (comment_pos != std::string::npos) {
            line = line.substr(0, comment_pos);
        }
        
        // Trim whitespace
        line.erase(0, line.find_first_not_of(" \t"));
        line.erase(line.find_last_not_of(" \t") + 1);
        
        if (line.empty()) {
            continue;
        }
        
        // Parse key=value
        size_t eq_pos = line.find('=');
        if (eq_pos != std::string::npos) {
            std::string key = line.substr(0, eq_pos);
            std::string value = line.substr(eq_pos + 1);
            
            // Trim key and value
            key.erase(0, key.find_first_not_of(" \t"));
            key.erase(key.find_last_not_of(" \t") + 1);
            value.erase(0, value.find_first_not_of(" \t"));
            value.erase(value.find_last_not_of(" \t") + 1);
            
            if (!key.empty()) {
                config_map_[key] = value;
            }
        }
    }
    
    return true;
}

std::string ConfigLoader::getString(const std::string& key, const std::string& default_value) const {
    std::lock_guard<std::mutex> lock(mutex_);
    auto it = config_map_.find(key);
    return (it != config_map_.end()) ? it->second : default_value;
}

int ConfigLoader::getInt(const std::string& key, int default_value) const {
    std::string value = getString(key);
    if (value.empty()) {
        return default_value;
    }
    return std::stoi(value);
}

float ConfigLoader::getFloat(const std::string& key, float default_value) const {
    std::string value = getString(key);
    if (value.empty()) {
        return default_value;
    }
    return std::stof(value);
}

bool ConfigLoader::getBool(const std::string& key, bool default_value) const {
    std::string value = getString(key);
    if (value.empty()) {
        return default_value;
    }
    
    std::transform(value.begin(), value.end(), value.begin(), ::tolower);
    return (value == "true" || value == "1" || value == "yes");
}

bool ConfigLoader::hasKey(const std::string& key) const {
    std::lock_guard<std::mutex> lock(mutex_);
    return config_map_.find(key) != config_map_.end();
}

void ConfigLoader::setValue(const std::string& key, const std::string& value) {
    std::lock_guard<std::mutex> lock(mutex_);
    config_map_[key] = value;
}

void ConfigLoader::clear() {
    std::lock_guard<std::mutex> lock(mutex_);
    config_map_.clear();
}

} // namespace core
} // namespace snakebite

