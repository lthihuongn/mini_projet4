# include "pic.h"

int main() {
    int width = 500;
    int height = 500;

    picture pic = new_pic(width, height);
    color red = {255, 0, 0};
    for (int y = 0; y < height; y++) {
        for (int x = 0; x < width; x++) {
            set_pixel(&pic, x, y, red);
        }
    }
    draw_cat_image(&pic, "cat.txt", red);
    save_pic(&pic, "cat.ppm");
    return 0;
}