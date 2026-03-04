cmake_minimum_required(VERSION 3.20)
project(FORGE_Editor VERSION 0.1.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

# ============================================================================
# OPCIONES DE COMPILACIÓN
# ============================================================================
option(BUILD_TESTS "Build tests" OFF)
option(BUILD_ANDROID "Build for Android" OFF)

# ============================================================================
# RAYLIB - Configuración
# ============================================================================
set(RAYLIB_VERSION 5.5)
set(BUILD_EXAMPLES OFF CACHE BOOL "" FORCE)
set(BUILD_GAMES OFF CACHE BOOL "" FORCE)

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
# IMGUI NODE EDITOR - Para Shader Graph
# ============================================================================
FetchContent_Declare(
    node_editor
    GIT_REPOSITORY https://github.com/thedmd/imgui-node-editor.git
    GIT_TAG master
)
FetchContent_MakeAvailable(node_editor)

# ============================================================================
# IMGUI FILE DIALOG
# ============================================================================
FetchContent_Declare(
    imgui_file_dialog
    GIT_REPOSITORY https://github.com/aiekick/ImGuiFileDialog.git
    GIT_TAG master
)
FetchContent_MakeAvailable(imgui_file_dialog)

# ============================================================================
# CGTLF - glTF Loader
# ============================================================================
FetchContent_Declare(
    cgltf
    GIT_REPOSITORY https://github.com/jkuhlmann/cgltf.git
    GIT_TAG master
)
FetchContent_MakeAvailable(cgltf)

# ============================================================================
# NLOHMANN JSON
# ============================================================================
FetchContent_Declare(
    json
    GIT_REPOSITORY https://github.com/nlohmann/json.git
    GIT_TAG v3.11.3
)
FetchContent_MakeAvailable(json)

# ============================================================================
# SOLoud Audio
# ============================================================================
FetchContent_Declare(
    soloud
    GIT_REPOSITORY https://github.com/jarikomppa/soloud.git
    GIT_TAG master
)
FetchContent_MakeAvailable(soloud)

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
    ${raylib_SOURCE_DIR}/src
    ${rlimgui_SOURCE_DIR}
    ${imguizmo_SOURCE_DIR}
    ${node_editor_SOURCE_DIR}
    ${imgui_file_dialog_SOURCE_DIR}
    ${cgltf_SOURCE_DIR}
    ${soloud_SOURCE_DIR}/include
)

# Enlazar con dependencias
target_link_libraries(${PROJECT_NAME} PRIVATE 
    raylib 
    rlimgui 
    soloud
)

# ============================================================================
# Dependencias por plataforma
# ============================================================================
if(WIN32)
    target_link_libraries(${PROJECT_NAME} PRIVATE
        opengl32
        glu32
        winmm
    )
    target_compile_definitions(${PROJECT_NAME} PRIVATE
        _CRT_SECURE_NO_WARNINGS
        PLATFORM_DESKTOP
        PLATFORM_WINDOWS
    )
elseif(APPLE)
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
        PLATFORM_MACOS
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
        PLATFORM_LINUX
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

# ============================================================================
# Tests (opcional)
# ============================================================================
if(BUILD_TESTS)
    enable_testing()
    add_subdirectory(tests)
endif()
