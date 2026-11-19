#include "configurestate.h"
#include "../game.h"
#include "../resourcemanager.h"
#include "../utils/positioning.h"
#include "playstate.h"

ConfigureState& ConfigureState::getInstance(Game &game)
{
    static ConfigureState singleton(game);
    return singleton;
}

ConfigureState::ConfigureState(Game &game)
    : m_game(game),
    m_title(ResourceManager::getInstance().getTextFont(), "SET INITIAL POSITION", 32),
    m_subtitle(ResourceManager::getInstance().getTextFont(), "Click to change cell state, press ENTER when done", 24)
{
    sf::Vector2f titlePos = {0.0, 0.0};
    Positioning::horizontalCenter(game.getWindow(), m_title.getGlobalBounds().size, titlePos);
    titlePos.y = 20.0f;

    m_title.setPosition(titlePos);
    m_title.setFillColor(sf::Color::Yellow);
    m_title.setStyle(sf::Text::Bold);

    sf::Vector2f subtitlePos = {0.0, 0.0};
    Positioning::horizontalCenter(game.getWindow(), m_subtitle.getGlobalBounds().size, subtitlePos);
    subtitlePos.y = 60.0f;

    m_subtitle.setPosition(subtitlePos);
    m_subtitle.setFillColor(sf::Color::Yellow);
    m_subtitle.setStyle(sf::Text::Bold);
}

void ConfigureState::handleInput(const std::optional<sf::Event> &event)
{
    if (sf::Mouse::isButtonPressed(sf::Mouse::Button::Left)) {
        toggleCell();
    } else if (const auto *key = event->getIf<sf::Event::KeyReleased>()) {
        switch(key->scancode) {
        case sf::Keyboard::Scan::Enter:
            m_game.setState(&PlayState::getInstance(m_game));
            break;
        default:
            break;
        }
    }
}

void ConfigureState::update()
{

}

void ConfigureState::draw()
{
    Board &board = m_game.getBoard();
    const GameConfig &config = m_game.getGameConfig();
    sf::RenderWindow &window = m_game.getWindow();

    window.clear();

    window.draw(m_title);
    window.draw(m_subtitle);
    board.draw(m_game.getWindow(), config);

    window.display();
}

void ConfigureState::toggleCell()
{
    const GameConfig &config = m_game.getGameConfig();
    Board &board = m_game.getBoard();
    sf::Vector2i mousePos = sf::Mouse::getPosition(m_game.getWindow());

    unsigned int cell_i = mousePos.y / config.cellSize;
    unsigned int cell_j = mousePos.x / config.cellSize;

    cell_i = std::min(cell_i, config.numRows - 1);
    cell_j = std::min(cell_j, config.numCols - 1);

    Cell &cell = board[cell_i][cell_j];
    cell.state = (cell.state == Cell::State::ALIVE ? Cell::State::DEAD : Cell::State::ALIVE);
}

