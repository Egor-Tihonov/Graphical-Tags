#pragma once
#include <SFML/Graphics.hpp>
#include <iostream>
#include <vector>

using namespace sf;

class Menu
{
private:
	Font font;
	Texture background_texture;
	Sprite background;
	bool has_background;
	RectangleShape shade; // dims the game under the menu when there is no background

	Text title;
	std::vector<Text> items;
	std::vector<RectangleShape> buttons;
	std::vector<RectangleShape> shadows;

	void center_text(Text&, float, float);

public:
	// main menu items
	static const int START = 0;
	static const int DEMO_AUTO = 1;
	static const int DEMO_STEP = 2;
	static const int EXIT = 3;

	// victory menu items
	static const int PLAY_AGAIN = 0;
	static const int TO_MENU = 1;

	// font, background ("" - draw over the game), title, item names, window width and height
	Menu(std::string, std::string, std::string, std::vector<std::string>, int, int);

	void draw_menu(RenderWindow&);
	int check_click(int, int);
};
