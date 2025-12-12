#include "ProtobufCodec.hpp"
#include "core/Logger.hpp"
#include <google/protobuf/message.h>
#include <google/protobuf/io/coded_stream.h>
#include <google/protobuf/io/zero_copy_stream_impl.h>
#include <sstream>
#include <unordered_map>
#include <functional>

namespace snakegame {

std::unordered_map<std::string, ProtobufCodec::MessageFactory> ProtobufCodec::s_factories;

ProtobufCodec::ProtobufCodec() {
}

ProtobufCodec::~ProtobufCodec() {
}

std::vector<uint8_t> ProtobufCodec::encode(const google::protobuf::Message& message) {
    std::vector<uint8_t> buffer(message.ByteSizeLong());
    
    if (!message.SerializeToArray(buffer.data(), static_cast<int>(buffer.size()))) {
        LOG_ERROR("Failed to serialize protobuf message");
        return {};
    }
    
    return buffer;
}

bool ProtobufCodec::decode(const std::vector<uint8_t>& data, google::protobuf::Message& message) {
    return message.ParseFromArray(data.data(), static_cast<int>(data.size()));
}

std::vector<uint8_t> ProtobufCodec::encodeWithType(const std::string& typeName,
                                                    const google::protobuf::Message& message) {
    std::vector<uint8_t> buffer;
    
    // Write type name length (4 bytes)
    uint32_t typeNameLength = static_cast<uint32_t>(typeName.length());
    buffer.resize(4 + typeNameLength);
    std::memcpy(buffer.data(), &typeNameLength, 4);
    std::memcpy(buffer.data() + 4, typeName.data(), typeNameLength);
    
    // Append message data
    std::vector<uint8_t> messageData = encode(message);
    buffer.insert(buffer.end(), messageData.begin(), messageData.end());
    
    return buffer;
}

std::unique_ptr<google::protobuf::Message> ProtobufCodec::decodeWithType(
    const std::vector<uint8_t>& data,
    const std::string& typeName) {
    
    if (data.size() < 4) {
        return nullptr;
    }
    
    // Read type name length
    uint32_t typeNameLength;
    std::memcpy(&typeNameLength, data.data(), 4);
    
    if (data.size() < 4 + typeNameLength) {
        return nullptr;
    }
    
    // Read type name
    std::string readTypeName(reinterpret_cast<const char*>(data.data() + 4), typeNameLength);
    
    // Create message
    auto message = createMessage(readTypeName);
    if (!message) {
        return nullptr;
    }
    
    // Decode message data
    std::vector<uint8_t> messageData(data.begin() + 4 + typeNameLength, data.end());
    if (!decode(messageData, *message)) {
        return nullptr;
    }
    
    return message;
}

void ProtobufCodec::registerType(const std::string& typeName, MessageFactory factory) {
    s_factories[typeName] = factory;
}

std::unique_ptr<google::protobuf::Message> ProtobufCodec::createMessage(const std::string& typeName) {
    auto it = s_factories.find(typeName);
    if (it != s_factories.end()) {
        return it->second();
    }
    
    LOG_ERROR("Unknown protobuf message type: {}", typeName);
    return nullptr;
}

} // namespace snakegame

