#include "Sound/SoundPlayer.h"
#include <format>

namespace Go
{
    SoundPlayer::SoundPlayer()
    {
        size_t index = 0;
        std::string error = "Error while loading sound buffer at index";
        try
        {
            if(!m_buffers[SoundContext::PlaceStoneSound].loadFromFile("resources/SFX/meow.mp3"))
                throw std::runtime_error(std::format("Error while loading sound buffer at index {}", index));

            if(!m_buffers[SoundContext::CaptureGroupSound].loadFromFile("resources/SFX/shot.mp3"))
                throw std::runtime_error(std::format("Error while loading sound buffer at index {}", index));
        }
        catch(const std::exception& e)
        {
            std::abort();
        }
    }

    void SoundPlayer::playSound(const SoundContext soundContext)
    {
        m_sound.setBuffer(m_buffers[soundContext]);
        m_sound.play();
    }
}