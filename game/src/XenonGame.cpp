// ============================================================================
// XenonGame.cpp
// Game-side implementation of the engine::Game contract for Xenon 2000.
// No main() here -- the Engine supplies main() in EntryPoint.cpp and calls
// engine::createGame() via Inversion of Control.
// ============================================================================
#include "XenonLevel.h"
#include "engine/Game.h"
#include <memory>

namespace {

constexpr int kWindowWidth = 800;
constexpr int kWindowHeight = 600;

class XenonGame : public engine::Game {
public:
    engine::ApplicationConfig config() const override {
        return engine::ApplicationConfig{
            .title = "Xenon 2000 - Engine Project",
            .width = kWindowWidth,
            .height = kWindowHeight
        };
    }

    std::unique_ptr<engine::Level> createFirstLevel() override {
        return std::make_unique<xenon::XenonLevel>(
            static_cast<float>(kWindowWidth),
            static_cast<float>(kWindowHeight));
    }
};

} // namespace

// The single factory function the Engine requires from every Game executable.
std::unique_ptr<engine::Game> engine::createGame() {
    return std::make_unique<XenonGame>();
}
