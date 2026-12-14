// Copyright (c) 2024 AccessHub
// All rights reserved

#include "Renderer.hpp"

void breakout::Renderer::render (
    sf::RenderWindow& window,
    Player const& player,
    Ball const& ball,
    std::vector<RectEntity> const& blocks
) {
    window.clear(sf::Color::Black);

    // Render player
    m_shape.setSize(player.getSize());
    m_shape.setPosition(player.getPosition());
    m_shape.setFillColor(sf::Color(52, 152, 219));
    window.draw(m_shape);

    // Render ball
    m_shape.setSize(ball.getSize());
    m_shape.setPosition(ball.getPosition());
    m_shape.setFillColor(sf::Color::White);
    window.draw(m_shape);

    // Render blocks
    m_shape.setFillColor(sf::Color(231, 76, 60));
    for(const auto& block : blocks) {
        m_shape.setSize(block.getSize());
        m_shape.setPosition(block.getPosition());
        window.draw(m_shape);
    }

    window.display();
}
