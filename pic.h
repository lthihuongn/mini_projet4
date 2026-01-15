#ifndef PIC_H
#define PIC_H

#include <stdio.h>
#include <stdlib.h>

typedef struct {
    char red;
    char green;
    char blue;
} color;

typedef struct {
    int width;
    int height;
    color** pixels;
} picture;

picture new_pic(int width, int height);
void save_pic(picture* pic, const char* filename);
void set_pixel(picture* pic, int x, int y, color c);
void draw_line(picture* pic, int x1, int y1, int x2, int y2, color c);
void draw_cat_image(picture* pic, const char* filename, color c);




#endif // PIC_H