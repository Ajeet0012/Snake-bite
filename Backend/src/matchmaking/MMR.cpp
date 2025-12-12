#include "MMR.hpp"
#include "core/Logger.hpp"
#include <algorithm>
#include <numeric>

namespace snakegame {

MMR::MMR() {
}

MMR::~MMR() {
}

MMR::PlayerRating MMR::getRating(const std::string& playerId) const {
    std::lock_guard<std::mutex> lock(m_mutex);
    auto it = m_ratings.find(playerId);
    if (it != m_ratings.end()) {
        return it->second;
    }
    
    // Return default rating for new player
    PlayerRating defaultRating;
    return defaultRating;
}

void MMR::setRating(const std::string& playerId, const PlayerRating& rating) {
    std::lock_guard<std::mutex> lock(m_mutex);
    m_ratings[playerId] = rating;
}

void MMR::updateRating(const std::string& playerId, double opponentRating, bool won) {
    std::lock_guard<std::mutex> lock(m_mutex);
    
    PlayerRating& rating = m_ratings[playerId];
    double expectedScore = calculateExpectedScore(rating.rating, opponentRating);
    double actualScore = won ? 1.0 : 0.0;
    
    rating.rating = calculateNewRating(rating.rating, expectedScore, won, rating.kFactor);
    rating.gamesPlayed++;
    
    if (won) {
        rating.wins++;
    } else {
        rating.losses++;
    }
    
    // Adjust K-factor based on games played (new players have higher K)
    if (rating.gamesPlayed < 30) {
        rating.kFactor = 32.0;
    } else if (rating.gamesPlayed < 100) {
        rating.kFactor = 24.0;
    } else {
        rating.kFactor = 16.0;
    }
}

std::vector<std::string> MMR::findPlayersInRange(const std::string& playerId,
                                                  double range,
                                                  size_t maxResults) const {
    std::lock_guard<std::mutex> lock(m_mutex);
    
    auto it = m_ratings.find(playerId);
    if (it == m_ratings.end()) {
        return {};
    }
    
    double playerRating = it->second.rating;
    std::vector<std::pair<std::string, double>> candidates;
    
    for (const auto& [id, rating] : m_ratings) {
        if (id == playerId) {
            continue;
        }
        
        double diff = std::abs(rating.rating - playerRating);
        if (diff <= range) {
            candidates.emplace_back(id, diff);
        }
    }
    
    // Sort by rating difference
    std::sort(candidates.begin(), candidates.end(),
        [](const auto& a, const auto& b) {
            return a.second < b.second;
        });
    
    // Return top N
    std::vector<std::string> results;
    for (size_t i = 0; i < std::min(maxResults, candidates.size()); ++i) {
        results.push_back(candidates[i].first);
    }
    
    return results;
}

double MMR::calculateExpectedScore(double playerRating, double opponentRating) const {
    return 1.0 / (1.0 + std::pow(10.0, (opponentRating - playerRating) / 400.0));
}

double MMR::calculateNewRating(double currentRating, double expectedScore,
                               bool won, double kFactor) const {
    double actualScore = won ? 1.0 : 0.0;
    return currentRating + kFactor * (actualScore - expectedScore);
}

double MMR::getAverageRating() const {
    std::lock_guard<std::mutex> lock(m_mutex);
    
    if (m_ratings.empty()) {
        return 1500.0;
    }
    
    double sum = 0.0;
    for (const auto& [id, rating] : m_ratings) {
        sum += rating.rating;
    }
    
    return sum / m_ratings.size();
}

} // namespace snakegame

