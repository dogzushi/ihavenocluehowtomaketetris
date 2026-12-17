//bscs26040 - ali raza.
#include "picture.h"
#include "helper.h"
#include <iostream>
#include <cstdlib>
using namespace std;

Picture img;

const int ROWS = 20;
const int COLS = 10;
const int CELL = 30;

int board[ROWS][COLS] = {};

int colours[8][3] = {
	{ 40,  40,  55 },
	{ 0, 230, 230 },
	{ 230, 230,   0 },
	{ 160,  32, 230 },
	{ 32, 208,  64 },
	{ 230,  32,  32 },
	{ 32,  80, 230 },
	{ 230, 138,   0 }
};

int shapes[7][4][4] = {
	{ { 0,0,0,0 },{ 1,1,1,1 },{ 0,0,0,0 },{ 0,0,0,0 } },
	{ { 0,1,1,0 },{ 0,1,1,0 },{ 0,0,0,0 },{ 0,0,0,0 } },
	{ { 0,1,0,0 },{ 1,1,1,0 },{ 0,0,0,0 },{ 0,0,0,0 } },
	{ { 0,1,1,0 },{ 1,1,0,0 },{ 0,0,0,0 },{ 0,0,0,0 } },
	{ { 1,1,0,0 },{ 0,1,1,0 },{ 0,0,0,0 },{ 0,0,0,0 } },
	{ { 1,0,0,0 },{ 1,1,1,0 },{ 0,0,0,0 },{ 0,0,0,0 } },
	{ { 0,0,1,0 },{ 1,1,1,0 },{ 0,0,0,0 },{ 0,0,0,0 } }
};

struct Piece {
	int shape[4][4];
	int type;
	int x;
	int y;
};

Piece current;
bool gameOver = false;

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

void drawCell(Picture& p, int r, int c, int value) {
	fillRect(p, c * CELL + 1, r * CELL + 1, CELL - 2, CELL - 2,
		colours[value][0], colours[value][1], colours[value][2]);
}

void drawBoard(Picture& p) {
	fillRect(p, 0, 0, p.W, p.H, 20, 20, 30);
	int r = 0;
	while (r < ROWS) {
		int c = 0;
		while (c < COLS) {
			drawCell(p, r, c, board[r][c]);
			c++;
		}
		r++;
	}
}

void drawPiece(Picture& p, Piece& pc) {
	int r = 0;
	while (r < 4) {
		int c = 0;
		while (c < 4) {
			if (pc.shape[r][c] == 1) {
				drawCell(p, pc.y + r, pc.x + c, pc.type);
			}
			c++;
		}
		r++;
	}
}

bool canPlace(Piece& pc, int newX, int newY) {
	int r = 0;
	while (r < 4) {
		int c = 0;
		while (c < 4) {
			if (pc.shape[r][c] == 1) {
				int boardR = newY + r;
				int boardC = newX + c;
				if (boardC < 0 || boardC >= COLS || boardR >= ROWS) {
					return false;
				}
				if (boardR >= 0 && board[boardR][boardC] != 0) {
					return false;
				}
			}
			c++;
		}
		r++;
	}
	return true;
}

void lockPiece(Piece& pc) {
	int r = 0;
	while (r < 4) {
		int c = 0;
		while (c < 4) {
			if (pc.shape[r][c] == 1) {
				int boardR = pc.y + r;
				int boardC = pc.x + c;
				if (boardR >= 0 && boardR < ROWS && boardC >= 0 && boardC < COLS) {
					board[boardR][boardC] = pc.type;
				}
			}
			c++;
		}
		r++;
	}
}

void spawnPiece() {
	srand((int)(get_time() * 1000) + rand());
	int t = rand() % 7;
	current.type = t + 1;
	int r = 0;
	while (r < 4) {
		int c = 0;
		while (c < 4) {
			current.shape[r][c] = shapes[t][r][c];
			c++;
		}
		r++;
	}
	current.x = 3;
	current.y = 0;
	if (canPlace(current, current.x, current.y) == false) {
		gameOver = true;
	}
}

int main() {
	img.W = COLS * CELL;
	img.H = ROWS * CELL;

	spawnPiece();
	double lastFall = 0;

	while (display(img, 60)) {
		if (is_key_pressed('Q')) {
			close_display();
		}

		if (gameOver == false) {
			double now = get_time();
			if (now - lastFall >= 0.5) {
				if (canPlace(current, current.x, current.y + 1)) {
					current.y++;
				}
				else {
					lockPiece(current);
					spawnPiece();
				}
				lastFall = now;
			}
		}

		drawBoard(img);
		if (gameOver == false) {
			drawPiece(img, current);
		}
	}
	return 0;
}