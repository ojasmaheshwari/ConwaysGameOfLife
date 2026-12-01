#include "playstate.h"
#include "../game.h"

#include <SFML/Graphics/RectangleShape.hpp>

#include "imgui.h"
#include "imgui-SFML.h"

PlayState::PlayState(Game &game)
    :   m_game(game)
{
    Board &board = m_game.getBoard();

    bool allDead = true;
    for (int i = 0; i < board.getNumRows(); i++) {
        for (int j = 0; j < board.getNumCols(); j++) {
            if (board[i][j].state == Cell::State::ALIVE) {
                allDead = false;
                break;
            }
        }
    }

    if (allDead) {
        // Example default configuration
        board[20][20].state = Cell::State::ALIVE;
        board[21][21].state = Cell::State::ALIVE;
        board[22][19].state = Cell::State::ALIVE;
        board[22][20].state = Cell::State::ALIVE;
        board[22][21].state = Cell::State::ALIVE;
    }
}

PlayState& PlayState::getInstance(Game &game)
{
    static PlayState singleton(game);
    return singleton;
}

void PlayState::handleInput(const std::optional<sf::Event> &event) {}

void PlayState::update() {
    sf::Time elapsedTime = m_deltaClock.getElapsedTime();
    int delay = (1.5 / m_game.getGameConfig().speed) * 100;
    if (elapsedTime > std::chrono::milliseconds(delay)) {
        generate();
        m_deltaClock.restart();
    }
}

void PlayState::draw()
{
    sf::RenderWindow &window = m_game.getWindow();

    Board& board = m_game.getBoard();
    GameConfig& config = m_game.getGameConfigMutable();
    board.draw(window, config);

    ImGui::Begin("Settings");
    ImGui::SliderFloat("Speed", &config.speed, 0.1, 1.0, "%.1f");
    ImGui::End();
}

int PlayState::getAliveNeighbours(size_t i, size_t j) const
{
    const GameConfig &config = m_game.getGameConfig();
    const Board &board = m_game.getBoard();

    int ans = 0;
    for (const auto dx : m_dxs) {
        size_t new_i = i + dx[0];
        size_t new_j = j + dx[1];

        if (new_i >= 0 and new_i < config.numRows
            && new_j >= 0 && new_j < config.numCols &&
            board[new_i][new_j].state == Cell::State::ALIVE) {
            ans++;
        }
    }
    return ans;
}

void PlayState::generate() {
    const GameConfig &config = m_game.getGameConfig();
    Board &board = m_game.getBoard();

    // decide which cells need change i.e. flipped
    std::vector<std::pair<int, int>> changedCells;
    for (size_t i = 0; i < config.numRows; i++) {
        for (size_t j = 0; j < config.numCols; j++) {
            int aliveNeighbours = getAliveNeighbours(i, j);

            if (aliveNeighbours < 2 or aliveNeighbours > 3) {
                if (board[i][j].state != Cell::State::DEAD)
                    changedCells.push_back({i, j});
            } else {
                if (aliveNeighbours == 3) {
                    if (board[i][j].state != Cell::State::ALIVE)
                        changedCells.push_back({i, j});
                }
            }
        }
    }

    // update the board
    for (const auto &[i, j] : changedCells) {
        if (board[i][j].state == Cell::State::ALIVE)
            board[i][j] = Cell(Cell::State::DEAD);
        else
            board[i][j] = Cell(Cell::State::ALIVE);
    }
}