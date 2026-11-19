#ifndef POSITIONING_H
#define POSITIONING_H

#include <SFML/System.hpp>
#include <SFML/Window.hpp>
#include <SFML/Graphics.hpp>

class Positioning
{
public:
    Positioning();

    template<typename T>
    static sf::Vector2<T> centerCoords(const sf::Vector2<T> &windowSize,
                                        const sf::Vector2<T> &elementSize,
                                        T xOffset = 0,
                                        T yOffset = 0)
    {
        return {
            windowSize.x / 2 - elementSize.x / 2 + xOffset,
            windowSize.y / 2 - elementSize.y / 2 + yOffset
        };
    }

    static void horizontalCenter(const sf::Window &window,
                                 const sf::Vector2f &elementSize,
                                 sf::Vector2f &coord)
    {
        sf::Vector2f windowSize = static_cast<sf::Vector2f>(window.getSize());
        coord.x = windowSize.x / 2 - elementSize.x / 2;
    }

    static void verticalCenter(const sf::Window &window,
                                 const sf::Vector2f &elementSize,
                                 sf::Vector2f &coord)
    {
        sf::Vector2f windowSize = static_cast<sf::Vector2f>(window.getSize());
        coord.x = windowSize.y / 2 - elementSize.y / 2;
    }
};

#endif // POSITIONING_H
