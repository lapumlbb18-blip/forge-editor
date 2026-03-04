# ============================================================================
# FORGE Windows Configuration
# ============================================================================

if(WIN32 OR PLATFORM_WINDOWS)
    # Windows-specific source files
    file(GLOB WINDOWS_SOURCES
        "src/platform/windows/*.cpp"
        "src/platform/windows/*.c"
    )
    
    # Add Windows-specific compile definitions
    target_compile_definitions(${PROJECT_NAME} PRIVATE
        PLATFORM_WINDOWS
        _WINDOWS
        WIN32
        _CRT_SECURE_NO_WARNINGS
        NOMINMAX
        WIN32_LEAN_AND_MEAN
    )
    
    # Windows libraries
    target_link_libraries(${PROJECT_NAME} PRIVATE
        opengl32
        glu32
        winmm
        user32
        gdi32
        shell32
        ole32
    )
    
    # Set Windows subsystem (comment out for console output during development)
    # set_target_properties(${PROJECT_NAME} PROPERTIES
    #     WIN32_EXECUTABLE TRUE
    # )
    
    # MSVC-specific settings
    if(MSVC)
        target_compile_options(${PROJECT_NAME} PRIVATE
            /W4
            /WX-
            /permissive-
            /Zc:__cplusplus
            /utf-8
        )
        
        # Enable hot reload for MSVC
        if(MSVC_VERSION GREATER_EQUAL 1920)
            target_compile_options(${PROJECT_NAME} PRIVATE /Zi)
        endif()
    endif()
endif()
