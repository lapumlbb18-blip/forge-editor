#include "Renderer.h"
#include "core/Logger.h"

namespace forge {

Renderer::Renderer() {
}

Renderer::~Renderer() {
    Shutdown();
}

bool Renderer::Init(const RendererConfig& config) {
    m_Config = config;

    // Setup default camera
    m_Camera.position = (Vector3){ 5.0f, 5.0f, 5.0f };
    m_Camera.target = (Vector3){ 0.0f, 0.0f, 0.0f };
    m_Camera.up = (Vector3){ 0.0f, 1.0f, 0.0f };
    m_Camera.fovy = 45.0f;
    m_Camera.projection = CAMERA_PERSPECTIVE;

    // Create framebuffer for post-processing
    m_FrameBuffer = LoadRenderTexture(config.screenWidth, config.screenHeight);
    if (m_FrameBuffer.id == 0) {
        FORGE_LOG_WARN("Failed to create framebuffer");
    }

    FORGE_LOG_INFO("Renderer initialized");
    FORGE_LOG_INFO("Screen size: " + std::to_string(config.screenWidth) + "x" + std::to_string(config.screenHeight));

    return true;
}

void Renderer::Shutdown() {
    if (m_FrameBuffer.id != 0) {
        UnloadRenderTexture(m_FrameBuffer);
        m_FrameBuffer = { 0 };
    }

    FORGE_LOG_INFO("Renderer shutdown");
}

void Renderer::BeginFrame() {
    m_DrawCalls = 0;
    m_VertexCount = 0;
}

void Renderer::EndFrame() {
    // Frame complete
}

void Renderer::Clear(const Color& color) {
    ClearBackground(color);
    m_DrawCalls++;
}

void Renderer::DrawLine(const Vector3& start, const Vector3& end, const Color& color) {
    DrawLine3D(start, end, color);
    m_DrawCalls++;
}

void Renderer::DrawForgeGrid(int slices, float spacing) {
    ::DrawGrid(slices, spacing);
    m_DrawCalls++;
}

void Renderer::DrawForgeCube(const Vector3& position, const Vector3& size, const Color& color) {
    ::DrawCubeV(position, size, color);
    m_DrawCalls++;
}

void Renderer::DrawForgeSphere(const Vector3& position, float radius, const Color& color) {
    ::DrawSphere(position, radius, 16, 16, color);
    m_DrawCalls++;
}

void Renderer::SetCamera(const Camera3D& camera) {
    m_Camera = camera;
}

void Renderer::SetViewport(int x, int y, int width, int height) {
    // Set viewport for rendering
    rlViewport(x, y, width, height);
}

void Renderer::ResetViewport() {
    rlViewport(0, 0, m_Config.screenWidth, m_Config.screenHeight);
}

void Renderer::ResetStats() {
    m_DrawCalls = 0;
    m_VertexCount = 0;
}

} // namespace forge
