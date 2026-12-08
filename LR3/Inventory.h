#pragma once
#include <vector>
#include <string>

class Robot;

class Inventory {
public:
	void addItem(int type);
	const std::vector<int>& items() const;
	void restoreItems(const std::vector<int>& items);
	int getCount() const;
	int getItem(int index) const;
	const char* getItemName(int type) const;
	bool useItem(int index, Robot& player);

private:
	std::vector<int> items_;
};
