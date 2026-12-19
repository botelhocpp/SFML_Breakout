// Copyright (c) 2026 Pedro Botelho
// All rights reserved

#pragma once

#include <vector>

#include <SFML/Graphics.hpp>

#include "AudioManager.hpp"
#include "Ball.hpp"
#include "Player.hpp"
#include "Renderer.hpp"

namespace breakout {

enum class GameState {
    Reset,
    Idle,
    Playing,
    Won,
    Lost
};

class Game {
public:
    explicit Game();

    virtual ~Game() = default;
    
    void run();

private:
    std::vector<RectEntity> createBricks();
    
    void processEvents();

    void update(float dt);

    void resetPositions();

    void resetGame();

    bool resolvePaddleCollision();

    std::size_t resolveBricksCollision();

    bool resolveFloorCollision();

    float readHorizontalInput() const;

private:
    sf::RenderWindow m_window;
    Renderer m_renderer;
    AudioManager m_audio;
    Player m_player;
    Ball m_ball;
    std::vector<RectEntity> m_bricks;

    std::uint32_t m_lives;
    std::uint32_t m_score{0};
    GameState m_state{GameState::Reset};
};

} // namespace breakout
