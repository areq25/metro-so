#pragma once

struct StanStacji {
    int pociag_na_peronie;
    int kierunek;
    int pasazerow;
    int rowerow;
    int dworzec_zamkniety;
    int P;
    int R;
    int kolejka[3];
};

enum {
    SEM_MUTEX = 0,
    SEM_DRZWI_1,
    SEM_DRZWI_2,
    SEM_DRZWI_ROWER,
    SEM_MIEJSCA_A,
    SEM_MIEJSCA_B,
    SEM_PERON,
    LICZBA_SEM
};

int utworz_pamiec();
StanStacji* podlacz_pamiec(int shmid);
void odlacz_pamiec(StanStacji* stan);
void usun_pamiec(int shmid);

int utworz_semafory();
void ustaw_semafor(int semid, int nr, int wartosc);
void zajmij(int semid, int nr);
void zwolnij(int semid,int nr);
void usun_semafory(int semid);

int utworz_kolejke();
void usun_kolejke(int msgid);

const long TYP_VIP = 1;
const long TYP_DO_KASY = 2;
const int PROMIL_VIP = 10;
const long TYP_ZAWIADOWCA = 3;

struct Komunikat{
    long mtype;
    int pid;
    int kierunek;
    int numer;
};

int pobierz_kolejke();
void wyslij(int msgid, Komunikat* k);
void odbierz(int msgid, Komunikat* k, long typ);

int pobierz_pamiec();
int pobierz_semafory();