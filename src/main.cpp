#include "core/App.h"
#include "core/Logger.h"
#include "core/Platform.h"
#include "scene/Scene.h"
#include "renderer/Renderer.h"

#include <cstdlib>

using namespace forge;

int main(int argc, char* argv[]) {
    // Initialize logger first
    Logger::Init();
    
    FORGE_LOG_INFO("========================================");
    FORGE_LOG_INFO("  FORGE Editor v0.1.0");
    FORGE_LOG_INFO("========================================");
    FORGE_LOG_INFO("Platform: " + std::string(PlatformInfo::GetPlatformName()));
    FORGE_LOG_INFO("Compiler: " + std::string(PlatformInfo::GetCompilerName()));
    FORGE_LOG_INFO("Architecture: " + std::string(PlatformInfo::GetArchName()));
    FORGE_LOG_INFO("Build: " + std::string(PlatformInfo::GetBuildName()));
    FORGE_LOG_INFO("========================================");
    
    // Create and initialize application
    AppConfig config;
    config.screenWidth = 1920;
    config.screenHeight = 1080;
    config.title = "FORGE Editor v0.1.0";
    config.vsync = true;
    config.targetFPS = 60;
    
    App& app = App::GetInstance();
    
    if (!app.Init(config)) {
        FORGE_LOG_FATAL("Failed to initialize application");
        Logger::Shutdown();
        return EXIT_FAILURE;
    }
    
    // Create initial scene
    Scene scene;
    scene.Create("Main Scene");
    
    // Create default camera entity
    Entity cameraEntity = scene.CreateEntity("Main Camera");
    auto& cameraTransform = cameraEntity.GetComponent<TransformComponent>();
    cameraTransform.position = (Vector3){ 5.0f, 5.0f, 5.0f };
    cameraTransform.rotation = (Vector3){ -45.0f, 45.0f, 0.0f };
    
    auto& cameraComponent = cameraEntity.AddComponent<CameraComponent>();
    cameraComponent.camera.position = cameraTransform.position;
    cameraComponent.camera.target = (Vector3){ 0.0f, 0.0f, 0.0f };
    cameraComponent.camera.up = (Vector3){ 0.0f, 1.0f, 0.0f };
    cameraComponent.camera.fovy = 45.0f;
    cameraComponent.camera.projection = CAMERA_PERSPECTIVE;
    
    // Create default light
    Entity lightEntity = scene.CreateEntity("Directional Light");
    auto& lightTransform = lightEntity.GetComponent<TransformComponent>();
    lightTransform.position = (Vector3){ 10.0f, 10.0f, 10.0f };
    
    auto& lightComponent = lightEntity.AddComponent<LightComponent>();
    lightComponent.color = { 1.0f, 1.0f, 0.9f };
    lightComponent.intensity = 1.5f;
    lightComponent.type = LightComponent::LightType::Directional;
    
    // Create test cube
    Entity cubeEntity = scene.CreateEntity("Cube");
    auto& cubeTransform = cubeEntity.GetComponent<TransformComponent>();
    cubeTransform.position = (Vector3){ 0.0f, 0.5f, 0.0f };
    cubeTransform.scale = (Vector3){ 1.0f, 1.0f, 1.0f };
    
    // Run main loop
    app.Run();
    
    // Cleanup
    scene.Unload();
    app.Shutdown();
    
    FORGE_LOG_INFO("Application exited successfully");
    Logger::Shutdown();
    
    return EXIT_SUCCESS;
}

#if defined(FORGE_PLATFORM_ANDROID)
#include <android/native_activity.h>

void ANativeActivity_onCreate(ANativeActivity* activity, void* savedState, size_t savedStateSize) {
    // Android entry point - will be implemented in platform/android
}
#endif
