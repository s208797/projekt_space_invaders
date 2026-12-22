# Space Invaders (C++ i SFML 3.1)

Prosta gra zręcznościowa typu Space Invaders napisana w języku C++ z wykorzystaniem biblioteki SFML 3.1.0.

# Zrzuty ekranu z gry

 <img width="399" height="309" alt="menu" src="https://github.com/user-attachments/assets/9daebac2-2382-4ee0-bfa0-159d2b2c0d9c" />  
 
 <img width="394" height="324" alt="gra" src="https://github.com/user-attachments/assets/6ae827db-d68f-4fac-ba30-948549d6cdbe" />   
 
 <img width="398" height="307" alt="gameover" src="https://github.com/user-attachments/assets/5cce8754-07e1-44bc-a9be-d6e79e036663" />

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
* `main.cpp` – punkt wejścia programu: inicjalizacja generatora losowego i uruchomienie `Aplikacja`.
* `aplikacja.h` / `aplikacja.cpp` – okno `sf::RenderWindow`, pętla główna, obsługa zdarzeń i stanów (`AppState`).
* `game.h` / `game.cpp` – logika rozgrywki (`Game`): działko, pociski, kolizje, punktacja i życia.
* `flota.h` / `flota.cpp` – fala przeciwników (`Flota`): tworzenie, ruch, wybór strzelającego i wykrywanie trafień.
* `invaders.h` / `invaders.cpp` – pojedynczy przeciwnik (`Invader`).
* `menu.h` / `menu.cpp` – menu wyboru (`Menu`).
* `dzialko.h` / `dzialko.cpp` – działko gracza (`dzialko`).
* `pocisk.h` / `pocisk.cpp` – pociski gracza i przeciwników (`pocisk`).
* `gamestate.h` / `gamestate.cpp` – zapis i odczyt stanu gry (`GameState`, `InvaderData`).
* `testy.cpp` – testy jednostkowe klas `dzialko`, `pocisk`, `Invader`, `Flota` i `GameState`.
  
## Wymagania i zasoby

* Kompilator obsługujący C++.
* Biblioteka SFML 3.1.0 (`graphics`, `window`, `system`).
* Pliki zasobów w katalogu roboczym programu:
  * czcionka `arial.ttf` (lub systemowa `C:/Windows/Fonts/arial.ttf`),
  * tekstury przeciwników: `invader1.png`, `invader2.png`, `invader3.png`.

## Kompilacja i uruchomienie
Ścieżki do kompilatora i SFML w `tasks.json` należy dostosować do własnego komputera. Plik powinien znajdować się w folderze `.vscode`.

* Gra: Terminal → Run Task → `build-game`, następnie `.\sfml-app.exe`
* Testy: Terminal → Run Task → `build-tests`, następnie `.\testy.exe`
