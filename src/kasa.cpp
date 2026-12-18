#include "logger.h"
#include "ipc.h"
#include "blad.h"
#include <cstdio>
#include <unistd.h>

int main(){
    try{
        int msgid = pobierz_kolejke();
        char tekst[128];
        int sprzedane = 0;
        int vipy = 0;
        loguj("kasa", "otwarcie kasy");

        while(true){
            Komunikat k;
            odbierz(msgid, &k, -TYP_DO_KASY);
            if(k.pid == 0){
                break;
            }
            if(k.mtype == TYP_VIP){
                vipy++;
                snprintf(tekst, sizeof(tekst), "VIP PID %d, bilet na %c (bez kolejki i oplaty)", k.pid, k.kierunek == 0 ? 'A' : 'B');
            }
            else{
                sprzedane++;
                snprintf(tekst, sizeof(tekst), "sprzedano bilet na %c, PID pasazera: %d", k.kierunek == 0 ? 'A' : 'B', k.pid);

            }
            loguj("kasa", tekst);

            k.mtype = k.pid;
            wyslij(msgid, &k);
        }
        snprintf(tekst, sizeof(tekst), "zamkniecie kasy, sprzedano %d biletow, VIP: %d", sprzedane, vipy);
        loguj("kasa", tekst);
    }
    catch(const BladProgramu& e){
        fprintf(stderr, "[kasa] Blad: %s\n", e.what());
        return 1;
    }
    return 0;
}