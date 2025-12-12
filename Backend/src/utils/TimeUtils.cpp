#include "TimeUtils.hpp"
#include <chrono>
#include <ctime>
#include <sstream>
#include <iomanip>

namespace snakegame {

int64_t TimeUtils::getCurrentTimestamp() {
    return std::chrono::duration_cast<std::chrono::seconds>(
        std::chrono::system_clock::now().time_since_epoch()
    ).count();
}

int64_t TimeUtils::getCurrentTimestampMs() {
    return std::chrono::duration_cast<std::chrono::milliseconds>(
        std::chrono::system_clock::now().time_since_epoch()
    ).count();
}

std::string TimeUtils::formatTimestamp(int64_t timestamp) {
    std::time_t time = timestamp;
    std::tm* tm = std::localtime(&time);
    std::ostringstream oss;
    oss << std::put_time(tm, "%Y-%m-%d %H:%M:%S");
    return oss.str();
}

int64_t TimeUtils::parseTimestamp(const std::string& formatted) {
    // TODO: Implement timestamp parsing
    return 0;
}

} // namespace snakegame

