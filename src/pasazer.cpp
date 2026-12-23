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

        int shmid = pobierz_pamiec();
        int semid = pobierz_semafory();
        StanStacji* stan = podlacz_pamiec(shmid);
        int sem_miejsca = (k.kierunek == 0) ? SEM_MIEJSCA_A : SEM_MIEJSCA_B;

        while(true){
            zajmij(semid, sem_miejsca);

            zajmij(semid, SEM_MUTEX);
            int drzwi;
            if(rower == 1){
                drzwi = 2;
            }
            else{
                drzwi = (stan->kolejka[0] <= stan->kolejka[1]) ? 0:1;
            }
            stan->kolejka[drzwi]++;
            zwolnij(semid, SEM_MUTEX);
            zajmij(semid, SEM_DRZWI_1 + drzwi);
            zajmij(semid, SEM_MUTEX);

            stan->kolejka[drzwi]--;
            int pociag = stan->pociag_na_peronie;
            int wsiadlem = (pociag != -1 && stan->kierunek == k.kierunek);
            if(wsiadlem){
                stan->pasazerow++;
            }
            zwolnij(semid, SEM_MUTEX);
            zwolnij(semid, SEM_DRZWI_1 + drzwi);

            if(wsiadlem){
                snprintf(tekst, sizeof(tekst), "wsiadlem do pociagu %d wejsciem %d", pociag, drzwi + 1);
                loguj("pasazer", tekst);
                break;
            }
        }
        odlacz_pamiec(stan);
    }
    catch(const BladProgramu& e){
        fprintf(stderr, "[pasazer] Blad: %s\n", e.what());
        return 1;
    }
    return 0;

}