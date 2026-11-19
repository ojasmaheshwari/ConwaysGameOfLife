#ifndef CONFIGURESTATE_H
#define CONFIGURESTATE_H

#include "gamestate.h"
#include <SFML/Graphics.hpp>

class ConfigureState : public GameState
{
public:

    static ConfigureState& getInstance(Game &game);

    void handleInput(const std::optional<sf::Event> &event) override;
    void update() override;
    void draw() override;

private:
    ConfigureState(Game &game);

    void toggleCell();

    // Resources
    Game &m_game;
    sf::Text m_title;
    sf::Text m_subtitle;
};

#endif // CONFIGURESTATE_H
