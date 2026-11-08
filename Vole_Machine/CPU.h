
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

    void executeLoadValue(const Instruction& inst) {
        Registers[inst.getR()] = inst.getXY();
    }

    void executeStore(const Instruction& inst) {
        memory.write(inst.getXY(), Registers[inst.getR()]);
    }

    void executeAddInt(const Instruction& inst) {
        Registers[inst.getR()] = Registers[inst.getS()] + Registers[inst.getT()];
    }

    void executeHalt() {
        Halted = true;
    }

    void executeLoadMemory(const Instruction& inst) {
        Registers[inst.getR()] = memory.read(inst.getXY());
    }

    // Please don't use this function; it doesn't work.
    void executeAddFloat(const Instruction& inst) {
        Registers[inst.getR()] = Registers[inst.getS()] + Registers[inst.getT()];
    }

    void executeOR(const Instruction& inst) {
        Registers[inst.getR()] = Registers[inst.getS()] | Registers[inst.getT()];
    }

    void executeAND(const Instruction& inst) {
        Registers[inst.getR()] = Registers[inst.getS()] & Registers[inst.getT()];
    }

    void executeXOR(const Instruction& inst) {
        Registers[inst.getR()] = Registers[inst.getS()] ^ Registers[inst.getT()];
    }

    void executeJump(const Instruction& inst) {
        if (Registers[inst.getR()] == Registers[0])
            PC = inst.getXY();
    }

    void executeMove(const Instruction& inst) {
        Registers[inst.getT()] = Registers[inst.getS()];
    }

    // This one probably won't work.
    void executeRotate(const Instruction& inst) {
        uint8_t value = Registers[inst.getR()];
        uint8_t rotate = inst.getT() % 8;
        if (rotate == 0)
            return;

        Registers[inst.getR()] =
            ((uint8_t)value >> rotate) | (value << (8 - rotate));
    }

public:
    CPU(Memory& mem) : memory(mem) {
        reset(0x00);
    }

    void reset(uint8_t startAddress) {
        for (int i = 0; i < 16; i++) {
            Registers[i] = 0x00;
        }
        PC = startAddress;
        IR = 0;
        Halted = false;
    }

    bool isHalted() const {
        return Halted;
    }

    uint8_t getPC() const {
        return PC;
    }

    uint16_t getIR() const {
        return IR;
    }

    uint8_t getRegister(short index) const {
        if (index > 15 || index < 0) {
            return 0;
        }
        return Registers[index];
    }

    void setPC(uint8_t address) {
        PC = address;
    }

    void setRegister(short index, uint8_t value) {
        if (index > 15 || index < 0) {
            return;
        }
        Registers[index] = value;
    }

    Instruction fetch() {
        uint8_t high = memory.read(PC);
        uint8_t low = memory.read(PC + 1);

        // high = 0x52 and low = 0x01:
        // (uint16_t)high makes it 16 bits wide first: 0x0052.
        // << 8 moves it up two hex digits: 0x5200.
        // | low fills the empty lower byte: 0x5201.

        IR = ((uint16_t)high << 8) | low;
        PC += 2;
        return Instruction(IR);
    }

    void execute(const Instruction& inst) {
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
            // executeAddFloat(inst);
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

    void step() {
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
};
