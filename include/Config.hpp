// Copyright (c) 2026 Pedro Botelho
// All rights reserved

#pragma once

#include <cstdint>
#include <string_view>

namespace breakout::config {

namespace game {
inline constexpr std::uint32_t lives = 3;
inline constexpr std::uint32_t points_per_brick = 20;
}

namespace window {
inline constexpr float width = 800;	
inline constexpr float height = 600;	
inline constexpr std::string_view title = "Breakout!";	
} // namespace window

namespace player {
inline constexpr float height = 24.f;	
inline constexpr float width = 160.f;	
inline constexpr float speed = 450.f;	
inline constexpr float pos_y = window::height - height;	
} // namespace player

namespace ball {
inline constexpr float size = 30.f;	
inline constexpr float speed_x = 320.f;	
inline constexpr float speed_y = -320.f;
inline constexpr float pos_y = 400.f;
} // namespace ball

namespace hud {
inline constexpr float height = 80.f;	
inline constexpr float width = window::width;	
} // namespace hug

namespace hearts {
inline constexpr float size = 56.f;	
inline constexpr float spacing = 8.f;	
inline constexpr float start_x = (window::width) - (game::lives * (hearts::size + hearts::spacing)) - hearts::spacing;	
inline constexpr float start_y = 12.f;	
} // namespace hug

namespace bricks {
inline constexpr float height = 24.f;	
inline constexpr float width = 80.f;
inline constexpr float gap = 10.f;
inline constexpr std::uint32_t rows = 6;
inline constexpr std::uint32_t cols = 8;
inline constexpr float start_x = 45.f;
inline constexpr float start_y = hud::height + start_x;
} // namespace bricks

} // namespace breakout::config
