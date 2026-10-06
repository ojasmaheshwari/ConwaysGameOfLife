#ifndef POSITIONING_H
#define POSITIONING_H

#include <SFML/System.hpp>

class Positioning
{
public:
    Positioning();

    template<class T>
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
};

#endif // POSITIONING_H
