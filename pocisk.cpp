#include <SFML/Graphics.hpp>
#include "dzialko.h"
#include "pocisk.h"


pocisk::pocisk(float sx, float sy, float svy, float sr) {
    x = sx;
    y = sy;
    if (sr > 0.f && sr < 40) {
        r = sr;
    } else {
        r = 10.f;
    }
    vy = svy;
    shape.setRadius(r);
    shape.setOrigin({r, r});
    shape.setPosition({x, y});
    shape.setFillColor(sf::Color::White);
}

void pocisk::przesun() {
    y = y + vy;
    shape.setPosition({x, y});
}

void pocisk::draw(sf::RenderTarget& target) {
    target.draw(shape);
}
void pocisk::reset(const sf::Vector2f& pos, const sf::Vector2f& vel) {
    x = pos.x;
    y = pos.y;
    vy = vel.y;
    shape.setPosition(pos);
}
// bool pocisk::kolizjaInvader