#include "Instructions.h"
#include <cctype>

Instruction::Instruction(string rawInstruction) {
    this->rawInstruction = rawInstruction;
    decode();
}

void Instruction::decode() {
    if (rawInstruction.length() == 4) {
        opcode = rawInstruction.substr(0, 1);
        operands = rawInstruction.substr(1, 3);
    }
}

bool Instruction::isValid() const {

    if (rawInstruction.length() != 4)
        return false;

    for (char c : rawInstruction) {
        if (!isxdigit(c))
            return false;
    }

    char op = toupper(rawInstruction[0]);

    char validOps[] = {'1', '2', '3', '5', '6', '7', '8', '9', 'B'};

    for (int i = 0; i < 9; i++) {
        if (op == validOps[i]) {
            return true;
        }
    }

    switch (op) {

        case '4':
            return rawInstruction[1] == '0';

        case 'A':
            return rawInstruction[2] == '0';

        case 'C':
            return rawInstruction.substr(1, 3) == "000";


        default:
            return false;
    }
}

string Instruction::getOpcode() const {
    return opcode;
}

string Instruction::getOperands() const {
    return operands;
}

