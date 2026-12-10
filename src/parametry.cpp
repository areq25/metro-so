#include "parametry.h"
#include "blad.h"
#include <cerrno>
#include <cstdlib>
#include <string>

static int na_liczbe(const char* tekst, const char* nazwa, int min, int max){
    char* koniec;
    errno = 0;
    long wartosc = strtol(tekst, &koniec, 10);
    
    if(errno != 0 || koniec == tekst || *koniec != '\0'){
        zglos_blad(std::string(nazwa) + " musi byc liczba calkowita");
    }
    if(wartosc < min || wartosc > max){
        zglos_blad(std::string(nazwa) + " musi byc w zakresie " + std::to_string(min) + "-" + std::to_string(max));
    }
    return (int)wartosc;
}

    Parametry wczytaj_parametry(int argc, char* argv[]){
        if(argc!=6){
            zglos_blad("Użycie: ./bin/main P R N T liczba_pasazerow");
        }
        Parametry p;
        p.P = na_liczbe(argv[1],"P", 1,500);
        p.R = na_liczbe(argv[2],"R", 0,p.P);
        p.N = na_liczbe(argv[3],"N", 1,10);
        p.T = na_liczbe(argv[4],"T", 1,60);
        p.pasazerowie = na_liczbe(argv[5],"pasazerowie", 1,1000);
        return p;
    }