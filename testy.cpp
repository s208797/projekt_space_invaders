#include <cassert>
#include <iostream>
#include <vector>
#include "dzialko.h"
#include "pocisk.h"
#include "invaders.h"
#include "gamestate.h"
#include "flota.h"

int main() {
    dzialko d(400.f, 550.f, 40.f, 10.f, 20.f, sf::Color::Green);
    d.przesunLewo();
    assert(d.getX() == 390.f);
    d.przesunPrawo();
    assert(d.getX() == 400.f);

    d.setPosition({5.f, 550.f});
    d.ograniczRuch(800.f);
    assert(d.getX() == 20.f);

    d.setPosition({795.f, 550.f});
    d.ograniczRuch(800.f);
    assert(d.getX() == 780.f); 

 
    pocisk p(100.f, 200.f, -10.f, 4.f, sf::Color::Yellow);
    assert(!p.czyAktywny());
    p.przesun();
    assert(p.getY() == 200.f);

    p.reset({150.f, 300.f}, {0.f, -10.f});
    assert(p.czyAktywny());
    p.przesun();
    assert(p.getY() == 290.f);

    p.dezaktywuj();
    assert(!p.czyAktywny());


    Invader inv({100.f, 100.f}, {INVADER_W, INVADER_H}, 2);
    assert(inv.getHp() == 2);
    assert(!inv.isDestroyed());

    p.reset({110.f, 110.f}, {0.f, -10.f});
    assert(p.getBounds().findIntersection(inv.getGlobalBounds()).has_value());

    inv.trafienie();
    assert(inv.getHp() == 1 && !inv.isDestroyed());
    inv.trafienie();
    assert(inv.getHp() == 0 && inv.isDestroyed());


    std::vector<Invader> wrogowie1;
    wrogowie1.emplace_back(sf::Vector2f(100.f, 50.f), sf::Vector2f(INVADER_W, INVADER_H), 3);
    wrogowie1.emplace_back(sf::Vector2f(160.f, 50.f), sf::Vector2f(INVADER_W, INVADER_H), 1);
    wrogowie1[1].trafienie();

    GameState gsZapis;
    gsZapis.capture(d, p, wrogowie1, 120, 2, -1);
    assert(gsZapis.saveToFile("test_zapis.txt"));

    GameState gsOdczyt;
    assert(gsOdczyt.loadFromFile("test_zapis.txt"));
    assert(gsOdczyt.getWynik() == 120);
    assert(gsOdczyt.getZycia() == 2);
    assert(gsOdczyt.getKierunek() == -1);

    dzialko d2(0.f, 0.f, 40.f, 10.f, 20.f, sf::Color::Green);
    pocisk p2(0.f, 0.f, -10.f, 4.f, sf::Color::Yellow);
    std::vector<Invader> wrogowie2;
    gsOdczyt.apply(d2, p2, wrogowie2);

    assert(d2.getX() == 780.f);
    assert(p2.czyAktywny());
    assert(wrogowie2.size() == 1);
    assert(wrogowie2[0].getHp() == 3);

    Flota flota;
    assert(flota.liczbaZywych() == 32);
    float x0 = flota.getInvaders()[0].getPosition().x;
    flota.przesun(800.f);
    assert(flota.getInvaders()[0].getPosition().x == x0 + 1.f);
    assert(!flota.czyDotarlaDo(500.f));
    int punkty = 0;
    assert(flota.kolizja(flota.getInvaders()[0].getGlobalBounds(), punkty));
    assert(punkty == 0);  // pierwszy rzad ma 3 HP

    std::cout << "Wszystkie testy OK!\n";
    return 0;
}