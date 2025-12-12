#pragma once

#include <string>
#include <unordered_map>
#include <cstdint>
#include <mutex>
#include <cmath>

namespace snakegame {

/**
 * MMR - Matchmaking Rating system (ELO-based)
 */
class MMR {
public:
    struct PlayerRating {
        double rating{1500.0};  // Default ELO
        int32_t gamesPlayed{0};
        int32_t wins{0};
        int32_t losses{0};
        double kFactor{32.0};   // K-factor for rating adjustments
    };

    MMR();
    ~MMR();

    // Rating management
    PlayerRating getRating(const std::string& playerId) const;
    void setRating(const std::string& playerId, const PlayerRating& rating);
    void updateRating(const std::string& playerId, double opponentRating, bool won);

    // Matchmaking
    std::vector<std::string> findPlayersInRange(const std::string& playerId, 
                                                 double range = 200.0,
                                                 size_t maxResults = 10) const;
    double calculateExpectedScore(double playerRating, double opponentRating) const;

    // Statistics
    double getAverageRating() const;
    size_t getPlayerCount() const { return m_ratings.size(); }

private:
    mutable std::mutex m_mutex;
    std::unordered_map<std::string, PlayerRating> m_ratings;
    
    double calculateNewRating(double currentRating, double expectedScore, 
                              bool won, double kFactor) const;
};

} // namespace snakegame

