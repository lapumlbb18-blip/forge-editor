#include "LinuxPlatform.h"

#ifdef FORGE_PLATFORM_LINUX

#include "core/Logger.h"
#include <unistd.h>
#include <limits.h>
#include <stdlib.h>
#include <sys/types.h>
#include <pwd.h>

namespace forge {
namespace Platform {

std::string GetExecutablePath() {
    char path[PATH_MAX];
    ssize_t count = readlink("/proc/self/exe", path, PATH_MAX);
    if (count != -1) {
        path[count] = '\0';
        return std::string(path);
    }
    return "";
}

std::string GetHomePath() {
    const char* home = getenv("HOME");
    if (home) {
        return std::string(home);
    }
    
    // Fallback to getpwuid
    struct passwd* pw = getpwuid(getuid());
    if (pw) {
        return std::string(pw->pw_dir);
    }
    
    return "";
}

std::string GetConfigPath() {
    const char* configHome = getenv("XDG_CONFIG_HOME");
    if (configHome) {
        return std::string(configHome) + "/forge-editor";
    }
    
    return GetHomePath() + "/.config/forge-editor";
}

std::string OpenFileDialog(const char* filter) {
    // Try zenity first
    std::string cmd = "zenity --file-selection 2>/dev/null";
    if (filter) {
        // Add file filter if provided
        cmd += " --file-filter='";
        cmd += filter;
        cmd += "'";
    }
    
    FILE* pipe = popen(cmd.c_str(), "r");
    if (!pipe) {
        // Try kdialog as fallback
        cmd = "kdialog --getopenfilename 2>/dev/null";
        pipe = popen(cmd.c_str(), "r");
    }
    
    if (pipe) {
        char buffer[256];
        std::string result;
        while (fgets(buffer, sizeof(buffer), pipe) != NULL) {
            result += buffer;
        }
        pclose(pipe);
        
        // Remove newline
        if (!result.empty() && result.back() == '\n') {
            result.pop_back();
        }
        
        return result;
    }
    
    return "";
}

std::string SaveFileDialog(const char* filter) {
    std::string cmd = "zenity --file-selection --save 2>/dev/null";
    
    FILE* pipe = popen(cmd.c_str(), "r");
    if (!pipe) {
        cmd = "kdialog --getsavefilename 2>/dev/null";
        pipe = popen(cmd.c_str(), "r");
    }
    
    if (pipe) {
        char buffer[256];
        std::string result;
        while (fgets(buffer, sizeof(buffer), pipe) != NULL) {
            result += buffer;
        }
        pclose(pipe);
        
        if (!result.empty() && result.back() == '\n') {
            result.pop_back();
        }
        
        return result;
    }
    
    return "";
}

bool GetEnvironmentVariable(const char* name, std::string& outValue) {
    const char* value = getenv(name);
    if (value) {
        outValue = std::string(value);
        return true;
    }
    return false;
}

bool SetEnvironmentVariable(const char* name, const std::string& value) {
    return setenv(name, value.c_str(), 1) == 0;
}

} // namespace Platform
} // namespace forge

#endif // FORGE_PLATFORM_LINUX
