// Copyright (c) 2026 Pedro Botelho
// All rights reserved

#pragma once

#include <cstdint>
#include <string_view>

namespace breakout::resources {

namespace visuals {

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

namespace audio {

// BGM
inline constexpr std::string_view bgm = "assets/bgm/track01.ogg";

// SFX
inline constexpr std::string_view brick_hit_sfx     = "assets/sfx/brick_hit.ogg";
inline constexpr std::string_view life_lost_sfx     = "assets/sfx/life_lost.ogg";
inline constexpr std::string_view lose_sfx          = "assets/sfx/lose.ogg";
inline constexpr std::string_view paddle_hit_sfx    = "assets/sfx/paddle_hit.ogg";
inline constexpr std::string_view wall_hit_sfx      = "assets/sfx/wall_hit.ogg";
inline constexpr std::string_view win_sfx           = "assets/sfx/win.ogg";

}

} // namespace breakout::resources
