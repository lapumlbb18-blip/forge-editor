# ============================================================================
# FORGE Android Configuration
# ============================================================================

if(ANDROID)
    set(CMAKE_SHARED_LINKER_FLAGS "${CMAKE_SHARED_LINKER_FLAGS} -Wl,--no-undefined")
    
    # Android NDK configuration
    set(ANDROID_PLATFORM android-24)
    set(ANDROID_STL c++_shared)
    set(ANDROID_ARM_NEON TRUE)
    
    # Find Android SDK and NDK
    if(NOT DEFINED ENV{ANDROID_NDK_HOME})
        message(FATAL_ERROR "ANDROID_NDK_HOME environment variable not set")
    endif()
    
    set(ANDROID_NDK $ENV{ANDROID_NDK_HOME})
    
    # Required Android libraries
    find_library(android-lib android)
    find_library(log-lib log)
    
    # Include Android-specific source files
    file(GLOB ANDROID_SOURCES
        "src/platform/android/*.cpp"
        "src/platform/android/*.c"
    )
    
    # Add Android-specific compile definitions
    target_compile_definitions(${PROJECT_NAME} PRIVATE
        PLATFORM_ANDROID
        __ANDROID__
    )
endif()
