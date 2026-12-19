// Copyright (c) 2026 Pedro Botelho
// All rights reserved

#include "Renderer.hpp"

#include <cstdint>
#include <optional>
#include <string_view>
#include <vector>

#include "Config.hpp"
#include "Resources.hpp"

namespace {

std::optional<sf::Sprite> setupSprite(std::optional<sf::Texture> const& texture, sf::Vector2f size, sf::Vector2f position) {
    if (!texture.has_value()) {
        return std::nullopt;
    }

    const sf::Vector2u texture_size = texture->getSize();
    if (texture_size.x == 0 || texture_size.y == 0) {
        return std::nullopt;
    }

    sf::Sprite sprite(*texture);
    sprite.setScale({
        size.x / static_cast<float>(texture_size.x),
        size.y / static_cast<float>(texture_size.y)
    });
    sprite.setPosition(position);

    return sprite;
}

void renderSprite(sf::RenderWindow& window, std::optional<sf::Texture> const& texture, sf::Vector2f size, sf::Vector2f position) {
    auto sprite = setupSprite(texture, size, position);

    if (!sprite.has_value()) {
        return;
    }

    window.draw(*sprite);
}

template <typename DrawFn>
void renderSprite(sf::RenderWindow& window, std::optional<sf::Texture> const& texture, sf::Vector2f size, sf::Vector2f position, DrawFn&& draw_fn) {
    auto sprite = setupSprite(texture, size, position);

    if (!sprite.has_value()) {
        return;
    }

    draw_fn(*sprite);

    window.draw(*sprite);
}

}

breakout::Renderer::Renderer() { 
    // Build HUD
    m_hud.setPosition({0.f, 0.f});
    m_hud.setSize({config::hud::width, config::hud::height});
    m_hud.setFillColor(sf::Color(25, 28, 36));
    m_hud.setOutlineThickness(2.f);
    m_hud.setOutlineColor(sf::Color(70, 80, 100));

    loadResources();

    if (m_font.has_value()) {
        m_end_popup.emplace(
            *m_font,
            sf::Vector2f{config::window::width, config::window::height},
            "",
            "Press R to Reset"
        );
    }
}

void breakout::Renderer::loadTexture(std::optional<sf::Texture>& target, std::string_view const& path, bool smooth) {
    sf::Texture texture;
    if (texture.loadFromFile(path)) {
        texture.setSmooth(smooth);
        target = std::move(texture);
    }
}

void breakout::Renderer::loadResources() {
    sf::Font font;
    if (font.openFromFile(resources::visuals::font)) {
        m_font = std::move(font);
    }
    
    loadTexture(m_heart_texture,      resources::visuals::lives,            true);
    loadTexture(m_background_texture, resources::visuals::background,       true);
    loadTexture(m_player_texture,     resources::visuals::bat_blue,         false);
    loadTexture(m_ball_texture,       resources::visuals::ball_yellow,      false);
    loadTexture(m_brick_texture,      resources::visuals::brick_blue_small, false);
}

void breakout::Renderer::render (
    sf::RenderWindow& window,
    float elapsed_seconds,
    Player const& player,
    Ball const& ball,
    std::vector<RectEntity> const& bricks,
    std::uint32_t lives,
    std::uint32_t score,
    EndPopupContent outcome
) {
    window.clear(sf::Color::Black);

    renderSprite(
        window,
        m_background_texture,
        {
            static_cast<float>(window.getSize().x),
            static_cast<float>(window.getSize().y) - config::hud::height
        },
        {0.f, config::hud::height}
    );

    drawHud(window, lives, score);

    renderSprite(
        window,
        m_player_texture,
        {config::player::width, config::player::height},
        player.getPosition()
    );

    renderSprite(
        window,
        m_ball_texture,
        {config::ball::size, config::ball::size},
        ball.getPosition()
    );

    // Render bricks
    for(const auto& brick : bricks) {
        renderSprite(
            window,
            m_brick_texture,
            {config::bricks::width, config::bricks::height},
            brick.getPosition()
        );
    }

    if(outcome != EndPopupContent::None) {
        drawEndPopup(window, outcome, elapsed_seconds);
    }

    window.display();
}

void breakout::Renderer::drawHud(sf::RenderWindow& window, std::uint32_t lives, std::uint32_t score) {
    window.draw(m_hud);

    if (m_font.has_value()) {
        sf::Text titleText(*m_font, "Breakout!", 44);
        titleText.setFillColor(sf::Color::White);
        titleText.setPosition({16.f, 12.f});
        window.draw(titleText);

        sf::Text scoreText(*m_font, "Points: " + std::to_string(score), 34);
        scoreText.setFillColor(sf::Color(241, 196, 15));
        scoreText.setPosition({220.f, 14.f});
        window.draw(scoreText);
    }

    drawHearts(window, lives);
}

void breakout::Renderer::drawHearts(sf::RenderWindow& window, std::uint32_t lives) {
    for (int i = 0; i < config::game::lives; ++i) {
        const sf::Vector2f position {
            config::hearts::start_x + static_cast<float>(i) * (config::hearts::size + config::hearts::spacing), 
            config::hearts::start_y
        };

        // Dim lost lives while keeping active hearts at full color
        const auto heart_fn = [&](sf::Sprite& sprite) {
                            if (static_cast<std::uint32_t>(i) >= lives) {
                                sprite.setColor(sf::Color(90, 90, 90, 140));
                            }
                        };

        renderSprite(
            window,
            m_heart_texture,
            {config::hearts::size, config::hearts::size},
            position,
            heart_fn
        );
    }
}

void breakout::Renderer::drawEndPopup(sf::RenderWindow& window, EndPopupContent content, float elapsed_seconds) {
    if(!m_end_popup.has_value()) return;

    m_end_popup->setContent(content);
    m_end_popup->updatePulse(elapsed_seconds);
    m_end_popup->draw(window);
}
