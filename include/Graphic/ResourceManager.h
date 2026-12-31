#pragma once

#include <SFML/Graphics.hpp>
#include <SFML/Audio.hpp>
#include <unordered_map>

namespace Go
{
    enum class SoundType
    {
        PlaceStone,
        CaptureGroup,
        Pass,
        WhiteWins,
        BlackWins
    };

    enum class FontType
    {
        FiraSans,
        OpenSans
    };

    enum class TextureType
    {
        BlackStone,
        WhiteStone
    };
    
    class ResourceManager
    {
    private:
        std::unordered_map<SoundType, sf::SoundBuffer> m_soundBuffers;
        std::unordered_map<FontType, sf::Font> m_fonts;
        //std::unordered_map<TextureType, sf::Texture> m_textures;

        void initializeFonts();
        void initializeSounds();
        //void initializeTextures();

    public:
        ResourceManager();
        //the must never be a copy of resourceManager
        ResourceManager(const ResourceManager&) = delete;
        ResourceManager& operator=(const ResourceManager&) = delete;

        const sf::SoundBuffer& getSoundBuffer(const SoundType soundType) const;
        const sf::Font& getFont(const FontType fontType) const;
        //const sf::Texture& getTexture(const TextureType textureType) const;
    };
}