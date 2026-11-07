#ifndef INSTRUCTION_H
#define INSTRUCTION_H

#include <string>
#include <cstdint>
using namespace std;

class Instruction {
private:
    uint16_t rawInstruction;
    int opcode;
    int R, S, T, XY;

public:
    Instruction(string rawInstruction);
    Instruction(uint16_t rawInstruction);

    void decode();
    bool isValid() const;

    int getOpcode() const;
    int getR() const;
    int getS() const;
    int getT() const;
    int getXY() const;
};

#endif
