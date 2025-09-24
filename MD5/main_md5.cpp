#include <iostream>
#include "md5.h"

using std::cout; using std::endl;

int main(int argc, char *argv[])
{
	std::cout << "Write md5 text: ";
	std::string text;
	std::cin >> text;
	std::cout << md5(text) << std::endl;
	return 0;
}
