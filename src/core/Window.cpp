#include "Window.h"
#include "Logger.h"

namespace forge {

Window::Window() {
}

Window::~Window() {
    Close();
}

bool Window::Create(const WindowConfig& config) {
    if (m_Created) {
        FORGE_LOG_WARN("Window already created");
        return true;
    }
    
    m_Config = config;
    
    // Set window hints
    if (config.resizable) {
        SetConfigFlags(FLAG_WINDOW_RESIZABLE);
    }
    if (config.vsync) {
        SetConfigFlags(FLAG_VSYNC_HINT);
    }
    if (config.fullscreen) {
        SetConfigFlags(FLAG_FULLSCREEN_MODE);
        m_Fullscreen = true;
    }
    if (config.hidden) {
        SetConfigFlags(FLAG_WINDOW_HIDDEN);
    }
    if (config.undecorated) {
        SetConfigFlags(FLAG_WINDOW_UNDECORATED);
    }
    
    // Create window
    InitWindow(config.width, config.height, config.title.c_str());
    
    if (!IsWindowReady()) {
        FORGE_LOG_ERROR("Failed to create window");
        return false;
    }
    
    // Set minimum window size
    SetWindowMinSize(config.minX, config.minY);
    
    // Get monitor info for fullscreen toggle
    m_Monitor = GetMonitorPhysicalWidth(0) > 0 ? GetCurrentMonitor() : nullptr;
    if (m_Monitor) {
        m_VideoMode = GetMonitorMode(m_Monitor, 0);
    }
    
    m_Created = true;
    
    FORGE_LOG_INFO("Window created: " + std::to_string(config.width) + "x" + std::to_string(config.height));
    
    return true;
}

void Window::Close() {
    if (!m_Created) {
        return;
    }
    
    CloseWindow();
    m_Created = false;
    
    FORGE_LOG_INFO("Window closed");
}

bool Window::ShouldClose() const {
    return WindowShouldClose();
}

void Window::Update() {
    // Window update handled by Raylib
}

int Window::GetWidth() const {
    return GetScreenWidth();
}

int Window::GetHeight() const {
    return GetScreenHeight();
}

bool Window::IsFullscreen() const {
    return m_Fullscreen;
}

bool Window::IsFocused() const {
    return !IsWindowMinimized();
}

bool Window::IsMinimized() const {
    return IsWindowMinimized();
}

void Window::SetTitle(const std::string& title) {
    SetWindowTitle(title.c_str());
}

void Window::SetPosition(int x, int y) {
    SetWindowPosition(x, y);
}

void Window::SetSize(int width, int height) {
    SetWindowSize(width, height);
}

void Window::SetFullscreen(bool fullscreen) {
    if (fullscreen == m_Fullscreen) {
        return;
    }
    
    if (fullscreen) {
        // Enter fullscreen
        int monitorWidth = GetMonitorWidth(m_Monitor);
        int monitorHeight = GetMonitorHeight(m_Monitor);
        SetWindowSize(monitorWidth, monitorHeight);
        SetWindowPosition(0, 0);
        m_Fullscreen = true;
        FORGE_LOG_INFO("Entered fullscreen mode");
    } else {
        // Exit fullscreen
        SetWindowSize(m_Config.width, m_Config.height);
        SetWindowPosition(100, 100);
        m_Fullscreen = false;
        FORGE_LOG_INFO("Exited fullscreen mode");
    }
}

void Window::Minimize() {
    MinimizeWindow();
}

void Window::Maximize() {
    MaximizeWindow();
}

void Window::Restore() {
    RestoreWindow();
}

void Window::Focus() {
    // Raylib doesn't have a direct focus function
}

Vector2 Window::GetScreenSize() const {
    return Vector2{ static_cast<float>(GetScreenWidth()), static_cast<float>(GetScreenHeight()) };
}

Vector2 Window::GetScreenPosition() const {
    // Raylib doesn't provide window position directly
    return Vector2{ 0, 0 };
}

float Window::GetDPI() const {
    // Default DPI, could be enhanced with platform-specific code
    return 1.0f;
}

std::string Window::GetClipboardText() const {
    const char* text = GetClipboardText();
    return text ? text : "";
}

void Window::SetClipboardText(const std::string& text) {
    SetClipboardText(text.c_str());
}

} // namespace forge
