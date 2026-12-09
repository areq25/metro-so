#include "logger.h"
#include <cstdio>
#include <unistd.h>

int main(){
    printf("[kasa] start, PID = %d\n", getpid());
    loguj("kasa", "otwarcie kasy");
    return 0;
}