#include <iostream>
#include <vector>
#include <Windows.h>


class Map {
public:
	// Game constructor
	Map(const int HEIGHT, const int WIDTH)
		: field(HEIGHT, std::vector<int>(WIDTH, 0)) // Vector initialization 
	{
		this->HEIGHT = HEIGHT;
		this->WIDTH = WIDTH;
	} 

	//Color code set
	void set(int x, int y, int colorCode) {
		field[y][x] = colorCode;
	}

	//Game display
	void display() {
		for (int i = 0; i < HEIGHT; i++) {
			for (int j = 0; j < WIDTH; j++) {
				switch (field[i][j]) {
				// Color code checking and pixel draw
				case 0:
					pixelDraw(hConsole, 2*j, i, 240);
					pixelDraw(hConsole, 2*j+1, i, 240);
					break;
				case 1:
					pixelDraw(hConsole, 2 * j, i, 48);
					pixelDraw(hConsole, 2 * j + 1, i, 48);
					break;
				}
			}
		}
	}
private:
	HANDLE hConsole = GetStdHandle(STD_OUTPUT_HANDLE); // Console
	std::vector<std::vector<int>> field; // Field vector

	// Field sizes
	int HEIGHT = 10;
	int WIDTH = 10;

	// Pixel methods
	void CursorPosition(HANDLE hConsole, int x, int y) {
		COORD pos{ static_cast<SHORT>(x), static_cast<SHORT>(y) };
		SetConsoleCursorPosition(hConsole, pos);
	}
	void pixelDraw(HANDLE hConsole, int x, int y, WORD color, char symbol = ' ') {
		SetConsoleTextAttribute(hConsole, color);
		CursorPosition(hConsole, x, y);
		std::cout << symbol;
		
		SetConsoleTextAttribute(hConsole, 7); // Standart console color
	}
};