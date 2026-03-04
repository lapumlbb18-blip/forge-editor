#ifndef FORGE_APP_H
#define FORGE_APP_H

#include "raylib.h"
#include <string>
#include <memory>

namespace forge {

struct AppConfig {
    int screenWidth = 1920;
    int screenHeight = 1080;
    std::string title = "FORGE Editor";
    bool fullscreen = false;
    bool vsync = true;
    int targetFPS = 60;
};

class App {
public:
    App();
    ~App();
    
    bool Init(const AppConfig& config = AppConfig());
    void Run();
    void Shutdown();
    
    bool IsRunning() const { return m_Running; }
    float GetDeltaTime() const { return m_DeltaTime; }
    
    // Singleton access
    static App& GetInstance();
    
private:
    void Update();
    void Render();
    void HandleInput();
    
    bool m_Running = false;
    bool m_Initialized = false;
    float m_DeltaTime = 0.0f;
    
    RenderTexture2D m_FrameBuffer = { 0 };
    AppConfig m_Config;
    
    static App* s_Instance;
};

} // namespace forge

#endif // FORGE_APP_H
