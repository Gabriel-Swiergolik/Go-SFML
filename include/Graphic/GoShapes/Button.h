#pragma once

#include <SFML/Graphics.hpp>

namespace Go
{
    class Button : public sf::Drawable, public sf::Transformable
    {
    private:
        virtual void draw(sf::RenderTarget& target, sf::RenderStates states) const
        {
            states.transform *= getTransform();
            target.draw(m_frame, states);
            target.draw(m_text, states);

            if(m_isSelected)
                target.draw(m_selectFrame, states);
        }

        bool m_isSelected{false};
        sf::Font m_font;
        sf::Text m_text;
        sf::RectangleShape m_frame;
        sf::RectangleShape m_selectFrame;
        int m_buttonBoardSize;

    public:
        Button() = default;
        Button(sf::Vector2f dimensions, std::string string, int buttonBoardSize, int fontSize = 24) :
            m_frame(dimensions),
            m_selectFrame(dimensions),
            m_buttonBoardSize(buttonBoardSize)
        {
            //m_selectFrame.setOrigin(sf::Vector2f(dimensions.x / 2.0f, dimensions.y / 2.0f)); 
            //m_frame.setOrigin(sf::Vector2f(dimensions.x / 2.0f, dimensions.y / 2.0f)); 

            
            m_frame.setFillColor(sf::Color(0xa17e52FF));
            // m_frame.setOutlineColor(sf::Color::Black);
            // m_frame.setOutlineThickness(0.1f * dimensions.y);

            try
            {
                if(!m_font.loadFromFile("resources/fonts/firaSans.ttf"))
                    throw std::runtime_error(std::string("Unable to load the font inside Button class\n"));
            }
            catch(const std::exception& e)
            {
                std::abort();
            }
            
            m_text.setFont(m_font);
            //maybe font size = dimensions.x / 2 ?
            m_text.setCharacterSize(fontSize);
            m_text.setString(string);
            m_text.setFillColor(sf::Color(255, 253, 249, 255));

            auto textBounds = m_text.getLocalBounds();
            m_text.setOrigin(sf::Vector2f(
                textBounds.left + textBounds.width / 2.0f,
                textBounds.top + textBounds.height / 2.0f
            ));

            sf::Vector2f rectPos = m_frame.getPosition();
            sf::Vector2f rectSize = m_frame.getSize();

            m_text.setPosition(
                rectPos.x + rectSize.x / 2.0f,
                rectPos.y + rectSize.y / 2.0f
            );

            m_selectFrame.setFillColor(sf::Color::Transparent);
            m_selectFrame.setOutlineColor(sf::Color(0xffecccFF));
            m_selectFrame.setOutlineThickness(0.1f * dimensions.y);
        }

        void select()            { m_isSelected = true; }
        void unselect()          { m_isSelected = false; }
        int getButtonBoardSize() { return m_buttonBoardSize; }
    };
}