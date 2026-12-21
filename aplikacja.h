#pragma once
#include <SFML/Graphics.hpp>
#include <optional>
#include "menu.h"
#include "game.h"

class Aplikacja {
private:
    enum class AppState { Menu, Playing, GameOver, Exiting };

    sf::RenderWindow window;
    sf::Font font;
    sf::Text gameOverText;
    sf::Text scoreText;
    Menu menu;
    Game game;
    AppState currentState = AppState::Menu;

    void obslugaZdarzen();
    void obslugaKlawisza(sf::Keyboard::Scancode klawisz);
    void obslugaMenu(sf::Keyboard::Scancode klawisz);
    void aktualizuj(sf::Time dt);
    void rysuj();

public:
    Aplikacja();
    void run();
};