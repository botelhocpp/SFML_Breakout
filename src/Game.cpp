// Copyright (c) 2024 AccessHub
// All rights reserved

#include "Game.hpp"
    
#include <cstddef>
#include <algorithm>

#include "Config.hpp"
#include "Utils.hpp"

constexpr float window_width = static_cast<float>(breakout::config::window::width);
constexpr float window_height = static_cast<float>(breakout::config::window::height);

namespace {

bool checkCollision(breakout::RectEntity const& entity_01, breakout::RectEntity const& entity_02) {
    const auto entity_01_pos = entity_01.getPosition();
    const auto entity_02_pos = entity_02.getPosition();
    const auto [entity_01_w, entity_01_h] = entity_01.getSize();
    const auto [entity_02_w, entity_02_h] = entity_02.getSize();

    const bool overlaps_x =
        (entity_01_pos.x < entity_02_pos.x + entity_02_w) &&
        (entity_01_pos.x + entity_01_w > entity_02_pos.x);

    const bool overlaps_y =
        (entity_01_pos.y < entity_02_pos.y + entity_02_h) &&
        (entity_01_pos.y + entity_01_h > entity_02_pos.y);

    return overlaps_x && overlaps_y;
}

}

breakout::Game::Game() :
    m_window (
        sf::VideoMode({config::window::width, config::window::height}),
        config::window::title
    ),
    m_player (
        sf::Vector2f{utils::centerAxis(window_width, config::player::width), config::player::pos_y},
        sf::Vector2f{config::player::width, config::player::height},
        config::player::speed
    ),
    m_ball (
        sf::Vector2f{utils::centerAxis(window_width, config::ball::size), config::ball::pos_y},
        sf::Vector2f{config::ball::size, config::ball::size},
        sf::Vector2f{config::ball::speed_x, config::ball::speed_y}
    ),
    m_blocks (
        createBlocks()
    ),
    m_lives(config::game::lives) {

}

void breakout::Game::run() {
    sf::Clock frame_clock;

    while (m_window.isOpen()) {
        processEvents();

        const float dt = frame_clock.restart().asSeconds();

        const float clamped_dt = std::min(dt, 0.05f);

        update(clamped_dt);

        render();
    }
}

std::vector<breakout::RectEntity> breakout::Game::createBlocks() {
    std::vector<RectEntity> blocks;
    blocks.reserve(static_cast<std::size_t>(config::blocks::rows * config::blocks::cols));

    for (int r = 0; r < config::blocks::rows; r++) {
        for (int c = 0; c < config::blocks::cols; c++) {
            const float x = config::blocks::start_x + static_cast<float>(c) * (config::blocks::width + config::blocks::gap);
            const float y = config::blocks::start_y + static_cast<float>(r) * (config::blocks::height + config::blocks::gap);
            blocks.emplace_back(sf::Vector2f{x, y}, sf::Vector2f{config::blocks::width, config::blocks::height});
        }
    }

    return blocks;
}

void breakout::Game::processEvents() {
    while (const auto event = m_window.pollEvent()) {
        if (event->is<sf::Event::Closed>()) {
            m_window.close();
        }
        else if (const auto* key_pressed = event->getIf<sf::Event::KeyPressed>()) {
            switch (key_pressed->code) {
                case sf::Keyboard::Key::Escape:
                    m_window.close();
                    break;
                default:
                    break;
            }
        }
    }
}

void breakout::Game::update(float dt) {
        const float dir_x = readHorizontalInput();

        m_player.moveHorizontal(dir_x, dt, 0.f, window_width);

        m_ball.update(dt, 0.f, window_width, 0.f);

        resolvePaddleCollision();

        resolveBlocksCollision();

        // Handles win/loss or reset conditions if all blocks are cleared or the ball drops past the bottom.
        if(resolveFloorCollision()) {
            // m_lives--;
            resetPositions();
        }
}

void breakout::Game::render() {
    m_renderer.render(m_window, m_player, m_ball, m_blocks);
}

void breakout::Game::resetPositions() {
    m_player.setPosition({utils::centerAxis(window_width, config::player::width), config::player::pos_y});
    m_ball.setPosition({utils::centerAxis(window_width, config::ball::size), config::ball::pos_y});
}

bool breakout::Game::resolvePaddleCollision() {
    const bool overlaps = checkCollision(m_ball, m_player);
    const bool descending = m_ball.getVelocity().y > 0.f;

    if (overlaps && descending) {
        const float ball_x = m_ball.getPosition().x;
        const float ball_h = m_ball.getSize().y;
        const float player_y = m_player.getPosition().y;

        m_ball.setPosition({ball_x, player_y - ball_h});
        m_ball.bounceY();
        return true;
    }

    return false;
}

bool breakout::Game::resolveBlocksCollision() {
    const auto removed = std::erase_if(m_blocks, [&](auto const& block) {
        return checkCollision(m_ball, block);
    });

    if (removed > 0) {
        m_ball.bounceY();
        return true;
    }

    return false;
}

bool breakout::Game::resolveFloorCollision() {
    return m_ball.getPosition().y >= window_height;
}

float breakout::Game::readHorizontalInput() const {
    float dir_x = 0.f;

    if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::Left) ||
        sf::Keyboard::isKeyPressed(sf::Keyboard::Key::A)) {
        dir_x -= 1.f;
    }
    if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::Right) ||
        sf::Keyboard::isKeyPressed(sf::Keyboard::Key::D)) {
        dir_x += 1.f;
    }
    return dir_x;
}
