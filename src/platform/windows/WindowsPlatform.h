#ifndef FORGE_PLATFORM_WINDOWS_H
#define FORGE_PLATFORM_WINDOWS_H

#ifdef FORGE_PLATFORM_WINDOWS

#include "core/Platform.h"
#include <string>

namespace forge {
namespace Platform {

// Windows-specific utilities
std::string GetExecutablePath();
std::string GetDocumentsPath();
std::string GetAppDataPath();

// Windows-specific file dialogs
std::string OpenFileDialog(const char* filter = nullptr);
std::string SaveFileDialog(const char* filter = nullptr);

// Registry operations (if needed)
bool ReadRegistryValue(const char* key, const char* valueName, std::string& outValue);
bool WriteRegistryValue(const char* key, const char* valueName, const std::string& value);

} // namespace Platform
} // namespace forge

#endif // FORGE_PLATFORM_WINDOWS

#endif // FORGE_PLATFORM_WINDOWS_H
