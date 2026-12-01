#ifndef PLAYSTATE_H
#define PLAYSTATE_H

#include "gamestate.h"

#include <SFML/System/Clock.hpp>

class PlayState : public GameState
{
public:

    static PlayState& getInstance(Game &game);

    void handleInput(const std::optional<sf::Event> &event) override;
    void update() override;
    void draw() override;

    void drawGrids();
    void drawBoard();
    void generate();
    int getAliveNeighbours(size_t i, size_t j) const;

private:

    PlayState(Game &game);

    // Resources
    Game &m_game;
    int m_dxs[8][2] = {{-1, -1}, {-1, 0}, {-1, 1}, {0, -1},
                        {0, 1},   {1, -1}, {1, 0},  {1, 1}};
    sf::Clock m_deltaClock;
};

#endif // PLAYSTATE_H
