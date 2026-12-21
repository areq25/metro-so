#include "ipc.h"
#include "blad.h"
#include <cerrno>
#include <cstdio>
#include <sys/ipc.h>
#include <sys/shm.h>
#include <sys/sem.h>
#include <sys/msg.h>

static key_t klucz(char znak){
    key_t k = ftok(".",znak);
    if(k == -1){
        perror("ftok");
        zglos_blad("nie udalo sie utworzyc klucza IPC");
    }
    return k;
}

int utworz_pamiec(){
    int shmid = shmget(klucz('M'), sizeof(StanStacji), IPC_CREAT | 0600);
    if(shmid == -1){
        perror("shmget");
        zglos_blad("nie udalo sie utworzyc pamieci dzielonej");
    }
    return shmid;
}

StanStacji* podlacz_pamiec(int shmid){
    void* adres = shmat(shmid, nullptr, 0);
    if (adres == (void*)-1){
        perror("shmat");
        zglos_blad("nie udalo sie podlaczyc pamieci dzielonej");
    }
    return (StanStacji*)adres;
}

void odlacz_pamiec(StanStacji* stan){
    if(shmdt(stan) == -1){
        perror("shmdt");
    }
}

void usun_pamiec(int shmid){
    if(shmctl(shmid, IPC_RMID, nullptr) == -1){
        perror("shmctl IPC_RMID");
    }
}

union semun{
    int val;
    struct semid_ds* buf;
    unsigned short* array;
};

int utworz_semafory(){
    int semid = semget(klucz('S'), LICZBA_SEM, IPC_CREAT | 0600);
    if(semid == -1){
        perror("semget");
        zglos_blad("nie udalo sie utworzyc semaforow");
    }
    return semid;
}

void ustaw_semafor(int semid, int nr, int wartosc){
    union semun arg;
    arg.val = wartosc;
    if(semctl(semid,nr,SETVAL,arg) == -1){
        perror("semctl SETVAL");
        zglos_blad("nie udalo sie ustawic semafora");
    }
}

void zajmij(int semid, int nr){
    struct sembuf op;
    op.sem_num = nr;
    op.sem_op = -1;
    op.sem_flg = 0;
    while(semop(semid, &op, 1) == -1){
        if(errno == EINTR) continue;
        perror("semop zajmij");
        zglos_blad("blad przy zajmowaniu semafora");
    }
}

void zwolnij(int semid, int nr){
    struct sembuf op;
    op.sem_num = nr;
    op.sem_op = 1;
    op.sem_flg = 0;
    while(semop(semid, &op, 1) == -1){
        if(errno == EINTR) continue;
        perror("semop zwolnij");
        zglos_blad("blad przy zwalnianiu semafora");
    }
}

void usun_semafory(int semid){
    if(semctl(semid,0,IPC_RMID)== -1){
        perror("semctl IPC_RMID");
    }
}

int utworz_kolejke(){
    int msgid = msgget(klucz('Q'), IPC_CREAT | 0600);
    if(msgid == -1){
        perror("msgget");
        zglos_blad("nie udalo sie utworzyc kolejki");
    }
    return msgid;
}

void usun_kolejke(int msgid){
    if(msgctl(msgid, IPC_RMID, nullptr) == -1){
        perror("msgctl IPC_RMID");
    }
}

int pobierz_kolejke(){
    int msgid = msgget(klucz('Q'), 0600);
    if(msgid == -1){
        perror("msgget");
        zglos_blad("nie udalo sie pobrac kolejki");
    }
    return msgid;
}

void wyslij(int msgid, Komunikat* k){
    while(msgsnd(msgid, k, sizeof(Komunikat) - sizeof(long), 0) == -1){
        if(errno == EINTR) continue;
        perror("msgsnd");
        zglos_blad("nie udalo sie wyslac komunikatu");
    }
}

void odbierz(int msgid, Komunikat* k, long typ){
    while(msgrcv(msgid, k, sizeof(Komunikat) - sizeof(long), typ, 0) == -1){
        if(errno == EINTR) continue;
        perror("msgrcv");
        zglos_blad("nie udalo sie odebrac komunikatu");
    }
}

int pobierz_pamiec(){
    int shmid = shmget(klucz('M'), sizeof(StanStacji), 0600);
    if(shmid == -1){
        perror("shmget");
        zglos_blad("nie udalo sie pobrac pamieci dzielonej");
    }
    return shmid;
}

int pobierz_semafory(){
    int semid = semget(klucz('S'), LICZBA_SEM, 0600);
    if(semid == -1){
        perror("semget");
        zglos_blad("nie udalo sie pobrac semaforow");
    }
    return semid;
}
