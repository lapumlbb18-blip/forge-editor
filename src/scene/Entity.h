#ifndef FORGE_ENTITY_H
#define FORGE_ENTITY_H

#include <cstdint>
#include <vector>
#include <unordered_map>
#include <typeindex>
#include <memory>
#include <functional>

namespace forge {

using EntityId = uint32_t;
const EntityId INVALID_ENTITY_ID = UINT32_MAX;

// Componente base
class Component {
public:
    virtual ~Component() = default;
};

// Registry de componentes por tipo
class ComponentRegistry {
public:
    template<typename T>
    static std::type_index GetTypeIndex() {
        static std::type_index index(typeid(T));
        return index;
    }
};

// Entidad simple
class Entity {
public:
    Entity() : m_Id(INVALID_ENTITY_ID), m_Registry(nullptr) {}
    Entity(EntityId id, class Scene* registry);
    
    bool IsValid() const { return m_Registry != nullptr && m_Id != INVALID_ENTITY_ID; }
    void Destroy();
    
    EntityId GetId() const { return m_Id; }
    
    template<typename T, typename... Args>
    T& AddComponent(Args&&... args) {
        if (!m_Registry) return *(new T());
        return m_Registry->AddComponent<T>(m_Id, std::forward<Args>(args)...);
    }
    
    template<typename T>
    T& GetComponent() {
        if (!m_Registry) {
            static T dummy;
            return dummy;
        }
        return m_Registry->GetComponent<T>(m_Id);
    }
    
    template<typename T>
    const T& GetComponent() const {
        if (!m_Registry) {
            static T dummy;
            return dummy;
        }
        return m_Registry->GetComponent<T>(m_Id);
    }
    
    template<typename T>
    bool HasComponent() const {
        if (!m_Registry) return false;
        return m_Registry->HasComponent<T>(m_Id);
    }
    
    template<typename T>
    void RemoveComponent() {
        if (m_Registry) {
            m_Registry->RemoveComponent<T>(m_Id);
        }
    }
    
    // Operators
    bool operator==(const Entity& other) const {
        return m_Id == other.m_Id && m_Registry == other.m_Registry;
    }
    
    bool operator!=(const Entity& other) const {
        return !(*this == other);
    }
    
private:
    EntityId m_Id;
    class Scene* m_Registry;
};

} // namespace forge

#endif // FORGE_ENTITY_H
