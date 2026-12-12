#pragma once
#include <iostream>
#include <vector>
#include <SFML/Graphics.hpp>
#include <fstream>
#include <string>
#include "invaders.h"
#include "pocisk.h"
#include "dzialko.h"

struct InvaderData {
    float x, y;
    int hp;
};

class GameState {
private:
    sf::Vector2f cannonPosition;
    sf::Vector2f bulletPosition;
    bool bulletActive = false;
    int score = 0;
    int lives = 3;
    int direction = 1;
    std::vector<InvaderData> invaders;

public:
    void capture(const dzialko& d, const pocisk& p, const std::vector<Invader>& st,
                 int wynik, int zycia, int kierunek);
    void print() const;
    bool saveToFile(const std::string& filename) const;
    bool loadFromFile(const std::string& filename);
    void apply(dzialko& d, pocisk& p, std::vector<Invader>& st) const;

    int getWynik() const { return score; }
    int getZycia() const { return lives; }
    int getKierunek() const { return direction; }
};
