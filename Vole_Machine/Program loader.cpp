
#include "Program loader.h"
#include <cctype>

ProgramLoader::ProgramLoader(
    string fileName,
    int startAddress,
    Memory& memory
)
    : fileName(fileName),
      startAddress(startAddress),
      memory(memory) {
}

bool ProgramLoader::parseLine(string line) {

    // Remove empty space at the beginning
    size_t first = line.find_first_not_of(" \t\r\n");

    if (first == string::npos)
        return true;

    line = line.substr(first);

    // Ignore comment lines
    if (line[0] == ';')
        return true;

    // Check if the line contains at least four characters
    if (line.length() < 4)
        return false;

    // Extract the first four characters as the instruction
    string instructionText = line.substr(0, 4);

    // Check that all four characters are hexadecimal digits
    for (char c : instructionText) {
        if (!isxdigit(static_cast<unsigned char>(c)))
            return false;
    }
    Instruction isValidInstruction(instructionText);
	return isValidInstruction.isValid();
}

bool ProgramLoader::validateStartAddress(int startAddress) {

    if (startAddress < 0 || startAddress >= 255)
        return false;

    if (startAddress % 2 != 0)
        return false;

    return true;
}


bool ProgramLoader::validateProgramFormat() {

    ifstream file(fileName);

    if (!file.is_open())
        return false;

    string line;
    int instructionCount = 0;

    while (getline(file, line)) {

        // Ignore comment lines
        size_t first = line.find_first_not_of(" \t\r\n");

        if (first == string::npos)
            continue;

        if (line[first] == ';')
            continue;

        if (!parseLine(line)) {
            cout << "Invalid line: [" << line << "]" << endl;
            file.close();
            return false;
        }

        instructionCount++;
    }

    file.close();
    // Ignore empty program
    if (instructionCount == 0)
        return false;

    // Make sure the program fits in memory (2 cells per instruction)
    if (startAddress + (instructionCount * 2) > 256)
        return false;

    return true;
}


void ProgramLoader::loadProgram() {

    if (!validateStartAddress(startAddress)) {
        cout << "Invalid starting address!" << endl;
        return;
    }

    if (!validateProgramFormat()) {
        cout << "Invalid program file!" << endl;
        return;
    }

    ifstream file(fileName);

    if (!file.is_open()) {
        cout << "Cannot open program file!" << endl;
        return;
    }

    string line;
    int address = startAddress;

    while (getline(file, line)) {

        size_t first = line.find_first_not_of(" \t\r\n");

        if (first == string::npos)
            continue;

        if (line[first] == ';')
            continue;
        string instructionText = line.substr(first, 4);

        int instructionValue = stoi(instructionText, nullptr, 16);


        int high = (instructionValue >> 8) & 0xFF;
        int low = instructionValue & 0xFF;
        memory.write(address, high);
        memory.write(address + 1, low);

        // Move to next instruction
        address += 2;
    }

    file.close();

    cout << "Program loaded successfully!" << endl;
}
