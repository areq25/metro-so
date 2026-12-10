#pragma once
#include <stdexcept>
#include <string>

class BladProgramu: public std::runtime_error{
public:
    explicit BladProgramu(const std::string& opis) : std::runtime_error(opis){}
};

[[noreturn]] void zglos_blad(const std::string& opis);