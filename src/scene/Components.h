#ifndef FORGE_COMPONENTS_H
#define FORGE_COMPONENTS_H

#include "raylib.h"
#include <string>

namespace forge {

// Transform component
struct TransformComponent {
    Vector3 position = { 0.0f, 0.0f, 0.0f };
    Vector3 rotation = { 0.0f, 0.0f, 0.0f };  // Euler angles (degrees)
    Vector3 scale = { 1.0f, 1.0f, 1.0f };
    
    // Dirty flags for optimization
    bool dirty = true;
    
    void MarkDirty() { dirty = true; }
};

// Mesh component
struct MeshComponent {
    Mesh mesh = { 0 };
    bool ownsMesh = true;  // Whether this component owns the mesh data
    
    ~MeshComponent() {
        if (ownsMesh && mesh.vertexCount > 0) {
            UnloadMesh(mesh);
        }
    }
};

// Material component
struct MaterialComponent {
    Material material = { 0 };
    Color color = WHITE;
    float metallic = 0.0f;
    float roughness = 0.5f;
    float ao = 1.0f;
    
    ~MaterialComponent() {
        if (material.shader.id > 0) {
            UnloadShader(material.shader);
        }
    }
};

// Camera component
struct CameraComponent {
    Camera3D camera = { 0 };
    bool active = true;
    float fov = 45.0f;
    float nearPlane = 0.01f;
    float farPlane = 1000.0f;
};

// Light component (for point lights)
struct LightComponent {
    Vector3 color = { 1.0f, 1.0f, 1.0f };
    float intensity = 1.0f;
    float range = 10.0f;
    
    enum class LightType {
        Point,
        Directional,
        Spot
    };
    LightType type = LightType::Point;
    
    // For spot lights
    float spotAngle = 45.0f;
    float spotInnerAngle = 30.0f;
};

// Rigidbody component
struct RigidbodyComponent {
    float mass = 1.0f;
    bool isKinematic = false;
    bool useGravity = true;
    
    Vector3 linearVelocity = { 0.0f, 0.0f, 0.0f };
    Vector3 angularVelocity = { 0.0f, 0.0f, 0.0f };
    
    // Collision
    bool useCollision = true;
    float friction = 0.5f;
    float bounciness = 0.0f;
};

// Collider component
struct ColliderComponent {
    enum class ColliderType {
        Box,
        Sphere,
        Capsule,
        Mesh
    };
    
    ColliderType type = ColliderType::Box;
    Vector3 size = { 1.0f, 1.0f, 1.0f };
    float radius = 0.5f;
    float height = 1.0f;
    
    bool isTrigger = false;
};

// Tag component (for entity identification)
struct TagComponent {
    std::string tag;
    
    TagComponent() = default;
    TagComponent(const std::string& t) : tag(t) {}
    TagComponent(const char* t) : tag(t) {}
};

// Name component (for display in editor)
struct NameComponent {
    std::string name;
    
    NameComponent() = default;
    NameComponent(const std::string& n) : name(n) {}
    NameComponent(const char* n) : name(n) {}
};

// Selected component (marks entity as selected in editor)
struct SelectedComponent {
    bool selected = false;
};

// Static component (marks entity as non-movable)
struct StaticComponent {
    // Empty - presence indicates static
};

// Script component
struct ScriptComponent {
    std::string scriptPath;
    bool enabled = true;
    void* scriptInstance = nullptr;  // Will hold Lua script reference
};

// Particle component
struct ParticleComponent {
    int maxParticles = 1000;
    float emissionRate = 10.0f;  // Particles per second
    float lifetime = 2.0f;
    
    Vector3 direction = { 0.0f, 1.0f, 0.0f };
    float spreadAngle = 10.0f;
    
    Color startColor = WHITE;
    Color endColor = GRAY;
    
    float startSize = 0.1f;
    float endSize = 0.0f;
    
    bool looping = true;
    bool playing = false;
};

// Audio source component
struct AudioSourceComponent {
    std::string clipPath;
    Sound sound = { 0 };
    
    float volume = 1.0f;
    float pitch = 1.0f;
    bool looping = false;
    bool playing = false;
    bool is3D = false;
    
    ~AudioSourceComponent() {
        if (sound.id != 0) {
            UnloadSound(sound);
        }
    }
};

// Audio listener component
struct AudioListenerComponent {
    float volume = 1.0f;
};

} // namespace forge

#endif // FORGE_COMPONENTS_H
