#include "Sound/SoundPlayer.h"

namespace Go
{
    void SoundPlayer::play(const SoundType soundType)
    {
        //funky stuff
        const sf::SoundBuffer& buffer = m_resourceManager.getSoundBuffer(soundType);
        m_sound.setBuffer(buffer);
        m_sound.play();
    }
}