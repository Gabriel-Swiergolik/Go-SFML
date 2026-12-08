#pragma once

#include <array>
#include "Graphic/GoShapes/Button.h"
#include "ResourceManager.h"

namespace Go
{
    enum class MoveDirection
    {
        Forward,
        Backward
    };

    class UIManager
    {
    private:
        sf::RenderWindow& m_window;
        std::array<Button,3> m_menuButtons;
        sf::VertexArray m_linesArray;
        sf::RectangleShape m_menuScreen;
        sf::CircleShape m_stoneShape;
        sf::Text m_titleText;

        sf::RectangleShape m_finalScoreScreen;
        sf::Text m_scoreText;

        const ResourceManager& m_resourceManager;
        int m_buttonSelector{0};
        unsigned& m_boardSize;


    public:
        UIManager(float cellSize, float margin, unsigned& boardSize, sf::RenderWindow& window, const ResourceManager& ResourceManager);
        UIManager(const UIManager&) = delete;
        UIManager& operator=(const UIManager&) = delete;

        void drawMenu();
        void nextMenuButton(MoveDirection moveDirection);
        void drawMenuButtons();
        void drawWinnerScreen();
    };
}