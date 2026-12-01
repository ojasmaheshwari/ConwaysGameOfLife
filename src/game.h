#ifndef GAME_H
#define GAME_H

#include "board.h"
#include "gameconfig.h"
#include "states/gamestate.h"

#include <SFML/Graphics/RenderWindow.hpp>

class Game
{
public:
    Game(GameConfig &gameConfig);
    ~Game();

    void play();
    void exit();

    void setState(GameState *state);

    // Getters
    sf::RenderWindow& getWindow();
    Board& getBoard();
    const GameConfig& getGameConfig() const;
    GameConfig& getGameConfigMutable();

    bool isRunning() const;

private:
    void takeInput();
    void update();
    void draw();

    Board m_board;
    GameConfig &m_gameConfig;
    sf::Clock m_deltaClock;

    bool m_running;

    GameState *m_currentState;

    // SFML native
    sf::RenderWindow m_window;
};

#endif // GAME_H
