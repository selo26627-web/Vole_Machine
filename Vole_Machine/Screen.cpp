#include"Screen.h"
#include<iostream>
using namespace std;
void Screen::write(int value) {
	if (value < 0 || value >255) {
		cout << "Invalid value" << endl;
	}
	else {
		buffer.push_back(value);
	}
}
void Screen::display() {
	for (int i = 0; i < buffer.size(); i++) {
		cout << buffer[i] << " " << endl;
	}
}
void Screen::clear() {
	buffer.clear();
}