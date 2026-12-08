#include "CommandInput.h"
#include <cctype>
#include <iostream>
#ifdef _WIN32
#include <conio.h>
#include <io.h>
#else
#include <termios.h>
#include <unistd.h>
#endif
#include <fstream>
#include <sstream>
#include <set>
#include <stdexcept>
#include <limits>

std::string CommandInput::trim(const std::string& s) {
	auto first = s.find_first_not_of(" \t\r\n");
	if (first == std::string::npos) return "";
	return s.substr(first, s.find_last_not_of(" \t\r\n") - first + 1);
}

const std::array<std::string, CommandInput::CommandCount>& CommandInput::names() {
	static const std::array<std::string, CommandCount> all = {
		"Up", "Down", "Left", "Right", "Ability1", "Ability2", "Ability3", "Ability4",
		"Inventory", "UseItem", "View", "EndTurn", "Save", "Load", "Menu"
	};
	return all;
}

CommandInput::CommandInput(std::istream& input) : input_(input) { useDefaults(); }
void CommandInput::useDefaults() {
	bindings_.clear();
	static const std::string keys = "wsad1234iuveplm";
	for (int i = 0; i < CommandCount; ++i) bindings_[keys[i]] = static_cast<CommandType>(i);
}

bool CommandInput::readControls(const std::string& path, std::string& warning) {
	std::ifstream file(path);
	if (!file) {
		useDefaults();
		warning = "Controls file not found. Default controls are active.";
		return false;
	}
	std::map<char, CommandType> proposed;
	std::set<std::string> seen;
	std::string line;
	while (std::getline(file, line)) {
		line = trim(line);
		if (line.empty() || line[0] == '#') continue;
		auto pos = line.find('=');
		if (pos == std::string::npos || line.find('=', pos + 1) != std::string::npos) {
			useDefaults();
			warning = "Invalid controls file format. Default controls are active.";
			return false;
		}
		auto key = trim(line.substr(0, pos)), value = trim(line.substr(pos + 1));
		int idx = -1;
		for (int i = 0; i < CommandCount; ++i)
			if (names()[i] == key) {
				idx = i;
				break;
			}
		if (idx < 0 || !seen.insert(key).second || value.size() != 1 ||
			std::isspace(static_cast<unsigned char>(value[0])) || proposed.count(value[0])) {
			useDefaults();
			warning = "Duplicate, unknown or malformed controls. Default controls are active.";
			return false;
		}
		proposed[value[0]] = static_cast<CommandType>(idx);
	}
	if (seen.size() != CommandCount || proposed.size() != CommandCount) {
		useDefaults();
		warning = "Some commands have no assigned key. Default controls are active.";
		return false;
	}
	bindings_ = std::move(proposed);
	warning.clear();
	return true;
}

Command CommandInput::readCommand() {
	char key = 0;

#ifdef _WIN32
	if (&input_ == &std::cin && _isatty(_fileno(stdin))) {
		int ch = _getch();
		if (ch == 0 || ch == 224) {
			_getch();
			return {CommandType::Invalid};
		}
		key = static_cast<char>(ch);
	}
#else
	if (&input_ == &std::cin && isatty(STDIN_FILENO)) {
		struct termios previous{};
		if (tcgetattr(STDIN_FILENO, &previous) == 0) {
			struct termios raw = previous;
			raw.c_lflag &= static_cast<tcflag_t>(~(ICANON | ECHO));
			raw.c_cc[VMIN] = 1;
			raw.c_cc[VTIME] = 0;
			if (tcsetattr(STDIN_FILENO, TCSANOW, &raw) == 0) {
				unsigned char ch = 0;
				ssize_t n = ::read(STDIN_FILENO, &ch, 1);
				tcsetattr(STDIN_FILENO, TCSANOW, &previous);
				if (n == 1) key = static_cast<char>(ch);
				else return {CommandType::Menu};
			}
		}
	}
#endif
	if (!key && !(input_ >> key)) return {CommandType::Menu};
	const auto it = bindings_.find(key);
	return {it == bindings_.end() ? CommandType::Invalid : it->second};
}

int CommandInput::readInteger() {
	int n;
	if (!(input_ >> n)) {
		if (input_.eof()) return - 1;
		input_.clear();
		input_.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
		return - 2;
	}
	return n;
}

bool CommandInput::readCoordinates(int& x, int& y) {
	if (input_ >> x >> y) return true;
	input_.clear();
	input_.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
	return false;
}

std::string CommandInput::bindings() const {
	std::ostringstream out;
	for (const auto& [key, type] : bindings_)
		out << names()[static_cast<int>(type)] << '=' << key << "  ";
	return out.str();
}
