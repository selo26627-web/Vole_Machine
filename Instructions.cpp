
#include "Instructions.h"
#include <cctype>

Instruction::Instruction(string rawInstruction) {
    this->rawInstruction = rawInstruction;
    decode();
}

void Instruction::decode() {
    opcode = rawInstruction.substr(0, 1);
    R = stoi(rawInstruction.substr(1, 1), nullptr, 16);
    S = stoi(rawInstruction.substr(2, 1), nullptr, 16);
    T = stoi(rawInstruction.substr(3, 1), nullptr, 16);
    XY = stoi(rawInstruction.substr(2, 2), nullptr, 16);
}

bool Instruction::isValid() const {

    if (rawInstruction.length() != 4) {
        return false;
    }

    for (char c : rawInstruction) {
        if (!isxdigit(static_cast<unsigned char>(c))) {
            return false;
        }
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

int Instruction::getOpcode() const {
    return stoi(opcode, nullptr, 16);
}

int Instruction::getR() const {
    return R;
}

int Instruction::getS() const {
    return S;
}

int Instruction::getT() const {
    return T;
}

int Instruction::getXY() const {
    return XY;
}
