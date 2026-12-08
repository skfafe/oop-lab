#pragma once
#include <ostream>
#include "Logger.h"

template<class Output>
class FileLogger final : public Logger {
public:
	explicit FileLogger(int mask) : mask_(mask), output_(mask) {}

	void write(Event event, const std::string& message) override {
		if (!(mask_ & static_cast<int>(event))) return;
		output_.stream(event) << '[' << label(event) << "] " << message << std::endl;
	}

private:
	int mask_;
	Output output_;

	const char* label(Event event) const {
		switch (event) {
		case Event::Program: return "program";
		case Event::Game: return "game";
		case Event::ProgramError: return "program error";
		case Event::GameError: return "game error";
		}
		return "unknown";
	}
};
