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
	int steps = 0;

	if (stepByStep) {
		cin.ignore();
	}

	while (!cpu.isHalted() && steps < 20) {

		cout << "\nPC before step: " << hex
			<< (int)cpu.getPC() << endl;

		cpu.step();

		cout << "IR: " << hex << cpu.getIR() << endl;
		cout << "Halted: " << cpu.isHalted() << endl;

		steps++;

		if (stepByStep) {
			displayAll();

			if (!cpu.isHalted()) {
				cout << "Press Enter for next instruction...";
				cin.get();
			}
		}

		if (cpu.getPC() == 0xFF) {
			break;
		}
	}

	displayAll();

	if (!cpu.isHalted()) {
		cout << "ERROR: CPU did not halt" << endl;
	}
}

int Machine::menu() {
	int choice;

	cout << "\nMenu:\n";
	cout << "1. Load Program\n";
	cout << "2. Edit Memory\n";
	cout << "3. Edit Register\n";
	cout << "4. Set PC\n";
	cout << "5. Run Program\n";
	cout << "6. Display All\n";
	cout << "7. Reset\n";
	cout << "0. Exit\n";
	cout << "Enter your choice: ";

	if (!(cin >> choice)) {
		cin.clear();
		cin.ignore(10000, '\n');
		cout << "Invalid input! Try again.\n";
		return -1;
	}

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
		int stepByStep;
		cout << "Run step by step? (1 for yes, 0 for no): ";
		cin >> stepByStep;
		run(stepByStep == 1);
		break;
	}
	case 6:
		displayAll();
		break;
	case 7:
		reset();
		break;
	case 0:
		return 0;
	default:
		cout << "Invalid choice!\n";
	}

	return choice;
}
void Machine::loadProgram() {
	cout << " Entered loadProgram()" << endl;

	string filename;
	cout << "Enter the filename to load: ";
	getline(cin >> ws, filename);
	cout << " Filename = " << filename << endl;

	int start_address;
	cout << "Enter the start address: ";
	cin >> hex >> start_address;

	cout << ": Start address = " << start_address << endl;

	if (start_address % 2 == 0 && start_address < 0xFF) {
		ProgramLoader loader(filename, start_address, memory);

		cout << " Loader created" << endl;

		if (loader.validateStartAddress(start_address) &&
			loader.validateProgramFormat()) {

			cout << " Validation passed" << endl;

			loader.loadProgram();
			setPC(start_address);

			cout << "Program loaded successfully!" << endl;
		}
		else {
			cout << "Validation failed!" << endl;
		}
	}
	else {
		cout << "Invalid start address!" << endl;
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








