#ifndef FORGE_SCENE_SERIALIZER_H
#define FORGE_SCENE_SERIALIZER_H

#include "Scene.h"
#include <string>
#include <nlohmann/json.hpp>

using json = nlohmann::json;

namespace forge {

class SceneSerializer {
public:
    static bool Serialize(const Scene& scene, const std::string& path);
    static bool Deserialize(Scene& scene, const std::string& path);
    
    static std::string SerializeToJSON(const Scene& scene);
    static bool DeserializeFromJSON(Scene& scene, const std::string& jsonStr);
    
private:
    static json TransformToJSON(const TransformComponent& transform);
    static void TransformFromJSON(json& j, TransformComponent& transform);
    
    static json MeshToJSON(const MeshComponent& mesh);
    static void MeshFromJSON(json& j, MeshComponent& mesh);
    
    static json MaterialToJSON(const MaterialComponent& material);
    static void MaterialFromJSON(json& j, MaterialComponent& material);
};

} // namespace forge

#endif // FORGE_SCENE_SERIALIZER_H
