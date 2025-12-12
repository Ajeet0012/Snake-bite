#include <catch2/catch_test_macros.hpp>
#include "../src/networking/PacketPipeline.hpp"
#include <cstring>

using namespace snakegame;

struct TestPacket {
    int32_t id;
    float value;
    char data[16];
};

TEST_CASE("PacketPipeline serializes trivially copyable types", "[packetpipeline]") {
    TestPacket original{123, 45.67f, "test data"};
    auto buffer = PacketPipeline::serialize(original);
    REQUIRE(buffer.size() == sizeof(TestPacket));

    TestPacket deserialized{};
    REQUIRE(PacketPipeline::deserialize(buffer, deserialized));
    REQUIRE(deserialized.id == original.id);
    REQUIRE(deserialized.value == Approx(original.value));
    REQUIRE(std::strcmp(deserialized.data, original.data) == 0);
}

TEST_CASE("PacketPipeline creates and converts packet buffers", "[packetpipeline]") {
    std::vector<uint8_t> data = {1, 2, 3, 4, 5};
    auto packet = PacketPipeline::createPacket(100, data);
    REQUIRE(packet.type == 100);
    REQUIRE(packet.size == 5);

    auto buffer = PacketPipeline::packetToBuffer(packet);
    auto reconstructed = PacketPipeline::bufferToPacket(buffer);
    REQUIRE(reconstructed.type == packet.type);
    REQUIRE(reconstructed.size == packet.size);
    REQUIRE(reconstructed.data == packet.data);
}

