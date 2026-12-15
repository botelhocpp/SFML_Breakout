// Copyright (c) 2026 Pedro Botelho
// All rights reserved

#pragma once

#include <SFML/System/Vector2.hpp>

namespace breakout {

class RectEntity {
public:
    explicit RectEntity(sf::Vector2f position, sf::Vector2f size)
        : m_position(position), m_size(size) {}

    virtual ~RectEntity() = default;

    sf::Vector2f getPosition() const { return m_position; }

    sf::Vector2f getSize() const { return m_size; }

    void setPosition(sf::Vector2f pos) { m_position = pos; }

    void setSize(sf::Vector2f size) { m_size = size; }
    
protected:
    sf::Vector2f m_position{};
    sf::Vector2f m_size{};
};

} // namespace breakout
