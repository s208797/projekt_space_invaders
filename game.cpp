#include <SFML/Graphics.hpp>
#include <cstdlib>
#include <iostream>
#include <vector>
#include "game.h"
#include "gamestate.h"


const float WIDTH = 800.0f;
const float HEIGHT = 600.0f;
Game::Game()
    : m_dzialko(400.f, 550.f, 20.f, 8.f, 40.f, sf::Color::Green),
      m_pocisk(0.f, 0.f, -10.f, 4.f, sf::Color::Yellow),
      m_pociskWroga(0.f, 0.f, 5.f, 5.f, sf::Color::Red) {}

void Game::nowaFala() {
    m_flota.stworz();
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
        gs1.capture(m_dzialko, m_pocisk, m_flota.getInvaders(), m_wynik, m_zycia, m_flota.getKierunek());
        gs1.print();
    }


    if (m_flota.liczbaZywych() == 0) {
        nowaFala();
        return;
    }

    m_flota.przesun(WIDTH);
    if (const auto start = m_flota.strzal(m_pociskWroga.czyAktywny())) {
        m_pociskWroga.reset(*start, {0.f, m_pociskWroga.getVy()});
    }

    m_pociskWroga.przesun();
    if (m_pociskWroga.czyAktywny() && m_pociskWroga.getY() - m_pociskWroga.getR() > HEIGHT) {
        m_pociskWroga.dezaktywuj();
    }


    if (m_pocisk.czyAktywny() && m_flota.kolizja(m_pocisk.getBounds(), m_wynik)) {
        m_pocisk.dezaktywuj();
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
    return m_flota.czyDotarlaDo(gornaKrawedz);
}

void Game::render(sf::RenderTarget& target) {
    m_dzialko.draw(target);
    m_pocisk.draw(target);
    m_pociskWroga.draw(target);

    m_flota.draw(target);
}

bool Game::loadGame(const std::string& filename) {
    GameState state;
    if (state.loadFromFile(filename)) {
        std::vector<Invader> invaders;
        state.apply(m_dzialko, m_pocisk, invaders);
        m_flota.ustaw(std::move(invaders), state.getKierunek());
        m_wynik = state.getWynik();
        m_zycia = state.getZycia();
        m_pociskWroga.dezaktywuj();
        return true;
    }
    return false;
}

bool Game::saveGame(const std::string& filename) {
    GameState state;
    state.capture(m_dzialko, m_pocisk, m_flota.getInvaders(), m_wynik, m_zycia, m_flota.getKierunek());
    return state.saveToFile(filename);
}