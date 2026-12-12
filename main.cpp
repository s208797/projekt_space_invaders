#include <SFML/Graphics.hpp>
#include <iostream>
#include <optional>
#include <cstdlib>
#include <ctime>
#include "menu.h"
#include "game.h"
#include "gamestate.h"


enum class AppState {
    Menu,
    Playing,
    Scores,
    Exiting
};

int main() {
    std::srand(static_cast<unsigned>(std::time(nullptr)));

    sf::RenderWindow window(sf::VideoMode({800, 600}), "Space Invaders");
    window.setFramerateLimit(60);

    if (!Invader::zaladujTekstury()) {
        std::cout << "Blad ladowania invaderow.\n";
    }

    Menu menu(static_cast<float>(window.getSize().x), static_cast<float>(window.getSize().y));
    Game game;
    AppState currentState = AppState::Menu;

    sf::Clock deltaClock;

    while (window.isOpen()) {
        sf::Time dt = deltaClock.restart();

        while (const std::optional event = window.pollEvent()) {
            if (event->is<sf::Event::Closed>()) {
                window.close();
            }

            if (const auto* keyPressed = event->getIf<sf::Event::KeyPressed>()) {
                if (currentState == AppState::Menu) {
                    if (keyPressed->scancode == sf::Keyboard::Scancode::Up) {
                        myDelay(250);
                        menu.przesunG();
                    }
                    else if (keyPressed->scancode == sf::Keyboard::Scancode::Down) {
                        myDelay(250);
                        menu.przesunD();
                    }
                    else if (keyPressed->scancode == sf::Keyboard::Scancode::Enter) {
                        int selected = menu.getSelectedItem();

                        if (selected == 0) {
                            std::cout << "Uruchamiam gre..." << std::endl;
                            game = Game();
                            currentState = AppState::Playing;
                        }
                        else if (selected == 1) {
                            if (game.loadGame("zapis.txt")) {
                                currentState = AppState::Playing;
                                std::cout << "Gra wczytana pomyslnie!\n";
                            } else {
                                std::cout << "Brak pliku zapisu!\n";
                            }
                        }
                        else if (selected == 2) {
                            std::cout << "Najlepsze wyniki..." << std::endl;
                            currentState = AppState::Scores;
                        }
                        else if (selected == 3) {
                            std::cout << "Koniec gry..." << std::endl;
                            currentState = AppState::Exiting;
                        }
                    }
                }
                else if (currentState == AppState::Playing) {
                    if (keyPressed->scancode == sf::Keyboard::Scancode::Escape) {
                        currentState = AppState::Menu;
                    }
                    if (keyPressed->scancode == sf::Keyboard::Scancode::Z) {
                        if (game.saveGame("zapis.txt")) {
                            std::cout << "Gra zapisana!\n";
                        } else {
                            std::cout << "Blad zapisu gry!\n";
                        }
                    }
                }
                else if (currentState == AppState::Scores) {
                    if (keyPressed->scancode == sf::Keyboard::Scancode::Escape) {
                        currentState = AppState::Menu;
                    }
                }
            }
        }

        if (currentState == AppState::Playing) {
            game.update(dt);
            if (game.isGameOver()) {
                std::cout << "KONIEC GRY! Wynik: " << game.getWynik() << ". Powrot do menu.\n";
                game = Game();
                currentState = AppState::Menu;
            }
        }
        else if (currentState == AppState::Exiting) {
            window.close();
        }

        window.clear(sf::Color(20, 20, 30));

        if (currentState == AppState::Menu) {
            menu.draw(window);
        }
        else if (currentState == AppState::Playing) {
            game.render(window);
        }

        window.display();
    }

    return 0;
}
