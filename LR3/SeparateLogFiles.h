#pragma once
#include <fstream>
#include <stdexcept>
#include "Logger.h"

class SeparateLogFiles {
public:
	explicit SeparateLogFiles(int mask) {
		const int infoMask = static_cast<int>(Event::Program) | static_cast<int>(Event::Game);
		const int errorMask = static_cast<int>(Event::ProgramError) | static_cast<int>(Event::GameError);
		if (mask & infoMask) open(info_, "info.log");
		if (mask & errorMask) open(errors_, "errors.log");
	}

	std::ostream& stream(Event event) {
		if (event == Event::ProgramError || event == Event::GameError) return errors_;
		return info_;
	}

private:
	std::ofstream info_;
	std::ofstream errors_;

	void open(std::ofstream& file, const char* name) {
		file.open(name, std::ios::app);
		if (!file) throw std::runtime_error(std::string("Cannot open ") + name);
	}
};
