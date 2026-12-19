// Copyright (c) 2026 Pedro Botelho
// All rights reserved

#pragma once

#include "Popup.hpp"

namespace breakout {

enum class EndPopupContent {
    None,
    Victory,
    Defeat
};

class EndPopup : public Popup {
public:
    explicit EndPopup (
        sf::Font const& font, 
        sf::Vector2f window_size, 
        std::string_view const& banner_text = "", 
        std::string_view const& hint_text = ""
    );

    virtual ~EndPopup() = default;

    void setContent(EndPopupContent content);

    void updatePulse(float elapsed_seconds);

private:
    EndPopupContent m_current_content{EndPopupContent::None};
    float m_popup_elapsed{0.f};
};

} // namespace breakout
