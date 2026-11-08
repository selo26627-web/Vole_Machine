#include "Machine.h"
#include "Program loader.h"
#include <iostream>
using namespace std;

Machine::Machine() : screen(), memory(screen), cpu(memory) {


}


void Machine::start() {
	int choice = 4;
	while (choice != 0) {
		choice = menu();
	}
}

void Machine::run(bool stepByStep) {
	if (stepByStep) {
		cin.ignore();
		while (true) {
			cpu.step();
			displayAll();
			if (cpu.isHalted() || cpu.getPC() == 0xFF) {
				break;
			}
			else {
				cin.get();
			}

		}
	}
	else {
		while (true) {
			cpu.step();
			if (cpu.isHalted() || cpu.getPC() == 0xFF) {
				break;
			}
		}
		displayAll();
	}
}

int Machine::menu() {
	int choice;

	cout << "Menu: " << endl;
	cout << "1. Load Program" << endl;
	cout << "2. Edit Memory" << endl;
	cout << "3. Edit Register" << endl;
	cout << "4. Set PC" << endl;
	cout << "5. Run Program" << endl;
	cout << "6. Display All" << endl;
	cout << "7. Reset" << endl;
	cout << "Enter your choice: ";
	cin >> choice;

	switch (choice) {

	case 1:
		loadProgram();
		break;

	case 2:
		editMemory();
		break;
	case 3:
		editRegister();
		break;
	case 4: {
		int start_address;
		cout << "Enter the start address: ";
		cin >> hex >> start_address;
		setPC(start_address);
		break;
	}
	case 5: {
		bool stepByStep;
		cout << "Run step by step? (1 for yes, 0 for no): ";
		cin >> stepByStep;
		run(stepByStep);
		break;
	}
	case 6:
		displayAll();
		break;
	case 7:
		reset();
		break;
	default:
		cout << "Invalid choice" << endl;
	}
	return choice;
}
void Machine::loadProgram() {
	string filename;
	cout << "Enter the filename to load: ";
	cin >> filename;
	int start_address;
	cout << "Enter the start address: ";
	cin >> hex >> start_address;
	if (start_address % 2 == 0 && start_address < 0xFF) {
		ProgramLoader loader(filename, start_address, memory);

		if (loader.validateStartAddress(start_address) &&
			loader.validateProgramFormat()) {
			loader.loadProgram();
			setPC(start_address);
		}
	}
	else {
		cout << "Error: Start address must be even and < 0xFF" << endl;
	}
}

void Machine::editMemory() {
	int address, value;
	cout << "Enter the memory address to edit: ";
	cin >> hex >> address;
	cout << "Enter the new value: ";
	cin >> hex >> value;
	memory.write(address, value);
}

void Machine::editRegister() {
	int reg, value;
	cout << "Enter the register number to edit (0-0xF): ";
	cin >> hex >> reg;
	cout << "Enter the new value: ";
	cin >> hex >> value;
	cpu.setRegister(reg, value);
}

void Machine::setPC(int start_address) {
	if (start_address >= 0 && start_address <= 0xFF) {
		cpu.setPC(start_address);
	}
	else {
		cout << "Invalid PC address!" << endl;
	}
}

void Machine::displayAll() {
	cout << "Memory Contents:" << endl;
	for (int row = 0; row < 16; row++) {
		for (int col = 0; col < 16; col++) {
			int address = row * 16 + col;
			cout << hex << memory.read(address) << "\t";
		}
		cout << endl;
	}
	cout << "CPU Registers:" << endl;
	for (int i = 0; i < 16; i++) {
		cout << "R" << hex << i << " = "
			<< hex << (int)cpu.getRegister(i) << endl;
	}
	cout << "PC: " << hex << cpu.getPC() << endl;
	cout << "IR: " << hex << cpu.getIR() << endl;
	cout << "Screen Contents:" << endl;
	screen.display();

}

void Machine::reset() {
	memory.clear();
	cpu.reset(0x00);
	screen.clear();
}

int main() {
	Machine machine;
	machine.start();
	return 0;
}











