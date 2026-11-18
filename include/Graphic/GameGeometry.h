#pragma once

#include "Common.h"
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
    
        Coordinate pixelsToCoordinates(const sf::RenderWindow& window) const;
        //Coordinate pixelsToCoordinates(sf::Vector2i cords) const;
        //Coordinate pixelsToCoordinates(int px, int py) const; 
        float getCellSize() const;
        float getMargin() const;
        float getBoardSize() const;
    };
}

