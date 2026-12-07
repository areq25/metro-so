#include <cstdio>
#include <unistd.h>

int main(){
    printf("[main] start, PID = %d\n", getpid());
    return 0;
}