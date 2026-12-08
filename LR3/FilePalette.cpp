#include "FilePalette.h"
#include <fstream>
#include <stdexcept>

FilePalette::FilePalette(const std::string& filename) {
	std::ifstream in(filename);
	if (!in) throw std::runtime_error("Cannot open " + filename);
	for (auto& mode : tiles_) {
		for (auto& tile : mode) {
			std::string glyph;
			if (!(in >> glyph >> tile.color) || glyph.size() != 1 ||
				glyph[0] < '!' || glyph[0] > '~' ||
				!(tile.color == 0 || (tile.color >= 30 && tile.color <= 37) ||
				  (tile.color >= 90 && tile.color <= 97)))
				throw std::runtime_error("Invalid symbol or color in " + filename);
			tile.symbol = glyph[0];
		}
	}
	std::string extra;
	if (in >> extra) throw std::runtime_error("Unexpected entries in " + filename);
}
