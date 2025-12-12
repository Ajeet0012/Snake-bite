#include "QuadTree.hpp"
#include "core/Logger.hpp"

namespace snakegame {

QuadTree::QuadTree(int32_t x, int32_t y, int32_t width, int32_t height,
                   int32_t maxEntities, int32_t maxDepth)
    : m_maxEntities(maxEntities)
    , m_maxDepth(maxDepth)
{
    AABB bounds{x, y, width, height};
    m_root = std::make_unique<Node>(bounds);
}

QuadTree::~QuadTree() {
    clear();
}

void QuadTree::insert(const std::string& entityId, const Position& position) {
    if (!m_root->bounds.contains(position)) {
        return;
    }
    insertRecursive(m_root.get(), entityId, position, 0);
}

void QuadTree::insertRecursive(Node* node, const std::string& entityId,
                               const Position& position, int32_t depth) {
    if (node->isLeaf) {
        if (node->entities.size() < static_cast<size_t>(m_maxEntities) || depth >= m_maxDepth) {
            node->entities.emplace_back(entityId, position);
            return;
        }
        subdivide(node);
    }

    int32_t quadrant = getQuadrant(node, position);
    if (node->children[quadrant]) {
        insertRecursive(node->children[quadrant].get(), entityId, position, depth + 1);
    }
}

void QuadTree::subdivide(Node* node) {
    if (!node->isLeaf) {
        return;
    }

    int32_t halfWidth = node->bounds.width / 2;
    int32_t halfHeight = node->bounds.height / 2;
    int32_t x = node->bounds.x;
    int32_t y = node->bounds.y;

    node->children[0] = std::make_unique<Node>(AABB{x, y, halfWidth, halfHeight});
    node->children[1] = std::make_unique<Node>(AABB{x + halfWidth, y, halfWidth, halfHeight});
    node->children[2] = std::make_unique<Node>(AABB{x, y + halfHeight, halfWidth, halfHeight});
    node->children[3] = std::make_unique<Node>(AABB{x + halfWidth, y + halfHeight, halfWidth, halfHeight});

    // Redistribute entities
    auto entities = std::move(node->entities);
    for (const auto& [entityId, pos] : entities) {
        int32_t quadrant = getQuadrant(node, pos);
        if (node->children[quadrant]) {
            node->children[quadrant]->entities.emplace_back(entityId, pos);
        }
    }

    node->isLeaf = false;
}

int32_t QuadTree::getQuadrant(const Node* node, const Position& pos) const {
    int32_t midX = node->bounds.x + node->bounds.width / 2;
    int32_t midY = node->bounds.y + node->bounds.height / 2;

    if (pos.x < midX) {
        return pos.y < midY ? 0 : 2;
    } else {
        return pos.y < midY ? 1 : 3;
    }
}

void QuadTree::remove(const std::string& entityId) {
    // TODO: Implement efficient removal
    // For now, clear and rebuild
    clear();
}

std::vector<std::string> QuadTree::query(const AABB& region) const {
    std::vector<std::string> results;
    queryRecursive(m_root.get(), region, results);
    return results;
}

void QuadTree::queryRecursive(const Node* node, const AABB& region,
                              std::vector<std::string>& results) const {
    if (!node->bounds.intersects(region)) {
        return;
    }

    if (node->isLeaf) {
        for (const auto& [entityId, pos] : node->entities) {
            if (region.contains(pos)) {
                results.push_back(entityId);
            }
        }
    } else {
        for (const auto& child : node->children) {
            if (child) {
                queryRecursive(child.get(), region, results);
            }
        }
    }
}

void QuadTree::clear() {
    AABB bounds = m_root->bounds;
    m_root = std::make_unique<Node>(bounds);
}

} // namespace snakegame

