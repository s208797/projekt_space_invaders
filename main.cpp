#include <SFML/Graphics.hpp>
#include "dzialko.h"
#include "pocisk.h"

int main() {
    const float WIDTH = 640.f;
    const float HEIGHT = 480.f;
    sf::RenderWindow window(sf::VideoMode({(unsigned)WIDTH, (unsigned)HEIGHT}), "Space Invaders");
    window.setFramerateLimit(60);

    dzialko dz(320.f, 440.f, 40.f, 8.f, 60.f, sf::Color::White);
    pocisk p(dz.getX(), dz.getY() - 48.f, -1.f, 15.f);
    while (window.isOpen()) {
        while (const std::optional event = window.pollEvent()) {
            if (event->is<sf::Event::Closed>()) {
                window.close();
            }
        }

    window.clear(sf::Color(20, 20, 30));
    dz.draw(window);
    p.draw(window);
    window.display();
    
    }
    return 0;

}