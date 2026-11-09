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
                const std::vector<int>& getBuffer() const {
                                  return buffer;
                 }
};
#endif