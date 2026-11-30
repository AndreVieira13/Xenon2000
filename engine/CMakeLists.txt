# ---------------------------------------------------------------------------
# Engine -- Generic, reusable 2D Game Engine static library
# ---------------------------------------------------------------------------
set(ENGINE_PUBLIC_HEADERS
    "${CMAKE_CURRENT_SOURCE_DIR}/include/engine/Actor.h"
    "${CMAKE_CURRENT_SOURCE_DIR}/include/engine/Application.h"
    "${CMAKE_CURRENT_SOURCE_DIR}/include/engine/Game.h"
    "${CMAKE_CURRENT_SOURCE_DIR}/include/engine/InputManager.h"
    "${CMAKE_CURRENT_SOURCE_DIR}/include/engine/Level.h"
    "${CMAKE_CURRENT_SOURCE_DIR}/include/engine/Renderer.h"
    "${CMAKE_CURRENT_SOURCE_DIR}/include/engine/ResourceManager.h"
    "${CMAKE_CURRENT_SOURCE_DIR}/include/engine/Shader.h"
    "${CMAKE_CURRENT_SOURCE_DIR}/include/engine/SpriteAnimation.h"
    "${CMAKE_CURRENT_SOURCE_DIR}/include/engine/Texture.h"
    "${CMAKE_CURRENT_SOURCE_DIR}/include/engine/Vector2D.h"
)

set(ENGINE_PRIVATE_HEADERS
    "${CMAKE_CURRENT_SOURCE_DIR}/src/OpenGLRenderer.h"
    "${CMAKE_CURRENT_SOURCE_DIR}/src/PhysicsWorld.h"
    "${CMAKE_CURRENT_SOURCE_DIR}/src/QuadMesh.h"
    "${CMAKE_CURRENT_SOURCE_DIR}/src/SDLWrappers.h"
)

set(ENGINE_SOURCES
    "${CMAKE_CURRENT_SOURCE_DIR}/src/Actor.cpp"
    "${CMAKE_CURRENT_SOURCE_DIR}/src/Application.cpp"
    "${CMAKE_CURRENT_SOURCE_DIR}/src/EntryPoint.cpp"
    "${CMAKE_CURRENT_SOURCE_DIR}/src/InputManager.cpp"
    "${CMAKE_CURRENT_SOURCE_DIR}/src/Level.cpp"
    "${CMAKE_CURRENT_SOURCE_DIR}/src/OpenGLRenderer.cpp"
    "${CMAKE_CURRENT_SOURCE_DIR}/src/PhysicsWorld.cpp"
    "${CMAKE_CURRENT_SOURCE_DIR}/src/QuadMesh.cpp"
    "${CMAKE_CURRENT_SOURCE_DIR}/src/ResourceManager.cpp"
    "${CMAKE_CURRENT_SOURCE_DIR}/src/Shader.cpp"
    "${CMAKE_CURRENT_SOURCE_DIR}/src/Texture.cpp"
    "${CMAKE_CURRENT_SOURCE_DIR}/src/Vector2D.cpp"
)

# Listed so they show up in the IDE; OpenGL compiles them at run time.
set(ENGINE_SHADERS
    "${CMAKE_CURRENT_SOURCE_DIR}/shaders/sprite.vert"
    "${CMAKE_CURRENT_SOURCE_DIR}/shaders/sprite.frag"
)

add_library(Engine STATIC
    ${ENGINE_PUBLIC_HEADERS}
    ${ENGINE_PRIVATE_HEADERS}
    ${ENGINE_SOURCES}
    ${ENGINE_SHADERS}
)

# Expose only engine/include/ publicly; SDL3, GLAD, Box2D and GLM stay PRIVATE
target_include_directories(Engine
    PUBLIC
        "${CMAKE_CURRENT_SOURCE_DIR}/include"
    PRIVATE
        "${CMAKE_CURRENT_SOURCE_DIR}/src"
)

target_link_libraries(Engine
    PRIVATE
        SDL3::SDL3
        box2d::box2d
        glad::glad
        glm::glm
)

enable_warnings(Engine)

# Helper function any game target can call to copy engine shaders next to its executable
set(ENGINE_SHADER_DIR "${CMAKE_CURRENT_SOURCE_DIR}/shaders" CACHE INTERNAL "")

function(engine_add_runtime_files target)
    add_custom_command(TARGET ${target} POST_BUILD
        COMMAND ${CMAKE_COMMAND} -E copy_directory
            "${ENGINE_SHADER_DIR}"
            "$<TARGET_FILE_DIR:${target}>/shaders"
    )
endfunction()

source_group(TREE "${CMAKE_CURRENT_SOURCE_DIR}" FILES
    ${ENGINE_PUBLIC_HEADERS}
    ${ENGINE_PRIVATE_HEADERS}
    ${ENGINE_SOURCES}
    ${ENGINE_SHADERS}
)
