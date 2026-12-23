#include "logger.h"
#include "blad.h"
#include "parametry.h"
#include "ipc.h"
#include <cstdio>
#include <unistd.h>
#include <sys/wait.h>
#include <sys/types.h>
#include <vector>
#include <cstdlib>

pid_t uruchom(const char* program, const char* arg1 = nullptr, const char* arg2 = nullptr){
    fflush(stdout);
    pid_t pid = fork();
    if(pid == -1){
        perror("fork");
        zglos_blad("nie udalo sie utworzyc procesu");
    }
    if(pid == 0){
        execl(program, program, arg1, arg2, (char*)nullptr);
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
        ustaw_semafor(semid, SEM_MIEJSCA_A, 0);
        ustaw_semafor(semid, SEM_MIEJSCA_B, 0);
        ustaw_semafor(semid, SEM_PERON, 1);
        
        zajmij(semid, SEM_MUTEX);
        stan->pociag_na_peronie = -1;
        stan->kierunek = 0;
        stan->pasazerow = 0;
        stan->rowerow = 0;
        stan->P = p.P;
        stan->R = p.R;
        for(int i=0;i<3;i++){
            stan->kolejka[i] = 0;
        }
        stan->dworzec_zamkniety = 0;
        zwolnij(semid, SEM_MUTEX);

        int msgid = utworz_kolejke();

        uruchom("./bin/zawiadowca");
        uruchom("./bin/kasa");

        char czas[12];
        snprintf(czas, sizeof(czas), "%d", p.T);
        std::vector<pid_t> maszynisci;
        for(int i=0; i<p.N;i++){
            char numer[12];
            snprintf(numer, sizeof(numer), "%d", i);
            maszynisci.push_back(uruchom("./bin/maszynista", numer, czas));
        }

        srand(getpid());
        std::vector<pid_t> pasazerowie;
        
        for(int i = 0; i < p.pasazerowie; i++){
            usleep(rand() % 200000);
            pasazerowie.push_back(uruchom("./bin/pasazer"));
        }
        
        for(pid_t pid : pasazerowie){
            waitpid(pid, nullptr, 0);
        }
        
        Komunikat koniec;
        koniec.mtype = TYP_DO_KASY;
        koniec.pid = 0;
        koniec.kierunek = 0;
        koniec.numer = 0;
        wyslij(msgid, &koniec);
        
        zajmij(semid, SEM_MUTEX);
        stan->dworzec_zamkniety = 1;
        zwolnij(semid, SEM_MUTEX);
        loguj("main", "dworzec zamkniety");
        
        for (pid_t pid : maszynisci) {
            waitpid(pid, nullptr, 0);
        }

        Komunikat koniec_z;
        koniec_z.mtype = TYP_ZAWIADOWCA;
        koniec_z.pid = 0;
        koniec_z.kierunek = 0;
        koniec_z.numer = 0;
        wyslij(msgid, &koniec_z);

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

