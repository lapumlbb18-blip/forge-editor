# ============================================================================
# FORGE Linux Configuration
# ============================================================================

if(PLATFORM_LINUX OR UNIX AND NOT APPLE AND NOT ANDROID)
    # Required packages for Linux
    find_package(PkgConfig REQUIRED)
    
    # X11
    find_package(X11 REQUIRED)
    include_directories(${X11_INCLUDE_DIR})
    
    # OpenGL
    find_package(OpenGL REQUIRED)
    include_directories(${OPENGL_INCLUDE_DIR})
    
    # Additional Linux dependencies
    pkg_check_modules(WAYLAND wayland-client)
    pkg_check_modules(XKBCOMMON xkbcommon)
    
    # Linux-specific source files
    file(GLOB LINUX_SOURCES
        "src/platform/linux/*.cpp"
        "src/platform/linux/*.c"
    )
    
    # Add Linux-specific compile definitions
    target_compile_definitions(${PROJECT_NAME} PRIVATE
        PLATFORM_LINUX
        __LINUX__
        _GLIBCXX_USE_CXX11_ABI=1
    )
    
    # Linux libraries
    target_link_libraries(${PROJECT_NAME} PRIVATE
        ${X11_LIBRARIES}
        ${OPENGL_LIBRARIES}
        pthread
        dl
        rt
        m
    )
    
    if(WAYLAND_FOUND)
        target_link_libraries(${PROJECT_NAME} PRIVATE ${WAYLAND_LIBRARIES})
        target_include_directories(${PROJECT_NAME} PRIVATE ${WAYLAND_INCLUDE_DIRS})
    endif()
    
    if(XKBCOMMON_FOUND)
        target_link_libraries(${PROJECT_NAME} PRIVATE ${XKBCOMMON_LIBRARIES})
        target_include_directories(${PROJECT_NAME} PRIVATE ${XKBCOMMON_INCLUDE_DIRS})
    endif()
endif()
