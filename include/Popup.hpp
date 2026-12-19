// Copyright (c) 2026 Pedro Botelho
// All rights reserved

#pragma once

#include <SFML/Graphics.hpp>

namespace breakout {

class Popup {
public:
    explicit Popup (
        sf::Font const& font, 
        sf::Vector2f window_size, 
        std::string_view const& banner_text = "", 
        std::string_view const& hint_text = ""
    );

    virtual ~Popup() = default;
    
    void draw(sf::RenderWindow& window) const;

    sf::Text& getBannerText();

    sf::Text& getHintText();

protected:
    sf::Font const& m_font;
    sf::RectangleShape m_backdrop;
    sf::RectangleShape m_card;
    sf::Text m_banner_text;
    sf::Text m_hint_text;
};

} // namespace breakout
