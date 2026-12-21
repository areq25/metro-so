#include "logger.h"
#include "ipc.h"
#include "blad.h"
#include <cstdio>
#include <unistd.h>

int main(){
    try{
        int msgid = pobierz_kolejke();
        int shmid = pobierz_pamiec();
        int semid = pobierz_semafory();
        StanStacji* stan = podlacz_pamiec(shmid);
        
        char tekst[128];
        loguj("zawiadowca", "zawiadowca zaczyna prace");

        while(true){
            Komunikat k;
            odbierz(msgid, &k, TYP_ZAWIADOWCA);
            if(k.pid == 0){
                break;
            }
            zajmij(semid, SEM_MUTEX);
            stan->pociag_na_peronie = k.numer;
            stan->kierunek = k.kierunek;
            stan->pasazerow = 0;
            stan->rowerow = 0;
            zwolnij(semid, SEM_MUTEX);
            snprintf(tekst, sizeof(tekst), "UWAGA: pociag %d w kierunku %c wjezdza na peron", k.numer, k.kierunek == 0 ? 'A' : 'B');
            loguj("zawiadowca", tekst);
            k.mtype = k.pid;
            wyslij(msgid, &k);
        }
        loguj("zawiadowca", "zawiadowca konczy prace");
        odlacz_pamiec(stan);
    }
    catch(const BladProgramu& e){
        fprintf(stderr, "[zawiadowca] Blad: %s\n", e.what());
        return 1;
    }
    return 0;
}