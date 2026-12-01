#pragma once

#include "Common.h"
#include <optional>
#include <SFML/Graphics.hpp>
#include <cmath>


//this whole class must go
namespace Go
{
    class GameGeometry
    {
    private:
        float m_cellSize;
        float m_margin;
        int m_boardSize; //Not sure about that
    
    public:
        GameGeometry(float cellSize, float margin, int boardSize);
        GameGeometry() = default;
    
        std::optional<Coordinate> pixelsToCoordinates(const sf::RenderWindow& window, const sf::Vector2i mousePos) const;
        float getCellSize() const;
        float getMargin() const;
        int getBoardSize() const;
    };
}

