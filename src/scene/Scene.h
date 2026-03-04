#ifndef FORGE_SCENE_H
#define FORGE_SCENE_H

#include "Entity.h"
#include "Components.h"
#include <string>
#include <memory>
#include <vector>
#include <unordered_map>
#include <typeindex>

namespace forge {

struct SceneProperties {
    std::string name = "Untitled Scene";
    std::string path;
    std::string description;
    
    // Skybox settings
    bool useSkybox = true;
    std::string skyboxPath;
    
    // Ambient lighting
    Vector3 ambientColor = { 0.1f, 0.1f, 0.1f };
    float ambientIntensity = 0.3f;
    
    // Gravity
    Vector3 gravity = { 0.0f, -9.81f, 0.0f };
    
    // Background color
    Color backgroundColor = SKYBLUE;
};

// Storage de componentes por tipo
class ComponentStorage {
public:
    virtual ~ComponentStorage() = default;
    virtual void RemoveEntity(EntityId id) = 0;
};

template<typename T>
class TypedComponentStorage : public ComponentStorage {
public:
    void RemoveEntity(EntityId id) override {
        m_Components.erase(id);
    }
    
    std::unordered_map<EntityId, T> m_Components;
};

class Scene {
public:
    Scene();
    ~Scene();
    
    // Scene management
    bool Create(const std::string& name = "Untitled Scene");
    bool Load(const std::string& path);
    bool Save(const std::string& path);
    void Unload();
    
    // Entity management
    Entity CreateEntity(const std::string& name = "Entity");
    void DestroyEntity(Entity entity);
    
    // Get entities
    Entity GetMainCamera() const;
    Entity GetSelectedEntity() const;
    void SetSelectedEntity(Entity entity);
    
    // Component management
    template<typename T, typename... Args>
    T& AddComponent(EntityId entityId, Args&&... args) {
        auto& storage = GetComponentStorage<T>();
        auto it = storage.m_Components.find(entityId);
        if (it == storage.m_Components.end()) {
            storage.m_Components[entityId] = T(std::forward<Args>(args)...);
        }
        return storage.m_Components[entityId];
    }
    
    template<typename T>
    T& GetComponent(EntityId entityId) {
        auto& storage = GetComponentStorage<T>();
        auto it = storage.m_Components.find(entityId);
        if (it == storage.m_Components.end()) {
            static T dummy;
            return dummy;
        }
        return it->second;
    }
    
    template<typename T>
    const T& GetComponent(EntityId entityId) const {
        auto it = GetComponentStorage<T>().m_Components.find(entityId);
        static T dummy;
        return (it != GetComponentStorage<T>().m_Components.end()) ? it->second : dummy;
    }
    
    template<typename T>
    bool HasComponent(EntityId entityId) const {
        return GetComponentStorage<T>().m_Components.find(entityId) != GetComponentStorage<T>().m_Components.end();
    }
    
    template<typename T>
    void RemoveComponent(EntityId entityId) {
        GetComponentStorage<T>().m_Components.erase(entityId);
    }
    
    // Get all entities with specific component
    template<typename T>
    std::vector<EntityId> GetEntitiesWith() {
        std::vector<EntityId> result;
        auto& storage = GetComponentStorage<T>();
        for (auto& [id, comp] : storage.m_Components) {
            result.push_back(id);
        }
        return result;
    }
    
    // Scene properties
    SceneProperties& GetProperties() { return m_Properties; }
    const SceneProperties& GetProperties() const { return m_Properties; }
    
    // Check if scene is loaded
    bool IsLoaded() const { return m_Loaded; }
    
    // Get scene name
    const std::string& GetName() const { return m_Properties.name; }
    
    // Get next entity ID
    EntityId GenerateEntityId() { return m_NextEntityId++; }
    
private:
    template<typename T>
    TypedComponentStorage<T>& GetComponentStorage() {
        std::type_index type(typeid(T));
        auto it = m_ComponentStorages.find(type);
        if (it == m_ComponentStorages.end()) {
            auto storage = std::make_shared<TypedComponentStorage<T>>();
            m_ComponentStorages[type] = storage;
            return *storage;
        }
        return *std::static_pointer_cast<TypedComponentStorage<T>>(it->second);
    }
    
    template<typename T>
    const TypedComponentStorage<T>& GetComponentStorage() const {
        std::type_index type(typeid(T));
        auto it = m_ComponentStorages.find(type);
        static TypedComponentStorage<T> dummy;
        return (it != m_ComponentStorages.end()) 
            ? *std::static_pointer_cast<TypedComponentStorage<T>>(it->second)
            : dummy;
    }
    
    SceneProperties m_Properties;
    
    Entity m_MainCamera;
    Entity m_SelectedEntity;
    
    std::unordered_map<std::type_index, std::shared_ptr<ComponentStorage>> m_ComponentStorages;
    
    EntityId m_NextEntityId = 0;
    
    bool m_Loaded = false;
    bool m_Modified = false;
};

} // namespace forge

#endif // FORGE_SCENE_H
