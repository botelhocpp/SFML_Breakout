// Copyright (c) 2026 Pedro Botelho
// All rights reserved

#pragma once

#include "RectEntity.hpp"

namespace breakout {

class Ball : public RectEntity {
public:
    explicit Ball(sf::Vector2f position, sf::Vector2f size, sf::Vector2f velocity)
        : RectEntity(position, size), m_velocity(velocity) {}

    virtual ~Ball() = default;

    void update(float dt, float minX, float maxX, float minY);
    
    void bounceX() { m_velocity.x = -m_velocity.x; }

    void bounceY() { m_velocity.y = -m_velocity.y; }

    sf::Vector2f getVelocity() const { return m_velocity; };

    void setVelocity(sf::Vector2f velocity) { m_velocity = velocity; };

private:
    sf::Vector2f m_velocity{};
};

} // namespace breakout
