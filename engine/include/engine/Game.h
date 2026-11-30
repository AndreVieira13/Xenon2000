// ============================================================================
// Game.h
// Inversion-of-control contract between the Engine and a Game executable.
// The Engine owns main() (src/EntryPoint.cpp) and calls these hooks; each Game
// subclasses Game and defines engine::createGame().
// ============================================================================
#ifndef ENGINE_GAME_H
#define ENGINE_GAME_H

#include "engine/Application.h"
#include "engine/Level.h"
#include <memory>

namespace engine {

class Game {
public:
    virtual ~Game() = default;

    // Start-up settings. Called BEFORE Application exists so it can create the window.
    virtual ApplicationConfig config() const { return {}; }

    // Called once Application is initialized, before the first level starts.
    virtual void setup(Application& /*app*/) {}

    // The level the game loop starts with. The engine takes ownership.
    virtual std::unique_ptr<Level> createFirstLevel() = 0;
};

// DECLARED by the engine, DEFINED by the game, called by the engine's main().
std::unique_ptr<Game> createGame();

} // namespace engine

#endif
