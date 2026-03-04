#ifndef FORGE_WINDOW_H
#define FORGE_WINDOW_H

#include "raylib.h"
#include <string>

namespace forge {

struct WindowConfig {
    std::string title = "FORGE Editor";
    int width = 1920;
    int height = 1080;
    int minX = 800;
    int minY = 600;
    bool fullscreen = false;
    bool vsync = true;
    bool resizable = true;
    bool hidden = false;
    bool undecorated = false;
};

class Window {
public:
    Window();
    ~Window();
    
    bool Create(const WindowConfig& config = WindowConfig());
    void Close();
    
    bool ShouldClose() const;
    void Update();
    
    // Window properties
    int GetWidth() const;
    int GetHeight() const;
    bool IsFullscreen() const;
    bool IsFocused() const;
    bool IsMinimized() const;
    
    // Window operations
    void SetTitle(const std::string& title);
    void SetPosition(int x, int y);
    void SetSize(int width, int height);
    void SetFullscreen(bool fullscreen);
    void Minimize();
    void Maximize();
    void Restore();
    void Focus();
    
    // Screen space
    Vector2 GetScreenSize() const;
    Vector2 GetScreenPosition() const;
    
    // DPI
    float GetDPI() const;
    
    // Clipboard
    std::string GetClipboardText() const;
    void SetClipboardText(const std::string& text);
    
private:
    WindowConfig m_Config;
    bool m_Created = false;
    bool m_Fullscreen = false;
    
    // Monitor info for fullscreen
    GLFWmonitor* m_Monitor = nullptr;
    const GLFWvidmode* m_VideoMode = nullptr;
};

} // namespace forge

#endif // FORGE_WINDOW_H
