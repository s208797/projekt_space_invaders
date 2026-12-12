#pragma once
#include <SFML/Graphics.hpp>
#include <vector>
#include "invaders.h"
#include "pocisk.h"
#include "dzialko.h"
#include "gamestate.h"

class Game {
private:
    dzialko m_dzialko;
    pocisk m_pocisk;
    pocisk m_pociskWroga;
    std::vector<Invader> m_invaders;

    int m_kierunek = 1;
    int m_wynik = 0;
    int m_zycia = 3;
    int m_licznikStrzalu = 0;

    void stworzInvadery();

public:
    Game();
    void update(sf::Time dt);
    void render(sf::RenderTarget& target);
    bool isGameOver() const;
    int getWynik() const { return m_wynik; }
    bool saveGame(const std::string& filename);
    bool loadGame(const std::string& filename);
};
