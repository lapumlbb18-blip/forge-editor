#ifndef FORGE_TIME_H
#define FORGE_TIME_H

#include <chrono>

namespace forge {

class Time {
public:
    static void Init();
    static void Update();
    
    // Get delta time in seconds
    static float GetDeltaTime();
    
    // Get time since start in seconds
    static float GetTimeSinceStart();
    
    // Get current FPS
    static float GetFPS();
    
    // Get frame count
    static unsigned long long GetFrameCount();
    
private:
    static float s_DeltaTime;
    static float s_TimeSinceStart;
    static float s_FPS;
    static unsigned long long s_FrameCount;
    
    static std::chrono::steady_clock::time_point s_StartTime;
    static std::chrono::steady_clock::time_point s_LastFrameTime;
};

} // namespace forge

#endif // FORGE_TIME_H
