#pragma once
#include <SFML/Graphics.hpp>
#include <iostream>
#include <vector>

using namespace sf;

class Game
{
private:
	static const int X = 4;
	static const int Y = 4;
	bool win;

	int correct_field[X][Y];
	int game_field[X][Y];

	std::vector<Texture> textures;
	Sprite sprite[17];

	const float MOVE_TIME = 0.15f; // seconds for one tile move
	bool is_moving;
	int moving_tile;
	Vector2f move_from, move_to;
	Clock move_clock;

	bool check_for_repeate(int);
	bool find_elem(int, int&, int&);
	void generate_field();
	bool is_solvable();
	void set_texture(std::string);
	void fill_sprites();

public:
	int BLOCK_WIDTH;
	int LEFT_INDENT, TOP_INDENT;

	Game(int, int, int);

	bool logic(int, int); // returns true when the field is solved

	void start_game(std::string, std::string, RenderWindow&);
	void draw_field(RenderWindow&);
	bool move_tile(int, int);
	std::vector<int> get_field();
};

