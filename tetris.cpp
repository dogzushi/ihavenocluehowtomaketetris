#include "picture.h"
#include "helper.h"
#include <iostream>
using namespace std;
//bscs26040 - ali raza;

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
    int y = 0;
    while (y < square ) {
        int x = 0 ;
        while (x < square ) {
            img.pic[Sy + y][Sx + x][0] = r;
            img.pic[Sy + y][Sx + x][1] = g;
            img.pic[Sy + y][Sx + x][2] = b;
            x++;
        }
        y++;
    }
}

int main() {
    img.W = 300;
    img.H = 600;

    cout << "Q: quit\n";

    while (display(img, 60)) {
        if (is_key_pressed('Q')) {
            close_display();
        }

        singleSq(img, 0,0, 255, 0, 0);
        singleSq(img, 0,1 , 255, 255, 255);

    }

    return 0;
}

