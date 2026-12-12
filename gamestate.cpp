#include <iostream>
#include <vector>
#include <SFML/Graphics.hpp>
#include <fstream>
#include <string>
#include "invaders.h"
#include "pocisk.h"
#include "dzialko.h"
#include "gamestate.h"

void GameState::capture(const dzialko& d, const pocisk& p, const std::vector<Invader>& st,
                        int wynik, int zycia, int kierunek) {
    cannonPosition = {d.getX(), d.getY()};
    bulletPosition = {p.getX(), p.getY()};
    bulletActive = p.czyAktywny();
    score = wynik;
    lives = zycia;
    direction = kierunek;

    invaders.clear();
    for (const auto& s : st) {
        if (!s.isDestroyed()) {
            invaders.push_back({s.getPosition().x, s.getPosition().y, s.getHp()});
        }
    }
}

void GameState::print() const {
    std::cout << "dzialko x=" << cannonPosition.x << " dzialko y=" << cannonPosition.y << "\n"
              << "pocisk x=" << bulletPosition.x << " pocisk y=" << bulletPosition.y
              << " aktywny=" << bulletActive << "\n"
              << "wynik: " << score << " zycia: " << lives << "\n";
}

bool GameState::saveToFile(const std::string& filename) const {
    std::ofstream file(filename);
    if (!file.is_open()) {
        return false;
    }

    file << "CANNON " << cannonPosition.x << " " << cannonPosition.y << "\n";
    file << "BULLET " << bulletPosition.x << " " << bulletPosition.y << " " << bulletActive << "\n";
    file << "STATS " << score << " " << lives << " " << direction << "\n";
    file << "INVADERS_COUNT " << invaders.size() << "\n";

    for (const auto& inv : invaders) {
        file << inv.x << " " << inv.y << " " << inv.hp << "\n";
    }

    file.close();
    return true;
}

bool GameState::loadFromFile(const std::string& filename) {
    std::ifstream file(filename);
    if (!file.is_open()) {
        return false;
    }

    std::string label;

    if (!(file >> label >> cannonPosition.x >> cannonPosition.y) || label != "CANNON") {
        return false;
    }

    if (!(file >> label >> bulletPosition.x >> bulletPosition.y >> bulletActive) || label != "BULLET") {
        return false;
    }

    if (!(file >> label >> score >> lives >> direction) || label != "STATS") {
        return false;
    }

    int invadersCount = 0;
    if (!(file >> label >> invadersCount) || label != "INVADERS_COUNT") {
        return false;
    }

    invaders.clear();
    for (int i = 0; i < invadersCount; ++i) {
        float x, y;
        int hp;
        if (!(file >> x >> y >> hp)) {
            return false;
        }
        invaders.push_back({x, y, hp});
    }

    file.close();
    return true;
}

void GameState::apply(dzialko& d, pocisk& p, std::vector<Invader>& st) const {
    d.setPosition(cannonPosition);

    if (bulletActive) {
        p.reset(bulletPosition, {0.f, p.getVy()});
    } else {
        p.dezaktywuj();
    }

    st.clear();
    sf::Vector2f invaderSize(INVADER_W, INVADER_H);

    for (const auto& data : invaders) {
        st.emplace_back(sf::Vector2f(data.x, data.y), invaderSize, data.hp);
    }
}
