#ifndef PICTURE_H
#define PICTURE_H

struct Picture {
    unsigned char pic[1000][1000][3];   // [row y][column x][colour: 0 = red, 1 = green, 2 = blue]
    int W;                              // width of the picture in use
    int H;                              // height of the picture in use
};


#endif // PICTURE_H
