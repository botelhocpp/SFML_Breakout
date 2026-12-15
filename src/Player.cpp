// Copyright (c) 2026 Pedro Botelho
// All rights reserved

#include "Player.hpp"

#include <algorithm>

void breakout::Player::moveHorizontal(float dir_x, float dt, float min_x, float max_x) {
    m_position.x += dir_x * m_speed * dt;

    const float clampled_max = std::max(min_x, max_x - m_size.x);
    
    m_position.x = std::clamp(m_position.x, min_x, clampled_max);
}
