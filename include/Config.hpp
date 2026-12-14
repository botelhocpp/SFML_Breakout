// Copyright (c) 2024 AccessHub
// All rights reserved

#pragma once

#include <cstdint>
#include <string_view>

namespace breakout::config {

namespace game {
inline constexpr std::uint32_t lives = 3;
}

namespace window {
inline constexpr std::uint32_t height = 600;	
inline constexpr std::uint32_t width = 800;	
inline constexpr std::string_view title = "Breakout!";	
} // namespace window

namespace player {
inline constexpr float height = 24.f;	
inline constexpr float width = 160.f;	
inline constexpr float speed = 450.f;	
inline constexpr float pos_y = window::height - height;	
} // namespace player

namespace ball {
inline constexpr float size = 25.f;	
inline constexpr float speed_x = 320.f;	
inline constexpr float speed_y = -320.f;
inline constexpr float pos_y = 400.f;
} // namespace ball

namespace blocks {
inline constexpr float height = 24.f;	
inline constexpr float width = 80.f;
inline constexpr float gap = 10.f;
inline constexpr std::uint32_t rows = 6;
inline constexpr std::uint32_t cols = 8;
inline constexpr float start_x = 45.f;
inline constexpr float start_y = 60.f;
} // namespace blocks

} // namespace breakout::config
