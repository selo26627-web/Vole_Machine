#ifndef INSTRUCTION_H
#define INSTRUCTION_H

#include <string>
using namespace std;

class Instruction {
private:
    string rawInstruction;
    string opcode;
    string operands;

public:
    Instruction(string rawInstruction);

    void decode();
    bool isValid() const;

    string getOpcode() const;
    string getOperands() const;
};

#endif