#pragma once
#include <vector>

class Cell {
public:
	Cell();
	~Cell();
	bool isPassable() const;
	void setPassable(bool value);
	void addStatus(int type);
	int getStatusCount() const;
	const std::vector<int>& getStatuses() const;
	int takeRandomStatus();

private:
	bool passable_;
	std::vector<int> statuses_;
};
