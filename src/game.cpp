#include <ctime>
#include <cstdlib>
#include <SFML/Window/VideoMode.hpp>
#include "states/mainmenustate.h"
#include "game.h"

Game::Game(const GameConfig &gameConfig)
:   m_gameConfig(gameConfig),
    m_board{gameConfig.numRows, gameConfig.numCols},
    m_window(
        sf::VideoMode({gameConfig.width, gameConfig.height}),
        gameConfig.title,
        sf::Style::Titlebar | sf::Style::Close
    ),
    m_running(true)
{
    srand(time(0));
    m_currentState = &MainMenuState::getInstance(*this);
}

void Game::takeInput()
{
    while (const std::optional<sf::Event> event = m_window.pollEvent())
    {
        if (event->is<sf::Event::Closed>()) {
            exit();
        }

        m_currentState->handleInput(event);
    }
}

void Game::play()
{
    while (m_running) {
        takeInput();
        update();
        draw();
    }
}

void Game::update()
{
    m_currentState->update();
}

void Game::draw()
{
    m_currentState->draw();
}

void Game::exit()
{
    m_running = false;
    if (m_window.isOpen()) {
        m_window.close();
    }
}

bool Game::isRunning() const
{
    return m_running;
}

void Game::setState(GameState *state)
{
    m_currentState = state;
}

sf::RenderWindow& Game::getWindow()
{
    return m_window;
}

Board& Game::getBoard()
{
    return m_board;
}

const GameConfig& Game::getGameConfig() const
{
    return m_gameConfig;
}