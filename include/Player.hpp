// Copyright (c) 2026 Pedro Botelho
// All rights reserved

#pragma once

#include "RectEntity.hpp"

namespace breakout {

class Player : public RectEntity {
public:
    explicit Player(sf::Vector2f position, sf::Vector2f size, float speed)
        : RectEntity(position, size), m_speed(speed) {}

    virtual ~Player() = default;

    float getSpeed() const { return m_speed; };

    void setSpeed(float speed) { m_speed = speed; };

    void moveHorizontal(float dir_x, float dt, float min_x, float max_x);

private:
    float m_speed{};
};

} // namespace breakout
