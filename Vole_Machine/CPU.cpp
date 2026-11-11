#include "CPU.h"

void CPU::executeLoadValue(const Instruction& inst) {
    Registers[inst.getR()] = inst.getXY();
}

void CPU::executeStore(const Instruction& inst) {
    memory.write(inst.getXY(), Registers[inst.getR()]);
}

void CPU::executeAddInt(const Instruction& inst) {
    Registers[inst.getR()] = Registers[inst.getS()] + Registers[inst.getT()];
}

void CPU::executeHalt() {
    Halted = true;
}

void CPU::executeLoadMemory(const Instruction& inst) {
    Registers[inst.getR()] = memory.read(inst.getXY());
}

void CPU::executeAddFloat(const Instruction& inst) {
    Registers[inst.getR()] = Registers[inst.getS()] + Registers[inst.getT()];
}

void CPU::executeOR(const Instruction& inst) {
    Registers[inst.getR()] = Registers[inst.getS()] | Registers[inst.getT()];
}

void CPU::executeAND(const Instruction& inst) {
    Registers[inst.getR()] = Registers[inst.getS()] & Registers[inst.getT()];
}

void CPU::executeXOR(const Instruction& inst) {
    Registers[inst.getR()] = Registers[inst.getS()] ^ Registers[inst.getT()];
}

void CPU::executeJump(const Instruction& inst) {
    if (Registers[inst.getR()] == Registers[0])
        PC = inst.getXY();
}

void CPU::executeMove(const Instruction& inst) {
    Registers[inst.getT()] = Registers[inst.getS()];
}

void CPU::executeRotate(const Instruction& inst) {
    uint8_t value = Registers[inst.getR()];
    uint8_t rotate = inst.getT() % 8;
    if (rotate == 0)
        return;

    Registers[inst.getR()] =
        ((uint8_t)value >> rotate) | (value << (8 - rotate));
}

CPU::CPU(Memory& mem) : memory(mem) {
    reset(0x00);
}

void CPU::reset(uint8_t startAddress) {
    for (int i = 0; i < 16; i++) {
        Registers[i] = 0x00;
    }
    PC = startAddress;
    IR = 0;
    Halted = false;
}

bool CPU::isHalted() const {
    return Halted;
}

uint8_t CPU::getPC() const {
    return PC;
}

uint16_t CPU::getIR() const {
    return IR;
}

uint8_t CPU::getRegister(short index) const {
    if (index > 15 || index < 0) {
        return 0;
    }
    return Registers[index];
}

void CPU::setPC(uint8_t address) {
    PC = address;
}

void CPU::setRegister(short index, uint8_t value) {
    if (index > 15 || index < 0) {
        return;
    }
    Registers[index] = value;
}

Instruction CPU::fetch() {
    uint8_t high = memory.read(PC);
    uint8_t low = memory.read(PC + 1);

    IR = ((uint16_t)high << 8) | low;
    PC += 2;
    return Instruction(IR);
}

void CPU::execute(const Instruction& inst) {
    switch (inst.getOpcode()) {
    case 0xC:
        executeHalt();
        break;
    case 0x1:
        executeLoadMemory(inst);
        break;
    case 0x2:
        executeLoadValue(inst);
        break;
    case 0x3:
        executeStore(inst);
        break;
    case 0x4:
        executeMove(inst);
        break;
    case 0x5:
        executeAddInt(inst);
        break;
    case 0x6:
        executeAddFloat(inst);
        break;
    case 0x7:
        executeOR(inst);
        break;
    case 0x8:
        executeAND(inst);
        break;
    case 0x9:
        executeXOR(inst);
        break;
    case 0xA:
        executeRotate(inst);
        break;
    case 0xB:
        executeJump(inst);
        break;
    default:
        Halted = true;
        break;
    }
}

void CPU::step() {
    if (Halted) {
        return;
    }

    Instruction inst = fetch();
    if (Halted) {
        return;
    }

    inst.decode();
    if (!inst.isValid()) {
        Halted = true;
        return;
    }
  execute(inst);
}
