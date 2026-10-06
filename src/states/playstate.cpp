#include "playstate.h"

#include "../game.h"

PlayState::PlayState(Game &game)
    :   m_game(game)
{}

PlayState& PlayState::getInstance(Game &game)
{
    static PlayState singleton(game);
    return singleton;
}

void PlayState::handleInput(const std::optional<sf::Event> &event) {}
void PlayState::update() {}

void PlayState::draw()
{
    sf::RenderWindow &window = m_game.getWindow();

    window.clear(sf::Color::Green);

    window.display();
}