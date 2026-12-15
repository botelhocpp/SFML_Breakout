// Copyright (c) 2026 Pedro Botelho
// All rights reserved

#pragma once

#include <cstddef>
#include <string_view>
#include <vector>

#include <SFML/Audio.hpp>

namespace breakout {

struct SoundEffect {
    sf::SoundBuffer buffer;
    std::vector<sf::Sound> sounds;
};

class AudioManager {
public:
    explicit AudioManager();

    virtual ~AudioManager() = default;

    void playBgm();
    void stopBgm();

    void playBrickHitSfx();
    void playLifeLostSfx();
    void playLoseSfx();
    void playPaddleHitSfx();
    void playWallHitSfx();
    void playWinSfx();

private:
    bool loadBackgroundMusic(std::string_view path, bool loop = true, float volume = 50.f);

    bool loadSoundEffect(SoundEffect& effect, std::string_view path, std::size_t poolSize = 6, float volume = 75.f);

    void playSoundEffect(breakout::SoundEffect& effect);

private:
    sf::Music m_bgm;
    
    SoundEffect m_brick_hit_sfx;
    SoundEffect m_life_lost_sfx;
    SoundEffect m_lose_sfx;
    SoundEffect m_paddle_hit_sfx;
    SoundEffect m_wall_hit_sfx;
    SoundEffect m_win_sfx;
};

} // namespace breakout
