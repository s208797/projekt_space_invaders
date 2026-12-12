#include <SFML/Graphics.hpp>
#include <cmath>
#include <cstdlib>
#include <iostream>
#include <optional>
#include <array>
#include <vector>
#include "game.h"
#include "gamestate.h"

const float WIDTH = 800.0f;
const float HEIGHT = 600.0f;
const int ILOSC_KOLUMN = 8;
const int ILOSC_WIERSZY = 4;

Game::Game()
    : m_dzialko(400.f, 550.f, 20.f, 8.f, 40.f, sf::Color::Green),
      m_pocisk(0.f, 0.f, -10.f, 4.f, sf::Color::Yellow),
      m_pociskWroga(0.f, 0.f, 5.f, 5.f, sf::Color::Red) {

    stworzInvadery();
}

void Game::stworzInvadery() {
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
    m_pocisk.dezaktywuj();
    m_pociskWroga.dezaktywuj();
}

void Game::update(sf::Time dt) {
    (void)dt;

    if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::A) ||
        sf::Keyboard::isKeyPressed(sf::Keyboard::Key::Left)) {
        m_dzialko.przesunLewo();
    }
    if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::D) ||
        sf::Keyboard::isKeyPressed(sf::Keyboard::Key::Right)) {
        m_dzialko.przesunPrawo();
    }
    m_dzialko.ograniczRuch(WIDTH);


    if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::Space) && !m_pocisk.czyAktywny()) {
        m_pocisk.reset({m_dzialko.getX(), m_dzialko.getY() - m_dzialko.getWysokosc() / 2.f},
                       {0.f, m_pocisk.getVy()});
    }

    m_pocisk.przesun();
    if (m_pocisk.czyAktywny() && m_pocisk.getY() + m_pocisk.getR() < 0.f) {
        m_pocisk.dezaktywuj();
    }

    if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::P)) {
        GameState gs1;
        gs1.capture(m_dzialko, m_pocisk, m_invaders, m_wynik, m_zycia, m_kierunek);
        gs1.print();
    }


    int zywe = 0;
    for (const auto& invader : m_invaders) {
        if (!invader.isDestroyed()) {
            zywe++;
        }
    }

    if (zywe == 0) {
        stworzInvadery();
        return;
    }


    float v = m_kierunek * (1.f + (ILOSC_KOLUMN * ILOSC_WIERSZY - zywe) * 0.1f);

    bool uderzylWSciane = false;
    for (const auto& invader : m_invaders) {
        if (invader.isDestroyed()) {
            continue;
        }
        sf::FloatRect b = invader.getGlobalBounds();
        if (b.position.x + v < 0.f || b.position.x + b.size.x + v > WIDTH) {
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


    m_licznikStrzalu++;
    if (m_licznikStrzalu >= 60 && !m_pociskWroga.czyAktywny()) {
        int los = std::rand() % zywe;
        for (const auto& invader : m_invaders) {
            if (invader.isDestroyed()) {
                continue;
            }
            if (los == 0) {
                sf::FloatRect b = invader.getGlobalBounds();
                m_pociskWroga.reset({b.position.x + b.size.x / 2.f, b.position.y + b.size.y},
                                    {0.f, m_pociskWroga.getVy()});
                break;
            }
            los--;
        }
        m_licznikStrzalu = 0;
    }

    m_pociskWroga.przesun();
    if (m_pociskWroga.czyAktywny() && m_pociskWroga.getY() - m_pociskWroga.getR() > HEIGHT) {
        m_pociskWroga.dezaktywuj();
    }


    if (m_pocisk.czyAktywny()) {
        for (auto& invader : m_invaders) {
            if (invader.isDestroyed()) {
                continue;
            }

            if (m_pocisk.getBounds().findIntersection(invader.getGlobalBounds())) {
                invader.trafienie();
                if (invader.isDestroyed()) {
                    m_wynik += 10;
                }
                m_pocisk.dezaktywuj();
                break;
            }
        }
    }
    if (m_pociskWroga.czyAktywny() &&
        m_pociskWroga.getBounds().findIntersection(m_dzialko.getBounds())) {
        m_pociskWroga.dezaktywuj();
        m_zycia--;
        std::cout << "Trafiony! Zycia: " << m_zycia << "\n";
    }
}

bool Game::isGameOver() const {
    if (m_zycia <= 0) {
        return true;
    }

    float gornaKrawedz = m_dzialko.getY() - m_dzialko.getWysokosc() / 2.f;
    for (const auto& invader : m_invaders) {
        if (invader.isDestroyed()) {
            continue;
        }
        sf::FloatRect b = invader.getGlobalBounds();
        if (b.position.y + b.size.y >= gornaKrawedz) {
            return true;
        }
    }
    return false;
}

void Game::render(sf::RenderTarget& target) {
    m_dzialko.draw(target);
    m_pocisk.draw(target);
    m_pociskWroga.draw(target);

    for (const auto& invader : m_invaders) {
        invader.draw(target);
    }
}

bool Game::loadGame(const std::string& filename) {
    GameState state;
    if (state.loadFromFile(filename)) {
        state.apply(m_dzialko, m_pocisk, m_invaders);
        m_wynik = state.getWynik();
        m_zycia = state.getZycia();
        m_kierunek = state.getKierunek();
        m_pociskWroga.dezaktywuj();
        m_licznikStrzalu = 0;
        return true;
    }
    return false;
}

bool Game::saveGame(const std::string& filename) {
    GameState state;
    state.capture(m_dzialko, m_pocisk, m_invaders, m_wynik, m_zycia, m_kierunek);
    return state.saveToFile(filename);
}
