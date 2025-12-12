#pragma once

#include <string>
#include <vector>
#include <unordered_map>
#include <cstdint>
#include <mutex>
#include <cmath>

namespace snakegame {

/**
 * RegionSelector - Region-aware server selection for low latency
 */
class RegionSelector {
public:
    struct Region {
        std::string id;
        std::string name;
        double latitude;
        double longitude;
        std::string serverEndpoint;
        int32_t ping{0};
        int32_t capacity{0};
        int32_t currentLoad{0};
    };

    RegionSelector();
    ~RegionSelector();

    // Region management
    void addRegion(const Region& region);
    void removeRegion(const std::string& regionId);
    Region getRegion(const std::string& regionId) const;

    // Selection
    std::string selectBestRegion(double clientLatitude, double clientLongitude) const;
    std::string selectBestRegionByPing(const std::string& clientRegionId) const;
    std::vector<std::string> getRegionsByProximity(double latitude, double longitude,
                                                   size_t count = 3) const;

    // Load balancing
    void updateRegionLoad(const std::string& regionId, int32_t load);
    std::string selectLeastLoadedRegion() const;

    // Statistics
    size_t getRegionCount() const { return m_regions.size(); }
    std::vector<std::string> getAllRegionIds() const;

private:
    mutable std::mutex m_mutex;
    std::unordered_map<std::string, Region> m_regions;
    
    double calculateDistance(double lat1, double lon1, double lat2, double lon2) const;
};

} // namespace snakegame

