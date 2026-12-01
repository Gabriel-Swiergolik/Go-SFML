#pragma once
#include <SFML/Audio.hpp>
#include "Common.h"
#include "Graphic/ResourceManager.h"

namespace Go
{
    class SoundPlayer
    {
    private:
        const ResourceManager& m_resourceManager;
        sf::Sound m_sound;

    public:
        SoundPlayer(const ResourceManager& resourceManager) : m_resourceManager(resourceManager){}
        SoundPlayer(const SoundPlayer&) = delete;
        SoundPlayer& operator=(const SoundPlayer&) = delete;

        void play(const SoundType soundType);
    };
}