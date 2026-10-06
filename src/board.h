#ifndef BOARD_H
#define BOARD_H

#include "cell.h"
#include <stddef.h>
#include <vector>

class Board
{
public:
    Board(const size_t numRows, const size_t numCols);

private:
    std::vector<std::vector<Cell>> m_board;
    const size_t m_numRows;
    const size_t m_numCols;
};

#endif // BOARD_H
