#pragma once

#include <array>
#include "Graphic/GoShapes/Button.h"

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
        std::array<Button,3> m_buttons;
        int m_buttonSelector{0};
        unsigned& m_boardSize;
        sf::RenderWindow& m_window;

    public:
        UIManager(float cellSize, float margin, unsigned& boardSize, sf::RenderWindow& window) : 
            m_buttons{{
                Button{{cellSize * 2, cellSize}, "9x9", 9},
                Button{{cellSize * 2, cellSize}, "13x13", 13},
                Button{{cellSize * 2, cellSize}, "19x19", 19}
            }},
            m_boardSize(boardSize),
            m_window(window)
        {
            sf::Vector2f buttonSize{cellSize * 2, cellSize};

            float yPos = (4 * cellSize) + margin;
            size_t index = 0;
            for(auto& button : m_buttons)
            {
                float xPos = (margin + 3 * index++ * cellSize);
                button.setPosition(sf::Vector2f{xPos, yPos});
            }

            m_buttons[0].select();
        }

        void nextButton(MoveDirection moveDirection)
        {
            //unmark current button -> no green border
            m_buttons[m_buttonSelector].unselect();

            //select next button
            if(moveDirection == MoveDirection::Backward)
                m_buttonSelector = (m_buttonSelector - 1) < 0 ? m_buttons.size() - 1 : m_buttonSelector - 1;
            else
                m_buttonSelector = (m_buttonSelector + 1) % m_buttons.size();

            m_boardSize = m_buttons[m_buttonSelector].getButtonBoardSize();
            
            //mark next button button
            m_buttons[m_buttonSelector].select();
        }

        void drawButtons()
        {
            for(const auto& button : m_buttons)
            {
                m_window.draw(button);
            }
        }
    };
}