#pragma once

#include <SFML/Window/Keyboard.hpp>

#include <optional>

#include "arcade/common.hpp"

namespace arcade::ui {

/// Arrow keys and WASD to directions.
inline std::optional<Direction> toDirection(sf::Keyboard::Key key) {
    using K = sf::Keyboard::Key;
    switch (key) {
        case K::Up: case K::W: return Direction::Up;
        case K::Down: case K::S: return Direction::Down;
        case K::Left: case K::A: return Direction::Left;
        case K::Right: case K::D: return Direction::Right;
        default: return std::nullopt;
    }
}

}  // namespace arcade::ui
