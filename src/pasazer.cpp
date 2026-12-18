#include "logger.h"
#include "ipc.h"
#include "blad.h"
#include <cstdio>
#include <unistd.h>
#include <cstdlib>

int main(){
    try{
        srand(getpid());
        int kierunek = rand() % 2;
        int wiek = 1 + rand() % 90;
        int rower = 0;
        if(rand() % 10 == 0){
            rower = 1;
        }
        int vip = 0;
        if(rand() % 1000 < PROMIL_VIP){
            vip = 1;
        }

        int msgid = pobierz_kolejke();
        Komunikat k;
        k.mtype = vip == 1 ? TYP_VIP : TYP_DO_KASY;
        k.pid = getpid();     
        k.kierunek = kierunek;
        wyslij(msgid, &k);

        odbierz(msgid, &k, getpid());
    
        char tekst[128];
        snprintf(tekst, sizeof(tekst), "kupilem bilet na %c, wiek %d, rower: %s, vip: %s", k.kierunek == 0 ? 'A' : 'B', wiek, rower == 1 ? "tak" : "nie", vip == 1 ? "tak" : "nie");
        loguj("pasazer", tekst);
    }
    catch(const BladProgramu& e){
        fprintf(stderr, "[pasazer] Blad: %s\n", e.what());
        return 1;
    }
    return 0;

}