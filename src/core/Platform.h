#ifndef FORGE_PLATFORM_H
#define FORGE_PLATFORM_H

// Platform detection
#if defined(_WIN32) || defined(_WIN64)
    #define FORGE_PLATFORM_WINDOWS
    #define FORGE_PLATFORM_NAME "Windows"
#elif defined(__APPLE__) && defined(__MACH__)
    #define FORGE_PLATFORM_MACOS
    #define FORGE_PLATFORM_NAME "macOS"
#elif defined(__linux__)
    #define FORGE_PLATFORM_LINUX
    #define FORGE_PLATFORM_NAME "Linux"
#elif defined(__ANDROID__)
    #define FORGE_PLATFORM_ANDROID
    #define FORGE_PLATFORM_NAME "Android"
#else
    #define FORGE_PLATFORM_UNKNOWN
    #define FORGE_PLATFORM_NAME "Unknown"
#endif

// Compiler detection
#if defined(_MSC_VER)
    #define FORGE_COMPILER_MSVC
    #define FORGE_COMPILER_NAME "MSVC"
#elif defined(__clang__)
    #define FORGE_COMPILER_CLANG
    #define FORGE_COMPILER_NAME "Clang"
#elif defined(__GNUC__)
    #define FORGE_COMPILER_GCC
    #define FORGE_COMPILER_NAME "GCC"
#else
    #define FORGE_COMPILER_UNKNOWN
    #define FORGE_COMPILER_NAME "Unknown"
#endif

// Architecture detection
#if defined(_M_X64) || defined(__x86_64__)
    #define FORGE_ARCH_X64
    #define FORGE_ARCH_NAME "x64"
#elif defined(_M_IX86) || defined(__i386__)
    #define FORGE_ARCH_X86
    #define FORGE_ARCH_NAME "x86"
#elif defined(_M_ARM64) || defined(__aarch64__)
    #define FORGE_ARCH_ARM64
    #define FORGE_ARCH_NAME "ARM64"
#elif defined(_M_ARM) || defined(__arm__)
    #define FORGE_ARCH_ARM
    #define FORGE_ARCH_NAME "ARM"
#else
    #define FORGE_ARCH_UNKNOWN
    #define FORGE_ARCH_NAME "Unknown"
#endif

// Build configuration
#ifdef NDEBUG
    #define FORGE_BUILD_RELEASE
    #define FORGE_BUILD_NAME "Release"
#else
    #define FORGE_BUILD_DEBUG
    #define FORGE_BUILD_NAME "Debug"
#endif

// Export macros for shared libraries
#if defined(FORGE_PLATFORM_WINDOWS)
    #ifdef FORGE_BUILD_DLL
        #define FORGE_API __declspec(dllexport)
    #else
        #define FORGE_API __declspec(dllimport)
    #endif
#else
    #if defined(FORGE_BUILD_DLL) && (defined(FORGE_PLATFORM_LINUX) || defined(FORGE_PLATFORM_MACOS))
        #define FORGE_API __attribute__((visibility("default")))
    #else
        #define FORGE_API
    #endif
#endif

// Force inline
#if defined(FORGE_COMPILER_MSVC)
    #define FORGE_FORCE_INLINE __forceinline
#else
    #define FORGE_FORCE_INLINE __attribute__((always_inline)) inline
#endif

// Unused parameter
#define FORGE_UNUSED(x) (void)(x)

// Assert
#ifdef FORGE_BUILD_DEBUG
    #include <cassert>
    #define FORGE_ASSERT(x) assert(x)
#else
    #define FORGE_ASSERT(x)
#endif

namespace forge {

struct PlatformInfo {
    static const char* GetPlatformName() { return FORGE_PLATFORM_NAME; }
    static const char* GetCompilerName() { return FORGE_COMPILER_NAME; }
    static const char* GetArchName() { return FORGE_ARCH_NAME; }
    static const char* GetBuildName() { return FORGE_BUILD_NAME; }
};

} // namespace forge

#endif // FORGE_PLATFORM_H
