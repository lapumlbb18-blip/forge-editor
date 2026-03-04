#ifndef FORGE_ENTITY_H
#define FORGE_ENTITY_H

#include <cstdint>
#include <entt.hpp>

namespace forge {

using EntityId = entt::entity;
using EntityRegistry = entt::registry;

class Entity {
public:
    Entity() = default;
    Entity(EntityId id, EntityRegistry* registry);
    
    bool IsValid() const { return m_Registry != nullptr && m_Registry->valid(m_Id); }
    void Destroy();
    
    EntityId GetId() const { return m_Id; }
    
    template<typename T, typename... Args>
    T& AddComponent(Args&&... args) {
        return m_Registry->emplace<T>(m_Id, std::forward<Args>(args)...);
    }
    
    template<typename T>
    T& GetComponent() {
        return m_Registry->get<T>(m_Id);
    }
    
    template<typename T>
    const T& GetComponent() const {
        return m_Registry->get<T>(m_Id);
    }
    
    template<typename T>
    bool HasComponent() const {
        return m_Registry->all_of<T>(m_Id);
    }
    
    template<typename T>
    void RemoveComponent() {
        m_Registry->remove<T>(m_Id);
    }
    
    // Operators
    bool operator==(const Entity& other) const {
        return m_Id == other.m_Id && m_Registry == other.m_Registry;
    }
    
    bool operator!=(const Entity& other) const {
        return !(*this == other);
    }
    
private:
    EntityId m_Id{ entt::null };
    EntityRegistry* m_Registry = nullptr;
};

} // namespace forge

#endif // FORGE_ENTITY_H
