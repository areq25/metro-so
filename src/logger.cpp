#include "logger.h"
#include <cstdio>
#include <ctime>
#include <fcntl.h>
#include <unistd.h>

void loguj(const char* kto, const char* tekst){
    time_t teraz = time(nullptr);
    struct tm* czas = localtime(&teraz);
    char czas_tekst[16];
    strftime(czas_tekst, sizeof(czas_tekst), "%H:%M:%S", czas);

    char linia[256];
    int dlugosc = snprintf(linia, sizeof(linia), "[%s] [%s %d] %s\n", czas_tekst, kto, getpid(), tekst);

    int fd = open("metro.log", O_WRONLY | O_CREAT | O_APPEND, 0600);
    if (fd == -1){
        perror("open metro.log");
        return;
    }
    if(write(fd, linia, dlugosc) == -1){
        perror("write metro.log");
    }
    close(fd);
}