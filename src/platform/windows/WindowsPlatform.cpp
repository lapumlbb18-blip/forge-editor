#include "WindowsPlatform.h"

#ifdef FORGE_PLATFORM_WINDOWS

#include "core/Logger.h"
#include <windows.h>
#include <shlobj.h>
#include <commdlg.h>

namespace forge {
namespace Platform {

std::string GetExecutablePath() {
    char path[MAX_PATH];
    GetModuleFileNameA(NULL, path, MAX_PATH);
    return std::string(path);
}

std::string GetDocumentsPath() {
    char path[MAX_PATH];
    if (SUCCEEDED(SHGetFolderPathA(NULL, CSIDL_PERSONAL, NULL, 0, path))) {
        return std::string(path);
    }
    return "";
}

std::string GetAppDataPath() {
    char path[MAX_PATH];
    if (SUCCEEDED(SHGetFolderPathA(NULL, CSIDL_APPDATA, NULL, 0, path))) {
        return std::string(path);
    }
    return "";
}

std::string OpenFileDialog(const char* filter) {
    OPENFILENAMEA ofn = { 0 };
    char szFile[MAX_PATH] = { 0 };
    
    ofn.lStructSize = sizeof(OPENFILENAMEA);
    ofn.hwndOwner = NULL;
    ofn.lpstrFile = szFile;
    ofn.nMaxFile = sizeof(szFile);
    ofn.lpstrFilter = filter;
    ofn.nFilterIndex = 1;
    ofn.lpstrFileTitle = NULL;
    ofn.nMaxFileTitle = 0;
    ofn.lpstrInitialDir = NULL;
    ofn.Flags = OFN_PATHMUSTEXIST | OFN_FILEMUSTEXIST;
    
    if (GetOpenFileNameA(&ofn)) {
        return std::string(szFile);
    }
    return "";
}

std::string SaveFileDialog(const char* filter) {
    OPENFILENAMEA ofn = { 0 };
    char szFile[MAX_PATH] = { 0 };
    
    ofn.lStructSize = sizeof(OPENFILENAMEA);
    ofn.hwndOwner = NULL;
    ofn.lpstrFile = szFile;
    ofn.nMaxFile = sizeof(szFile);
    ofn.lpstrFilter = filter;
    ofn.nFilterIndex = 1;
    ofn.lpstrFileTitle = NULL;
    ofn.nMaxFileTitle = 0;
    ofn.lpstrInitialDir = NULL;
    ofn.Flags = OFN_OVERWRITEPROMPT;
    
    if (GetSaveFileNameA(&ofn)) {
        return std::string(szFile);
    }
    return "";
}

bool ReadRegistryValue(const char* key, const char* valueName, std::string& outValue) {
    HKEY hKey;
    if (RegOpenKeyExA(HKEY_CURRENT_USER, key, 0, KEY_READ, &hKey) == ERROR_SUCCESS) {
        char value[1024];
        DWORD size = sizeof(value);
        if (RegQueryValueExA(hKey, valueName, NULL, NULL, (LPBYTE)value, &size) == ERROR_SUCCESS) {
            outValue = std::string(value);
            RegCloseKey(hKey);
            return true;
        }
        RegCloseKey(hKey);
    }
    return false;
}

bool WriteRegistryValue(const char* key, const char* valueName, const std::string& value) {
    HKEY hKey;
    if (RegCreateKeyExA(HKEY_CURRENT_USER, key, 0, NULL, 0, KEY_WRITE, NULL, &hKey, NULL) == ERROR_SUCCESS) {
        RegSetValueExA(hKey, valueName, 0, REG_SZ, (const BYTE*)value.c_str(), value.length() + 1);
        RegCloseKey(hKey);
        return true;
    }
    return false;
}

} // namespace Platform
} // namespace forge

#endif // FORGE_PLATFORM_WINDOWS
