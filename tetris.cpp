#include "picture.h"
#include "helper.h"
#include <iostream>
using namespace std;
//bscs26040 - ali raza;

Picture img; 

void onlyBrush(Picture& img, int px, int py, int r, int g, int b) {
    if (px >= 0 && px < img.W && py >= 0 && py < img.H) {
        img.pic[py][px][0] = r;
        img.pic[py][px][1] = g;
        img.pic[py][px][2] = b;
    }
}

int main() {
    img.W = 1000;
    img.H = 1000;

    cout << "Q: quit\n";

    while (display(img, 60)) {
        if (is_key_pressed('Q')) {
            close_display();   
        }
       
    }

    return 0;
}

