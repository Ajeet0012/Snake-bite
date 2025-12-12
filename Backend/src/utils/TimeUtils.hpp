#pragma once

#include <cstdint>
#include <string>

namespace snakegame {

/**
 * TimeUtils - Time-related utility functions
 */
class TimeUtils {
public:
    static int64_t getCurrentTimestamp();
    static int64_t getCurrentTimestampMs();
    static std::string formatTimestamp(int64_t timestamp);
    static int64_t parseTimestamp(const std::string& formatted);
};

} // namespace snakegame

