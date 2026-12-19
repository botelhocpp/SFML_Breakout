#include "EndPopup.hpp"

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

breakout::EndPopup::EndPopup(
    sf::Font const& font, 
    sf::Vector2f window_size, 
    std::string_view const& banner_text, 
    std::string_view const& hint_text
) : Popup(font, window_size, banner_text, hint_text) {
    
}

void breakout::EndPopup::setContent(EndPopupContent content) {
    if (content == m_current_content) {
        return;
    }

    m_current_content = content;

    if(m_current_content == EndPopupContent::None) {
        return;
    }

    m_popup_elapsed = 0.f;

    if (content == EndPopupContent::Victory) {
        m_banner_text.setString("WIN!");
        m_banner_text.setFillColor(sf::Color(80, 230, 120));
        m_card.setOutlineColor(sf::Color(80, 230, 120));
    } 
    else if (content == EndPopupContent::Defeat) {
        m_banner_text.setString("LOSE!");
        m_banner_text.setFillColor(sf::Color(240, 80, 80));
        m_card.setOutlineColor(sf::Color(240, 80, 80));
    }
    centerOrigin(m_banner_text);
    m_banner_text.setScale({1.f, 1.f});
}

void breakout::EndPopup::updatePulse(float elapsed_seconds) {
    if (m_current_content == EndPopupContent::None) {
        return;
    }

    m_popup_elapsed += elapsed_seconds;
    
    float const pulse = 1.f + 0.06f * std::sin(m_popup_elapsed * 7.f);
    m_banner_text.setScale({pulse, pulse});
}
