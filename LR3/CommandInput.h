#pragma once
#include "Command.h"
#include <array>
#include <istream>
#include <map>
#include <string>

class CommandInput {
public:
	explicit CommandInput(std::istream& input);

	bool readControls(const std::string& path, std::string& warning);
	Command readCommand();
	int readInteger();
	bool readCoordinates(int& x, int& y);
	std::string bindings() const;
	static constexpr int CommandCount = 15;
private:
	std::string trim(const std::string& text);
	static const std::array<std::string, CommandCount>& names();
	void useDefaults();
	std::istream& input_;
	std::map<char, CommandType> bindings_;
};
