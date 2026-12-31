#include "Graphic/GameGeometry.h"


namespace Go
{
    GameGeometry::GameGeometry(float cellSize, float margin, int boardSize) :
        m_cellSize(cellSize), 
        m_margin(margin),
        m_boardSize(boardSize) {}
    

    // Coordinate GameGeometry::pixelsToCoordinates(const sf::RenderWindow& window) const
    // {
    //     sf::Vector2i pixelCords = sf::Mouse::getPosition(window);
    //     sf::Vector2f worldPos = window.mapPixelToCoords(pixelCords);

    //     int x = std::round((static_cast<float>(pixelCords.x) - m_margin) / m_cellSize);
    //     int y = std::round((static_cast<float>(pixelCords.y) - m_margin) / m_cellSize);
    
    //     x = std::clamp(x, 0, m_boardSize - 1);
    //     y = std::clamp(y, 0, m_boardSize - 1);
    
    //     return {x, y};
    // }
    std::optional<Coordinate> GameGeometry::pixelsToCoordinates(const sf::RenderWindow& window, const sf::Vector2i mousePos) const
    {
        //gets passed
        //sf::Vector2i pixelCords = sf::Mouse::getPosition(window);
        sf::Vector2u windowSize = window.getSize();

        if(mousePos.x < 0 + m_margin - 0.5 * m_cellSize || mousePos.y < 0 + m_margin - 0.5 * m_cellSize 
        || mousePos.x >= windowSize.x - m_margin + 0.5 * m_cellSize || mousePos.y >= windowSize.y - (m_margin/2.f) - m_margin + 0.5 * m_cellSize)
            return std::nullopt;

        sf::Vector2f worldPos = window.mapPixelToCoords(mousePos);

        uint8_t x = static_cast<uint8_t>(std::round(((worldPos.x) - m_margin) / m_cellSize));
        uint8_t y = static_cast<uint8_t>(std::round(((worldPos.y) - m_margin) / m_cellSize));
    
        // x = std::clamp(x, 0u, m_boardSize - 1);
        // y = std::clamp(y, 0u, m_boardSize - 1);
    
        // if(x == 1)
        //     return {};
        return Coordinate{x, y};
    }

    float GameGeometry::getCellSize() const
    {
        return m_cellSize;
    }
    
    float GameGeometry::getMargin() const
    {
        return m_margin;
    }
    
    int GameGeometry::getBoardSize() const
    {
        return m_boardSize;
    }
}    
