#include "logger.h"
#include "blad.h"
#include "parametry.h"
#include "ipc.h"
#include <cstdio>
#include <unistd.h>
#include <sys/wait.h>
#include <sys/types.h>

pid_t uruchom(const char* program, const char* argument){
    fflush(stdout);
    pid_t pid = fork();
    if(pid == -1){
        perror("fork");
        zglos_blad("nie udalo sie utworzyc procesu");
    }
    if(pid == 0){
        execl(program, program, argument, (char*)nullptr);
        perror("execl");
        _exit(1);
    }
    return pid;
}

int main(int argc, char* argv[]){
    try{
        Parametry p = wczytaj_parametry(argc, argv);
        printf("[main] P=%d R=%d N=%d T=%d pasazerowie=%d\n", p.P, p.R, p.N, p.T, p.pasazerowie);
        loguj("main", "parametry poprawne, start symulacji");
        int shmid = utworz_pamiec();
        int semid = utworz_semafory();
        
        StanStacji* stan = podlacz_pamiec(shmid);
        
        ustaw_semafor(semid, SEM_MUTEX, 1);
        ustaw_semafor(semid, SEM_DRZWI_1, 1);
        ustaw_semafor(semid, SEM_DRZWI_2, 1);
        ustaw_semafor(semid, SEM_DRZWI_ROWER, 1);
        ustaw_semafor(semid, SEM_PERON, 1);
        
        zajmij(semid, SEM_MUTEX);
        stan->pociag_na_peronie = -1;
        stan->kierunek = 0;
        stan->pasazerow = 0;
        stan->rowerow = 0;
        stan->dworzec_zamkniety = 0;
        zwolnij(semid, SEM_MUTEX);

        int msgid = utworz_kolejke();

        uruchom("./bin/zawiadowca", nullptr);
        uruchom("./bin/kasa", nullptr);
        for(int i=0; i<p.N;i++){
            char numer[12];
            snprintf(numer, sizeof(numer), "%d", i);
            uruchom("./bin/maszynista", numer);
        }
        while(wait(nullptr)>0){

        }
        loguj("main", "wszystkie procesy zakonczone");
        usun_kolejke(msgid);
        odlacz_pamiec(stan);
        usun_pamiec(shmid);
        usun_semafory(semid);
    }
    catch(const BladProgramu& e){
        fprintf(stderr, "Blad: %s\n", e.what());
        return 1;
    }
    return 0;
}

