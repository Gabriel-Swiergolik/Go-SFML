#pragma once

#include "Graphic/GameGeometry.h"
#include "Logic/Core/Board.h"
#include <SFML/Graphics.hpp>
#include "Graphic/GoShapes/XShape.h"
#include "Graphic/ResourceManager.h"



namespace Go
{
    class BoardPainter
    {
    private:
        sf::RenderWindow& m_window;
        const ResourceManager& m_resourceManager;
        const Board& m_board;
        const GameGeometry& m_gameGeometry;
    
        sf::VertexArray m_linesArray;
        sf::CircleShape m_hoshiShape;
        std::vector<sf::Vector2f> m_hoshiPositions;
        sf::CircleShape m_stoneShape;
        sf::RectangleShape m_boardShape;
        Go::XShape m_xShape;

        sf::RectangleShape m_scoreBox;
        sf::Text m_whiteCapturedTitle;
        sf::Text m_blackCapturedTitle;
        sf::Text m_scoreText;

        std::array<sf::Text,MAX_PLAYABLE_SIZE> m_fieldLetters;
        std::array<sf::Text,MAX_PLAYABLE_SIZE> m_fieldNumbers;
    


        void drawLines();
        void drawHoshi(); 
    
    public:
        BoardPainter(sf::RenderWindow& window, const Board& board, const GameGeometry& gameGeometry, const ResourceManager& resourceManager);
        BoardPainter() = default;
    
        void shiftFieldMarkings();
        void drawStoneHighlight(Stone currentPlayer, const sf::Vector2i mousePos);
        void drawStone(int index);
        void drawFieldMarkings();
        void markDeadStones(const std::vector<int>& deadStones);
        void drawBoard();
        void drawScore();
        void drawFinalScore();
        
    };
}
