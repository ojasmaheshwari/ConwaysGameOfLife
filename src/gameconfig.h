#ifndef GAMECONFIG_H
#define GAMECONFIG_H

#include <SFML/Graphics/Color.hpp>

class GameConfig
{
public:
    GameConfig() = default;

    GameConfig& setWidth(const unsigned int widthA);
    GameConfig& setHeight(const unsigned int heightA);
    GameConfig& setCellSize(const unsigned int cellSizeA);
    GameConfig& setTitle(const char *titleA);
    GameConfig& setCellColor(const sf::Color &cellColorA);
    GameConfig& setBackgroundColor(const sf::Color &backgroundColorA);
    GameConfig& setSpeed(const float speedA);

    GameConfig& build();

    unsigned int width;
    unsigned int height;
    unsigned int cellSize;
    unsigned int numRows;
    unsigned int numCols;
    const char* title;
    sf::Color cellColor;
    sf::Color backgroundColor;
    float speed;
};

#endif // GAMECONFIG_H
