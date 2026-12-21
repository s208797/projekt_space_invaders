#include <iostream>
#include <string>
#include "aplikacja.h"

Aplikacja::Aplikacja()
    : window(sf::VideoMode({800, 600}), "Space Invaders"),
      gameOverText(font),
      scoreText(font),
      menu(static_cast<float>(window.getSize().x), static_cast<float>(window.getSize().y)) {
    window.setFramerateLimit(60);

    if (!Invader::zaladujTekstury()) {
        std::cout << "Blad ladowania invaderow.\n";
    }
    game = Game();

    if (!font.openFromFile("arial.ttf") &&
        !font.openFromFile("C:/Windows/Fonts/arial.ttf")) {
        std::cout << "Blad wczytywania czcionki\n";
    }

    gameOverText.setString("GAME OVER");
    gameOverText.setCharacterSize(52);
    gameOverText.setFillColor(sf::Color::Red);
    gameOverText.setStyle(sf::Text::Bold);
    gameOverText.setPosition({235.f, 190.f});

    scoreText.setCharacterSize(30);
    scoreText.setFillColor(sf::Color::White);
    scoreText.setPosition({285.f, 275.f});
}

void Aplikacja::run() {
    sf::Clock deltaClock;

    while (window.isOpen()) {
        sf::Time dt = deltaClock.restart();
        obslugaZdarzen();
        aktualizuj(dt);
        rysuj();
    }
}

void Aplikacja::obslugaZdarzen() {
    while (const std::optional event = window.pollEvent()) {
        if (event->is<sf::Event::Closed>()) {
            window.close();
        }
        if (const auto* keyPressed = event->getIf<sf::Event::KeyPressed>()) {
            obslugaKlawisza(keyPressed->scancode);
        }
    }
}

void Aplikacja::obslugaKlawisza(sf::Keyboard::Scancode klawisz) {
    if (currentState == AppState::Menu) {
        obslugaMenu(klawisz);
    } else if (currentState == AppState::Playing) {
        if (klawisz == sf::Keyboard::Scancode::Escape) {
            currentState = AppState::Menu;
        } else if (klawisz == sf::Keyboard::Scancode::Z) {
            std::cout << (game.saveGame("zapis.txt") ? "Gra zapisana!\n" : "Blad zapisu gry!\n");
        }
    } else if (klawisz == sf::Keyboard::Scancode::Escape) {
        game = Game();
        currentState = AppState::Menu;
    }
}

void Aplikacja::obslugaMenu(sf::Keyboard::Scancode klawisz) {
    if (klawisz == sf::Keyboard::Scancode::Up) {
        myDelay(250);
        menu.przesunG();
    } else if (klawisz == sf::Keyboard::Scancode::Down) {
        myDelay(250);
        menu.przesunD();
    } else if (klawisz == sf::Keyboard::Scancode::Enter) {
        int selected = menu.getSelectedItem();

        if (selected == 0) {
            std::cout << "Uruchamiam gre..." << std::endl;
            game = Game();
            currentState = AppState::Playing;
        } else if (selected == 1) {
            if (game.loadGame("zapis.txt")) {
                currentState = AppState::Playing;
                std::cout << "Gra wczytana pomyslnie!\n";
            } else {
                std::cout << "Brak pliku zapisu!\n";
            }
        } else if (selected == 2) {
            std::cout << "Koniec gry..." << std::endl;
            currentState = AppState::Exiting;
        }
    }
}

void Aplikacja::aktualizuj(sf::Time dt) {
    if (currentState == AppState::Exiting) {
        window.close();
    }
    if (currentState != AppState::Playing) {
        return;
    }

    game.update(dt);
    if (game.isGameOver()) {
        std::cout << "KONIEC GRY! Wynik: " << game.getWynik() << ".\n";
        scoreText.setString("Twoj wynik: " + std::to_string(game.getWynik()));
        currentState = AppState::GameOver;
    }
}

void Aplikacja::rysuj() {
    window.clear(sf::Color(20, 20, 30));

    if (currentState == AppState::Menu) {
        menu.draw(window);
    } else if (currentState == AppState::Playing) {
        game.render(window);
    } else if (currentState == AppState::GameOver) {
        window.draw(gameOverText);
        window.draw(scoreText);
    }

    window.display();
}