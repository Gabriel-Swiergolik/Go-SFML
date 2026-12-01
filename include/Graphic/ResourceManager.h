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
        Test
    };

    enum class FontType
    {
        FiraSans
    };
    
    class ResourceManager
    {
    private:
        std::unordered_map<SoundType, sf::SoundBuffer> m_soundBuffers;
        std::unordered_map<FontType, sf::Font> m_fonts;

        const std::string m_soundError = "Error while loading sound buffer\n";
        const std::string m_fontError = "Error while loading font\n";

        void initializeFonts();
        void initializeSounds();

    public:
        ResourceManager();

        //the must never be a copy of resourceManager
        ResourceManager(const ResourceManager&) = delete;
        ResourceManager& operator=(const ResourceManager&) = delete;

        const sf::SoundBuffer& getSoundBuffer(const SoundType SoundType) const;
        const sf::Font& getFont(const FontType FontType) const;
    };
}