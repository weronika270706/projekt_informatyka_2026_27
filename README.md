# Projekt Informatyka II

Autor: Weronika Kocieniewska, Politechnika Gdańska
Laboratorium informatyki 2026/27

Gra Arkanoid w C++ z biblioteką SFML. Celem gry jest odbijanie piłki paletką i zbijanie nią bloków. Gra jest przeznaczona dla jednego gracza i nie ma przeciwników. Bloki mają od 1 do 3 żyć, a ich kolor pokazuje, ile trafień jeszcze zostało. Każde trafienie w blok daje 1 punkt, a punkty nie są odejmowane. Gra kończy się przegraną, gdy piłka spadnie poniżej dolnej krawędzi okna, lub wygraną, gdy wszystkie bloki zostaną zbite. Na koniec gry w konsoli wyświetla się wynik.

Sterowanie:

- A / strzałka w lewo – ruch paletki w lewo
- D / strzałka w prawo – ruch paletki w prawo
- P – pauza
- S – zapis gry do pliku
- ESC – wyjście z gry
- Strzałki góra / dół – wybór opcji w menu
- Enter – zatwierdzenie opcji w menu

Klasy:

- Paletka: ruch paletki i pilnowanie granic okna
- Pilka: ruch piłki i odbicia od ścian i paletki
- Stone: blok, jego życie i kolor
- Game: rozgrywka, kolizje i usuwanie zbitych bloków
- Menu: menu główne i wybór opcji
- GameState: zapis i odczyt stanu gry
- main.cpp: pętla programu i obsługa klawiszy
- game.h: stałe, takie jak rozmiar okna i bloków

Testy:

Plik testy.cpp to osobny program, który sprawdza klasy Stone, Paletka, Pilka i GameState bez uruchamiania gry. W CLion uruchamia się go, wybierając konfigurację Testy zamiast Arkanoid.
