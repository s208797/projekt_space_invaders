# Space Invaders (C++ i SFML 3.1)

Prosta gra zręcznościowa typu Space Invaders napisana w języku C++ z wykorzystaniem biblioteki SFML 3.1.0.

## Funkcjonalności

* Menu: nawigacja strzałkami (Góra / Dół) oraz zatwierdzanie klawiszem Enter (Nowa gra, Wczytaj grę, Wyjście).
* Sterowanie: poruszanie działkiem gracza (strzałki - prawo/lewo) oraz strzelanie pojedynczymi pociskami (spacja).
* Fala Invaderów: siatka 8×4 (32) o zróżnicowanej wytrzymałości (1–3 HP), dynamicznie zmieniająca tekstury po trafieniu i przyspieszająca wraz ze zmniejszaniem się liczby żywych wrogów.
* Ostrzał przeciwnika: losowy przeciwnik co określony czas wystrzeliwuje pocisk w stronę gracza.
* Zapis i odczyt stanu gry (GameState): możliwość zapisu postępu do pliku tekstowego "zapis.txt" i jego późniejszego wczytania z menu.
* Testy jednostkowe ("testy.cpp"): automatyczna weryfikacja klas logicznych w izolacji za pomocą "assert".

## Sterowanie

* `Strzałka w lewo` - Ruch działkiem w lewo 
* `Strzałka w prawo` - Ruch działkiem w prawo 
* `Spacja` - Wystrzelenie pocisku 
* `Z` - Zapis stanu gry do pliku "zapis.txt" 
* `P` - Wypisanie bieżącego stanu gry w konsoli 
* `Esc` - Powrót do menu głównego 

## Struktura projektu
* `main.cpp` - uruchamianie gry.
* `aplikacja.cpp` / `aplikacja.h` – okno `sf::RenderWindow`, obsługa zdarzeń i stanów (`AppState`).
* `game.h` / `game.cpp` – główna logika rozgrywki (`Game`), zarządzanie falą wrogów, kolizjami i punktacją.
* `menu.h` / `menu.cpp` – obsługa menu wyboru (`Menu`).
* `dzialko.h` / `dzialko.cpp` – klasa reprezentująca działko gracza (`dzialko`).
* `pocisk.h` / `pocisk.cpp` – obsługa pocisków gracza i przeciwników (`pocisk`).
* `invaders.h` / `invaders.cpp` – klasa przeciwnika (`Invader`).
* `gamestate.h` / `gamestate.cpp` – serializacja i deserializacja stanu gry do pliku tekstowego (`GameState`, `InvaderData`).
* `testy.cpp` – testy jednostkowe klas `dzialko`, `pocisk`, `Invader` oraz `GameState`.

## Wymagania i zasoby

* Kompilator obsługujący C++.
* Biblioteka SFML 3.1.0 (`graphics`, `window`, `system`).
* Pliki zasobów w katalogu roboczym programu:
  * czcionka `arial.ttf` (lub systemowa `C:/Windows/Fonts/arial.ttf`),
  * tekstury przeciwników: `invader1.png`, `invader2.png`, `invader3.png`.

## Kompilacja i uruchomienie
 * Konieczne jest odpowiednie uruchomienie gry/testów np. (dla pliku tasks.json o analogicznej strukturze):
 * gra - run task - build game, nastepnie w terminalu .\sfml-app.exe
 * testy - run task - build tests, następnie w terminalu .\testy.exe
