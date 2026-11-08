#ifndef MACHINE_H
#define MACHINE_H


#include "Screen.h"
#include "Memory.h"
#include "CPU.h"




class Machine {
private:
	Screen screen;
	Memory memory;
	CPU cpu;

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



