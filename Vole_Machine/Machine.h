#ifndef MACHINE_H
#define MACHINE_H

#include "Memory.h"
#include "ProgramLoader.h"
#include "CPU.h"
#include "Screen.h"

class Machine {
private:
	Memory memory;
	CPU cpu;
	Screen screen;
	ProgramLoader loader;

public:

	void start();
	int menu();
	void loadProgram();
	void editMemory();
	void editRegister();
	void setPC(int start_address);
	void run(bool stepByStep);
	void displayAll();
	void reset();

	Machine();
};



#endif // MACHINE_H



