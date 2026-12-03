#include "Game.h"
#include <SFML/Graphics.hpp>
#include <cstdlib>
#include <cstring>
#include <numeric>
#include <time.h>
#include <utility>



Game::Game(int size_of_tile, int left_indent, int top_indent)
{
	LEFT_INDENT = left_indent;
	TOP_INDENT = top_indent;
	game_field[X][Y] = { 0 };
	win = false;
	is_moving = false;
	moving_tile = 0;

	BLOCK_WIDTH = size_of_tile;

	for (int i = 0; i < X; i++) {
		for (int j = 0; j < Y; j++) {
			correct_field[i][j] = 1 + j + i * X;
		}
	}
}

void Game::start_game(std::string tiles, std::string background, RenderWindow& window)
{
	if (textures.empty()) { // textures are loaded once, the field is new on every start
		set_texture(background);
		set_texture(tiles);
		fill_sprites();
	}

	for (int i = 0; i < X; i++)
	{
		memset(game_field[i], 0, sizeof(int) * X);
	}

	is_moving = false;
	generate_field();
	draw_field(window);
}

void Game::draw_field(RenderWindow& window)
{
	int numb = 0;
	sprite[numb].setTexture(textures[numb]);
	window.draw(sprite[0]);
	for (int i = 0; i < 4; i++) {
		for (int j = 0; j < 4; j++)
		{
			numb = game_field[i][j];
			if (is_moving && numb == moving_tile) { // drawn last, on top of the others
				continue;
			}
			sprite[numb].setPosition(j * BLOCK_WIDTH + LEFT_INDENT, i * BLOCK_WIDTH + TOP_INDENT);
			window.draw(sprite[numb]);
		}
	}

	if (is_moving) {
		float t = move_clock.getElapsedTime().asSeconds() / MOVE_TIME;
		if (t >= 1) {
			t = 1;
			is_moving = false;
		}

		t = t * t * (3 - 2 * t); // smooth start and stop
		sprite[moving_tile].setPosition(move_from + (move_to - move_from) * t);
		window.draw(sprite[moving_tile]);
	}
}

bool Game::check_for_repeate(int a)
{
	for (int i = 0; i < X; i++)
	{
		for (int j = 0; j < Y; j++)
		{
			if (game_field[i][j] == a && a == 0) // if a is 0 we allow to stay
			{
				return true;
			}
			else if (game_field[i][j] == a)
			{
				return false;
			}
		}
	}
	return true;
}

bool Game::find_elem(int a, int& xa, int& ya)
{

	for (int i = 0; i < X; i++)
	{
		for (int j = 0; j < X; j++)
		{
			if (game_field[i][j] == a)
			{
				xa = i;
				ya = j;
				return 1;
			}
		}
	}

	return 0;
}

void Game::generate_field()
{
	int new_value = 0;
	bool a = false;

	srand(time(0));
	for (int i = 0; i < X; i++)
	{
		for (int j = 0; j < Y; j++)
		{
			do
			{
				new_value = 1 + rand() % 16;
				a = check_for_repeate(new_value);
			} while (!a);

			game_field[i][j] = new_value;
		}
	}

	if (!is_solvable()) { // swapping two tiles changes the parity and makes the field solvable
		int xa = 0, ya = 0, xb = 0, yb = 0;
		find_elem(1, xa, ya);
		find_elem(2, xb, yb);
		std::swap(game_field[xa][ya], game_field[xb][yb]);
	}
}

bool Game::is_solvable()
{
	std::vector<int> tiles;
	int empty_row = 0;

	for (int i = 0; i < X; i++)
	{
		for (int j = 0; j < Y; j++)
		{
			if (game_field[i][j] == 16)
			{
				empty_row = i;
			}
			else
			{
				tiles.push_back(game_field[i][j]);
			}
		}
	}

	int inversions = 0;
	for (int i = 0; i < tiles.size(); i++)
	{
		for (int j = i + 1; j < tiles.size(); j++)
		{
			if (tiles[i] > tiles[j])
			{
				inversions++;
			}
		}
	}

	// 4x4 board: solvable when inversions + row of the empty cell (from the top) is odd
	return (inversions + empty_row) % 2 == 1;
}

std::vector<int> Game::get_field()
{
	std::vector<int> field;
	for (int i = 0; i < X; i++)
	{
		for (int j = 0; j < Y; j++)
		{
			field.push_back(game_field[i][j]);
		}
	}
	return field;
}


bool Game::logic(int mouse_x, int mouse_y)
{
	win = move_tile(mouse_x, mouse_y);
	return win;
}

void Game::set_texture(std::string path)
{
	Texture new_texture;
	new_texture.loadFromFile(path);
	textures.push_back(new_texture);
}

void Game::fill_sprites()
{
	for (int i = 0, n = 1; i < X; i++) {
		for (int j = 0; j < X; j++)
		{
			sprite[n].setTexture(textures[1]);
			sprite[n].setTextureRect(sf::IntRect(j * BLOCK_WIDTH, i * BLOCK_WIDTH, BLOCK_WIDTH, BLOCK_WIDTH));
			n++;
		}
	}
}

bool Game::move_tile(int mouse_x, int mouse_y) {
	int xa = 0, ya = 0;

	bool ok = find_elem(16, xa, ya);
	if (!ok) {
		return 0;
	}

	if ((game_field[mouse_y - 1][mouse_x] == 16 && mouse_y - 1 >= 0) || (game_field[mouse_y + 1][mouse_x] == 16 && mouse_y + 1 <= 3) || (game_field[mouse_y][mouse_x + 1] == 16 && mouse_x + 1 <= 3) || (game_field[mouse_y][mouse_x - 1] == 16 && mouse_x - 1 >= 0))
	{
		moving_tile = game_field[mouse_y][mouse_x]; // animate from the clicked cell to the empty one
		move_from = Vector2f(mouse_x * BLOCK_WIDTH + LEFT_INDENT, mouse_y * BLOCK_WIDTH + TOP_INDENT);
		move_to = Vector2f(ya * BLOCK_WIDTH + LEFT_INDENT, xa * BLOCK_WIDTH + TOP_INDENT);
		is_moving = true;
		move_clock.restart();

		game_field[xa][ya] = game_field[mouse_y][mouse_x]; // move numbers
		game_field[mouse_y][mouse_x] = 16;

	}
	else
	{
		return 0;
	}

	for (int i = 0; i < X; i++)
	{
		for (int j = 0; j < Y; j++)
		{
			if (game_field[i][j] != correct_field[i][j])
			{
				return 0;
			}
		}
	}
	return 1;
}