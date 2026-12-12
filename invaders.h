#pragma once
#include <SFML/Graphics.hpp>
#include <array>

const float INVADER_W = 40.f;
const float INVADER_H = 28.f;

class Invader : public sf::RectangleShape
{
private:
    int m_punktyZycia;
    bool m_jestZniszczony;
    static std::array<sf::Texture, 3> m_texture;
    static bool m_teksturyOk;

public:
    Invader(sf::Vector2f startPos, sf::Vector2f rozmiar, int L);
    static bool zaladujTekstury();
    void trafienie();
    void aktualizujWyglad();
    bool isDestroyed() const { return m_jestZniszczony; }
    void draw(sf::RenderTarget &target) const;
    int getHp() const { return m_punktyZycia; }
};
