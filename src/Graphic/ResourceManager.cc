#include "Graphic/ResourceManager.h"
#include <format>

namespace Go
{
    ResourceManager::ResourceManager()
    {
        initializeFonts();
        initializeSounds();
    }

    void ResourceManager::initializeFonts()
    {
        if(!m_fonts[FontType::FiraSans].loadFromFile("resources/fonts/firaSans.ttf"))
            throw std::runtime_error(m_fontError);
    }

    void ResourceManager::initializeSounds()
    {
        if(!m_soundBuffers[SoundType::PlaceStone].loadFromFile("resources/SFX/stonePlace.mp3"))
            throw std::runtime_error(m_soundError);

        if(!m_soundBuffers[SoundType::CaptureGroup].loadFromFile("resources/SFX/stoneCapture.mp3"))
            throw std::runtime_error(m_soundError);
    }

    const sf::Font& ResourceManager::getFont(const FontType fontType) const
    {
        return m_fonts.at(fontType);
    }

    const sf::SoundBuffer& ResourceManager::getSoundBuffer(const SoundType soundType) const
    {
        return m_soundBuffers.at(soundType);
    }
}