#pragma once
#include "IGame.h"
#include "ConsoleRenderer.h"
#include "SaveSystem.h"
#include "CommandInput.h"
#include <istream>
#include <memory>
#include <string>

class Application {
public:
	explicit Application(std::istream& input);
	void run();
private:
	ConsoleRenderer renderer_;
	SaveSystem saves_;
	std::unique_ptr<StandardPalette> palette_;

	template<class Palette>
	void selectPalette() {
		palette_ = std::make_unique<Palette>();
	}

	void settings();
	void log(Event event, const std::string& message);
	std::unique_ptr<Logger> logger_;
	bool loadGame();
	void play();
	CommandInput input_;
	std::unique_ptr<IGame> game_;
	const std::string savePath_ = "savegame.txt";
};
