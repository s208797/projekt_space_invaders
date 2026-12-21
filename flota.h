#pragma once
#include <SFML/Graphics.hpp>
#include <optional>
#include <vector>
#include "invaders.h"

class Flota {
private:
    std::vector<Invader> m_invaders;
    int m_kierunek = 1;
    int m_licznikStrzalu = 0;

public:
    Flota() { stworz(); }

    void stworz();
    void ustaw(std::vector<Invader> invaders, int kierunek);
    void przesun(float szerokoscPola);

    std::optional<sf::Vector2f> strzal(bool pociskWLocie);
    bool kolizja(const sf::FloatRect& pocisk, int& wynik);
    bool czyDotarlaDo(float y) const;
    int liczbaZywych() const;
    void draw(sf::RenderTarget& target) const;

    const std::vector<Invader>& getInvaders() const { return m_invaders; }
    int getKierunek() const { return m_kierunek; }
};