#include <SFML/Graphics.hpp>

#pragma once

namespace Go
{
    class XShape : public sf::Drawable, public sf::Transformable
    {
    private:
        virtual void draw(sf::RenderTarget& target, sf::RenderStates states) const
        {
            states.transform *= getTransform();
            target.draw(bar1, states);
            target.draw(bar2, states);
        }
        sf::RectangleShape bar1;
        sf::RectangleShape bar2;

    public:
        XShape() = default;
        XShape(sf::Vector2f dimensions) :
            bar1(dimensions),
            bar2(dimensions)
        {
            bar1.rotate(45.f);
            bar2.rotate(-45.f);

            bar1.setOrigin(sf::Vector2f(dimensions.x / 2.0f, dimensions.y / 2.0f)); 
            bar2.setOrigin(sf::Vector2f(dimensions.x / 2.0f, dimensions.y / 2.0f)); 

            setColor(sf::Color::Red);
        }

        void setColor(sf::Color color)
        {
            bar1.setFillColor(color);
            bar2.setFillColor(color);
        }
    };
}