#include "Application.h"
#include <iostream>
#include <exception>

int main() {
	try {
		Application(std::cin).run();
	} catch (const std::exception& e) {
		std::cerr << "Fatal error: " << e.what() << '\n';
		return 1;
	}
}
