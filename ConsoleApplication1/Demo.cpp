#include "Demo.h"
#include "Solver.h"
#include <SFML/Graphics.hpp>
#include <string>



Demo::Demo(std::string font_path)
{
	font.loadFromFile(font_path);

	info.setFont(font);
	info.setCharacterSize(28);
	info.setFillColor(Color::White);
	info.setOutlineColor(Color::Black);
	info.setOutlineThickness(2);
	info.setPosition(20, 20);

	total_moves = 0;
	done_moves = 0;
	auto_mode = true;
}

void Demo::start(Game& game, bool is_auto)
{
	Solver solver;
	std::vector<int> solution = solver.solve(game.get_field());

	moves = std::queue<int>();
	for (int i = 0; i < solution.size(); i++) {
		moves.push(solution[i]);
	}

	total_moves = solution.size();
	done_moves = 0;
	auto_mode = is_auto;
	clock.restart();
}

void Demo::make_step(Game& game)
{
	if (moves.empty()) {
		return;
	}

	int cell = moves.front();
	moves.pop();
	game.move_tile(cell % 4, cell / 4); // the same as a click on the cell
	done_moves++;
}

void Demo::update(Game& game)
{
	if (auto_mode && clock.getElapsedTime().asSeconds() >= DELAY) {
		make_step(game);
		clock.restart();
	}
}

void Demo::next_step(Game& game)
{
	if (!auto_mode) {
		make_step(game);
	}
}

void Demo::draw_info(RenderWindow& window)
{
	std::string text;
	if (moves.empty()) {
		text = "Solved in " + std::to_string(total_moves) + " moves. Esc - menu";
	}
	else if (auto_mode) {
		text = "Auto demo: move " + std::to_string(done_moves) + " / " + std::to_string(total_moves) + ". Esc - menu";
	}
	else
	{
		text = "Step demo: move " + std::to_string(done_moves) + " / " + std::to_string(total_moves) + ". Any key - next move, Esc - menu";
	}

	info.setString(text);
	window.draw(info);
}
