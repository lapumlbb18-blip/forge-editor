#include "Time.h"
#include "raylib.h"

namespace forge {

float Time::s_DeltaTime = 0.0f;
float Time::s_TimeSinceStart = 0.0f;
float Time::s_FPS = 0.0f;
unsigned long long Time::s_FrameCount = 0;

std::chrono::steady_clock::time_point Time::s_StartTime;
std::chrono::steady_clock::time_point Time::s_LastFrameTime;

void Time::Init() {
    s_StartTime = std::chrono::steady_clock::now();
    s_LastFrameTime = s_StartTime;
    s_FrameCount = 0;
}

void Time::Update() {
    auto now = std::chrono::steady_clock::now();
    
    // Calculate delta time
    std::chrono::duration<float> delta = now - s_LastFrameTime;
    s_DeltaTime = delta.count();
    
    // Update time since start
    std::chrono::duration<float> elapsed = now - s_StartTime;
    s_TimeSinceStart = elapsed.count();
    
    // Update FPS
    s_FPS = 1.0f / s_DeltaTime;
    
    // Increment frame count
    s_FrameCount++;
    
    s_LastFrameTime = now;
}

float Time::GetDeltaTime() {
    return s_DeltaTime;
}

float Time::GetTimeSinceStart() {
    return s_TimeSinceStart;
}

float Time::GetFPS() {
    return s_FPS;
}

unsigned long long Time::GetFrameCount() {
    return s_FrameCount;
}

} // namespace forge
