#include "logger.h"
#include "ipc.h"
#include "blad.h"
#include <cstdio>
#include <unistd.h>
#include <cstdlib>

int main(int argc, char* argv[]){
    if (argc < 3) {
        fprintf(stderr, "Uzycie: maszynista numer_pociagu czas_postoju\n");
        return 1;
    }
    int numer = atoi(argv[1]);
    int T = atoi(argv[2]);
    char tekst[128];
    
    try{
        int shmid = pobierz_pamiec();
        int semid = pobierz_semafory();
        StanStacji* stan = podlacz_pamiec(shmid);
        srand(getpid());
        int kierunek = numer % 2;
        
        while(true){
            zajmij(semid, SEM_PERON);
            zajmij(semid, SEM_MUTEX);
            int zamkniety = stan->dworzec_zamkniety;
            if(!zamkniety){
                stan->pociag_na_peronie = numer;
                stan->kierunek = kierunek;
                stan->pasazerow = 0;
                stan->rowerow = 0;
            }
            zwolnij(semid, SEM_MUTEX);

            if(zamkniety){
                zwolnij(semid, SEM_PERON);
                break;
            }
            
            snprintf(tekst, sizeof(tekst), "pociag %d wjechal na peron, kierunek %c", numer, kierunek == 0 ? 'A' : 'B');
            loguj("maszynista", tekst);

            sleep(T);

            zajmij(semid, SEM_MUTEX);
            stan->pociag_na_peronie = -1;
            zwolnij(semid, SEM_MUTEX);

            snprintf(tekst, sizeof(tekst), "pociag %d odjechal w kierunku %c", numer, kierunek == 0 ? 'A' : 'B');
            loguj("maszynista", tekst);
            zwolnij(semid, SEM_PERON);

            int Ti = (kierunek == 0) ? 2 + rand() % 3 : 3 + rand() % 4;
            sleep(Ti);
            kierunek = 1 - kierunek;
            
            snprintf(tekst, sizeof(tekst), "pociag %d wrocil po %d s, teraz kierunek %c", numer, Ti, kierunek == 0 ? 'A' : 'B');
            loguj("maszynista", tekst);
        }
        snprintf(tekst, sizeof(tekst), "pociag %d konczy prace", numer);
        loguj("maszynista", tekst);
        odlacz_pamiec(stan);
    }
    catch(const BladProgramu& e){
        fprintf(stderr, "[maszynista] Blad: %s\n", e.what());
        return 1;
    }
    return 0;
}