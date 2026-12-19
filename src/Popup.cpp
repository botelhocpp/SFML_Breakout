#include "Popup.hpp"

#include <cmath>

namespace {

void centerOrigin(sf::Text& text) {
    sf::FloatRect const bounds = text.getLocalBounds();
    text.setOrigin({
        bounds.position.x + bounds.size.x * 0.5f,
        bounds.position.y + bounds.size.y * 0.5f
    });
}

} // namespace

breakout::Popup::Popup(
    sf::Font const& font, 
    sf::Vector2f window_size, 
    std::string_view const& banner_text, 
    std::string_view const& hint_text
) :
    m_font(font),
    m_backdrop(sf::Vector2f(window_size)),
    m_card({440.f, 220.f}),
    m_banner_text(m_font, banner_text, 84),
    m_hint_text(m_font, hint_text, 24)
{
    sf::Vector2f const center{
        static_cast<float>(window_size.x) * 0.5f,
        static_cast<float>(window_size.y) * 0.5f
    };

    m_backdrop.setFillColor(sf::Color(0, 0, 0, 165));

    m_card.setOrigin(m_card.getSize() * 0.5f);
    m_card.setPosition(center);
    m_card.setFillColor(sf::Color(24, 28, 38, 240));
    m_card.setOutlineThickness(3.f);
    m_card.setOutlineColor(sf::Color(220, 220, 230));

    m_banner_text.setOutlineThickness(4.f);
    m_banner_text.setOutlineColor(sf::Color::Black);
    m_banner_text.setPosition({center.x, center.y - 32.f});

    centerOrigin(m_hint_text);
    m_hint_text.setFillColor(sf::Color(200, 205, 215));
    m_hint_text.setPosition({center.x, center.y + 56.f});
}

void breakout::Popup::draw(sf::RenderWindow& window) const {
    window.draw(m_backdrop);
    window.draw(m_card);
    window.draw(m_banner_text);
    window.draw(m_hint_text);
}

sf::Text& breakout::Popup::getBannerText() {
    return m_banner_text;
}

sf::Text& breakout::Popup::getHintText() {
    return m_hint_text;
}
