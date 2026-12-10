#pragma once

struct Parametry{
    int P;
    int R;
    int N;
    int T;
    int pasazerowie;
};

Parametry wczytaj_parametry(int argc, char* argv[]);