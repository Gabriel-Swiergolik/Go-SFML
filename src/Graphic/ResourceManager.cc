#include "Graphic/ResourceManager.h"
#include <format>

namespace Go
{
    ResourceManager::ResourceManager()
    {
        initializeFonts();
        initializeSounds();
        //initializeTextures();
    }

    void ResourceManager::initializeFonts()
    {
        const std::string m_fontError = "Error while loading font\n";

        if(!m_fonts[FontType::FiraSans].loadFromFile("resources/fonts/firaSans.ttf"))
            throw std::runtime_error(m_fontError);
        if(!m_fonts[FontType::OpenSans].loadFromFile("resources/fonts/openSans.ttf"))
            throw std::runtime_error(m_fontError);
    }

    void ResourceManager::initializeSounds()
    {
        const std::string m_soundError = "Error while loading sound buffer\n";

        if(!m_soundBuffers[SoundType::PlaceStone].loadFromFile("resources/SFX/stonePlace.mp3"))
            throw std::runtime_error(m_soundError);

        if(!m_soundBuffers[SoundType::CaptureGroup].loadFromFile("resources/SFX/stoneCapture.mp3"))
            throw std::runtime_error(m_soundError);

        //miku
        // if(!m_soundBuffers[SoundType::Pass].loadFromFile("resources/SFX/pass.mp3"))
        //     throw std::runtime_error(m_soundError);
        
        // if(!m_soundBuffers[SoundType::BlackWins].loadFromFile("resources/SFX/blackWins.mp3"))
        //     throw std::runtime_error(m_soundError);
        
        // if(!m_soundBuffers[SoundType::WhiteWins].loadFromFile("resources/SFX/whiteWins.mp3"))
        //     throw std::runtime_error(m_soundError);

        //neutral
        if(!m_soundBuffers[SoundType::Pass].loadFromFile("resources/SFX/neutr_pass.mp3"))
            throw std::runtime_error(m_soundError);
        
        if(!m_soundBuffers[SoundType::BlackWins].loadFromFile("resources/SFX/neutr_blackWins.mp3"))
            throw std::runtime_error(m_soundError);
        
        if(!m_soundBuffers[SoundType::WhiteWins].loadFromFile("resources/SFX/neutr_whiteWins.mp3"))
            throw std::runtime_error(m_soundError);
    }

    // void ResourceManager::initializeTextures()
    // {
    //     const std::string m_textureError = "Error while loading texture\n";

    //     if(!m_textures[TextureType::BlackStone].loadFromFile("resources/textures/blackStone.png"))
    //         throw std::runtime_error(m_textureError);
    //     if(!m_textures[TextureType::WhiteStone].loadFromFile("resources/textures/whiteStone.png"))
    //         throw std::runtime_error(m_textureError);
    // }

    const sf::Font& ResourceManager::getFont(const FontType fontType) const
    {
        return m_fonts.at(fontType);
    }

    const sf::SoundBuffer& ResourceManager::getSoundBuffer(const SoundType soundType) const
    {
        return m_soundBuffers.at(soundType);
    }

    // const sf::Texture& ResourceManager::getTexture(const TextureType textureType) const
    // {
    //     return m_textures.at(textureType);
    // }
}