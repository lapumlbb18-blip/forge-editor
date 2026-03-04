#ifndef FORGE_PLATFORM_LINUX_H
#define FORGE_PLATFORM_LINUX_H

#ifdef FORGE_PLATFORM_LINUX

#include "core/Platform.h"
#include <string>

namespace forge {
namespace Platform {

// Linux-specific utilities
std::string GetExecutablePath();
std::string GetHomePath();
std::string GetConfigPath();

// Linux-specific file dialogs (using zenity or kdialog)
std::string OpenFileDialog(const char* filter = nullptr);
std::string SaveFileDialog(const char* filter = nullptr);

// Environment variables
bool GetEnvironmentVariable(const char* name, std::string& outValue);
bool SetEnvironmentVariable(const char* name, const std::string& value);

} // namespace Platform
} // namespace forge

#endif // FORGE_PLATFORM_LINUX

#endif // FORGE_PLATFORM_LINUX_H
