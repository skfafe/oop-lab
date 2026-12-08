#pragma once
#include <fstream>
#include <stdexcept>
#include "Logger.h"

class SingleLogFile {
public:
	explicit SingleLogFile(int mask) {
		if (mask != 0) {
			file_.open("game.log", std::ios::app);
			if (!file_) throw std::runtime_error("Cannot open game.log");
		}
	}

	std::ostream& stream(Event) { return file_; }

private:
	std::ofstream file_;
};
