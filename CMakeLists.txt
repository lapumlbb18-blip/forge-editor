cmake_minimum_required(VERSION 3.20)
project(FORGE_Editor VERSION 1.0.0 LANGUAGES CXX)

# Establecer estándar C++17
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Opciones de build
option(BUILD_TESTS "Build tests" OFF)

# Directorios de código fuente
set(SOURCES_DIR src)

# Recopilar todos los archivos fuente
file(GLOB_RECURSE SOURCES "${SOURCES_DIR}/*.cpp" "${SOURCES_DIR}/*.c")
file(GLOB_RECURSE HEADERS "${SOURCES_DIR}/*.hpp" "${SOURCES_DIR}/*.h")

# Crear ejecutable
add_executable(${PROJECT_NAME} ${SOURCES} ${HEADERS})

# Incluir directorios
target_include_directories(${PROJECT_NAME} PRIVATE
    ${CMAKE_CURRENT_SOURCE_DIR}/${SOURCES_DIR}
    ${CMAKE_CURRENT_SOURCE_DIR}/include
)

# Dependencias de Linux (X11, OpenGL, ALSA)
if(UNIX AND NOT APPLE)
    find_package(X11 REQUIRED)
    find_package(OpenGL REQUIRED)
    
    target_include_directories(${PROJECT_NAME} PRIVATE ${X11_INCLUDE_DIR})
    target_link_libraries(${PROJECT_NAME} 
        ${X11_LIBRARIES}
        ${OPENGL_LIBRARIES}
        asound
    )
endif()

# Dependencias de Windows
if(WIN32)
    target_link_libraries(${PROJECT_NAME} PRIVATE
        opengl32
        glu32
    )
endif()

# Dependencias de macOS
if(APPLE)
    find_package(OpenGL REQUIRED)
    target_link_libraries(${PROJECT_NAME} PRIVATE
        ${OPENGL_LIBRARIES}
        "-framework Cocoa"
        "-framework IOKit"
        "-framework CoreVideo"
    )
endif()

# Opciones de compilación
if(MSVC)
    target_compile_options(${PROJECT_NAME} PRIVATE /W4 /WX-)
else()
    target_compile_options(${PROJECT_NAME} PRIVATE -Wall -Wextra -Wpedantic)
endif()

# Tests (opcional)
if(BUILD_TESTS)
    enable_testing()
    add_subdirectory(tests)
endif()
