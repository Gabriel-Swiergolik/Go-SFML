#include "Graphic/UIManager.h"

namespace Go
{
        UIManager::UIManager(float cellSize, float margin, unsigned& boardSize, sf::RenderWindow& window, const ResourceManager& ResourceManager) : 
            m_boardSize(boardSize),
            m_window(window),
            m_resourceManager(ResourceManager),
            m_menuButtons{{
                Button{{cellSize * 2, cellSize}, "9x9", 9, ResourceManager.getFont(FontType::FiraSans)},
                Button{{cellSize * 2, cellSize}, "13x13", 13, ResourceManager.getFont(FontType::FiraSans)},
                Button{{cellSize * 2, cellSize}, "19x19", 19, ResourceManager.getFont(FontType::FiraSans)}
            }}
        {
            float yPos = (4 * cellSize) + margin;
            size_t index = 0;
            for(auto& button : m_menuButtons)
            {
                float xPos = (margin + 3 * index++ * cellSize);
                button.setPosition(sf::Vector2f{xPos, yPos});
            }

            m_menuButtons[0].select();
        }

        void UIManager::nextMenuButton(MoveDirection moveDirection)
        {
            //unmark current button -> no green border
            m_menuButtons[m_buttonSelector].unselect();

            //select next button
            if(moveDirection == MoveDirection::Backward)
                m_buttonSelector = (m_buttonSelector - 1) < 0 ? m_menuButtons.size() - 1 : m_buttonSelector - 1;
            else
                m_buttonSelector = (m_buttonSelector + 1) % m_menuButtons.size();

            m_boardSize = m_menuButtons[m_buttonSelector].getButtonBoardSize();
            
            //mark next button button
            m_menuButtons[m_buttonSelector].select();
        }

        void UIManager::drawMenuButtons()
        {
            for(const auto& button : m_menuButtons)
            {
                m_window.draw(button);
            }
        }
}