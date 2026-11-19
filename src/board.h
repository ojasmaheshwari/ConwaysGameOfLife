#ifndef BOARD_H
#define BOARD_H

#include "cell.h"
#include <stddef.h>
#include <vector>

#include <SFML/Graphics.hpp>
#include "gameconfig.h"

class Board
{
public:
    Board(const size_t numRows, const size_t numCols);

    size_t getNumRows() const;
    size_t getNumCols() const;

    std::vector<Cell>& operator[](size_t index);
    const std::vector<Cell>& operator[](size_t index) const;

    void draw(sf::RenderWindow &window, const GameConfig &config);

private:
    std::vector<std::vector<Cell>> m_board;
    const size_t m_numRows;
    const size_t m_numCols;
};

#endif // BOARD_H
