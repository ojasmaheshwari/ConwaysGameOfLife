#ifndef GAMESTATE_H
#define GAMESTATE_H

#include <optional>
#include <SFML/Window/Event.hpp>

class Game;

class GameState
{
public:
    GameState();

    virtual void handleInput(const std::optional<sf::Event> &event) = 0;
    virtual void update() = 0;
    virtual void draw() = 0;
};

#endif // GAMESTATE_H
