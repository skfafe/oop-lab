#pragma once
#include <array>
#include <string>

#include "TileStyle.h"

class StandardPalette {
public:
	virtual TileStyle style(int mode, int entity, bool statusCell) const;
	virtual ~StandardPalette() = default;
};
