#include "logger.h"
#include <cstdio>
#include <unistd.h>

int main(int argc, char* argv[]){
    if (argc < 2) {
        fprintf(stderr, "Uzycie: maszynista numer_pociagu\n");
        return 1;
    }
    char tekst[64];
    printf("[maszynista] start, PID = %d\n", getpid());
    snprintf(tekst, sizeof(tekst), "pociag %s gotowy, PPID = %d", argv[1] ,getppid());
    loguj("maszynista", tekst);
    sleep(1);
    snprintf(tekst, sizeof(tekst), "pociag %s odjezdza, PPID = %d", argv[1] ,getppid());
    loguj("maszynista", tekst);
    return 0;
}