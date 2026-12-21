#include <cstdlib>
#include <utility>
#include "flota.h"

const int ILOSC_KOLUMN = 8;
const int ILOSC_WIERSZY = 4;

void Flota::stworz() {
    m_invaders.clear();
    m_invaders.reserve(ILOSC_KOLUMN * ILOSC_WIERSZY);

    for (int w = 0; w < ILOSC_WIERSZY; w++) {
        int L = (w < 1) ? 3 : (w < 3) ? 2 : 1;

        for (int k = 0; k < ILOSC_KOLUMN; k++) {
            float posX = 100.f + k * (INVADER_W + 20.f);
            float posY = w * (INVADER_H + 10.f) + 50.f;
            m_invaders.emplace_back(sf::Vector2f(posX, posY), sf::Vector2f(INVADER_W, INVADER_H), L);
        }
    }
    m_kierunek = 1;
}

void Flota::ustaw(std::vector<Invader> invaders, int kierunek) {
    m_invaders = std::move(invaders);
    m_kierunek = kierunek;
    m_licznikStrzalu = 0;
}

void Flota::przesun(float szerokoscPola) {
    float v = m_kierunek * (1.f + (ILOSC_KOLUMN * ILOSC_WIERSZY - liczbaZywych()) * 0.1f);

    bool uderzylWSciane = false;
    for (const auto& invader : m_invaders) {
        if (invader.isDestroyed()) {
            continue;
        }
        sf::FloatRect b = invader.getGlobalBounds();
        if (b.position.x + v < 0.f || b.position.x + b.size.x + v > szerokoscPola) {
            uderzylWSciane = true;
        }
    }

    if (uderzylWSciane) {
        m_kierunek = -m_kierunek;
        for (auto& invader : m_invaders) {
            invader.move({0.f, 20.f});
        }
    } else {
        for (auto& invader : m_invaders) {
            invader.move({v, 0.f});
        }
    }
}

std::optional<sf::Vector2f> Flota::strzal(bool pociskWLocie) {
    m_licznikStrzalu++;
    if (m_licznikStrzalu >= 60 && !pociskWLocie) {
        m_licznikStrzalu = 0;
        int los = std::rand() % liczbaZywych();
        for (const auto& invader : m_invaders) {
            if (invader.isDestroyed()) {
                continue;
            }
            if (los == 0) {
                sf::FloatRect b = invader.getGlobalBounds();
                return sf::Vector2f(b.position.x + b.size.x / 2.f, b.position.y + b.size.y);
            }
            los--;
        }
    }
    return std::nullopt;
}

bool Flota::kolizja(const sf::FloatRect& pocisk, int& wynik) {
    for (auto& invader : m_invaders) {
        if (invader.isDestroyed()) {
            continue;
        }

        if (pocisk.findIntersection(invader.getGlobalBounds())) {
            invader.trafienie();
            if (invader.isDestroyed()) {
                wynik += 10;
            }
            return true;
        }
    }
    return false;
}

bool Flota::czyDotarlaDo(float y) const {
    for (const auto& invader : m_invaders) {
        if (invader.isDestroyed()) {
            continue;
        }
        sf::FloatRect b = invader.getGlobalBounds();
        if (b.position.y + b.size.y >= y) {
            return true;
        }
    }
    return false;
}

int Flota::liczbaZywych() const {
    int zywe = 0;
    for (const auto& invader : m_invaders) {
        if (!invader.isDestroyed()) {
            zywe++;
        }
    }
    return zywe;
}

void Flota::draw(sf::RenderTarget& target) const {
    for (const auto& invader : m_invaders) {
        invader.draw(target);
    }
}