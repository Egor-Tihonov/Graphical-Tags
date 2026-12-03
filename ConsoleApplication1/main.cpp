#include <iostream>
#include "Game.h"
#include "Menu.h"
#include "Demo.h"

using namespace sf;

enum State { MENU, PLAY, DEMO, VICTORY };

int main()
{
	RenderWindow window(sf::VideoMode(1277, 741), "Tags");
	window.setFramerateLimit(60);

	Game game(82, 474, 206);
	Menu menu("./DejaVuSans.ttf", "./Board.png", "Tags", { "Start game", "Demo: auto", "Demo: step by step", "Exit" }, 1277, 741);
	Menu victory_menu("./DejaVuSans.ttf", "", "Victory!", { "Play again", "Menu" }, 1277, 741);
	Demo demo("./DejaVuSans.ttf");
	State state = MENU;

	while (window.isOpen())
	{

		sf::Event event;
		while (window.pollEvent(event))
		{
			if (event.type == event.Closed) {
				window.close();
			}

			if (event.type == event.KeyPressed) {
				if (event.key.code == Keyboard::Escape) {
					state = MENU;
				}
				else if (state == DEMO) {
					demo.next_step(game);
				}
			}

			if (event.type == event.MouseButtonPressed) {
				if (event.key.code == sf::Mouse::Left) {
					Vector2i position = Mouse::getPosition(window);

					if (state == MENU) {
						int item = menu.check_click(position.x, position.y);
						if (item == Menu::START) {
							game.start_game("./Tiles.png", "./Board.png", window);
							state = PLAY;
						}
						else if (item == Menu::DEMO_AUTO || item == Menu::DEMO_STEP) {
							game.start_game("./Tiles.png", "./Board.png", window);
							demo.start(game, item == Menu::DEMO_AUTO);
							state = DEMO;
						}
						else if (item == Menu::EXIT) {
							window.close();
						}
					}
					else if (state == PLAY) {
						int mouse_x = (position.x - game.LEFT_INDENT) / game.BLOCK_WIDTH;
						int mouse_y = (position.y - game.TOP_INDENT) / game.BLOCK_WIDTH;

						bool is_win = game.logic(mouse_x, mouse_y);
						if (is_win) {
							state = VICTORY;
						}
					}
					else if (state == VICTORY) {
						int item = victory_menu.check_click(position.x, position.y);
						if (item == Menu::PLAY_AGAIN) {
							game.start_game("./Tiles.png", "./Board.png", window);
							state = PLAY;
						}
						else if (item == Menu::TO_MENU) {
							state = MENU;
						}
					}
				}
			}
		}

		if (!window.isOpen()) {
			break;
		}

		if (state == MENU) {
			menu.draw_menu(window);
		}
		else if (state == PLAY) {
			game.draw_field(window);
		}
		else if (state == VICTORY) {
			game.draw_field(window);
			victory_menu.draw_menu(window);
		}
		else
		{
			demo.update(game);
			game.draw_field(window);
			demo.draw_info(window);
		}
		window.display();
	}
	return 0;
}
