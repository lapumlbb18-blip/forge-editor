#include "App.h"
#include "Logger.h"
#include "Platform.h"

namespace forge {

App* App::s_Instance = nullptr;

App::App() {
    s_Instance = this;
    FORGE_LOG_INFO("FORGE Editor Application created");
    FORGE_LOG_INFO("Platform: " + std::string(PlatformInfo::GetPlatformName()));
    FORGE_LOG_INFO("Compiler: " + std::string(PlatformInfo::GetCompilerName()));
    FORGE_LOG_INFO("Architecture: " + std::string(PlatformInfo::GetArchName()));
    FORGE_LOG_INFO("Build: " + std::string(PlatformInfo::GetBuildName()));
}

App::~App() {
    Shutdown();
    s_Instance = nullptr;
}

bool App::Init(const AppConfig& config) {
    if (m_Initialized) {
        FORGE_LOG_WARN("App already initialized");
        return true;
    }
    
    m_Config = config;
    
    // Initialize Logger
    Logger::Init();
    FORGE_LOG_INFO("Initializing FORGE Editor...");
    
    // Setup window hints
    SetConfigFlags(FLAG_WINDOW_RESIZABLE);
    if (config.vsync) {
        SetConfigFlags(FLAG_VSYNC_HINT);
    }
    
    // Initialize Raylib window
    InitWindow(config.screenWidth, config.screenHeight, config.title.c_str());
    
    if (!IsWindowReady()) {
        FORGE_LOG_ERROR("Failed to create window");
        return false;
    }
    
    // Create framebuffer for rendering
    m_FrameBuffer = LoadRenderTexture(config.screenWidth, config.screenHeight);
    if (m_FrameBuffer.id == 0) {
        FORGE_LOG_WARN("Failed to create framebuffer, using default");
    }
    
    // Set target FPS
    SetTargetFPS(config.targetFPS);
    
    m_Initialized = true;
    m_Running = true;
    
    FORGE_LOG_INFO("FORGE Editor initialized successfully");
    FORGE_LOG_INFO("Window size: " + std::to_string(config.screenWidth) + "x" + std::to_string(config.screenHeight));
    
    return true;
}

void App::Run() {
    if (!m_Initialized) {
        FORGE_LOG_ERROR("App not initialized");
        return;
    }
    
    FORGE_LOG_INFO("Starting main loop...");
    
    while (m_Running && !WindowShouldClose()) {
        Update();
        Render();
    }
    
    FORGE_LOG_INFO("Main loop ended");
}

void App::Update() {
    m_DeltaTime = GetFrameTime();
    HandleInput();
    
    // Update logic here
}

void App::Render() {
    BeginDrawing();
    
    // Clear background
    ClearBackground(DARKGRAY);
    
    // Render scene here
    
    // Render UI here
    
    // Draw FPS
    DrawFPS(10, 10);
    
    EndDrawing();
}

void App::HandleInput() {
    // Close window with ESC key
    if (IsKeyPressed(KEY_ESCAPE)) {
        m_Running = false;
    }
}

void App::Shutdown() {
    if (!m_Initialized) {
        return;
    }
    
    FORGE_LOG_INFO("Shutting down FORGE Editor...");
    
    // Unload framebuffer
    if (m_FrameBuffer.id != 0) {
        UnloadRenderTexture(m_FrameBuffer);
    }
    
    // Close window
    CloseWindow();
    
    // Shutdown logger
    Logger::Shutdown();
    
    m_Initialized = false;
    m_Running = false;
    
    FORGE_LOG_INFO("FORGE Editor shutdown complete");
}

App& App::GetInstance() {
    if (!s_Instance) {
        s_Instance = new App();
    }
    return *s_Instance;
}

} // namespace forge
