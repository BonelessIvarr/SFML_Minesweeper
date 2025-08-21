#include <SFML/Graphics.hpp>
#include <time.h>

using namespace sf;

int main()
{
	srand(time(0));
	RenderWindow window(VideoMode({ 400, 400 }), "Minesweeper");

	int w = 32;
	int gridLogic[12][12];
	int gridView[12][12];

	Texture t;
	t.loadFromFile("S:\\dev\\OwnProjectsCPP\\SFML_Minesweeper\\images\\tiles.jpg");
	Sprite s(t);

	for (int i = 0; i < 10; ++i) {
		for (int j = 0; j < 10; ++j) {
			gridView[i][j] = 10;
			if (rand() % 5 == 0) gridLogic[i][j] = 9;
			else gridLogic[i][j] = 0;

		}
	}

	for (int i = 0; i < 10; ++i) {
		for (int j = 0; j < 10; ++j) {
			int n = 0;
			if (gridLogic[i][j] == 9) continue;
			if (gridLogic[i + 1][j] == 9) n++;
			if (gridLogic[i][j + 1] == 9) n++;
			if (gridLogic[i - 1][j] == 9) n++;
			if (gridLogic[i][j - 1] == 9) n++;
			if (gridLogic[i + 1][j + 1] == 9) n++;
			if (gridLogic[i - 1][j - 1] == 9) n++;
			if (gridLogic[i - 1][j + 1] == 9) n++;
			if (gridLogic[i + 1][j - 1] == 9) n++;
			gridLogic[i][j] = n;
		}
	}

	while (window.isOpen())
	{

		Vector2i pos = Mouse::getPosition(window);
		int x = pos.x / w;
		int y = pos.y / w;


		while (const std::optional event = window.pollEvent())
		{
			if (event->is<Event::Closed>())	
				window.close();

			if (event->is<Event::MouseButtonPressed>()) {
				if (const auto* mouseEvent = event->getIf<Event::MouseButtonPressed>()) {
					if (mouseEvent->button == Mouse::Button::Left) {
						gridView[x][y] = gridLogic[x][y];
					}
					else if (mouseEvent->button == Mouse::Button::Right) {
						gridView[x][y] = 11;
					}
				}
			
			}
		}

		window.clear(Color::White);
		for (int i = 0; i < 10; ++i) {
			for (int j = 0; j < 10; ++j) {
				
				s.setTextureRect(IntRect({ gridView[i][j] * w, 0 }, { w, w }));
				s.setPosition({ float(i * w),  float(j * w) });
				window.draw(s);
			}
		}

		window.display();
	}
}