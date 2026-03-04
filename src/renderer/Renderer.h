#ifndef FORGE_RENDERER_H
#define FORGE_RENDERER_H

#include "raylib.h"
#include <string>
#include <vector>

namespace forge {

struct RendererConfig {
    int screenWidth = 1920;
    int screenHeight = 1080;
    bool vsync = true;
    bool fullscreen = false;
    float gamma = 2.2f;
};

class Renderer {
public:
    Renderer();
    ~Renderer();
    
    bool Init(const RendererConfig& config = RendererConfig());
    void Shutdown();
    
    void BeginFrame();
    void EndFrame();
    
    // Clear screen
    void Clear(const Color& color = DARKGRAY);
    
    // Draw functions
    void DrawLine(const Vector3& start, const Vector3& end, const Color& color);
    void DrawForgeGrid(int slices, float spacing);
    void DrawForgeCube(const Vector3& position, const Vector3& size, const Color& color);
    void DrawForgeSphere(const Vector3& position, float radius, const Color& color);
    
    // Camera
    void SetCamera(const Camera3D& camera);
    const Camera3D& GetCamera() const { return m_Camera; }
    
    // Viewport
    void SetViewport(int x, int y, int width, int height);
    void ResetViewport();
    
    // Stats
    int GetDrawCalls() const { return m_DrawCalls; }
    void ResetStats();
    
private:
    RendererConfig m_Config;
    Camera3D m_Camera = { 0 };
    
    int m_DrawCalls = 0;
    int m_VertexCount = 0;
    
    RenderTexture2D m_FrameBuffer = { 0 };
};

} // namespace forge

#endif // FORGE_RENDERER_H
