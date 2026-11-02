#ifndef MEMORY_H
#define MEMORY_H
#include"Screen.h"
class Memory {
private:
	int cells[256] = {};
	Screen& screen;
public:
	Memory(Screen& scr);
	int read(int address);
	void write(int address, int value);
	void clear();

};
#endif

