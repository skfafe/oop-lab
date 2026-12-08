#include "Palette.h"
#include <fstream>
#include <stdexcept>

TileStyle StandardPalette::style(int mode, int entity, bool statusCell) const {
	constexpr char symbols[] = ".#!*PET";
	int color = 0;
	if (mode == 1 && entity == 5) color = 91;
	if (mode == 2 && entity == 1) color = 93;
	if (mode == 3 && statusCell) color = 95;
	return {symbols[entity], color};
}
