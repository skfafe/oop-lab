#pragma once
#include <string>

struct ActionResult {
	bool succeeded = false;
	bool endedTurn = false;
	std::string message;
};
