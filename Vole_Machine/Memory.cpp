#include"Memory.h"
#include<iostream>
using namespace std;
Memory::Memory(Screen& scr) :screen(scr) {
}
int Memory::read(int address) {
	if (address < 0 || address > 255) {
		cout << "Invalid address" << endl;
		return -1;
	}
	else {
		return cells[address];
	}
}
void Memory::write(int address, int value) {
	if (address < 0 || address >255) {
		cout << "Invalid address" << endl;
		return;
	}
	if (value < 0 || value > 255) {
		cout << "Invalid value" << endl;
		return;
	}
	cells[address] = value;
	if (address == 0xff) {
		screen.write(value);
	}
}
void Memory::clear() {
	for (int i = 0; i < 256; i++) {
		cells[i] = 0;
	}
}
