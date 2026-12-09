#include "logger.h"
#include <cstdio>
#include <unistd.h>

int main(){
    printf("[main] start, PID = %d\n", getpid());
    loguj("main", "start symulacji");
    return 0;
}

