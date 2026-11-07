#ifndef SCREEN_H
#define SCREEN_H
#include <vector>
class Screen {
private:
	std::vector<int>buffer;
public:
	void write(int value);
	void display();
	void clear();
};
#endif