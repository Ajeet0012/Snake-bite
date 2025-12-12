#include "ECS.hpp"
#include "Logger.hpp"

namespace snakegame {

ECS::ECS() {
    m_entitySignatures.reset();
    for (auto& sig : m_componentSignatures) {
        sig.reset();
    }
}

ECS::~ECS() {
    clear();
}

Entity ECS::createEntity() {
    if (m_nextEntity >= MAX_ENTITIES) {
        LOG_ERROR("Maximum entities reached");
        return 0;
    }

    Entity entity = m_nextEntity++;
    m_entitySignatures.set(entity);
    return entity;
}

void ECS::destroyEntity(Entity entity) {
    if (!isValid(entity)) {
        return;
    }

    m_entitySignatures.reset(entity);
    m_componentSignatures[entity].reset();
}

bool ECS::isValid(Entity entity) const {
    return entity > 0 && entity < MAX_ENTITIES && m_entitySignatures[entity];
}

void ECS::clear() {
    m_entitySignatures.reset();
    for (auto& sig : m_componentSignatures) {
        sig.reset();
    }
    m_nextEntity = 1;
    m_componentTypes.clear();
    m_componentArrays.clear();
    m_nextComponentType = 0;
}

} // namespace snakegame

