#include "gameconfig.h"
#include <assert.h>

GameConfig& GameConfig::setWidth(const unsigned int widthA)
{
    width = widthA;
    return *this;
}

GameConfig& GameConfig::setHeight(const unsigned int heightA)
{
    height = heightA;
    return *this;
}

GameConfig& GameConfig::setCellSize(const unsigned int cellSizeA)
{
    cellSize = cellSizeA;
    return *this;
}

GameConfig& GameConfig::setTitle(const char *titleA)
{
    title = titleA;
    return *this;
}

GameConfig& GameConfig::setCellColor(const sf::Color &cellColorA)
{
    cellColor = cellColorA;
    return *this;
}

GameConfig& GameConfig::setBackgroundColor(const sf::Color &backgroundColorA)
{
    backgroundColor = backgroundColorA;
    return *this;
}

GameConfig& GameConfig::setSpeed(const float speedA)
{
    assert(speedA >= 0.1 && speedA <= 1);
    speed = speedA;
    return *this;
}

GameConfig& GameConfig::build()
{
    numRows = height / cellSize;
    numCols = width / cellSize;
    return *this;
}