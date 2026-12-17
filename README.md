# Projekt Informatyka 2026/27

Autor: Maciej Nowak

Laboratorium informatyki 2026/27


# gra Arkanoid

Opis programu:
Gra typu Arkanoid napisana obiektowo w C++ z wykorzystaniem biblioteki SFML.
Wszystkie pliki (game.cpp, game.h, GameState.h, main.cpp, paletka.h, pilka.h, stone.h i run.bat) znajdują się w folderze arkanoid.

# Klasy
- `Paletka` – platforma sterowana przez gracza za pomocą strzałek lewo-prawo albo A-D. Zatrzymuje się po zderzeniu z ekranem.
- `Pilka` – porusza się sama, odbija od ścian, sufitu i paletki.
- `Stone` – zniszczalny przez piłkę blok, kolor zależy od punktów życia
- `Game` – okno, pętla gry, generowanie planszy 7×6, kolizje i rysowanie (`processEvents`, `update`, `render`).
- `GameState` + `BlockData` – zapis stanu gry (paletka, piłka, prędkość, bloki) i zapis do pliku.

# Sterowanie

A / strzłka w lewo  --> ruch paletki w lewo
D / strzałka w prawo --> ruck paletki w prawo
F5 --> zapis stanu gry

# Kompilacja
Uruchom `run.bat` (MinGW + SFML 3.1.0, ścieżki ustawione w pliku), potem `sfml-app.exe`.
Obok pliku `.exe` muszą być biblioteki DLL SFML.

