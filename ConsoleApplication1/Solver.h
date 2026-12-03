#pragma once
#include <vector>

// Finds a solution for the 4x4 field with weighted A*.
// The solution is not always the shortest, but it is found fast.
class Solver
{
private:
	static const int SIZE = 4;
	static const int CELLS = 16;
	static const int EMPTY = 16;
	const int WEIGHT = 2; // > 1 makes the search faster and the solution a bit longer

	unsigned long long encode(const std::vector<int>&);
	std::vector<int> decode(unsigned long long);
	int find_empty(const std::vector<int>&);
	int heuristic(const std::vector<int>&);

public:
	// field: 16 numbers row by row, 16 is the empty cell.
	// returns the cells (row * 4 + column) to click one after another
	std::vector<int> solve(const std::vector<int>&);
};
