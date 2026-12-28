#include "raylib.h"//2D
#include <cmath>//sinf()
#include <string>//std::string, std::to_string()

const int SzerokoscOkna = 1000;
const int WysokoscOkna = 650;
const int LiczbaStacji = 6;
const float CzasJazdy = 3.0f; // 3s nie ma magic numbers GetFrameTime()

struct Stacja { //pusty formularz
    const char* Nazwa; 
    const char* Motyw;
    int X, Y;
    Color Kolor;
    const char* Pytanie;
    const char* Odpowiedzi[4];//4 odpowiedzi na pytania mamy
    int Poprawna; // poprawna odpowiedz 0 1 2 3
    const char* Info;
};
Stacja Stacje[LiczbaStacji] = {
    {"BOOMBAYAH", "Wodospady", 115, 455, {56, 210, 215, 255},
     "W którym roku zadebiutował zespół BLACKPINK?", {"2014", "2016", "1921", "2027"}, 1,
     "Debiut: 8 sierpnia 2016 r. z singlem Square One."},
    {"AS IF IT'S YOUR LAST", "Różowe kolumny", 280, 315, {255, 130, 185, 255},
     "Jak nazywa się oficjalny fandom zespołu BLACKPINK?", {"BLINK", "BLACKROSE", "Jensetters", "Pinkvelvet"}, 0,
     "BLINK to połączenie słów BLACK oraz PINK."},
    {"DDU-DU DDU-DU", "Diamenty", 450, 450, {255, 95, 175, 255},
     "Ile członkiń liczy zespół BLACKPINK?", {"24", "4", "0", "6"}, 1,
     "Zespół tworzą: Jisoo, Jennie, Rose oraz Lisa."},
    {"KILL THIS LOVE", "Czerwone pioruny", 615, 315, {245, 70, 95, 255},
     "Która z członkiń BLACKPINK jest najstarsza?", {"Jennie", "Lisa", "Rosé", "Jisoo"}, 3,
     "Jisoo urodziła się 3 stycznia 1995 r. i jest najstrasza"},
    {"HOW YOU LIKE THAT", "Lodowe góry", 770, 450, {130, 210, 255, 255},
     "Która wytwórnia utworzyła zespół BLACKPINK?", {"BIG HIT", "BLOCKBERRY", "YG Ent.", "HYBE"}, 2,
     "BLACKPINK zadebiutował w YG Entertainment"},
    {"PINK VENOM", "Neonowe miasto", 895, 315, {230, 90, 225, 255},
     "Który album był pierwszym pełnym albumem BLACKPINK?", {"THE ALBUM", "BORN PINK", "SQUARE UP", "RUBY"}, 0,
     "THE ALBUM ukazał się w październiku 2020 r"}
};

//https://raylibtech.itch.io/rguilayout
Rectangle BtnStart = {385, 286, 230, 64};
Rectangle BtnMapa = {20, 16, 120, 38};
Rectangle BtnDalej = {690, 360, 220, 56};
Rectangle BtnAgain = {260, 490, 230, 54};
Rectangle BtnBack = {510, 490, 230, 54};

// zasoby
Font Czcionka = {0};
Texture2D TloStart = {0}, ImgPociag = {0}, ImgOdznaka = {0}, ImgBilet = {0};

void Tekst(const char* Str, float X, float Y, float Rozmiar, Color Kolor) {
    DrawTextEx(Czcionka, Str, {X, Y}, Rozmiar, 1.0f, Kolor);
}

void TekstMid(const char* Str, float SrodekX, float Y, float Rozmiar, Color Kolor) {
    Vector2 Wymiar = MeasureTextEx(Czcionka, Str, Rozmiar, 1.0f);
    Tekst(Str, SrodekX - Wymiar.x / 2.0f, Y, Rozmiar, Kolor);
}

Rectangle PoleOdp(int Idx) {
    float X;
    if (Idx % 2 == 0) { // parzyste: 0 (A) i 2 (C)  lewa kolumna
        X = 90.0f;
    } else { // nieparzyste: 1 (B) i 3 (D)  prawa kolumna
        X = 514.0f; 
    }
    float Y; 
    if (Idx / 2 == 0) { // 0 (A) i 1 (B) górny rząd
        Y = 200.0f;
    } else {
        Y = 272.0f; // 2 (C) i 3 (D) dolny rząd
    }
    return {X, Y, 396.0f, 58.0f};
}

void Przycisk(Rectangle Pole, const char* Txt, float Rozmiar, bool Hover, Color Tlo, Color Ramka) {
    Color KolorTla;
    Color KolorRamki;
    if (Hover) {
        KolorTla = {225, 78, 148, 255}; //rozowy
        KolorRamki = WHITE;
    } else {
        KolorTla = Tlo;
        KolorRamki = Ramka;
    }
    DrawRectangleRec(Pole, KolorTla);
    DrawRectangleLinesEx(Pole, 3, KolorRamki);
    TekstMid(Txt, Pole.x + Pole.width / 2.0f, Pole.y + (Pole.height - Rozmiar) / 2.0f, Rozmiar, WHITE);
}
void RysujTlo(int Idx, int StartX, int Szer, float Czas) {
    if (Szer <= 0) return;
    BeginScissorMode(StartX, 0, Szer, WysokoscOkna);//zeby nie wychodzilo na inne stacje 
    if (Idx == 0) { //wodospad
        DrawRectangleGradientV(StartX, 0, Szer, WysokoscOkna, {28, 72, 92, 255}, {16, 48, 58, 255});
        int WodaX = StartX + Szer / 4, WodaSzer = Szer / 2;
        DrawRectangle(WodaX, 160, WodaSzer, 420, {58, 198, 210, 255});
        for (int Y = 160 + (int)(Czas * 90) % 40; Y < 580; Y += 40)
            DrawRectangle(WodaX + 10, Y, WodaSzer - 20, 12, {220, 250, 255, 160});
        DrawRectangle(StartX, 560, Szer, 100, {36, 152, 172, 255});
    } else if (Idx == 1) { //kolumny
        DrawRectangleGradientV(StartX, 0, Szer, WysokoscOkna, {235, 118, 162, 255}, {118, 42, 92, 255});
        DrawRectangle(StartX, 90, Szer, 22, {248, 212, 228, 255});
        int Ile;
        if (Szer > 400) {
            Ile = 5;
        } else {
            Ile = 2;
        }
        int Gap = Szer / (Ile + 1);
        for (int I = 1; I <= Ile; I++) DrawRectangle(StartX + I * Gap - 16, 112, 32, 470, {246, 212, 228, 255});
        DrawRectangle(StartX, 580, Szer, 80, {150, 78, 118, 255});
    } else if (Idx == 2) { //diamenty
        DrawRectangleGradientV(StartX, 0, Szer, WysokoscOkna, {48, 14, 52, 255}, {118, 28, 78, 255});
        int Ile;
        if (Szer > 400) {
            Ile = 6;
        } else {
            Ile = 2;
        }
        for (int I = 0; I < Ile; I++) {
            Vector2 Punkt = {StartX + (I + 1) * Szer / (float)(Ile + 1), 230 + (I % 3) * 85 + sinf(Czas * 2.5f + I) * 8};
            DrawPoly(Punkt, 4, 24, 0, {255, 105, 185, 220});
            DrawPolyLines(Punkt, 4, 24, 0, WHITE);
        }
    } else if (Idx == 3) { //piorun
        DrawRectangleGradientV(StartX, 0, Szer, WysokoscOkna, {32, 8, 16, 255}, {98, 22, 36, 255});
        for (int X = StartX; X < StartX + Szer; X += 70) DrawRectangle(X, 420 - ((X * 37) % 140), 50, 400, {24, 10, 18, 255});
        float SrodekX = StartX + Szer / 2.0f;
        DrawLineEx({SrodekX - 10, 40}, {SrodekX + 20, 210}, 5, {255, 115, 130, 220});
        DrawLineEx({SrodekX + 20, 210}, {SrodekX - 12, 250}, 5, {255, 115, 130, 220});
        DrawLineEx({SrodekX - 12, 250}, {SrodekX + 16, 410}, 4, {255, 115, 130, 220});
    } else if (Idx == 4) { // lodowe gory
        DrawRectangleGradientV(StartX, 0, Szer, WysokoscOkna, {20, 42, 78, 255}, {78, 138, 188, 255});
        DrawTriangle({(float)(StartX + Szer / 2), 180}, {(float)(StartX - 30), (float)WysokoscOkna}, {(float)(StartX + Szer + 30), (float)WysokoscOkna}, {138, 198, 236, 255});
        int ZakresX;
        if (Szer > 0) {
            ZakresX = Szer;
        } else {
            ZakresX = 1;
        }
        for (int I = 0; I < 18; I++)
            DrawCircle(StartX + ((I * 73) % ZakresX), ((int)(Czas * 40) + I * 67) % WysokoscOkna, 2.5f, WHITE);
    } else { //miasto neon
        DrawRectangleGradientV(StartX, 0, Szer, WysokoscOkna, {18, 8, 34, 255}, {68, 16, 66, 255});
        for (int X = StartX; X < StartX + Szer; X += 56) {
            int WysBloku = 160 + ((X * 53) % 180);
            DrawRectangle(X, WysokoscOkna - WysBloku, 46, WysBloku, {22, 10, 32, 255});
            DrawRectangle(X, WysokoscOkna - WysBloku, 46, 3, {255, 95, 190, 220});
            for (int Y = WysokoscOkna - WysBloku + 18; Y < WysokoscOkna - 40; Y += 24)
                DrawRectangle(X + 12, Y, 8, 8, {255, 110, 195, 190});
        }
    }
    EndScissorMode();
}

void Semafor(int X, int Y, bool Zielone) {
    DrawRectangle(X - 3, Y, 6, 42, GRAY);
    DrawRectangle(X - 10, Y - 30, 20, 32, BLACK);
    DrawRectangleLines(X - 10, Y - 30, 20, 32, WHITE);
    Color GorneSwiatlo;
    Color DolneSwiatlo;
    if (Zielone) {
        GorneSwiatlo = {70, 24, 30, 255};
        DolneSwiatlo = GREEN;
    } else {
        GorneSwiatlo = RED;
        DolneSwiatlo = {24, 68, 42, 255};
    }
    DrawCircle(X, Y - 20, 5.5f, GorneSwiatlo);
    DrawCircle(X, Y - 8, 5.5f, DolneSwiatlo);
}
void Tory(int Y, int Przesuniecie) {
    DrawRectangle(0, Y, SzerokoscOkna, WysokoscOkna - Y, {20, 14, 28, 255});
    for (int X = -Przesuniecie; X < SzerokoscOkna + 40; X += 38) DrawRectangle(X, Y + 12, 10, 30, {68, 46, 52, 255});//Co 38 px rysuje pionową brązową belke
    DrawRectangle(0, Y + 16, SzerokoscOkna, 5, {240, 195, 225, 255});//Dwie jasnoróżowe szyny
    DrawRectangle(0, Y + 34, SzerokoscOkna, 5, {240, 195, 225, 255});
}
void Pociag(float X, float DolY, float Szer) {
    if (ImgPociag.id == 0) return;
    float Wys = Szer * ((float)ImgPociag.height / (float)ImgPociag.width);//(aspect ratio) – ten sam wzór (szerokość *wysokość / szerokość)
    DrawTexturePro(ImgPociag, {0, 0, (float)ImgPociag.width, (float)ImgPociag.height}, {X, DolY - Wys, Szer, Wys}, {0, 0}, 0, WHITE);//iały oznaczaoryginalne kolory
}
//start programu v
int main() {
    InitWindow(SzerokoscOkna, WysokoscOkna, "BLACKPINK RAILWAY - Linia Różowa");
    SetTargetFPS(60);//60 klatek na sekundę
    const char* Znaki = " !\"#$%&'()*+,-./0123456789:;<=>?@ABCDEFGHIJKLMNOPQRSTUVWXYZ[\\]^_`abcdefghijklmnopqrstuvwxyz{|}~ąćęłńóśźżĄĆĘŁŃÓŚŹŻéÉ–—•→";
    int LiczbaZnakow = 0, *Kody = LoadCodepoints(Znaki, &LiczbaZnakow);
    if (FileExists("C:/Windows/Fonts/segoeuib.ttf")) Czcionka = LoadFontEx("C:/Windows/Fonts/segoeuib.ttf", 64, Kody, LiczbaZnakow);
    else if (FileExists("C:/Windows/Fonts/arialbd.ttf")) Czcionka = LoadFontEx("C:/Windows/Fonts/arialbd.ttf", 64, Kody, LiczbaZnakow);
    else Czcionka = GetFontDefault();
    UnloadCodepoints(Kody);
    SetTextureFilter(Czcionka.texture, TEXTURE_FILTER_BILINEAR); //wygładza litery

    if (FileExists("assets/welcome_bg.png")) TloStart = LoadTexture("assets/welcome_bg.png");
    if (FileExists("assets/pink_express_train.png")) ImgPociag = LoadTexture("assets/pink_express_train.png");
    if (FileExists("assets/lightstick_emblem.png")) ImgOdznaka = LoadTexture("assets/lightstick_emblem.png");
    if (FileExists("assets/pink_ticket.png")) ImgBilet = LoadTexture("assets/pink_ticket.png");

    // 0 start 1 mapa 2 pytanie 3 przejazd 4 koniec
    int Ekran = 0, Aktualna = 0, Wybrana = 0, ZStacji = 0, DoStacji = 1, WybranaOdp = -1, Wynik = 0;
    float Timer = 0.0f;
    bool Zaliczone[LiczbaStacji] = {false}, Poprawne[LiczbaStacji] = {false};

    while (!WindowShouldClose()) {//sprawdza czy użytkownik nie kliknął krzyżyka zamknięcia okna
        Vector2 Mysz = GetMousePosition();
        bool Klik = IsMouseButtonPressed(MOUSE_LEFT_BUTTON);

        if (Ekran == 0) {
            if ((Klik && CheckCollisionPointRec(Mysz, BtnStart)) || IsKeyPressed(KEY_ENTER)) Ekran = 1;
        } else if (Ekran == 1) {
            if (Klik) {
                for (int I = 0; I < LiczbaStacji; I++)
                    if ((I == Aktualna || Zaliczone[I]) && CheckCollisionPointCircle(Mysz, {(float)Stacje[I].X, (float)Stacje[I].Y}, 34)) {
                        Wybrana = I;
                        if (Zaliczone[I]) {
                            WybranaOdp = Stacje[I].Poprawna;
                        } else {
                            WybranaOdp = -1;
                        }
                        Ekran = 2;
                    }
            }
            if (IsKeyPressed(KEY_ENTER)) { Wybrana = Aktualna; WybranaOdp = -1; Ekran = 2; }
        } else if (Ekran == 2) {
            if (IsKeyPressed(KEY_BACKSPACE) || (Klik && CheckCollisionPointRec(Mysz, BtnMapa))) Ekran = 1;
            else if (WybranaOdp == -1) {
                int Wybor = -1;
                if (IsKeyPressed(KEY_ONE)) Wybor = 0;
                else if (IsKeyPressed(KEY_TWO)) Wybor = 1;
                else if (IsKeyPressed(KEY_THREE)) Wybor = 2;
                else if (IsKeyPressed(KEY_FOUR)) Wybor = 3;
                else if (Klik) for (int I = 0; I < 4; I++) if (CheckCollisionPointRec(Mysz, PoleOdp(I))) Wybor = I;
                if (Wybor != -1) {
                    WybranaOdp = Wybor; //dodaje punkty
                    if (!Zaliczone[Wybrana]) {//chroni przed podwójnym nabijaniem punktów
                        Zaliczone[Wybrana] = true;
                        Poprawne[Wybrana] = (Wybor == Stacje[Wybrana].Poprawna);
                        if (Poprawne[Wybrana]) Wynik++;
                    }
                }
            } else if ((Klik && CheckCollisionPointRec(Mysz, BtnDalej)) || IsKeyPressed(KEY_ENTER) || IsKeyPressed(KEY_SPACE)) {
                if (Wybrana + 1 < LiczbaStacji) {
                    ZStacji = Wybrana; DoStacji = Wybrana + 1;
                    if (Aktualna < DoStacji) Aktualna = DoStacji;
                    Timer = 0.0f; Ekran = 3;
                } else Ekran = 4;
            }
        } else if (Ekran == 3) {
            Timer += GetFrameTime();
            if (Timer >= CzasJazdy || Klik || IsKeyPressed(KEY_SPACE) || IsKeyPressed(KEY_ENTER)) {
                Wybrana = DoStacji;
                if (Zaliczone[DoStacji]) {
                    WybranaOdp = Stacje[DoStacji].Poprawna;
                } else {
                    WybranaOdp = -1;
                }
                Ekran = 2;
            }
        } else if (Ekran == 4) {
            if ((Klik && CheckCollisionPointRec(Mysz, BtnAgain)) || IsKeyPressed(KEY_R)) {
                Aktualna = 0; Wynik = 0; WybranaOdp = -1;
                for (int I = 0; I < LiczbaStacji; I++) Zaliczone[I] = Poprawne[I] = false;
                Ekran = 1;
            } else if ((Klik && CheckCollisionPointRec(Mysz, BtnBack)) || IsKeyPressed(KEY_BACKSPACE)) Ekran = 1;
        }

        //ekrany
        BeginDrawing();//w raylibie każda klatka ma parę
        ClearBackground(BLACK);//trzeba czyscic
        float Czas = (float)GetTime();//animacje 

        if (Ekran == 0) { //bez obrazka nie wywala sie 
            if (TloStart.id != 0) DrawTexturePro(TloStart, {0, 0, (float)TloStart.width, (float)TloStart.height}, {0, 0, (float)SzerokoscOkna, (float)WysokoscOkna}, {0, 0}, 0, WHITE);
            else DrawRectangleGradientV(0, 0, SzerokoscOkna, WysokoscOkna, {18, 10, 32, 255}, {58, 18, 52, 255});
            DrawRectangle(160, 48, 680, 190, {14, 6, 26, 185});
            DrawRectangleLinesEx({160, 48, 680, 190}, 3, {255, 115, 190, 255});
            TekstMid("BLACKPINK RAILWAY", 500, 74, 52, {255, 130, 198, 255});
            TekstMid("LINIA RÓŻOWA  •  GRA QUIZOWA O KOLEI I BLACKPINK", 500, 146, 19, WHITE);//wyśrodkowuje tekst w poziomie względem X = 500 (połowa z SzerokoscOkna = 1000)
            TekstMid("BLACKPIK IN YOUR AREA", 500, 192, 16, {105, 245, 170, 255});
            Przycisk(BtnStart, "ROZPOCZNIJ", 26, CheckCollisionPointRec(Mysz, BtnStart), {158, 38, 96, 255}, {255, 150, 208, 255});//zwraca true jak nasza myszka jest nad przyciskiem
        } else if (Ekran == 1) { //mapa trasy
            int Granice[LiczbaStacji + 1] = {0, 200, 365, 535, 695, 835, SzerokoscOkna};//6pasów
            for (int I = 0; I < LiczbaStacji; I++) RysujTlo(I, Granice[I], Granice[I + 1] - Granice[I], Czas);
            DrawRectangle(0, 0, SzerokoscOkna, 70, {18, 10, 28, 220});//pasek 
            DrawRectangle(0, 68, SzerokoscOkna, 3, {255, 110, 185, 255});//linia na dole
            Tekst("BLACKPINK RAILWAY", 24, 22, 23, {255, 175, 220, 255});
            Tekst((std::string("Stacja: ") + std::to_string(Aktualna + 1) + "/" + std::to_string(LiczbaStacji) + "   |   Wynik: " + std::to_string(Wynik) + "/" + std::to_string(LiczbaStacji)).c_str(), 690, 24, 20, WHITE);

            for (int I = 0; I < LiczbaStacji - 1; I++) {
                Vector2 A = {(float)Stacje[I].X, (float)Stacje[I].Y}, B = {(float)Stacje[I + 1].X, (float)Stacje[I + 1].Y};
                DrawLineEx(A, B, 14, {65, 50, 62, 255});
                DrawLineEx(A, B, 4, {235, 210, 228, 255});
            }
            for (int I = 0; I < LiczbaStacji; I++) {
                bool Hover = (I == Aktualna || Zaliczone[I]) && CheckCollisionPointCircle(Mysz, {(float)Stacje[I].X, (float)Stacje[I].Y}, 34);
                Semafor(Stacje[I].X + 36, Stacje[I].Y - 30, Zaliczone[I]);//hover true jesli stacja odblokowana kursor na kolku
                Color KolorKola; 
                if (Zaliczone[I]) {
                    if (Poprawne[I]) {
                        KolorKola = {28, 132, 82, 255};//zielony
                    } else {
                        KolorKola = {145, 42, 62, 255};//czerwony
                    }
                } else if (I == Aktualna) {
                    KolorKola = {215, 65, 138, 255};//rozowy
                } else {
                    KolorKola = {58, 40, 62, 255};//czarny
                }
                Color Obwod;
                if (Hover) {
                    Obwod = WHITE;
                } else if (Zaliczone[I]) {
                    Obwod = {95, 240, 165, 255}; //zielonyjasniejszy
                } else {
                    Obwod = Stacje[I].Kolor; //u gory zmienne
                }
                DrawCircle(Stacje[I].X, Stacje[I].Y, 24, Obwod);
                DrawCircle(Stacje[I].X, Stacje[I].Y, 20, KolorKola);
                TekstMid(std::to_string(I + 1).c_str(), (float)Stacje[I].X, (float)(Stacje[I].Y - 12), 22, WHITE);
                int TabY;
                if (I % 2 == 1) {
                    TabY = Stacje[I].Y - 82; //nieparzyste przez semafor 
                } else {
                    TabY = Stacje[I].Y + 34; //pazyste do dolu kola 24 i daje 10 przerwy +34
                }
                int TabX = Stacje[I].X - 70;
                if (TabX < 8) TabX = 8; //odstep programowanie defensywne
                if (TabX + 140 > SzerokoscOkna - 8) TabX = SzerokoscOkna - 148;
                DrawRectangle(TabX, TabY, 140, 40, {24, 14, 34, 240});//fiolet
                DrawRectangleLines(TabX, TabY, 140, 40, Obwod);//ramka
                TekstMid(Stacje[I].Nazwa, (float)(TabX + 70), (float)(TabY + 4), 12, WHITE);
                TekstMid(Stacje[I].Motyw, (float)(TabX + 70), (float)(TabY + 21), 11, Stacje[I].Kolor);
            }
            DrawRectangle(0, WysokoscOkna - 50, SzerokoscOkna, 50, {18, 10, 28, 220});//fiolet 
            TekstMid((std::string("Kliknij podświetloną stację ")
                + std::to_string(Aktualna + 1)
                + " (" + Stacje[Aktualna].Nazwa
                + "), aby odpowiedzieć na pytanie!").c_str(),
                500, WysokoscOkna - 35, 18, WHITE);
        } else if (Ekran == 2) {
            Stacja St = Stacje[Wybrana];
            bool CzyOdp = (WybranaOdp != -1);
            RysujTlo(Wybrana, 0, SzerokoscOkna, Czas);
            DrawRectangle(0, 0, SzerokoscOkna, WysokoscOkna, {14, 8, 22, 100}); //cemna warstwa 
            DrawRectangle(0, 0, SzerokoscOkna, 70, {18, 10, 28, 230});
            DrawRectangle(0, 68, SzerokoscOkna, 3, St.Kolor);
            Przycisk(BtnMapa, "MAPA", 16, CheckCollisionPointRec(Mysz, BtnMapa), {58, 24, 52, 255}, St.Kolor);
            TekstMid((std::to_string(Wybrana + 1) + ". " + St.Nazwa + " — " + St.Motyw).c_str(), 500, 22, 23, WHITE);
            Tekst((std::string("Wynik: ") + std::to_string(Wynik) + "/" + std::to_string(LiczbaStacji)).c_str(), 840, 24, 19, St.Kolor);

            DrawRectangle(66, 94, 868, 252, {20, 11, 30, 230});
            DrawRectangleLinesEx({66, 94, 868, 252}, 3, St.Kolor);
            TekstMid((std::string("PYTANIE ") + std::to_string(Wybrana + 1) + " Z " + std::to_string(LiczbaStacji)).c_str(), 500, 108, 16, St.Kolor);
            TekstMid(St.Pytanie, 500, 138, 26, WHITE);

            const char* Litery[4] = {"A", "B", "C", "D"};
            for (int I = 0; I < 4; I++) {
                Rectangle Pole = PoleOdp(I);//funkcja z kodu na nasz prostakart
                bool Hover = !CzyOdp && CheckCollisionPointRec(Mysz, Pole);
                Color Tlo;
                Color Ramka;
                if (Hover) {
                    Tlo = {138, 44, 96, 255}; //// jaśniejszy róż po najechaniu
                    Ramka = WHITE;
                } else {
                    Tlo = {48, 24, 58, 245}; 
                    Ramka = St.Kolor;
                }
                if (CzyOdp && I == St.Poprawna){ 
                    Tlo = {24, 118, 72, 255}; // zielone tło
                    Ramka = {100, 245, 170, 255}; } // jasnozielona ramka
                else if (CzyOdp && I == WybranaOdp) { 
                    Tlo = {132, 32, 52, 255}; 
                    Ramka = {255, 100, 120, 255}; }
                DrawRectangleRec(Pole, Tlo);
                DrawRectangleLinesEx(Pole, 3, Ramka);
                Tekst(Litery[I], Pole.x + 20, Pole.y + 18, 22, St.Kolor); //W KWADRATACH
                Tekst(St.Odpowiedzi[I], Pole.x + 60, Pole.y + 18, 22, WHITE);
            }
            if (!CzyOdp) TekstMid("Wybierz odpowiedź myszą lub klawiszami 1–4", 500, 376, 18, WHITE);//PRZED ODP
            else {
                bool Ok = (WybranaOdp == St.Poprawna); 
                Color TloInfo;
                Color RamkaInfo;
                const char* NapisInfo;
                if (Ok) { //ODP POPRAWNA
                    TloInfo = {18, 58, 42, 240};
                    RamkaInfo = GREEN;
                    NapisInfo = "DOBRZE! Semafor otwarty.";
                } else { //ODP NIEPOPRAWNA
                    TloInfo = {64, 20, 34, 240};
                    RamkaInfo = RED;
                    NapisInfo = "NIE TYM RAZEM! Jedziemy dalej.";
                }
                DrawRectangle(66, 358, 608, 62, TloInfo);
                DrawRectangleLinesEx({66, 358, 608, 62}, 2, RamkaInfo);
                Tekst(NapisInfo, 84, 366, 18, WHITE);
                Tekst(St.Info, 84, 392, 14, {230, 230, 230, 255});
                const char* NapisDalej;
                if (Wybrana + 1 < LiczbaStacji) {
                    NapisDalej = "JEDŹ DALEJ >";
                } else {
                    NapisDalej = "WYNIK KOŃCOWY >";
                }
                Przycisk(BtnDalej, NapisDalej, 19,
                         CheckCollisionPointRec(Mysz, BtnDalej), {165, 42, 102, 255}, St.Kolor);
            }
            Tory(554, 0);
            Pociag(160, 582, 460);
            Semafor(870, 554, CzyOdp);
        } else if (Ekran == 3) {
            float Postep = Timer / CzasJazdy;
            if (Postep > 1.0f) Postep = 1.0f; //CLAMPING
            int PodzialX = (int)((1.0f - Postep) * SzerokoscOkna); //Gdy Postep = 0.5  PodzialX = 500 (pół ekranu starej, pół nowej)
            RysujTlo(ZStacji, 0, PodzialX, Czas);
            RysujTlo(DoStacji, PodzialX, SzerokoscOkna - PodzialX, Czas);
            DrawRectangle(0, 0, SzerokoscOkna, 114, {16, 10, 28, 230});
            DrawRectangle(0, 112, SzerokoscOkna, 3, {85, 240, 155, 255});
            TekstMid((std::string(Stacje[ZStacji].Nazwa) + "  →  " + Stacje[DoStacji].Nazwa).c_str(), 500, 16, 26, WHITE);
            TekstMid((std::string("Prędkość: ") + std::to_string((int)(sinf(Postep * 3.14159f) * 200.0f)) + " km/h").c_str(), 500, 54, 18, {115, 255, 180, 255});//W połowie (0.5) 200 km/h.
            DrawRectangle(160, 84, 680, 14, {42, 26, 54, 255}); //// ciemne tło paska
            DrawRectangle(160, 84, (int)(680 * Postep), 14, {255, 105, 185, 255}); //wypelnienie
            Tory(514, ((int)(Postep * 1600)) % 38);
            Pociag(-460.0f + (SzerokoscOkna + 480.0f) * Postep, 544, 520);//jedzie liniowo
            DrawRectangle(0, 598, SzerokoscOkna, 52, {14, 8, 24, 240});
            TekstMid("(Spacja lub kliknięcie pomija animację)", 500, 616, 14, LIGHTGRAY);
        } else if (Ekran == 4) {
            RysujTlo(5, 0, SzerokoscOkna, Czas);
            DrawRectangle(0, 0, SzerokoscOkna, WysokoscOkna, {12, 6, 24, 160});
            DrawRectangle(110, 68, 780, 400, {24, 12, 34, 240});
            DrawRectangleLinesEx({110, 68, 780, 400}, 4, {255, 115, 190, 255});
            TekstMid("PODRÓŻ ZAKOŃCZONA!", 500, 92, 34, {255, 160, 215, 255});
            if (ImgBilet.id != 0) DrawTexturePro(ImgBilet, {0, 0, (float)ImgBilet.width, (float)ImgBilet.height}, {150, 174, 190, 92}, {0, 0}, 0, WHITE);//chroni przed błędem, gdyby brakowało pliku PNG
            if (ImgOdznaka.id != 0) DrawTexturePro(ImgOdznaka, {0, 0, (float)ImgOdznaka.width, (float)ImgOdznaka.height}, {710, 160, 118, 118}, {0, 0}, 0, WHITE);
            TekstMid((std::to_string(Wynik) + " / " + std::to_string(LiczbaStacji)).c_str(), 500, 162, 64, WHITE);
            const char* Ranga;
            if (Wynik == LiczbaStacji) {
                Ranga = "prawdziwy Blink";
            } else if (Wynik >= 4) {
                Ranga = "średni Blink";
            } else if (Wynik >= 2) {
                Ranga = "baby Blink";
            } else {
                Ranga = "jescze nie jestes Blinkiem";
            }
            TekstMid(Ranga, 500, 248, 24, {110, 250, 180, 255});//mietowy kolor
            for (int I = 0; I < LiczbaStacji; I++) {
                int X = 158 + I * 116;
                Color TloKarty;
                Color RamkaKarty;
                const char* WynikKarty;
                if (Poprawne[I]) {
                    TloKarty = {22, 100, 66, 255};
                    RamkaKarty = GREEN;
                    WynikKarty = "DOBRZE";
                } else {
                    TloKarty = {112, 30, 50, 255};
                    RamkaKarty = RED;
                    WynikKarty = "BŁĄD";
                }
                DrawRectangle(X, 304, 104, 72, TloKarty);
                DrawRectangleLines(X, 304, 104, 72, RamkaKarty);
                TekstMid((std::string("Stacja ") + std::to_string(I + 1)).c_str(), (float)(X + 52), 314, 14, WHITE);
                TekstMid(WynikKarty, (float)(X + 52), 342, 16, WHITE);
            }
            TekstMid("Dziękujemy za podróż pociągiem BLACKPINK RAILWAY", 500, 412, 16, WHITE);
            Przycisk(BtnAgain, "ZAGRAJ PONOWNIE", 19, CheckCollisionPointRec(Mysz, BtnAgain), {155, 38, 96, 255}, {255, 115, 190, 255});
            Przycisk(BtnBack, "WRÓĆ NA MAPĘ", 19, CheckCollisionPointRec(Mysz, BtnBack), {66, 36, 98, 255}, {165, 125, 220, 255});
        }

        EndDrawing();
    }
    //czyscimy pamiec
    if (TloStart.id != 0) UnloadTexture(TloStart);//obrazki
    if (ImgPociag.id != 0) UnloadTexture(ImgPociag);
    if (ImgOdznaka.id != 0) UnloadTexture(ImgOdznaka);
    if (ImgBilet.id != 0) UnloadTexture(ImgBilet);
    if (Czcionka.texture.id != GetFontDefault().texture.id) UnloadFont(Czcionka);//zwa;lnia czcionki
    CloseWindow();
    return 0;
}
