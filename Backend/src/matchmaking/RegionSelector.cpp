#include "RegionSelector.hpp"
#include "core/Logger.hpp"
#include <algorithm>
#include <cmath>
#include <limits>

namespace snakegame {

constexpr double EARTH_RADIUS_KM = 6371.0;

RegionSelector::RegionSelector() {
}

RegionSelector::~RegionSelector() {
}

void RegionSelector::addRegion(const Region& region) {
    std::lock_guard<std::mutex> lock(m_mutex);
    m_regions[region.id] = region;
    LOG_INFO("Added region: {} ({})", region.id, region.name);
}

void RegionSelector::removeRegion(const std::string& regionId) {
    std::lock_guard<std::mutex> lock(m_mutex);
    m_regions.erase(regionId);
}

RegionSelector::Region RegionSelector::getRegion(const std::string& regionId) const {
    std::lock_guard<std::mutex> lock(m_mutex);
    auto it = m_regions.find(regionId);
    if (it != m_regions.end()) {
        return it->second;
    }
    return {};
}

std::string RegionSelector::selectBestRegion(double clientLatitude, double clientLongitude) const {
    std::lock_guard<std::mutex> lock(m_mutex);
    
    if (m_regions.empty()) {
        return "";
    }
    
    std::string bestRegion;
    double minDistance = std::numeric_limits<double>::max();
    
    for (const auto& [id, region] : m_regions) {
        double distance = calculateDistance(clientLatitude, clientLongitude,
                                           region.latitude, region.longitude);
        
        // Factor in load (prefer regions with lower load)
        double loadFactor = 1.0 + (region.currentLoad / static_cast<double>(region.capacity));
        double score = distance * loadFactor;
        
        if (score < minDistance) {
            minDistance = score;
            bestRegion = id;
        }
    }
    
    return bestRegion;
}

std::string RegionSelector::selectBestRegionByPing(const std::string& clientRegionId) const {
    std::lock_guard<std::mutex> lock(m_mutex);
    
    auto it = m_regions.find(clientRegionId);
    if (it != m_regions.end()) {
        return clientRegionId; // Client's region is best
    }
    
    // Find region with lowest ping
    std::string bestRegion;
    int32_t minPing = INT32_MAX;
    
    for (const auto& [id, region] : m_regions) {
        if (region.ping < minPing) {
            minPing = region.ping;
            bestRegion = id;
        }
    }
    
    return bestRegion;
}

std::vector<std::string> RegionSelector::getRegionsByProximity(
    double latitude, double longitude, size_t count) const {
    
    std::lock_guard<std::mutex> lock(m_mutex);
    
    std::vector<std::pair<std::string, double>> distances;
    
    for (const auto& [id, region] : m_regions) {
        double distance = calculateDistance(latitude, longitude,
                                           region.latitude, region.longitude);
        distances.emplace_back(id, distance);
    }
    
    // Sort by distance
    std::sort(distances.begin(), distances.end(),
        [](const auto& a, const auto& b) {
            return a.second < b.second;
        });
    
    // Return top N
    std::vector<std::string> results;
    for (size_t i = 0; i < std::min(count, distances.size()); ++i) {
        results.push_back(distances[i].first);
    }
    
    return results;
}

void RegionSelector::updateRegionLoad(const std::string& regionId, int32_t load) {
    std::lock_guard<std::mutex> lock(m_mutex);
    auto it = m_regions.find(regionId);
    if (it != m_regions.end()) {
        it->second.currentLoad = load;
    }
}

std::string RegionSelector::selectLeastLoadedRegion() const {
    std::lock_guard<std::mutex> lock(m_mutex);
    
    if (m_regions.empty()) {
        return "";
    }
    
    std::string bestRegion;
    double minLoadRatio = std::numeric_limits<double>::max();
    
    for (const auto& [id, region] : m_regions) {
        if (region.capacity == 0) {
            continue;
        }
        
        double loadRatio = region.currentLoad / static_cast<double>(region.capacity);
        if (loadRatio < minLoadRatio) {
            minLoadRatio = loadRatio;
            bestRegion = id;
        }
    }
    
    return bestRegion;
}

std::vector<std::string> RegionSelector::getAllRegionIds() const {
    std::lock_guard<std::mutex> lock(m_mutex);
    
    std::vector<std::string> ids;
    for (const auto& [id, region] : m_regions) {
        ids.push_back(id);
    }
    
    return ids;
}

double RegionSelector::calculateDistance(double lat1, double lon1, 
                                        double lat2, double lon2) const {
    // Haversine formula
    double dLat = (lat2 - lat1) * M_PI / 180.0;
    double dLon = (lon2 - lon1) * M_PI / 180.0;
    
    double a = std::sin(dLat / 2) * std::sin(dLat / 2) +
               std::cos(lat1 * M_PI / 180.0) * std::cos(lat2 * M_PI / 180.0) *
               std::sin(dLon / 2) * std::sin(dLon / 2);
    
    double c = 2 * std::atan2(std::sqrt(a), std::sqrt(1 - a));
    return EARTH_RADIUS_KM * c;
}

} // namespace snakegame

