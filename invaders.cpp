#include <SFML/Graphics.hpp>
#include <array>
#include <string>
#include "invaders.h"

std::array<sf::Texture, 3> Invader::m_texture;
bool Invader::m_teksturyOk = false;


bool Invader::zaladujTekstury() {
    m_teksturyOk = m_texture[0].loadFromFile("invader1.png") &&
                   m_texture[1].loadFromFile("invader2.png") &&
                   m_texture[2].loadFromFile("invader3.png");
    return m_teksturyOk;
}

Invader::Invader(sf::Vector2f startPos, sf::Vector2f rozmiar, int L) {
    m_punktyZycia = L;
    m_jestZniszczony = (L <= 0);
    this->setPosition(startPos);
    this->setSize(rozmiar);
    aktualizujWyglad();
}

void Invader::trafienie() {
    if (m_jestZniszczony) {
        return;
    }
    m_punktyZycia--;
    aktualizujWyglad();
    if (m_punktyZycia <= 0) {
        m_jestZniszczony = true;
    }
}

void Invader::aktualizujWyglad() {
    if (m_punktyZycia < 1 || m_punktyZycia > 3) {
        return;
    }
    if (m_teksturyOk) {
        this->setFillColor(sf::Color::White);
        this->setTexture(&m_texture[m_punktyZycia - 1]);
    }
}

void Invader::draw(sf::RenderTarget &target) const {
    if (!m_jestZniszczony) {
        target.draw(*this);
    }
}
