#include <SFML/Graphics.hpp>
#include "dzialko.h"


dzialko::dzialko(float sx, float sy, float sszerokosc, float svx, float swysokosc, sf::Color skolor) {
    x = sx;
    y = sy;
    szerokosc = sszerokosc;
    vx = svx;
    wysokosc = swysokosc;

    shape.setSize({szerokosc, wysokosc});
    shape.setOrigin({szerokosc / 2.f, wysokosc / 2.f});
    shape.setPosition({x, y});
    shape.setFillColor(skolor);
}

void dzialko::przesunLewo() {
    x = x - vx;
    shape.setPosition({x, y});
}

void dzialko::przesunPrawo() {
    x = x + vx;
    shape.setPosition({x, y});
}

void dzialko::ograniczRuch(float width) {
    if (x - szerokosc / 2.f <= 0.f) {
        x = szerokosc / 2.f;
    }
    if (x + szerokosc / 2.f >= width) {
        x = width - szerokosc / 2.f;
    }
    shape.setPosition({x, y});
}

void dzialko::draw(sf::RenderTarget& target) {
    target.draw(shape);
}
void dzialko::setPosition(const sf::Vector2f& pos) {
    
    x = pos.x;
    y = pos.y;
    shape.setPosition(pos);
}