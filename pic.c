#include "pic.h"
#include <string.h>

picture new_pic(int width, int height) {
    picture pic;
    pic.width = width;
    pic.height = height;
    pic.pixels = (color**)malloc(height * sizeof(color*));
    for (int i = 0; i < height; i++) {
        pic.pixels[i] = (color*)malloc(width * sizeof(color));
    }  
    return pic;

}

void save_pic(picture* pic, const char* filename) {
    
    // chemin ./images
    char fullpath[512];
    snprintf(fullpath, sizeof(fullpath), "images/%s", filename);
    
    FILE *f = fopen(fullpath, "wb");
    if (!f) {
        perror("Erreur ouverture fichier");
        return;
    }

    // en-tete PPM
    fprintf(f, "P6\n%d %d\n255\n", pic->width, pic->height);

    // Pixels en binaire
    for (int i = 0; i < pic->height; i++) {
        fwrite(pic->pixels[i], sizeof(color), pic->width, f);
    }

    fclose(f);
}

void set_pixel(picture* pic, int x, int y, color c) {

    if (x >= 0 && x < pic->width && y >= 0 && y < pic->height) {
        pic->pixels[y][x] = c;
    }

}

void draw_line(picture* pic, int x1, int y1, int x2, int y2, color c) {
    // n pixels à tracer
    int dx = abs(x2 - x1); //abs = valeur absolue
    int dy = abs(y2 - y1);
    int n = (dx > dy ? dx : dy) + 1; // = n = max(|x1-x2|, |y1-y2|) + 1

    /*int n = 0;
    if (dx >= dy) {
        n = dx + 1;
    } else {
        n = dy + 1;
    }*/
    
    //tracer  n pixels
    for (int i = 0; i < n; i++) {
        int x = (n == 1) ? x1 : x1 + (x2 - x1) * i / (n - 1);
        int y = (n == 1) ? y1 : y1 + (y2 - y1) * i / (n - 1);
        set_pixel(pic, x, y, c);
    }
}

void draw_image(picture* pic, const char* filename, color c){
    FILE* f = fopen(filename, "r");
    if (!f) {
        perror("Erreur ouverture fichier");
        return;
    }

    double x1, y1, x2, y2; // valeurs de .txt sont des flottants
    while (fscanf(f, "%lf %lf %lf %lf", &x1, &y1, &x2, &y2) == 4) {
        draw_line(pic, (int)x1, (int)y1, (int)x2, (int)y2, c);
    }

    fclose(f);
}