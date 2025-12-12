#pragma once

#include "Snake.hpp"
#include <vector>
#include <memory>
#include <cstdint>
#include <algorithm>

namespace snakegame {

/**
 * QuadTree - Spatial partitioning tree for efficient range queries
 */
class QuadTree {
public:
    struct AABB {
        int32_t x, y, width, height;
        
        bool contains(const Position& pos) const {
            return pos.x >= x && pos.x < x + width &&
                   pos.y >= y && pos.y < y + height;
        }
        
        bool intersects(const AABB& other) const {
            return !(x + width <= other.x || other.x + other.width <= x ||
                     y + height <= other.y || other.y + other.height <= y);
        }
    };

    struct Node {
        AABB bounds;
        std::vector<std::pair<std::string, Position>> entities;
        std::unique_ptr<Node> children[4];
        bool isLeaf{true};
        
        Node(const AABB& b) : bounds(b) {}
    };

    QuadTree(int32_t x, int32_t y, int32_t width, int32_t height, 
             int32_t maxEntities = 4, int32_t maxDepth = 8);
    ~QuadTree();

    void insert(const std::string& entityId, const Position& position);
    void remove(const std::string& entityId);
    std::vector<std::string> query(const AABB& region) const;
    void clear();

private:
    std::unique_ptr<Node> m_root;
    int32_t m_maxEntities;
    int32_t m_maxDepth;

    void subdivide(Node* node);
    void insertRecursive(Node* node, const std::string& entityId, 
                        const Position& position, int32_t depth);
    void queryRecursive(const Node* node, const AABB& region, 
                       std::vector<std::string>& results) const;
    int32_t getQuadrant(const Node* node, const Position& pos) const;
};

} // namespace snakegame

