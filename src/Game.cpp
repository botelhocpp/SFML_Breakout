// Copyright (c) 2026 Pedro Botelho
// All rights reserved

#include "Game.hpp"
    
#include <cstddef>
#include <algorithm>

#include "AudioManager.hpp"
#include "Config.hpp"
#include "Utils.hpp"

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

constexpr auto window_width = static_cast<std::uint32_t>(breakout::config::window::width);
constexpr auto window_height = static_cast<std::uint32_t>(breakout::config::window::height);

constexpr auto go_nowhere = 0.f;
constexpr auto go_left = -1.f;
constexpr auto go_right = 1.f;

breakout::Game::Game() :
    m_window (
        sf::VideoMode({window_width, window_height}),
        config::window::title
    ),
    m_player (
        sf::Vector2f{utils::centerAxis(config::window::width, config::player::width), config::player::pos_y},
        sf::Vector2f{config::player::width, config::player::height},
        config::player::speed
    ),
    m_ball (
        sf::Vector2f{utils::centerAxis(config::window::width, config::ball::size), config::ball::pos_y},
        sf::Vector2f{config::ball::size, config::ball::size},
        sf::Vector2f{config::ball::speed_x, config::ball::speed_y}
    ),
    m_bricks (
        createBlocks()
    ),
    m_lives(config::game::lives) {}

void breakout::Game::run() {
    sf::Clock frame_clock;

    m_audio.playBgm();

    while (m_window.isOpen()) {
        processEvents();

        const float dt = frame_clock.restart().asSeconds();

        const float clamped_dt = std::min(dt, 0.05f);

        update(clamped_dt);

        m_renderer.render(m_window, m_player, m_ball, m_bricks, m_lives, m_score);
    }
}

std::vector<breakout::RectEntity> breakout::Game::createBlocks() {
    std::vector<RectEntity> bricks;
    bricks.reserve(static_cast<std::size_t>(config::bricks::rows * config::bricks::cols));

    for (int r = 0; r < config::bricks::rows; r++) {
        for (int c = 0; c < config::bricks::cols; c++) {
            const float x = config::bricks::start_x + static_cast<float>(c) * (config::bricks::width + config::bricks::gap);
            const float y = config::bricks::start_y + static_cast<float>(r) * (config::bricks::height + config::bricks::gap);
            bricks.emplace_back(sf::Vector2f{x, y}, sf::Vector2f{config::bricks::width, config::bricks::height});
        }
    }

    return bricks;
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

        if(dir_x != go_nowhere && !m_running) {
            m_running = true;
        }

        m_player.moveHorizontal(dir_x, dt, 0.f, config::window::width);

        if(m_running) {
            m_ball.update(dt, 0.f, config::window::width, 0.f);    
        }

        if(resolvePaddleCollision()) {
            m_audio.playPaddleHitSfx();
        }

        auto brick_count = resolveBlocksCollision(); 
        while (brick_count--) {
            m_audio.playBrickHitSfx();
        }

        if(resolveFloorCollision()) {
            m_audio.playLifeLostSfx();
            m_lives--;
            resetPositions();
            m_running = false;
        }
}

void breakout::Game::resetPositions() {
    m_player.setPosition({utils::centerAxis(config::window::width, config::player::width), config::player::pos_y});
    m_ball.setPosition({utils::centerAxis(config::window::width, config::ball::size), config::ball::pos_y});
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

std::size_t breakout::Game::resolveBlocksCollision() {
    const auto removed = std::erase_if(m_bricks, [&](auto const& brick) {
        return checkCollision(m_ball, brick);
    });

    if (removed > 0) {
        m_ball.bounceY();
        m_score += removed * config::game::points_per_brick;
    }

    return removed;
}

bool breakout::Game::resolveFloorCollision() {
    return m_ball.getPosition().y >= config::window::height;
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
