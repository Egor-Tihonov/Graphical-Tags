#include "Menu.h"
#include <SFML/Graphics.hpp>



Menu::Menu(std::string font_path, std::string background_path, std::string title_text, std::vector<std::string> names, int width, int height)
{
	font.loadFromFile(font_path);

	has_background = !background_path.empty();
	if (has_background) {
		background_texture.loadFromFile(background_path);
		background.setTexture(background_texture);
	}

	shade.setSize(Vector2f(width, height));
	shade.setFillColor(Color(0, 0, 0, 150));

	title.setFont(font);
	title.setString(title_text);
	title.setCharacterSize(110);
	title.setFillColor(Color::White);
	title.setOutlineColor(Color(110, 50, 30));
	title.setOutlineThickness(6);
	center_text(title, width / 2.f, 85);

	int count = names.size();
	items.resize(count);
	buttons.resize(count);
	shadows.resize(count);

	for (int i = 0; i < count; i++) {
		float y = 368 - (count - 1) * 41 + i * 82; // buttons lie on the wooden board of the background

		buttons[i].setSize(Vector2f(400, 62));
		buttons[i].setOrigin(200, 31);
		buttons[i].setPosition(width / 2.f, y);
		buttons[i].setOutlineThickness(4);
		buttons[i].setOutlineColor(Color(110, 50, 30));

		shadows[i] = buttons[i];
		shadows[i].move(5, 5);
		shadows[i].setFillColor(Color(60, 25, 10, 150));
		shadows[i].setOutlineColor(Color(60, 25, 10, 150));

		items[i].setFont(font);
		items[i].setString(names[i]);
		items[i].setCharacterSize(32);
		items[i].setFillColor(Color(60, 30, 20)); // the color of the numbers on the tiles
		center_text(items[i], width / 2.f, y);
	}
}

void Menu::center_text(Text& text, float x, float y)
{
	FloatRect bounds = text.getLocalBounds();
	text.setOrigin(bounds.left + bounds.width / 2, bounds.top + bounds.height / 2);
	text.setPosition(x, y);
}

void Menu::draw_menu(RenderWindow& window)
{
	Vector2i position = Mouse::getPosition(window);

	if (has_background) {
		window.draw(background);
	}
	else
	{
		window.draw(shade);
	}

	window.draw(title);
	for (int i = 0; i < buttons.size(); i++)
	{
		if (buttons[i].getGlobalBounds().contains(position.x, position.y)) { // highlight under the cursor
			buttons[i].setFillColor(Color(255, 205, 90));
		}
		else
		{
			buttons[i].setFillColor(Color(240, 165, 50));
		}

		window.draw(shadows[i]);
		window.draw(buttons[i]);
		window.draw(items[i]);
	}
}

int Menu::check_click(int mouse_x, int mouse_y)
{
	for (int i = 0; i < buttons.size(); i++)
	{
		if (buttons[i].getGlobalBounds().contains(mouse_x, mouse_y))
		{
			return i;
		}
	}

	return -1;
}
