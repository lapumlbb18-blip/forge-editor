cmake_minimum_required(VERSION 3.20)
project(FORGE_Editor VERSION 0.1.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# ============================================================================
# RAYLIB - Configuración
# ============================================================================
set(RAYLIB_VERSION 5.0)

# Descargar y configurar Raylib automáticamente
include(FetchContent)
FetchContent_Declare(
    raylib
    GIT_REPOSITORY https://github.com/raysan5/raylib.git
    GIT_TAG ${RAYLIB_VERSION}
    GIT_SHALLOW TRUE
)
FetchContent_MakeAvailable(raylib)

# ============================================================================
# RLIMGUI - Dear ImGui para Raylib
# ============================================================================
FetchContent_Declare(
    rlimgui
    GIT_REPOSITORY https://github.com/RobLoach/raylib-rlimgui.git
    GIT_TAG master
)
FetchContent_MakeAvailable(rlimgui)

# ============================================================================
# IMGUIZMO - Gizmos 3D
# ============================================================================
FetchContent_Declare(
    imguizmo
    GIT_REPOSITORY https://github.com/CedricGuillemet/ImGuizmo.git
    GIT_TAG master
)
FetchContent_MakeAvailable(imguizmo)

# ============================================================================
# Recopilar archivos fuente
# ============================================================================
file(GLOB_RECURSE SOURCES
    "src/*.cpp"
    "src/*.c"
)

file(GLOB_RECURSE HEADERS
    "src/*.h"
    "src/*.hpp"
)

# ============================================================================
# Ejecutable principal
# ============================================================================
add_executable(${PROJECT_NAME} ${SOURCES} ${HEADERS})

target_include_directories(${PROJECT_NAME} PRIVATE
    ${CMAKE_CURRENT_SOURCE_DIR}/src
    ${CMAKE_CURRENT_SOURCE_DIR}/include
)

# Enlazar con Raylib y rlimgui
target_link_libraries(${PROJECT_NAME} PRIVATE raylib rlimgui)

# ============================================================================
# Dependencias por plataforma
# ============================================================================
if(WIN32)
    # Windows
    target_link_libraries(${PROJECT_NAME} PRIVATE
        opengl32
        glu32
        winmm
    )
    target_compile_definitions(${PROJECT_NAME} PRIVATE
        _CRT_SECURE_NO_WARNINGS
        PLATFORM_DESKTOP
    )
elseif(APPLE)
    # macOS
    find_package(OpenGL REQUIRED)
    target_link_libraries(${PROJECT_NAME} PRIVATE
        ${OPENGL_LIBRARIES}
        "-framework Cocoa"
        "-framework IOKit"
        "-framework CoreVideo"
        "-framework QuartzCore"
    )
    target_compile_definitions(${PROJECT_NAME} PRIVATE
        PLATFORM_DESKTOP
    )
else()
    # Linux
    target_link_libraries(${PROJECT_NAME} PRIVATE
        GL
        m
        pthread
        dl
        rt
        X11
    )
    target_compile_definitions(${PROJECT_NAME} PRIVATE
        PLATFORM_DESKTOP
    )
endif()

# ============================================================================
# Opciones de compilación
# ============================================================================
if(MSVC)
    target_compile_options(${PROJECT_NAME} PRIVATE /W4 /WX-)
else()
    target_compile_options(${PROJECT_NAME} PRIVATE -Wall -Wextra)
endif()

# ============================================================================
# Copiar assets al directorio de build
# ============================================================================
if(EXISTS "${CMAKE_CURRENT_SOURCE_DIR}/assets")
    add_custom_command(TARGET ${PROJECT_NAME} POST_BUILD
        COMMAND ${CMAKE_COMMAND} -E copy_directory
        "${CMAKE_CURRENT_SOURCE_DIR}/assets"
        "$<TARGET_FILE_DIR:${PROJECT_NAME}>/assets"
    )
endif()
