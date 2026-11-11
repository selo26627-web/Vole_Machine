#pragma once
#include <cstdint>
#include "Memory.h"
#include "Instructions.h"

class CPU
{
private:
    uint8_t Registers[16];
    uint8_t PC;
    uint16_t IR;
    bool Halted;
    Memory& memory;

    void executeLoadValue(const Instruction& inst);
    void executeStore(const Instruction& inst);
    void executeAddInt(const Instruction& inst);
    void executeHalt();
    void executeLoadMemory(const Instruction& inst);
    void executeAddFloat(const Instruction& inst);
    void executeOR(const Instruction& inst);
    void executeAND(const Instruction& inst);
    void executeXOR(const Instruction& inst);
    void executeJump(const Instruction& inst);
    void executeMove(const Instruction& inst);
    void executeRotate(const Instruction& inst);

public:
    CPU(Memory& mem);

    void reset(uint8_t startAddress);

    bool isHalted() const;
    uint8_t getPC() const;
    uint16_t getIR() const;

    uint8_t getRegister(short index) const;
    void setPC(uint8_t address);
    void setRegister(short index, uint8_t value);

    Instruction fetch();

    void execute(const Instruction& inst);
    void step();
};
