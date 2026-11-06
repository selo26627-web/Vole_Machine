#ifndef PROGRAMLOADER_H
#define PROGRAMLOADER_H

#include <iostream>
#include <fstream>
#include <string>

#include "Memory.h"
#include "Instructions.h"

using namespace std;

class ProgramLoader {
private:
    string fileName;
    int startAddress;
    Memory& memory;

    bool parseLine(string line);

public:
    ProgramLoader(string fileName, int startAddress, Memory& memory);

    bool validateProgramFormat();
    bool validateStartAddress(int startAddress);

    void loadProgram();
};

#endif