#include <SFML/Graphics.hpp>
#include <SFML/Window.hpp>
#include <cassert>
#include "game.h"

int main() {
    GameConfig gameConfig = GameConfig()
                            .setTitle("Conway's Game of Life")
                            .setWidth(1200)
                            .setHeight(700)
                            .setBackgroundColor(sf::Color::Black)
                            .setCellSize(20)
                            .setCellColor(sf::Color::White)
                            .setSpeed(0.5)
                            .build();
    Game game(gameConfig);

    game.play();
}
