// Copyright (c) 2026 Pedro Botelho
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
    explicit Renderer();

    virtual ~Renderer() = default;

    void render (
        sf::RenderWindow& window,
        Player const& player,
        Ball const& ball,
        std::vector<RectEntity> const& bricks,
        std::uint32_t lives,
        std::uint32_t score
    ); 

private:
    void loadTexture(std::optional<sf::Texture>& target, std::string_view const& path, bool smooth);

    void loadResources();
    
    void drawHud(sf::RenderWindow& window, std::uint32_t lives, std::uint32_t score);

    void drawHearts(sf::RenderWindow& window, std::uint32_t lives);

private:
    sf::RectangleShape m_shape;
    sf::RectangleShape m_hud;

    // Resources
    std::optional<sf::Font> m_font;
    std::optional<sf::Texture> m_heart_texture;
    std::optional<sf::Texture> m_background_texture;
    std::optional<sf::Texture> m_player_texture;
    std::optional<sf::Texture> m_ball_texture;
    std::optional<sf::Texture> m_brick_texture;
};

} // namespace breakout
