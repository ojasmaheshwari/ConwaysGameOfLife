#include "board.h"

Board::Board(const size_t numRows, const size_t numCols)
    : m_numRows(numRows), m_numCols(numCols),
    m_board(
        std::vector<std::vector<Cell>>(
            numRows,
            std::vector<Cell>(numCols, Cell())
        )
    )
{}
