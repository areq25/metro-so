#include "logger.h"
#include <cstdio>
#include <unistd.h>

int main(){
    char tekst[64];
    printf("[zawiadowca] start, PID = %d\n", getpid());
    snprintf(tekst, sizeof(tekst), "start zawiadowcy, PPID = %d", getppid());
    loguj("zawiadowca", tekst);
    sleep(1);
    snprintf(tekst, sizeof(tekst), "stop zawiadowcy, PPID = %d", getppid());
    loguj("zawiadowca", tekst);
    return 0;
}