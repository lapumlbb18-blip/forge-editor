#include "Scene.h"
#include "Logger.h"
#include "SceneSerializer.h"

namespace forge {

Scene::Scene() {
}

Scene::~Scene() {
    Unload();
}

bool Scene::Create(const std::string& name) {
    m_Properties.name = name;
    m_Properties.path.clear();
    m_Loaded = true;
    m_Modified = false;
    
    FORGE_LOG_INFO("Scene created: " + name);
    
    return true;
}

bool Scene::Load(const std::string& path) {
    FORGE_LOG_INFO("Loading scene: " + path);
    
    // Clear existing scene
    Unload();
    
    // Load from file
    if (!SceneSerializer::Deserialize(*this, path)) {
        FORGE_LOG_ERROR("Failed to load scene: " + path);
        return false;
    }
    
    m_Properties.path = path;
    m_Loaded = true;
    m_Modified = false;
    
    FORGE_LOG_INFO("Scene loaded successfully: " + m_Properties.name);
    
    return true;
}

bool Scene::Save(const std::string& path) {
    FORGE_LOG_INFO("Saving scene: " + path);
    
    if (!SceneSerializer::Serialize(*this, path)) {
        FORGE_LOG_ERROR("Failed to save scene: " + path);
        return false;
    }
    
    m_Properties.path = path;
    m_Modified = false;
    
    FORGE_LOG_INFO("Scene saved successfully");
    
    return true;
}

void Scene::Unload() {
    m_Registry.clear();
    m_MainCamera = Entity();
    m_SelectedEntity = Entity();
    m_Loaded = false;
    m_Modified = false;
    
    FORGE_LOG_INFO("Scene unloaded");
}

Entity Scene::CreateEntity(const std::string& name) {
    EntityId id = m_Registry.create();
    Entity entity(id, &m_Registry);
    
    // Add required components
    entity.AddComponent<TransformComponent>();
    entity.AddComponent<TagComponent>(name);
    entity.AddComponent<NameComponent>(name);
    
    FORGE_LOG_DEBUG("Entity created: " + name);
    
    return entity;
}

void Scene::DestroyEntity(Entity entity) {
    if (!entity.IsValid()) {
        return;
    }
    
    if (entity == m_SelectedEntity) {
        m_SelectedEntity = Entity();
    }
    
    m_Registry.destroy(entity.GetId());
    
    FORGE_LOG_DEBUG("Entity destroyed");
}

Entity Scene::GetMainCamera() const {
    return m_MainCamera;
}

Entity Scene::GetSelectedEntity() const {
    return m_SelectedEntity;
}

void Scene::SetSelectedEntity(Entity entity) {
    m_SelectedEntity = entity;
}

} // namespace forge
