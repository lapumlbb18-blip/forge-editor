# ============================================================================
# FORGE Dependencies Configuration
# Uses FetchContent for automatic dependency management
# ============================================================================

include(FetchContent)

# ============================================================================
# STB Image - Image loading
# ============================================================================
FetchContent_Declare(
    stb
    GIT_REPOSITORY https://github.com/nothings/stb.git
    GIT_TAG master
)
FetchContent_MakeAvailable(stb)

# ============================================================================
# GLM - Mathematics library (optional, for advanced math)
# ============================================================================
# FetchContent_Declare(
#     glm
#     GIT_REPOSITORY https://github.com/g-truc/glm.git
#     GIT_TAG 0.9.9.8
# )
# FetchContent_MakeAvailable(glm)

# ============================================================================
# Mesh Optimizer - Mesh optimization
# ============================================================================
FetchContent_Declare(
    meshoptimizer
    GIT_REPOSITORY https://github.com/zeux/meshoptimizer.git
    GIT_TAG master
)
FetchContent_MakeAvailable(meshoptimizer)

# ============================================================================
# xxHash - Fast hashing
# ============================================================================
FetchContent_Declare(
    xxhash
    GIT_REPOSITORY https://github.com/Cyan4973/xxHash.git
    GIT_TAG v0.8.2
)
FetchContent_MakeAvailable(xxhash)

# ============================================================================
# EFSW - File watcher for hot-reload
# ============================================================================
# FetchContent_Declare(
#     efsw
#     GIT_REPOSITORY https://github.com/SpartanJ/efsw.git
#     GIT_TAG master
# )
# FetchContent_MakeAvailable(efsw)

# ============================================================================
# Thread Pool - Background task processing
# ============================================================================
FetchContent_Declare(
    thread_pool
    GIT_REPOSITORY https://github.com/bshoshany/thread-pool.git
    GIT_TAG v4.1.0
)
FetchContent_MakeAvailable(thread_pool)

# ============================================================================
# Tiny OBJ Loader
# ============================================================================
FetchContent_Declare(
    tinyobjloader
    GIT_REPOSITORY https://github.com/tinyobjloader/tinyobjloader.git
    GIT_TAG release
)
FetchContent_MakeAvailable(tinyobjloader)

# ============================================================================
# Configure include directories
# ============================================================================
include_directories(
    ${stb_SOURCE_DIR}
    ${meshoptimizer_SOURCE_DIR}
    ${xxhash_SOURCE_DIR}
    ${thread_pool_SOURCE_DIR}/include
    ${tinyobjloader_SOURCE_DIR}
)
