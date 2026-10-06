#ifndef PLAYSTATE_H
#define PLAYSTATE_H

#include "gamestate.h"

class PlayState : public GameState
{
public:

    static PlayState& getInstance(Game &game);

    void handleInput(const std::optional<sf::Event> &event) override;
    void update() override;
    void draw() override;

private:

    PlayState(Game &game);

    // Resources
    Game &m_game;
};

#endif // PLAYSTATE_H
