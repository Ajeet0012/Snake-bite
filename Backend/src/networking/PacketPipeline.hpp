#pragma once

#include <vector>
#include <memory>
#include <cstdint>
#include <cstring>
#include <type_traits>

namespace snakegame {

/**
 * PacketPipeline - Zero-copy binary packet serializer/deserializer
 */
class PacketPipeline {
public:
    struct Packet {
        uint16_t type;
        uint16_t size;
        std::vector<uint8_t> data;
    };

    PacketPipeline();
    ~PacketPipeline();

    // Serialization
    template<typename T>
    static std::vector<uint8_t> serialize(const T& obj);

    template<typename T>
    static bool deserialize(const std::vector<uint8_t>& data, T& obj);

    // Packet creation
    static Packet createPacket(uint16_t type, const std::vector<uint8_t>& data);
    static std::vector<uint8_t> packetToBuffer(const Packet& packet);
    static Packet bufferToPacket(const std::vector<uint8_t>& buffer);

    // Zero-copy operations
    static void* getDataPointer(std::vector<uint8_t>& buffer, size_t offset);
    static const void* getDataPointer(const std::vector<uint8_t>& buffer, size_t offset);

private:
    static constexpr size_t HEADER_SIZE = sizeof(uint16_t) * 2;
};

// Template serialization for POD types
template<typename T>
std::vector<uint8_t> PacketPipeline::serialize(const T& obj) {
    static_assert(std::is_trivially_copyable_v<T>, "Type must be trivially copyable");
    
    std::vector<uint8_t> buffer(sizeof(T));
    std::memcpy(buffer.data(), &obj, sizeof(T));
    return buffer;
}

template<typename T>
bool PacketPipeline::deserialize(const std::vector<uint8_t>& data, T& obj) {
    static_assert(std::is_trivially_copyable_v<T>, "Type must be trivially copyable");
    
    if (data.size() < sizeof(T)) {
        return false;
    }
    
    std::memcpy(&obj, data.data(), sizeof(T));
    return true;
}

} // namespace snakegame

