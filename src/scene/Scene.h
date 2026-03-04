#ifndef FORGE_SCENE_H
#define FORGE_SCENE_H

#include "Entity.h"
#include "Components.h"
#include <string>
#include <memory>
#include <vector>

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
    
    // Get all entities with specific component
    template<typename T>
    auto GetEntitiesWith() {
        return m_Registry.view<T>();
    }
    
    // Scene properties
    SceneProperties& GetProperties() { return m_Properties; }
    const SceneProperties& GetProperties() const { return m_Properties; }
    
    // Get registry
    EntityRegistry& GetRegistry() { return m_Registry; }
    const EntityRegistry& GetRegistry() const { return m_Registry; }
    
    // Check if scene is loaded
    bool IsLoaded() const { return m_Loaded; }
    
    // Get scene name
    const std::string& GetName() const { return m_Properties.name; }
    
private:
    EntityRegistry m_Registry;
    SceneProperties m_Properties;
    
    Entity m_MainCamera;
    Entity m_SelectedEntity;
    
    bool m_Loaded = false;
    bool m_Modified = false;
};

} // namespace forge

#endif // FORGE_SCENE_H
