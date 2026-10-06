#ifndef MAINMENUSTATE_H
#define MAINMENUSTATE_H

#include <SFML/Graphics/Text.hpp>

#include "gamestate.h"
#include "../optionchooser.h"

class MainMenuState : public GameState
{
public:

    static MainMenuState& getInstance(Game &game);

    void handleInput(const std::optional<sf::Event> &event) override;
    void update() override;
    void draw() override;

    void handleChoiceSelect();

private:

    MainMenuState(Game &game);

    // Resources
    Game &m_game;
    sf::Text m_title;
    std::array<sf::Text, 3> m_options;
    OptionChooser<3> m_optionChooser;
};

#endif // MAINMENUSTATE_H
