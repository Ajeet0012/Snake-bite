#pragma once

#include <cstdint>
#include <bitset>
#include <unordered_map>
#include <vector>
#include <memory>
#include <typeindex>
#include <type_traits>
#include <algorithm>

namespace snakegame {

using Entity = uint32_t;
using ComponentType = uint8_t;
constexpr Entity MAX_ENTITIES = 10000;
constexpr ComponentType MAX_COMPONENTS = 64;

/**
 * ECS - Entity Component System for efficient game object management
 */
class ECS {
public:
    ECS();
    ~ECS();

    // Entity management
    Entity createEntity();
    void destroyEntity(Entity entity);
    bool isValid(Entity entity) const;

    // Component management
    template<typename T>
    void registerComponent();

    template<typename T>
    void addComponent(Entity entity, T component);

    template<typename T>
    void removeComponent(Entity entity);

    template<typename T>
    T& getComponent(Entity entity);

    template<typename T>
    bool hasComponent(Entity entity) const;

    template<typename T>
    ComponentType getComponentType();

    // System management
    template<typename... Components>
    std::vector<Entity> getEntitiesWith();

    // Cleanup
    void clear();

private:
    Entity m_nextEntity{1};
    std::bitset<MAX_ENTITIES> m_entitySignatures;
    std::array<std::bitset<MAX_COMPONENTS>, MAX_ENTITIES> m_componentSignatures;
    
    std::unordered_map<std::type_index, ComponentType> m_componentTypes;
    ComponentType m_nextComponentType{0};
    
    std::unordered_map<std::type_index, std::shared_ptr<void>> m_componentArrays;
    
    template<typename T>
    struct ComponentArray {
        std::array<T, MAX_ENTITIES> components;
        std::array<Entity, MAX_ENTITIES> entityToIndex;
        std::array<Entity, MAX_ENTITIES> indexToEntity;
        size_t size{0};
    };

    template<typename T>
    std::shared_ptr<ComponentArray<T>> getComponentArray();
};

// Template implementations
template<typename T>
void ECS::registerComponent() {
    std::type_index typeName = std::type_index(typeid(T));
    if (m_componentTypes.find(typeName) == m_componentTypes.end()) {
        m_componentTypes[typeName] = m_nextComponentType++;
        m_componentArrays[typeName] = std::make_shared<ComponentArray<T>>();
    }
}

template<typename T>
void ECS::addComponent(Entity entity, T component) {
    auto array = getComponentArray<T>();
    if (array->size >= MAX_ENTITIES) {
        return; // Array full
    }

    size_t newIndex = array->size;
    array->entityToIndex[entity] = newIndex;
    array->indexToEntity[newIndex] = entity;
    array->components[newIndex] = component;
    array->size++;

    ComponentType compType = getComponentType<T>();
    m_componentSignatures[entity].set(compType);
}

template<typename T>
void ECS::removeComponent(Entity entity) {
    auto array = getComponentArray<T>();
    if (!hasComponent<T>(entity)) {
        return;
    }

    size_t indexOfRemovedEntity = array->entityToIndex[entity];
    size_t indexOfLastElement = array->size - 1;
    Entity entityOfLastElement = array->indexToEntity[indexOfLastElement];

    array->components[indexOfRemovedEntity] = array->components[indexOfLastElement];
    array->entityToIndex[entityOfLastElement] = indexOfRemovedEntity;
    array->indexToEntity[indexOfRemovedEntity] = entityOfLastElement;
    array->size--;

    ComponentType compType = getComponentType<T>();
    m_componentSignatures[entity].reset(compType);
}

template<typename T>
T& ECS::getComponent(Entity entity) {
    auto array = getComponentArray<T>();
    return array->components[array->entityToIndex[entity]];
}

template<typename T>
bool ECS::hasComponent(Entity entity) const {
    ComponentType compType = getComponentType<T>();
    return m_componentSignatures[entity].test(compType);
}

template<typename T>
ComponentType ECS::getComponentType() {
    std::type_index typeName = std::type_index(typeid(T));
    return m_componentTypes[typeName];
}

template<typename... Components>
std::vector<Entity> ECS::getEntitiesWith() {
    std::bitset<MAX_COMPONENTS> signature;
    (signature.set(getComponentType<Components>()), ...);

    std::vector<Entity> entities;
    for (Entity entity = 1; entity < MAX_ENTITIES; ++entity) {
        if (m_entitySignatures[entity] && 
            (m_componentSignatures[entity] & signature) == signature) {
            entities.push_back(entity);
        }
    }
    return entities;
}

template<typename T>
std::shared_ptr<typename ECS::ComponentArray<T>> ECS::getComponentArray() {
    std::type_index typeName = std::type_index(typeid(T));
    if (m_componentArrays.find(typeName) == m_componentArrays.end()) {
        registerComponent<T>();
    }
    return std::static_pointer_cast<ComponentArray<T>>(m_componentArrays[typeName]);
}

} // namespace snakegame

