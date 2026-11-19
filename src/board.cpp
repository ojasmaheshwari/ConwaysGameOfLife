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

size_t Board::getNumRows() const
{
    return m_numRows;
}

size_t Board::getNumCols() const
{
    return m_numCols;
}

std::vector<Cell>& Board::operator[](size_t index)
{
    return m_board[index];
}

const std::vector<Cell>& Board::operator[](size_t index) const
{
    return m_board[index];
}

void Board::draw(sf::RenderWindow &window, const GameConfig &config)
{
    sf::Color colorGray(179, 169, 168);

    // row lines
    for (int i = 0; i < config.numRows; i++) {
        sf::RectangleShape rect({
            static_cast<float>(config.width),
            1
        });
        rect.setPosition({0, i * config.cellSize * 1.0f});
        rect.setFillColor(colorGray);
        window.draw(rect);
    }
    // column lines
    for (int i = 0; i < config.numCols; i++) {
        sf::RectangleShape rect({
            1,
            static_cast<float>(config.height)
        });
        rect.setPosition({i * config.cellSize * 1.0f, 0});
        rect.setFillColor(colorGray);
        window.draw(rect);
    }

    for (size_t i = 0; i < config.numRows; i++) {
        for (size_t j = 0; j < config.numCols; j++) {
            const Cell &cell = m_board[i][j];
            if (cell.state == Cell::State::ALIVE) {
                sf::RectangleShape rect({config.cellSize * 1.0f, config.cellSize * 1.0f});
                rect.setPosition({j * config.cellSize * 1.0f, i * config.cellSize * 1.0f});
                rect.setFillColor(config.cellColor);

                window.draw(rect);
            }
        }
    }
}