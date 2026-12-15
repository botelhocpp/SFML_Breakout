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

class Game {
public:
    explicit Game();

    virtual ~Game() = default;
    
    void run();

private:
    std::vector<RectEntity> createBlocks();
    
    void processEvents();

    void update(float dt);

    void resetPositions();

    bool resolvePaddleCollision();

    std::size_t resolveBlocksCollision();

    bool resolveFloorCollision();

    float readHorizontalInput() const;

private:
    sf::RenderWindow m_window;
    Renderer m_renderer;
    Player m_player;
    Ball m_ball;
    AudioManager m_audio;
    std::vector<RectEntity> m_bricks;
    bool m_running{false};
    std::uint32_t m_lives;
    std::uint32_t m_score{0};
};

} // namespace breakout
