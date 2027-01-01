//bscs26040 - ali raza;
#include "picture.h"
#include "helper.h"
#include <iostream>
#include <cstdlib>
using namespace std;

Picture img; 

const int square = 30;
const int cols = 10;
const int rows = 20;

void onlyBrush(Picture& img, int px, int py, int r, int g, int b) {
    if (px >= 0 && px < img.W && py >= 0 && py < img.H) {
        img.pic[py][px][0] = r;
        img.pic[py][px][1] = g;
        img.pic[py][px][2] = b;
    }
}

void singleSq(Picture& img, int row, int col, int r, int g, int b) {
    if (row < 0 || row >= rows || col < 0 || col >= cols) {
        return;
    }
    int Sx = col * square;
    int Sy = row * square;
    int y = 1;
    while (y <  square) {
        int x = 1;
        while (x < square) {
            img.pic[Sy + y][Sx + x][0] = r;
            img.pic[Sy + y][Sx + x][1] = g;
            img.pic[Sy + y][Sx + x][2] = b;
            x++;
        }
        y++;
    }
}
int board[rows * cols] = {};
int colors[8][3] = {
    { 45,  38,  35 },
    { 120, 170, 160 },
    { 220, 190, 110 },
    { 170, 110, 140 },
    { 130, 160,  90 },
    { 200, 100,  80 },
    { 90, 110, 150 },
    { 210, 140,  80 }
};

void boardRef(Picture& img){
    int row = 0;
    while (row < rows) {
        int col = 0;
        while (col < cols) {
            int note = board[row * cols + col];
            singleSq(img, row, col, colors[note][0], colors[note][1], colors[note][2]);
            col++;
        }
        row++;
    }
}

int pieces[7][4][4] = {
    { { 0, 15,  0,  0 },{ 2,  2,  2,  2 },{ 0,  0, 15,  0 },{ 4,  4,  4,  4 } },
    { { 6,  6,  0,  0 },{ 6,  6,  0,  0 },{ 6,  6,  0,  0 },{ 6,  6,  0,  0 } },
    { { 4, 14,  0,  0 },{ 4,  6,  4,  0 },{ 0, 14,  4,  0 },{ 4, 12,  4,  0 } },
    { { 6, 12,  0,  0 },{ 4,  6,  2,  0 },{ 0,  6, 12,  0 },{ 8, 12,  4,  0 } },
    { { 12,  6,  0,  0 },{ 2,  6,  4,  0 },{ 0, 12,  6,  0 },{ 4, 12,  8,  0 } },
    { { 8, 14,  0,  0 },{ 6,  4,  4,  0 },{ 0, 14,  2,  0 },{ 4,  4, 12,  0 } },
    { { 2, 14,  0,  0 },{ 4,  4,  6,  0 },{ 0, 14,  8,  0 },{ 12,  4,  4,  0 } }
};


void eachPeace(Picture& img, int type, int turn, int row, int col) {
    int r = 0;
    while (r < 4) {
        int piece = pieces[type][turn][r];
        int  c = 3;
        while (c >= 0) {
            if (piece % 2 == 1) {
                singleSq(img, row + r, col + c, colors[type + 1][0], colors[type + 1][1], colors[type + 1][2]);
            }
            piece = piece / 2;
            c--;
        }
        r++;
    }
}
int whatsFalling = 0;
int whichRow = 2;
int whichCol = 2;
int turning = 0;
bool gameOver = false;
int score = 0;
bool canGo(int type, int turn, int row,  int col) {
    int r = 0;
    while (r < 4) {
        int piece = pieces[type][turn][r];
        int c = 3;
        while (c >= 0) {
            if (piece % 2 == 1) {
                int bordR = row + r;
                int bordC = col + c;
                if (bordC < 0 || bordC >= cols || bordR >= rows) {
                    return false;
                }
                if (bordR >= 0 && board[bordR * cols + bordC] != 0) {
                    return false;
                }
            }
                piece = piece / 2;
                c--;
            }
          
        r++;
    }
    return true;
}

void placed(int type, int turn, int row, int col) {
    int r = 0;
    while (r < 4) {
        int piece = pieces[type][turn][r];
        int c = 3;
        while (c >= 0) {
            if (piece % 2 == 1) {
                int bordR = row + r;
                int bordC = col + c;
                if (bordR >= 0 && bordR < rows && bordC >= 0 && bordC < cols) {
                    board[bordR * cols + bordC] = type + 1;
                }
            }
            piece = piece / 2;
            c--;
        }
        r++;
    }
}

void randomPeaces() {
    srand((get_time() * 1000) + rand());
    whatsFalling = rand() % 7;
    turning = 0;
    whichRow = 0;
    whichCol = 5;
}

int clearRows() {
    int cleared = 0;
    int row = rows - 1;
    while (row >= 0) {
        int filled = 0;
        int col = 0;
        while (col < cols) {
            if (board[row * cols + col] != 0) {
                filled++;
            }
            col++;
        }
        if (filled == cols) {
            int i = row * cols + cols - 1;
            while (i >= cols) {
                board[i] = board[i - cols];
                i--;
            }
            i = 0;
            while (i < cols) {
                board[i] = 0;
                i++;
            }
            cleared++;
        }
        else {
            row--;
        }
    }
    return cleared;
}

void addScore(int cleared) {
    if (cleared == 1) {
        score = score + 40;
    }
    else if (cleared == 2) {
        score = score + 100;
    }
    else if (cleared == 3) {
        score = score + 300;
    }
    else if (cleared == 4) {
        score = score + 1200;
    }
    if (cleared > 0) {
        cout << "Score: " << score << endl;
    }
}


int main() {
    img.W = 300;
    img.H = 600;
    int y = 0;
    while (y < img.H) {
        int x = 0;
        while (x < img.W) {
            img.pic[y][x][0] = 30;
            img.pic[y][x][1] = 25;
            img.pic[y][x][2] = 22;
            x++;
        }
        y++;
    }

    float falling = 0;
    cout << "Q: quit\n";
   
    while (display(img, 60)) {
        if (gameOver == true) {
            continue;
        }
        if (is_key_pressed('Q')) {
            close_display();
        };
        if (is_key_pressed(263) && canGo(whatsFalling, turning, whichRow, whichCol - 1)) {
            whichCol--;
        }
        if (is_key_pressed(262) && canGo(whatsFalling, turning, whichRow, whichCol + 1)) {
            whichCol++;
        }
        if (is_key_pressed(265)) {
            int nextTurn = (turning + 1) % 4;
            if (canGo(whatsFalling, nextTurn, whichRow, whichCol)) {
                turning= nextTurn;
            }
        }
        if (get_time() - falling >= 0.2) {
            if (canGo(whatsFalling, turning, whichRow + 1, whichCol)) {
                whichRow++;
            }
            else {
                placed(whatsFalling, turning, whichRow, whichCol);
               int cleared = clearRows();
               addScore(cleared);
                randomPeaces();
                if (canGo(whatsFalling,turning, whichRow, whichCol) == false) {
                    gameOver = true;
                    cout << "GAME OVER. Final score: " << score << endl;
                }   
            }
            falling = get_time();
        }
        boardRef(img);

        eachPeace(img,whatsFalling, turning, whichRow, whichCol);
    }

    return 0;

}

