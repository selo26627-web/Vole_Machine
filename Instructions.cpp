
#include "Instructions.h"
#include <cctype>

Instruction::Instruction(string rawInstruction) {
    this->rawInstruction = static_cast<uint16_t>(
        stoul(rawInstruction, nullptr, 16)
    );
    decode();
}

Instruction::Instruction(uint16_t rawInstruction) {
    this->rawInstruction = rawInstruction;
    decode();
}

void Instruction::decode() {
    opcode = (rawInstruction >> 12) & 0xF;
    R = (rawInstruction >> 8) & 0xF;
    S = (rawInstruction >> 4) & 0xF;
    T = rawInstruction & 0xF;
    XY = rawInstruction & 0xFF;
}

bool Instruction::isValid() const {
    switch (opcode) {
    case 0x1:
    case 0x2:
    case 0x3:
    case 0x5:
    case 0x6:
    case 0x7:
    case 0x8:
    case 0x9:
    case 0xB:
        return true;

    case 0x4:
        return R == 0;

    case 0xA:
        return S == 0;

    case 0xC:
        return R == 0 && S == 0 && T == 0;

    default:
        return false;
    }
}

int Instruction::getOpcode() const {
    return opcode;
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
