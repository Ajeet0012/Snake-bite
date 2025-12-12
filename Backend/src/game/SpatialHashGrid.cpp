#include "SpatialHashGrid.hpp"
#include "core/Logger.hpp"
#include <algorithm>

namespace snakegame {

SpatialHashGrid::SpatialHashGrid(int32_t worldWidth, int32_t worldHeight, int32_t cellSize)
    : m_worldWidth(worldWidth)
    , m_worldHeight(worldHeight)
    , m_cellSize(cellSize)
    , m_cellsX((worldWidth + cellSize - 1) / cellSize)
    , m_cellsY((worldHeight + cellSize - 1) / cellSize)
{
}

SpatialHashGrid::~SpatialHashGrid() {
    clear();
}

int64_t SpatialHashGrid::hashCell(int32_t cellX, int32_t cellY) const {
    return static_cast<int64_t>(cellY) * m_cellsX + cellX;
}

std::pair<int32_t, int32_t> SpatialHashGrid::worldToCell(const Position& pos) const {
    int32_t cellX = std::max(0, std::min(m_cellsX - 1, pos.x / m_cellSize));
    int32_t cellY = std::max(0, std::min(m_cellsY - 1, pos.y / m_cellSize));
    return {cellX, cellY};
}

void SpatialHashGrid::insert(const std::string& entityId, const Position& position) {
    auto [cellX, cellY] = worldToCell(position);
    int64_t cellHash = hashCell(cellX, cellY);

    // Remove from old cell if exists
    remove(entityId);

    // Add to new cell
    m_grid[cellHash].entities.push_back(entityId);
    m_entityPositions[entityId] = position;
    m_entityCells[entityId] = cellHash;
}

void SpatialHashGrid::update(const std::string& entityId, const Position& oldPos, const Position& newPos) {
    auto [oldCellX, oldCellY] = worldToCell(oldPos);
    auto [newCellX, newCellY] = worldToCell(newPos);

    if (oldCellX == newCellX && oldCellY == newCellY) {
        // Same cell, just update position
        m_entityPositions[entityId] = newPos;
        return;
    }

    // Different cell, move entity
    remove(entityId);
    insert(entityId, newPos);
}

void SpatialHashGrid::remove(const std::string& entityId) {
    auto cellIt = m_entityCells.find(entityId);
    if (cellIt == m_entityCells.end()) {
        return;
    }

    int64_t cellHash = cellIt->second;
    auto gridIt = m_grid.find(cellHash);
    if (gridIt != m_grid.end()) {
        auto& entities = gridIt->second.entities;
        entities.erase(std::remove(entities.begin(), entities.end(), entityId), entities.end());
        
        if (entities.empty()) {
            m_grid.erase(gridIt);
        }
    }

    m_entityPositions.erase(entityId);
    m_entityCells.erase(entityId);
}

void SpatialHashGrid::clear() {
    m_grid.clear();
    m_entityPositions.clear();
    m_entityCells.clear();
}

std::vector<std::string> SpatialHashGrid::getNearby(const Position& position, int32_t radius) const {
    std::vector<std::string> result;
    std::vector<std::pair<int32_t, int32_t>> cells = getCellsInRadius(position, radius);

    for (const auto& [cellX, cellY] : cells) {
        int64_t cellHash = hashCell(cellX, cellY);
        auto it = m_grid.find(cellHash);
        if (it != m_grid.end()) {
            for (const auto& entityId : it->second.entities) {
                auto posIt = m_entityPositions.find(entityId);
                if (posIt != m_entityPositions.end()) {
                    int32_t dx = posIt->second.x - position.x;
                    int32_t dy = posIt->second.y - position.y;
                    int32_t distSq = dx * dx + dy * dy;
                    if (distSq <= radius * radius) {
                        result.push_back(entityId);
                    }
                }
            }
        }
    }

    return result;
}

std::vector<std::string> SpatialHashGrid::getInCell(int32_t cellX, int32_t cellY) const {
    int64_t cellHash = hashCell(cellX, cellY);
    auto it = m_grid.find(cellHash);
    if (it != m_grid.end()) {
        return it->second.entities;
    }
    return {};
}

std::vector<std::string> SpatialHashGrid::getInRegion(const Position& min, const Position& max) const {
    std::vector<std::string> result;
    auto [minCellX, minCellY] = worldToCell(min);
    auto [maxCellX, maxCellY] = worldToCell(max);

    for (int32_t cellY = minCellY; cellY <= maxCellY; ++cellY) {
        for (int32_t cellX = minCellX; cellX <= maxCellX; ++cellX) {
            auto entities = getInCell(cellX, cellY);
            result.insert(result.end(), entities.begin(), entities.end());
        }
    }

    // Filter by actual region bounds
    result.erase(
        std::remove_if(result.begin(), result.end(),
            [&](const std::string& entityId) {
                auto it = m_entityPositions.find(entityId);
                if (it == m_entityPositions.end()) return true;
                const Position& pos = it->second;
                return pos.x < min.x || pos.x > max.x || pos.y < min.y || pos.y > max.y;
            }),
        result.end()
    );

    return result;
}

std::vector<std::pair<int32_t, int32_t>> SpatialHashGrid::getCellsInRadius(
    const Position& center, int32_t radius) const {
    
    std::vector<std::pair<int32_t, int32_t>> cells;
    auto [centerCellX, centerCellY] = worldToCell(center);
    
    int32_t cellRadius = (radius + m_cellSize - 1) / m_cellSize;
    
    for (int32_t dy = -cellRadius; dy <= cellRadius; ++dy) {
        for (int32_t dx = -cellRadius; dx <= cellRadius; ++dx) {
            int32_t cellX = centerCellX + dx;
            int32_t cellY = centerCellY + dy;
            
            if (cellX >= 0 && cellX < m_cellsX && cellY >= 0 && cellY < m_cellsY) {
                cells.emplace_back(cellX, cellY);
            }
        }
    }
    
    return cells;
}

} // namespace snakegame

