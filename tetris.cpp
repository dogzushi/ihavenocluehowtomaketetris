//bscs26040 - ali raza.
#include "picture.h"
#include "helper.h"
#include <iostream>
using namespace std;

Picture img;

const int ROWS = 20;
const int COLS = 10;
const int CELL = 40;            // each square is 30x30 pixels

int board[ROWS][COLS] = {};     // 0 = empty, 1..7 = a landed block's colour

// colours a rectangle, skips pixels outside the picture
void fillRect(Picture& p, int x, int y, int w, int h, int r, int g, int b) {
	int row = y;
	while (row < y + h) {
		int col = x;
		while (col < x + w) {
			if (row >= 0 && row < p.H && col >= 0 && col < p.W) {
				p.pic[row][col][0] = r;
				p.pic[row][col][1] = g;
				p.pic[row][col][2] = b;
			}
			col++;
		}
		row++;
	}
}

void drawBoard(Picture& p) {
	fillRect(p, 0, 0, p.W, p.H, 20, 20, 30);      // dark background
	int r = 0;
	while (r < ROWS) {
		int c = 0;
		while (c < COLS) {
			fillRect(p, c * CELL + 1, r * CELL + 1, CELL - 2, CELL - 2, 40, 40, 55);
			c++;
		}
		r++;
	}
}

int main() {
	img.W = COLS * CELL;   // 300
	img.H = ROWS * CELL;   // 600

	while (display(img, 60)) {
		if (is_key_pressed('Q')) {
			close_display();
		}
		drawBoard(img);
	}
	return 0;
}