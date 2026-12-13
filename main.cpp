#include <SFML/Graphics.hpp>
#include <optional>
#include <cstdlib>
#include <ctime>
#include "Menu.h"
#include "Game.h"

enum class GameState { Menu, Playing, Exiting };

int main() {
    std::srand(static_cast<unsigned int>(std::time(nullptr)));

    sf::RenderWindow window(sf::VideoMode({ 640, 480 }), "Asteroids");
    window.setFramerateLimit(60);

    Menu menu(static_cast<float>(window.getSize().x), static_cast<float>(window.getSize().y));
    Game game;
    GameState currentState = GameState::Menu;

    while (window.isOpen()) {
        while (const std::optional event = window.pollEvent()) {
            if (event->is<sf::Event::Closed>()) {
                window.close();
            }

            if (const auto* keyPressed = event->getIf<sf::Event::KeyPressed>()) {
                if (currentState == GameState::Menu) {
                    if (keyPressed->scancode == sf::Keyboard::Scancode::Up) {
                        menu.moveUp();
                    }
                    else if (keyPressed->scancode == sf::Keyboard::Scancode::Down) {
                        menu.moveDown();
                    }
                    else if (keyPressed->scancode == sf::Keyboard::Scancode::Enter) {
                        int wybrane = menu.getSelectedItem();
                        if (wybrane == 0) { // Nowa gra
                            game.reset();
                            currentState = GameState::Playing;
                        }
                        else if (wybrane == 1) { // Wyjście
                            currentState = GameState::Exiting;
                        }
                    }
                }
                else if (currentState == GameState::Playing) {
                    if (keyPressed->scancode == sf::Keyboard::Scancode::Escape) {
                        currentState = GameState::Menu;
                    }
                }
            }
        }

        if (currentState == GameState::Playing) {
            game.update();

            if (game.czyKoniecGry()) {
                currentState = GameState::Menu;
            }
        }
        else if (currentState == GameState::Exiting) {
            window.close();
        }

        window.clear();

        if (currentState == GameState::Menu) {
            menu.draw(window);
        }
        else if (currentState == GameState::Playing) {
            game.render(window);
        }

        window.display();
    }

    return 0;
}