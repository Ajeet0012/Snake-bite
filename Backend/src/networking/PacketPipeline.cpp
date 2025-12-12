#include "PacketPipeline.hpp"
#include "core/Logger.hpp"
#include <stdexcept>

namespace snakegame {

PacketPipeline::PacketPipeline() {
}

PacketPipeline::~PacketPipeline() {
}

PacketPipeline::Packet PacketPipeline::createPacket(uint16_t type, const std::vector<uint8_t>& data) {
    Packet packet;
    packet.type = type;
    packet.size = static_cast<uint16_t>(data.size());
    packet.data = data;
    return packet;
}

std::vector<uint8_t> PacketPipeline::packetToBuffer(const Packet& packet) {
    std::vector<uint8_t> buffer(HEADER_SIZE + packet.size);
    
    // Write header
    std::memcpy(buffer.data(), &packet.type, sizeof(uint16_t));
    std::memcpy(buffer.data() + sizeof(uint16_t), &packet.size, sizeof(uint16_t));
    
    // Write data
    if (packet.size > 0) {
        std::memcpy(buffer.data() + HEADER_SIZE, packet.data.data(), packet.size);
    }
    
    return buffer;
}

PacketPipeline::Packet PacketPipeline::bufferToPacket(const std::vector<uint8_t>& buffer) {
    if (buffer.size() < HEADER_SIZE) {
        throw std::runtime_error("Buffer too small for packet header");
    }

    Packet packet;
    std::memcpy(&packet.type, buffer.data(), sizeof(uint16_t));
    std::memcpy(&packet.size, buffer.data() + sizeof(uint16_t), sizeof(uint16_t));

    if (buffer.size() < HEADER_SIZE + packet.size) {
        throw std::runtime_error("Buffer too small for packet data");
    }

    packet.data.resize(packet.size);
    if (packet.size > 0) {
        std::memcpy(packet.data.data(), buffer.data() + HEADER_SIZE, packet.size);
    }

    return packet;
}

void* PacketPipeline::getDataPointer(std::vector<uint8_t>& buffer, size_t offset) {
    if (offset >= buffer.size()) {
        return nullptr;
    }
    return buffer.data() + offset;
}

const void* PacketPipeline::getDataPointer(const std::vector<uint8_t>& buffer, size_t offset) {
    if (offset >= buffer.size()) {
        return nullptr;
    }
    return buffer.data() + offset;
}

} // namespace snakegame

