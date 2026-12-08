#pragma once
#include <string>

enum class Event { Program = 1, Game = 2, ProgramError = 4, GameError = 8 };
class Logger {
public:
	virtual ~Logger() = default;
	virtual void write(Event event, const std::string& message) = 0;
};
