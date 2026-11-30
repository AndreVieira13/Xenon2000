// ============================================================================
// EntryPoint.cpp
// Engine-owned program entry point (Inversion of Control).
// Pulls the Game implementation from the linking executable via createGame(),
// enforces safe construction/destruction order, and handles top-level errors.
// ============================================================================
#include "engine/Application.h"
#include "engine/Game.h"
#include <exception>
#include <iostream>
#include <memory>
#include <stdexcept>

#if defined(_MSC_VER) && defined(_DEBUG) && !defined(__SANITIZE_ADDRESS__)
#include <crtdbg.h>
#endif

int main() {
#if defined(_MSC_VER) && defined(_DEBUG) && !defined(__SANITIZE_ADDRESS__)
    // Enable MSVC Debug CRT heap leak reporting on process exit.
    _CrtSetDbgFlag(_CRTDBG_ALLOC_MEM_DF | _CRTDBG_LEAK_CHECK_DF);
#endif

    try {
        // 1. Ask the game to describe itself. Declared BEFORE `app` so it is
        //    destroyed AFTER `app` (the game outlives the engine and its levels).
        std::unique_ptr<engine::Game> game = engine::createGame();
        if (!game) {
            throw std::runtime_error("engine::createGame() returned nullptr");
        }

        // 2. Start the engine with the game's window/startup configuration.
        engine::Application app{game->config()};

        // 3. Let the game configure the running engine (e.g., bindings, preloading).
        game->setup(app);

        // 4. Run the game loop with the game's initial level until the player quits.
        app.run(game->createFirstLevel());
        return 0;
    } catch (const std::exception& error) {
        // By now `app` and `game` are already destroyed cleanly via RAII.
        std::cerr << "Fatal error: " << error.what() << '\n';
    }
    return 1;
}
