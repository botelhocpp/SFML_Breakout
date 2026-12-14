// Copyright (c) 2024 AccessHub
// All rights reserved

#pragma once

#include <vector>

#include <SFML/Graphics.hpp>

#include "Ball.hpp"
#include "Player.hpp"
#include "RectEntity.hpp"

namespace breakout {

class Renderer {
public:
    explicit Renderer() = default;

    virtual ~Renderer() = default;

    void render (
        sf::RenderWindow& window,
        Player const& player,
        Ball const& ball,
        std::vector<RectEntity> const& blocks
    ); 

private:
    sf::RectangleShape m_shape;
};

} // namespace breakout
