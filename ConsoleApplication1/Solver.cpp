#include "Solver.h"
#include <algorithm>
#include <cstdlib>
#include <functional>
#include <queue>
#include <unordered_map>



struct Node
{
	int f;
	int g;
	unsigned long long key;

	bool operator>(const Node& other) const
	{
		return f > other.f;
	}
};

unsigned long long Solver::encode(const std::vector<int>& field)
{
	unsigned long long key = 0;
	for (int i = 0; i < CELLS; i++) {
		key |= (unsigned long long)(field[i] - 1) << (i * 4); // 4 bits per cell
	}
	return key;
}

std::vector<int> Solver::decode(unsigned long long key)
{
	std::vector<int> field(CELLS);
	for (int i = 0; i < CELLS; i++) {
		field[i] = (int)((key >> (i * 4)) & 15) + 1;
	}
	return field;
}

int Solver::find_empty(const std::vector<int>& field)
{
	for (int i = 0; i < CELLS; i++)
	{
		if (field[i] == EMPTY)
		{
			return i;
		}
	}
	return -1;
}

int Solver::heuristic(const std::vector<int>& field)
{
	int distance = 0;
	for (int i = 0; i < CELLS; i++)
	{
		if (field[i] == EMPTY)
		{
			continue;
		}

		int goal = field[i] - 1;
		distance += abs(i / SIZE - goal / SIZE) + abs(i % SIZE - goal % SIZE); // manhattan distance
	}
	return distance;
}

std::vector<int> Solver::solve(const std::vector<int>& field)
{
	std::vector<int> goal_field(CELLS);
	for (int i = 0; i < CELLS; i++) {
		goal_field[i] = i + 1;
	}

	unsigned long long start = encode(field);
	unsigned long long goal = encode(goal_field);

	std::priority_queue<Node, std::vector<Node>, std::greater<Node>> open;
	std::unordered_map<unsigned long long, int> best_g;
	std::unordered_map<unsigned long long, unsigned long long> parent;

	open.push({ WEIGHT * heuristic(field), 0, start });
	best_g[start] = 0;

	int shift_row[4] = { -1, 1, 0, 0 };
	int shift_col[4] = { 0, 0, -1, 1 };

	while (!open.empty())
	{
		Node node = open.top();
		open.pop();

		if (node.key == goal)
		{
			break;
		}

		if (node.g > best_g[node.key]) // an outdated copy, a shorter way was found later
		{
			continue;
		}

		std::vector<int> current = decode(node.key);
		int empty = find_empty(current);

		for (int k = 0; k < 4; k++)
		{
			int row = empty / SIZE + shift_row[k];
			int col = empty % SIZE + shift_col[k];
			if (row < 0 || row >= SIZE || col < 0 || col >= SIZE)
			{
				continue;
			}

			std::vector<int> next = current;
			std::swap(next[empty], next[row * SIZE + col]);

			unsigned long long next_key = encode(next);
			int g = node.g + 1;

			auto found = best_g.find(next_key);
			if (found != best_g.end() && found->second <= g)
			{
				continue;
			}

			best_g[next_key] = g;
			parent[next_key] = node.key;
			open.push({ g + WEIGHT * heuristic(next), g, next_key });
		}
	}

	std::vector<int> moves;
	if (best_g.find(goal) == best_g.end()) // unsolvable field
	{
		return moves;
	}

	// going back from the goal: the clicked cell is where the empty cell is after the move
	for (unsigned long long key = goal; key != start; key = parent[key])
	{
		moves.push_back(find_empty(decode(key)));
	}
	std::reverse(moves.begin(), moves.end());

	return moves;
}
