// Copyright (c) 2024 AccessHub
// All rights reserved

#pragma once

#include <cstdint>
#include <string_view>

namespace breakout::config {

namespace resources {

inline constexpr std::string_view background = "assets/background/background.jpg";

inline constexpr std::string_view font = "assets/fonts/boldpixels.ttf";

inline constexpr std::string_view lives = "assets/lives/heart.png";

inline constexpr std::string_view ball_blue   = "assets/balls/ball_blue.png";
inline constexpr std::string_view ball_green  = "assets/balls/ball_green.png";
inline constexpr std::string_view ball_orange = "assets/balls/ball_orange.png";
inline constexpr std::string_view ball_red    = "assets/balls/ball_red.png";
inline constexpr std::string_view ball_silver = "assets/balls/ball_silver.png";
inline constexpr std::string_view ball_yellow = "assets/balls/ball_yellow.png";

inline constexpr std::string_view bat_black  = "assets/bats/bat_black.png";
inline constexpr std::string_view bat_blue   = "assets/bats/bat_blue.png";
inline constexpr std::string_view bat_orange = "assets/bats/bat_orange.png";
inline constexpr std::string_view bat_pink   = "assets/bats/bat_pink.png";
inline constexpr std::string_view bat_yellow = "assets/bats/bat_yellow.png";

inline constexpr std::string_view brick_blue_small           = "assets/bricks/brick_blue_small.png";
inline constexpr std::string_view brick_blue_small_cracked   = "assets/bricks/brick_blue_small_cracked.png";
inline constexpr std::string_view brick_green_small          = "assets/bricks/brick_green_small.png";
inline constexpr std::string_view brick_green_small_cracked  = "assets/bricks/brick_green_small_cracked.png";
inline constexpr std::string_view brick_pink_small           = "assets/bricks/brick_pink_small.png";
inline constexpr std::string_view brick_pink_small_try       = "assets/bricks/brick_pink_small_try.png";
inline constexpr std::string_view brick_violet_small         = "assets/bricks/brick_violet_small.png";
inline constexpr std::string_view brick_violet_small_cracked = "assets/bricks/brick_violet_small_cracked.png";
inline constexpr std::string_view brick_yellow_small         = "assets/bricks/brick_yellow_small.png";
inline constexpr std::string_view brick_yellow_small_cracked = "assets/bricks/brick_yellow_small_cracked.png";

inline constexpr std::string_view powerup_yellow    = "assets/powerups/star_yellow.png";
inline constexpr std::string_view powerup_blue      = "assets/powerups/star_blue.png";
inline constexpr std::string_view powerup_gree      = "assets/powerups/star_gree.png";
inline constexpr std::string_view powerup_red       = "assets/powerups/star_red.png";

inline constexpr std::string_view wall_green    = "assets/walls/wall_green.png";
inline constexpr std::string_view wall_blue     = "assets/walls/wall_blue.png";
inline constexpr std::string_view wall_pink     = "assets/walls/wall_pink.png";
inline constexpr std::string_view wall_red      = "assets/walls/wall_red.png";
}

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
