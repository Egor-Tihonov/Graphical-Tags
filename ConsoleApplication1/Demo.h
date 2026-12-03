#pragma once
#include <SFML/Graphics.hpp>
#include <iostream>
#include <queue>
#include "Game.h"

using namespace sf;

// Shows the solution of the field: continuous (with a delay) or step by step (by any key).
class Demo
{
private:
	const float DELAY = 0.5f; // seconds between moves in the continuous mode

	std::queue<int> moves; // cells to click, from the solver
	int total_moves;
	int done_moves;
	bool auto_mode;
	Clock clock;

	Font font;
	Text info;

	void make_step(Game&);

public:
	Demo(std::string);

	void start(Game&, bool);
	void update(Game&);
	void next_step(Game&);
	void draw_info(RenderWindow&);
};
