# Projekt Informatyka 2026/27

Autor: Maciej Nowak

Laboratorium informatyki 2026/27


# Gra Arkanoid

Opis programu:
Gra typu Arkanoid napisana obiektowo w C++ z wykorzystaniem biblioteki SFML.
Wszystkie pliki (main.cpp, game.cpp, game.h, GameState.h, Menu.h, paletka.h, pilka.h, stone.h, run.bat i arial.ttf) znajdują się w folderze arkanoid.

# Klasy
- `Paletka` – platforma sterowana przez gracza za pomocą strzałek lewo-prawo albo A-D. Zatrzymuje się na krawędzi ekranu.
- `Pilka` – porusza się sama, odbija od ścian, sufitu, paletki i bloków.
- `Stone` – zniszczalny przez piłkę blok, kolor zależy od punktów życia.
- `Game` – logika gry: generowanie planszy 7×6, ruch, kolizje i rysowanie (`update`, `render`).
- `GameState` + `BlockData` – stan gry (paletka, piłka, prędkość, bloki), zapis do pliku i odczyt z pliku.
- `Menu` – menu główne gry.

# Menu
W menu znajduje się opcja rozpoczęcia nowej gry [Nowa gra], powrócenie do stanu gry z poprzedniego zapisu [Wczytaj gre], ekran wyników [Ostatnie wyniki] (na razie pusty, powrót klawiszem ESC) oraz wyjście z gry [Wyjscie].

# Sterowanie
- strzałka w górę / w dół --> wybór opcji w menu
- Enter --> zatwierdzenie opcji
- A / strzałka w lewo --> ruch paletki w lewo
- D / strzałka w prawo --> ruch paletki w prawo
- F5 --> zapis stanu gry
- ESC --> powrót do menu

# Kompilacja
Uruchom `run.bat` (MinGW + SFML 3.1.0, ścieżki ustawione w pliku), potem `sfml-app.exe`.
Obok pliku `.exe` muszą być biblioteki DLL SFML oraz plik `arial.ttf`.