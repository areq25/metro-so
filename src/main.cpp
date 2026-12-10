#include "logger.h"
#include "blad.h"
#include "parametry.h"
#include <cstdio>
#include <unistd.h>

int main(int argc, char* argv[]){
    try{
        Parametry p = wczytaj_parametry(argc, argv);
        printf("[main] P=%d R=%d T=%d pasazerowie=%d\n", p.P, p.R, p.T, p.pasazerowie);
        loguj("main", "parametry poprawne, start symulacji");
    }
    catch(const BladProgramu& e){
        fprintf(stderr, "Blad: %s\n", e.what());
        return 1;
    }
    return 0;
}

