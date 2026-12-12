#include <SFML/Graphics.hpp>
#include <iostream>
#include <vector>
#include "menu.h"


Menu::Menu(float width, float height) {
    if (!font.openFromFile("arial.ttf")) {
        if (!font.openFromFile("C:/Windows/Fonts/arial.ttf")) {
            std::cout << "Blad wczytywania czcionki\n";
            return;
        }
    }

    sf::Text t(font);
    t.setFont(font);
    t.setFillColor(sf::Color::Cyan);
    t.setString("Nowa gra");
    t.setPosition(sf::Vector2f(width / 3, height / (MAX_LICZBA_POZIOMOW + 1) * 1));
    menu.push_back(t);

    t.setFont(font);
    t.setFillColor(sf::Color::White);
    t.setString("Wczytaj gre");
    t.setPosition(sf::Vector2f(width / 3, height / (MAX_LICZBA_POZIOMOW + 1) * 2));
    menu.push_back(t);

    t.setFont(font);
    t.setFillColor(sf::Color::White);
    t.setString("Wyjscie");
    t.setPosition(sf::Vector2f(width / 3, height / (MAX_LICZBA_POZIOMOW + 1) * 3));
    menu.push_back(t);
}

void Menu::draw(sf::RenderWindow& window) {
    for (size_t i = 0; i < menu.size(); i++) {
        window.draw(menu[i]);
    }
}

void Menu::przesunG() {
    if (menu.empty()) {
        return;
    }
    if (selectedItem >= 0 && selectedItem < MAX_LICZBA_POZIOMOW) {
        menu[selectedItem].setFillColor(sf::Color::White);
        menu[selectedItem].setStyle(sf::Text::Regular);
        selectedItem--;
        if (selectedItem < 0)
            selectedItem = MAX_LICZBA_POZIOMOW - 1;
        menu[selectedItem].setFillColor(sf::Color::Cyan);
        menu[selectedItem].setStyle(sf::Text::Bold);
    }
}

void Menu::przesunD() {
    if (menu.empty()) {
        return;
    }
    if (selectedItem >= 0 && selectedItem < MAX_LICZBA_POZIOMOW) {
        menu[selectedItem].setFillColor(sf::Color::White);
        menu[selectedItem].setStyle(sf::Text::Regular);
        selectedItem++;
        if (selectedItem >= MAX_LICZBA_POZIOMOW)
            selectedItem = 0;
        menu[selectedItem].setFillColor(sf::Color::Cyan);
        menu[selectedItem].setStyle(sf::Text::Bold);
    }
}

void myDelay(int opoznienie) {
    sf::Clock zegar;
    sf::Time czas;
    while (1) {
        czas = zegar.getElapsedTime();
        if (czas.asMilliseconds() > opoznienie) {
            zegar.restart();
            break;
        }
    }
}
