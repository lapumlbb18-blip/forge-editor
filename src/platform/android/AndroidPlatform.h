#ifndef FORGE_PLATFORM_ANDROID_H
#define FORGE_PLATFORM_ANDROID_H

#ifdef FORGE_PLATFORM_ANDROID

#include "core/Platform.h"
#include <string>
#include <android/native_activity.h>

namespace forge {
namespace Platform {

// Initialize Android platform
void Init(ANativeActivity* activity);
void Shutdown();

// Android-specific utilities
std::string GetInternalDataPath();
std::string GetExternalDataPath();
std::string GetObbPath();

// Asset management (Android assets)
std::string LoadAsset(const std::string& path);
bool AssetExists(const std::string& path);

// Display metrics
float GetDPI();
Vector2 GetScreenSize();

// Toast notifications
void ShowToast(const std::string& message);

} // namespace Platform
} // namespace forge

#endif // FORGE_PLATFORM_ANDROID

#endif // FORGE_PLATFORM_ANDROID_H
