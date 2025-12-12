#include <gtest/gtest.h>
#include "../src/matchmaking/MMR.hpp"
#include "../src/matchmaking/RegionSelector.hpp"
#include "../src/matchmaking/ShardBalancer.hpp"

using namespace snakegame;

TEST(MMRTest, RatingManagement) {
    MMR mmr;
    
    auto rating1 = mmr.getRating("player1");
    EXPECT_EQ(rating1.rating, 1500.0); // Default ELO
    
    mmr.updateRating("player1", 1500.0, true); // Win
    rating1 = mmr.getRating("player1");
    EXPECT_GT(rating1.rating, 1500.0);
    EXPECT_EQ(rating1.gamesPlayed, 1);
    EXPECT_EQ(rating1.wins, 1);
}

TEST(MMRTest, FindPlayersInRange) {
    MMR mmr;
    
    mmr.setRating("player1", {1500.0, 0, 0, 0, 32.0});
    mmr.setRating("player2", {1600.0, 0, 0, 0, 32.0});
    mmr.setRating("player3", {1700.0, 0, 0, 0, 32.0});
    mmr.setRating("player4", {2000.0, 0, 0, 0, 32.0});
    
    auto matches = mmr.findPlayersInRange("player1", 200.0, 10);
    EXPECT_GE(matches.size(), 2); // Should find player2 and player3
}

TEST(RegionSelectorTest, RegionManagement) {
    RegionSelector selector;
    
    RegionSelector::Region region;
    region.id = "us-east";
    region.name = "US East";
    region.latitude = 40.7128;
    region.longitude = -74.0060;
    region.serverEndpoint = "us-east.example.com";
    
    selector.addRegion(region);
    EXPECT_EQ(selector.getRegionCount(), 1);
    
    auto retrieved = selector.getRegion("us-east");
    EXPECT_EQ(retrieved.id, "us-east");
}

TEST(RegionSelectorTest, BestRegionSelection) {
    RegionSelector selector;
    
    RegionSelector::Region usEast;
    usEast.id = "us-east";
    usEast.latitude = 40.7128;
    usEast.longitude = -74.0060;
    usEast.currentLoad = 50;
    usEast.capacity = 100;
    selector.addRegion(usEast);
    
    RegionSelector::Region euWest;
    euWest.id = "eu-west";
    euWest.latitude = 51.5074;
    euWest.longitude = -0.1278;
    euWest.currentLoad = 30;
    euWest.capacity = 100;
    selector.addRegion(euWest);
    
    // Client in New York should prefer us-east
    std::string best = selector.selectBestRegion(40.7128, -74.0060);
    EXPECT_EQ(best, "us-east");
}

TEST(ShardBalancerTest, ShardManagement) {
    ShardBalancer balancer;
    
    ShardBalancer::Shard shard;
    shard.id = "shard-1";
    shard.regionId = "us-east";
    shard.maxCapacity = 1000;
    shard.currentLoad = 500;
    
    balancer.addShard(shard);
    EXPECT_EQ(balancer.getShardCount(), 1);
    
    auto retrieved = balancer.getShard("shard-1");
    EXPECT_EQ(retrieved.id, "shard-1");
}

TEST(ShardBalancerTest, LoadBalancing) {
    ShardBalancer balancer;
    
    ShardBalancer::Shard shard1;
    shard1.id = "shard-1";
    shard1.currentLoad = 800;
    shard1.maxCapacity = 1000;
    shard1.isHealthy = true;
    balancer.addShard(shard1);
    
    ShardBalancer::Shard shard2;
    shard2.id = "shard-2";
    shard2.currentLoad = 200;
    shard2.maxCapacity = 1000;
    shard2.isHealthy = true;
    balancer.addShard(shard2);
    
    // Should select shard-2 (less loaded)
    std::string selected = balancer.selectShardForRoom();
    EXPECT_EQ(selected, "shard-2");
}

