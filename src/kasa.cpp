#include "logger.h"
#include <cstdio>
#include <unistd.h>

int main(){
    char tekst[64];
    printf("[kasa] start, PID = %d\n", getpid());
    snprintf(tekst, sizeof(tekst), "otwarcie kasy, PPID = %d", getppid());
    loguj("kasa", tekst);
    sleep(1);
    snprintf(tekst, sizeof(tekst), "zamkniecie kasy, PPID = %d", getppid());
    loguj("kasa", tekst);
    return 0;
}