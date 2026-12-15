// Copyright (c) 2026 Pedro Botelho
// All rights reserved

#include "Ball.hpp"

void breakout::Ball::update(float dt, float min_x, float max_x, float min_y) {
    m_position += m_velocity * dt;

    // Hits left wall
    if (m_position.x <= min_x) {
        m_position.x = min_x;
        bounceX();
    }
    
    // Hits right wall
    else if (m_position.x + m_size.x >= max_x) {
        m_position.x = max_x - m_size.x;
        bounceX();
    }

    // Hits ceiling
    if (m_position.y <= min_y) {
        m_position.y = min_y;
        bounceY();
    }
}
