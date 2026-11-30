# ---------------------------------------------------------------------------
# Xenon2000 -- Vertical space shooter clone built exclusively on Engine
# ---------------------------------------------------------------------------
set(GAME_HEADERS
    "${CMAKE_CURRENT_SOURCE_DIR}/src/CollisionLayers.h"
    "${CMAKE_CURRENT_SOURCE_DIR}/src/Enemy.h"
    "${CMAKE_CURRENT_SOURCE_DIR}/src/EnemyProjectile.h"
    "${CMAKE_CURRENT_SOURCE_DIR}/src/Explosion.h"
    "${CMAKE_CURRENT_SOURCE_DIR}/src/Loner.h"
    "${CMAKE_CURRENT_SOURCE_DIR}/src/Missile.h"
    "${CMAKE_CURRENT_SOURCE_DIR}/src/Projectile.h"
    "${CMAKE_CURRENT_SOURCE_DIR}/src/Rusher.h"
    "${CMAKE_CURRENT_SOURCE_DIR}/src/Spaceship.h"
    "${CMAKE_CURRENT_SOURCE_DIR}/src/XenonLevel.h"
)

set(GAME_SOURCES
    "${CMAKE_CURRENT_SOURCE_DIR}/src/Enemy.cpp"
    "${CMAKE_CURRENT_SOURCE_DIR}/src/EnemyProjectile.cpp"
    "${CMAKE_CURRENT_SOURCE_DIR}/src/Explosion.cpp"
    "${CMAKE_CURRENT_SOURCE_DIR}/src/Loner.cpp"
    "${CMAKE_CURRENT_SOURCE_DIR}/src/Missile.cpp"
    "${CMAKE_CURRENT_SOURCE_DIR}/src/Projectile.cpp"
    "${CMAKE_CURRENT_SOURCE_DIR}/src/Rusher.cpp"
    "${CMAKE_CURRENT_SOURCE_DIR}/src/Spaceship.cpp"
    "${CMAKE_CURRENT_SOURCE_DIR}/src/XenonGame.cpp"
    "${CMAKE_CURRENT_SOURCE_DIR}/src/XenonLevel.cpp"
)

add_executable(Xenon2000
    ${GAME_HEADERS}
    ${GAME_SOURCES}
)

# Only link Engine -- the game cannot include SDL3, OpenGL, GLAD, GLM, or Box2D directly
target_link_libraries(Xenon2000
    PRIVATE
        Engine
)

enable_warnings(Xenon2000)

# Run-time files: the engine's shaders and the game's own assets
engine_add_runtime_files(Xenon2000)
add_custom_command(TARGET Xenon2000 POST_BUILD
    COMMAND ${CMAKE_COMMAND} -E copy_directory
        "${CMAKE_CURRENT_SOURCE_DIR}/assets"
        "$<TARGET_FILE_DIR:Xenon2000>/assets"
)

# Copy MSVC's AddressSanitizer runtime DLL next to the game so terminal runs find it
if (MSVC AND ENGINE_ENABLE_ASAN)
    get_filename_component(MSVC_BIN_DIR "${CMAKE_CXX_COMPILER}" DIRECTORY)
    add_custom_command(TARGET Xenon2000 POST_BUILD
        COMMAND ${CMAKE_COMMAND} -E copy_if_different
            "${MSVC_BIN_DIR}/clang_rt.asan_dynamic-x86_64.dll"
            "$<TARGET_FILE_DIR:Xenon2000>"
    )
endif()

# Run from the executable directory when launched via Visual Studio or Xcode
set_target_properties(Xenon2000 PROPERTIES
    VS_DEBUGGER_WORKING_DIRECTORY   "$<TARGET_FILE_DIR:Xenon2000>"
    XCODE_SCHEME_WORKING_DIRECTORY  "$<TARGET_FILE_DIR:Xenon2000>"
)

source_group(TREE "${CMAKE_CURRENT_SOURCE_DIR}" FILES
    ${GAME_HEADERS}
    ${GAME_SOURCES}
)
