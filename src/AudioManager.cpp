// Copyright (c) 2026 Pedro Botelho
// All rights reserved

#include "AudioManager.hpp"

#include <algorithm>

#include "Resources.hpp"

breakout::AudioManager::AudioManager() {
    if(!loadBackgroundMusic(resources::audio::bgm)) {
        // log
    }

    loadSoundEffect(m_life_lost_sfx,    resources::audio::life_lost_sfx, 1);
    loadSoundEffect(m_lose_sfx,         resources::audio::lose_sfx, 1);
    loadSoundEffect(m_paddle_hit_sfx,   resources::audio::paddle_hit_sfx, 1);
    loadSoundEffect(m_win_sfx,          resources::audio::win_sfx, 1);
    loadSoundEffect(m_brick_hit_sfx,    resources::audio::brick_hit_sfx);
    loadSoundEffect(m_wall_hit_sfx,     resources::audio::wall_hit_sfx);
}

bool breakout::AudioManager::loadBackgroundMusic(std::string_view path, bool loop, float volume) {
    if (!m_bgm.openFromFile(path)) {
        return false;
    }

    m_bgm.setLooping(loop);
    m_bgm.setVolume(volume);
    return true;
}

bool breakout::AudioManager::loadSoundEffect(breakout::SoundEffect& effect, std::string_view path, std::size_t poolSize, float volume) {
    effect.sounds.clear();
    if (!effect.buffer.loadFromFile(path) || poolSize == 0) {
        return false;
    }

    effect.sounds.reserve(poolSize);
    for (std::size_t i = 0; i < poolSize; ++i) {
        effect.sounds.emplace_back(effect.buffer);
        effect.sounds.back().setVolume(volume);
    }
    return true;
}

void breakout::AudioManager::playSoundEffect(breakout::SoundEffect& effect) {
    if (effect.sounds.empty()) {
        return;
    }
    
    if (effect.sounds.size() == 1) {
        effect.sounds.front().play();
        return;
    }

    auto it = std::find_if(effect.sounds.begin(), effect.sounds.end(), [](auto const& s) {
            return s.getStatus() != sf::Sound::Status::Playing;
        }
    );

    // Pick the next or just play the first
    sf::Sound& chosen = (it != effect.sounds.end()) ? *it : effect.sounds.front();
    chosen.play();
}

void breakout::AudioManager::playBgm() {
    m_bgm.play();
}

void breakout::AudioManager::stopBgm() {
    m_bgm.stop();
}

void breakout::AudioManager::playBrickHitSfx() {
    playSoundEffect(m_brick_hit_sfx);
}

void breakout::AudioManager::playLifeLostSfx() {
    playSoundEffect(m_life_lost_sfx);
}

void breakout::AudioManager::playLoseSfx() {
    playSoundEffect(m_lose_sfx);
}

void breakout::AudioManager::playPaddleHitSfx() {
    playSoundEffect(m_paddle_hit_sfx);
}

void breakout::AudioManager::playWallHitSfx() {
    playSoundEffect(m_wall_hit_sfx);
}

void breakout::AudioManager::playWinSfx() {
    playSoundEffect(m_win_sfx);
}
