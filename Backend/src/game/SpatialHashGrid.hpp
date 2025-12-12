#pragma once

#include "Snake.hpp"
#include <unordered_map>
#include <vector>
#include <cstdint>
#include <cmath>

namespace snakegame {

/**
 * SpatialHashGrid - Optimized spatial partitioning for collision detection
 */
class SpatialHashGrid {
public:
    SpatialHashGrid(int32_t worldWidth, int32_t worldHeight, int32_t cellSize = 50);
    ~SpatialHashGrid();

    // Entity management
    void insert(const std::string& entityId, const Position& position);
    void update(const std::string& entityId, const Position& oldPos, const Position& newPos);
    void remove(const std::string& entityId);
    void clear();

    // Query operations
    std::vector<std::string> getNearby(const Position& position, int32_t radius) const;
    std::vector<std::string> getInCell(int32_t cellX, int32_t cellY) const;
    std::vector<std::string> getInRegion(const Position& min, const Position& max) const;

    // Statistics
    size_t getEntityCount() const { return m_entityPositions.size(); }
    size_t getCellCount() const { return m_grid.size(); }

private:
    struct Cell {
        std::vector<std::string> entities;
    };

    int32_t m_worldWidth;
    int32_t m_worldHeight;
    int32_t m_cellSize;
    int32_t m_cellsX;
    int32_t m_cellsY;

    std::unordered_map<int64_t, Cell> m_grid;
    std::unordered_map<std::string, Position> m_entityPositions;
    std::unordered_map<std::string, int64_t> m_entityCells;

    int64_t hashCell(int32_t cellX, int32_t cellY) const;
    std::pair<int32_t, int32_t> worldToCell(const Position& pos) const;
    std::vector<std::pair<int32_t, int32_t>> getCellsInRadius(
        const Position& center, int32_t radius) const;
};

} // namespace snakegame

