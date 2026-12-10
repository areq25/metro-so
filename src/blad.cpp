#include "blad.h"
#include "logger.h"

void zglos_blad(const std::string& opis){
    loguj("blad", opis.c_str());
    throw BladProgramu(opis);
}