#include <SFML/Graphics.hpp>
#include "pocisk.h"

pocisk::pocisk(float sx, float sy, float svy, float sr, sf::Color skolor) {
    x = sx;
    y = sy;
    if (sr > 0.f && sr < 40.f) {
        r = sr;
    } else {
        r = 10.f;
    }
    vy = svy;
    aktywny = false;
    shape.setRadius(r);
    shape.setOrigin({r, r});
    shape.setPosition({x, y});
    shape.setFillColor(skolor);
}

void pocisk::przesun() {
    if (!aktywny) {
        return;
    }
    y = y + vy;
    shape.setPosition({x, y});
}

void pocisk::draw(sf::RenderTarget& target) {
    if (aktywny) {
        target.draw(shape);
    }
}

void pocisk::reset(const sf::Vector2f& pos, const sf::Vector2f& vel) {
    x = pos.x;
    y = pos.y;
    vy = vel.y;
    aktywny = true;
    shape.setPosition(pos);
}
