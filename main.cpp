#include <iostream>
#include <SFML/Graphics.hpp>
#include "game_parameters.hpp"
#include "scenes.hpp"
#include "physics.hpp"

using param = parameters;

int main() {
    Physics::initialise();

    Scenes::level = std::make_shared<LevelScene>();
    Scenes::level->load();

    Scenes::menu = std::make_shared<MenuScene>();
    Scenes::menu->load();

    GameSystem::set_active_scene(Scenes::menu);

    GameSystem::start(param::game_width, param::game_height,
        "Trapped in Hell", Physics::time_step, true);

    Physics::shutdown();
    return 0;
}