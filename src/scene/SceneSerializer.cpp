#include "SceneSerializer.h"
#include "core/Logger.h"
#include <fstream>

namespace forge {

bool SceneSerializer::Serialize(const Scene& scene, const std::string& path) {
    std::ofstream file(path);
    if (!file.is_open()) {
        FORGE_LOG_ERROR("Failed to open file for writing: " + path);
        return false;
    }
    
    json j;
    
    // Scene properties
    j["scene"]["name"] = scene.GetProperties().name;
    j["scene"]["description"] = scene.GetProperties().description;
    j["scene"]["ambientColor"] = {
        scene.GetProperties().ambientColor.x,
        scene.GetProperties().ambientColor.y,
        scene.GetProperties().ambientColor.z
    };
    j["scene"]["ambientIntensity"] = scene.GetProperties().ambientIntensity;
    j["scene"]["backgroundColor"] = {
        scene.GetProperties().backgroundColor.r,
        scene.GetProperties().backgroundColor.g,
        scene.GetProperties().backgroundColor.b,
        scene.GetProperties().backgroundColor.a
    };
    
    // Entities
    j["entities"] = json::array();
    
    auto& registry = const_cast<Scene&>(scene).GetRegistry();
    registry.each([&](EntityId entityId) {
        Entity entity(entityId, &registry);
        if (!entity.IsValid()) return;
        
        json entityJson;
        
        // Entity ID
        entityJson["id"] = entt::to_integral(entityId);
        
        // Name component
        if (entity.HasComponent<NameComponent>()) {
            entityJson["name"] = entity.GetComponent<NameComponent>().name;
        }
        
        // Tag component
        if (entity.HasComponent<TagComponent>()) {
            entityJson["tag"] = entity.GetComponent<TagComponent>().tag;
        }
        
        // Transform component
        if (entity.HasComponent<TransformComponent>()) {
            auto& transform = entity.GetComponent<TransformComponent>();
            entityJson["transform"] = {
                { "position", { transform.position.x, transform.position.y, transform.position.z } },
                { "rotation", { transform.rotation.x, transform.rotation.y, transform.rotation.z } },
                { "scale", { transform.scale.x, transform.scale.y, transform.scale.z } }
            };
        }
        
        j["entities"].push_back(entityJson);
    });
    
    file << j.dump(4);
    file.close();
    
    return true;
}

bool SceneSerializer::Deserialize(Scene& scene, const std::string& path) {
    std::ifstream file(path);
    if (!file.is_open()) {
        FORGE_LOG_ERROR("Failed to open file for reading: " + path);
        return false;
    }
    
    json j;
    try {
        j = json::parse(file);
    } catch (const std::exception& e) {
        FORGE_LOG_ERROR("Failed to parse JSON: " + std::string(e.what()));
        return false;
    }
    
    file.close();
    
    // Scene properties
    if (j.contains("scene")) {
        auto& sceneProps = j["scene"];
        scene.GetProperties().name = sceneProps.value("name", "Untitled Scene");
        scene.GetProperties().description = sceneProps.value("description", "");
        
        if (sceneProps.contains("ambientColor")) {
            auto& color = sceneProps["ambientColor"];
            scene.GetProperties().ambientColor = {
                color[0].get<float>(),
                color[1].get<float>(),
                color[2].get<float>()
            };
        }
        
        scene.GetProperties().ambientIntensity = sceneProps.value("ambientIntensity", 0.3f);
    }
    
    // Entities
    if (j.contains("entities")) {
        for (auto& entityJson : j["entities"]) {
            Entity entity = scene.CreateEntity(entityJson.value("name", "Entity"));
            
            // Transform
            if (entityJson.contains("transform")) {
                auto& transformJson = entityJson["transform"];
                auto& transform = entity.GetComponent<TransformComponent>();
                
                if (transformJson.contains("position")) {
                    auto& pos = transformJson["position"];
                    transform.position = {
                        pos[0].get<float>(),
                        pos[1].get<float>(),
                        pos[2].get<float>()
                    };
                }
                
                if (transformJson.contains("rotation")) {
                    auto& rot = transformJson["rotation"];
                    transform.rotation = {
                        rot[0].get<float>(),
                        rot[1].get<float>(),
                        rot[2].get<float>()
                    };
                }
                
                if (transformJson.contains("scale")) {
                    auto& scale = transformJson["scale"];
                    transform.scale = {
                        scale[0].get<float>(),
                        scale[1].get<float>(),
                        scale[2].get<float>()
                    };
                }
            }
        }
    }
    
    return true;
}

std::string SceneSerializer::SerializeToJSON(const Scene& scene) {
    json j;
    // Simplified serialization for in-memory use
    j["name"] = scene.GetName();
    return j.dump();
}

bool SceneSerializer::DeserializeFromJSON(Scene& scene, const std::string& jsonStr) {
    try {
        json j = json::parse(jsonStr);
        scene.GetProperties().name = j.value("name", "Untitled Scene");
        return true;
    } catch (...) {
        return false;
    }
}

json SceneSerializer::TransformToJSON(const TransformComponent& transform) {
    json j;
    j["position"] = { transform.position.x, transform.position.y, transform.position.z };
    j["rotation"] = { transform.rotation.x, transform.rotation.y, transform.rotation.z };
    j["scale"] = { transform.scale.x, transform.scale.y, transform.scale.z };
    return j;
}

void SceneSerializer::TransformFromJSON(json& j, TransformComponent& transform) {
    if (j.contains("position")) {
        auto& pos = j["position"];
        transform.position = { pos[0].get<float>(), pos[1].get<float>(), pos[2].get<float>() };
    }
    if (j.contains("rotation")) {
        auto& rot = j["rotation"];
        transform.rotation = { rot[0].get<float>(), rot[1].get<float>(), rot[2].get<float>() };
    }
    if (j.contains("scale")) {
        auto& scale = j["scale"];
        transform.scale = { scale[0].get<float>(), scale[1].get<float>(), scale[2].get<float>() };
    }
}

json SceneSerializer::MeshToJSON(const MeshComponent& mesh) {
    json j;
    j["vertexCount"] = mesh.mesh.vertexCount;
    // Additional mesh serialization would go here
    return j;
}

void SceneSerializer::MeshFromJSON(json& j, MeshComponent& mesh) {
    // Mesh deserialization would go here
}

json SceneSerializer::MaterialToJSON(const MaterialComponent& material) {
    json j;
    j["color"] = { material.color.r, material.color.g, material.color.b, material.color.a };
    j["metallic"] = material.metallic;
    j["roughness"] = material.roughness;
    j["ao"] = material.ao;
    return j;
}

void SceneSerializer::MaterialFromJSON(json& j, MaterialComponent& material) {
    if (j.contains("color")) {
        auto& color = j["color"];
        material.color = {
            static_cast<unsigned char>(color[0].get<float>() * 255),
            static_cast<unsigned char>(color[1].get<float>() * 255),
            static_cast<unsigned char>(color[2].get<float>() * 255),
            static_cast<unsigned char>(color[3].get<float>() * 255)
        };
    }
    material.metallic = j.value("metallic", 0.0f);
    material.roughness = j.value("roughness", 0.5f);
    material.ao = j.value("ao", 1.0f);
}

} // namespace forge
