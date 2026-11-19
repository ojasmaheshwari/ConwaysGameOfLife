#include "mainmenustate.h"
#include "../game.h"
#include "../resourcemanager.h"
#include "../utils/positioning.h"
#include "playstate.h"
#include "configurestate.h"

#include <SFML/Graphics/Text.hpp>
#include <iostream>

MainMenuState& MainMenuState::getInstance(Game &game)
{
    static MainMenuState singleton(game);
    return singleton;
}

MainMenuState::MainMenuState(Game &game)
    :   m_game(game),
        m_title(ResourceManager::getInstance().getTextFont(), "GAME OF LIFE", 64),
        m_options({
          sf::Text{ResourceManager::getInstance().getTextFont(), "PLAY", 32},
          sf::Text{ResourceManager::getInstance().getTextFont(), "CONFIGURE", 32},
          sf::Text{ResourceManager::getInstance().getTextFont(), "EXIT", 32}
        }),
        m_optionChooser(m_options)
{
    sf::RenderWindow &window = game.getWindow();
    m_title.setPosition(
        Positioning::centerCoords(
            static_cast<sf::Vector2f>(window.getSize()),
            m_title.getGlobalBounds().size,
            0.0f,
            -64.0f
        )
    );

    for (size_t i = 0; i < m_options.size(); i++) {
        static float posX = (window.getSize().x / 2) - (m_options[i].getGlobalBounds().size.x / 2);
        float posY = (window.getSize().y / 2) - (m_options[i].getGlobalBounds().size.y / 2) + ((i + 1) * 32.0f);
        m_options[i].setPosition({posX, posY});
    }
}

void MainMenuState::handleInput(const std::optional<sf::Event> &event)
{
    if (const auto *key = event->getIf<sf::Event::KeyReleased>()) {
        switch(key->scancode) {
        case sf::Keyboard::Scan::Down:
            m_optionChooser.moveNext();
            break;
        case sf::Keyboard::Scan::Up:
            m_optionChooser.movePrev();
            break;
        case sf::Keyboard::Scan::Enter:
            handleChoiceSelect();
            break;
        default:
            break;
        }
    }
}

void MainMenuState::update()
{

}

void MainMenuState::draw()
{
    sf::RenderWindow &window = m_game.getWindow();
    window.clear(sf::Color::Black);

    window.draw(m_title);
    for (const auto &option : m_options) {
        window.draw(option);
    }

    window.display();
}

void MainMenuState::handleChoiceSelect()
{
    const std::string &choice = m_optionChooser.getCurrentChoice();

    if (choice == "PLAY") {
        m_game.setState(&PlayState::getInstance(m_game));
    } else if (choice == "CONFIGURE") {
        m_game.setState(&ConfigureState::getInstance(m_game));
    } else if (choice == "EXIT") {
        m_game.exit();
    } else {
        std::cerr << "[MainMenuState]: Invalid choice selection\n";
    }
}
