#pragma once

#include <string>
#include <vector>
#include <memory>
#include <google/protobuf/message.h>

namespace snakegame {

/**
 * ProtobufCodec - Protobuf encoder/decoder pipeline
 */
class ProtobufCodec {
public:
    ProtobufCodec();
    ~ProtobufCodec();

    // Encode protobuf message to binary
    static std::vector<uint8_t> encode(const google::protobuf::Message& message);
    
    // Decode binary to protobuf message
    static bool decode(const std::vector<uint8_t>& data, google::protobuf::Message& message);
    
    // Encode with type prefix
    static std::vector<uint8_t> encodeWithType(const std::string& typeName, 
                                               const google::protobuf::Message& message);
    
    // Decode with type prefix
    static std::unique_ptr<google::protobuf::Message> decodeWithType(
        const std::vector<uint8_t>& data, 
        const std::string& typeName);

    // Type registry for dynamic message creation
    using MessageFactory = std::function<std::unique_ptr<google::protobuf::Message>()>;
    static void registerType(const std::string& typeName, MessageFactory factory);
    static std::unique_ptr<google::protobuf::Message> createMessage(const std::string& typeName);

private:
    static std::unordered_map<std::string, MessageFactory> s_factories;
};

} // namespace snakegame

