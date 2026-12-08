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

            sf::Vector2u winSize = m_window.getSize();

            //float yPos = (4 * cellSize) + margin;
            float buttonPosX = 0;
            float buttonPosY = winSize.y - winSize.y / 2.5f;
            size_t index = 1;
            for(auto& button : m_menuButtons)
            {
                // buttonPosX = (margin + 3 * index * cellSize);
                buttonPosX = index * (winSize.x / 4.0f);
                button.setPosition(sf::Vector2f{buttonPosX, buttonPosY});
                index++;
            }

            m_menuButtons[0].select();

            m_menuScreen = sf::RectangleShape({static_cast<float>(winSize.x), static_cast<float>(winSize.y)});
            m_menuScreen.setFillColor(sf::Color(245, 170, 59, 255));
            m_menuScreen.setOrigin(winSize.x / 2.0f, winSize.y / 2.0f);
            m_menuScreen.setPosition(winSize.x / 2.0f, winSize.y / 2.0f);

            m_titleText.setFont(m_resourceManager.getFont(FontType::FiraSans));
            m_titleText.setFillColor({250, 234, 210,255});
            m_titleText.setString("Game of Go");
            m_titleText.setCharacterSize(60);
            auto textBounds = m_titleText.getLocalBounds();
            m_titleText.setOrigin(sf::Vector2f(
                    textBounds.left + textBounds.width / 2.0f,
                    textBounds.top + textBounds.height / 2.0f
            ));
            int titlePosX = winSize.x / 2.0f;
            int titlePosY = winSize.y / 4.0f;
            m_titleText.setPosition(titlePosX, titlePosY);


            m_stoneShape = sf::CircleShape((cellSize / 2), 50);
            m_stoneShape.setOrigin(m_stoneShape.getRadius(), m_stoneShape.getRadius());
            m_stoneShape.setFillColor({250, 234, 210,255});
            m_stoneShape.setPosition({winSize.x / 4.0f, winSize.y - (winSize.y / 4.0f)});
            //{33, 26, 18,255} BLACK
            //{250, 234, 210,255} WHITE

            // m_linesArray = sf::VertexArray(sf::Lines, 4*2);
            // int baseIndex;
            // for(int i = 0; i < m_menuButtons.size(); ++i)
            // {
            //     baseIndex = i * 2;
            //     /* vertical lines */
            //     sf::Vector2f currentButtonPos{m_menuButtons[i].getPosition().x, m_menuButtons[i].getPosition().y};

            //     m_linesArray[baseIndex + 0].position = currentButtonPos;
            //     m_linesArray[baseIndex + 1].position = {currentButtonPos.x, currentButtonPos.y + 2.5f * cellSize };
        
            //     for(int j = 0; j < 2; j++)
            //         m_linesArray[baseIndex + j].color = sf::Color(28, 21, 14,255);
            // }
            // baseIndex++;

            // m_linesArray[6].position = {winSize.x / 4.0f - cellSize, winSize.y - (winSize.y / 4.0f)};
            // m_linesArray[6].color = sf::Color(28, 21, 14,255);
            // m_linesArray[7].position = {winSize.x - (winSize.x / 4.0f) + cellSize, winSize.y - (winSize.y / 4.0f)};
            // m_linesArray[7].color = sf::Color(28, 21, 14,255);

        }

        void UIManager::nextMenuButton(MoveDirection moveDirection)
        {
            //unmark current button -> no green border
            m_menuButtons[m_buttonSelector].unselect();

            //select next button
            if(moveDirection == MoveDirection::Backward)
            {
                m_buttonSelector = (m_buttonSelector - 1) < 0 ? m_menuButtons.size() - 1 : m_buttonSelector - 1;
               // m_stoneShape.move(m_menuButtons[m_buttonSelector].getPosition().x, m_stoneShape.getPosition().y);
            }
            else
            {
                m_buttonSelector = (m_buttonSelector + 1) % m_menuButtons.size();

            }

            m_boardSize = m_menuButtons[m_buttonSelector].getButtonBoardSize();
            
            //mark next button button
            m_menuButtons[m_buttonSelector].select();     

            m_stoneShape.setPosition(m_menuButtons[m_buttonSelector].getPosition().x, m_stoneShape.getPosition().y);
        }

        void UIManager::drawMenuButtons()
        {
            for(const auto& button : m_menuButtons)
            {
                m_window.draw(button);
            }
        }

        void UIManager::drawMenu()
        {
            m_window.draw(m_menuScreen);
            m_window.draw(m_titleText);
            //m_window.draw(m_linesArray);
            m_window.draw(m_stoneShape);
            drawMenuButtons();
        }
}