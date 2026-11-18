#pragma once
#include <array>
#include <SFML/Audio.hpp>
#include <cstdlib>
#include "Common.h"
#include <map>

namespace Go
{
    class SoundPlayer
    {
    private:
        //std::array<sf::SoundBuffer, 10> m_buffers;
        std::map<SoundContext, sf::SoundBuffer> m_buffers;
        sf::Sound m_sound;

    public:
        SoundPlayer();

        void playSound(const SoundContext soundContext);
    };
}