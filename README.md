BLACKPINK RAILWAY - Linia Różowa
hejka! Jestem Ania, fanka BLACKPINK (moja biaska to Jennie). Stworzyłam ten projekt w C++, łącząc Blackpik z tematyką nowoczesnej kolei.

Jak działa projekt

Prosta gra quizowa z animowanym przejazdem pociągu po 6 stacjach inspirowanych piosenkami BLACKPINK:
1. BOOMBAYAH (wodospady)
2. AS IF IT'S YOUR LAST (różowe kolumny)
3. DDU-DU DDU-DU (diamenty)
4. KILL THIS LOVE (czerwone pioruny)
5. HOW YOU LIKE THAT (lodowe góry)
6. PINK VENOM (neonowe miasto)

Ekrany w grze
1. Ekran startowy  tło, tytuł przycisk ROZPOCZNIJ.
2. Mapa trasy 6 stacji połączonych torami Klikasz podświetloną stację lub naciskasz Enter, żeby wejść do pytania.
3. Stacja 1 pytanie z 4 odpowiedziami (A, B, C, D, wybierane myszką albo klawiszami 1-4). 
4. Przejazd pociągu  krótka animacja przejazdu między stacjami z wyświetlaną prędkością (Spacja lub kliknięcie pomija animację).
5. Podsumowanie wynik końcowy ranga bilet odznaka i status wszystkich 6 stacji.

Struktura projektu

1. main.cpp - cały kod gry w C++ (nazewnictwo w stylu PascalCase)
2. assets/ - obrazki wykorzystane w grze (tło startowe, pociąg, odznaka, bilet)

Uwaga: grafiki z folderu assets/ zostały wczytane z pliku za pomocą funkcji LoadTexture.

Wymagania
1. Kompilator C++: g++ (np. MSYS2 / MinGW-w64)
2. Biblioteka graficzna: raylib
3. System Windows (czcionka systemowa segoeuib.ttf lub arialbd.ttf)

Jak uruchomić projekt
1. Otwórz terminal (np. MSYS2 UCRT64 lub terminal w VS Code) i przejdź do folderu projektu:
cd blackpink_railway
2. Skompiluj projekt:
g++ main.cpp -o railway.exe -lraylib -lopengl32 -lgdi32 -lwinmm
3. Uruchom grę:
./railway.exe

Sterowanie
1. Myszka - klikanie przycisków, stacji i odpowiedzi
2. Enter / Spacja - start, przejście dalej, pominięcie animacji przejazdu
3. 1, 2, 3, 4 - szybki wybór odpowiedzi
4. Backspace - powrót na mapę
5. R - zagranie od nowa na ekranie końcowym

Linki

1. rGuiLayout (narzędzie do układania przycisków/interfejsu, link z main.cpp): https://raylibtech.itch.io/rguilayout
https://htmlcolorcodes.com/color-picker/
