#pragma once
#include "Palette.h"

class FilePalette final : public StandardPalette {
public:
	explicit FilePalette(const std::string& filename = "palette.txt");
	TileStyle style(int mode, int entity, bool) const override { return tiles_[mode][entity]; }
private:
	std::array<std::array<TileStyle, 7>, 4> tiles_{};
};
