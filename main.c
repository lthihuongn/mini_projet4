# include "pic.h"
# include "vector.h"

int main() {
    int width = 500;
    int height = 500;

    picture pic = new_pic(width, height);
    color white = {255, 255, 255};
    color red = {255, 0, 0};
    for (int y = 0; y < height; y++) {
        for (int x = 0; x < width; x++) {
            set_pixel(&pic, x, y, white);
        }
    }

    //1) test
    /*draw_image(&pic, "kang.txt", red);
    save_pic(&pic, "cat.ppm");*/

    //2) test
    vector* head = NULL;
    head = read_vector_file("cat.txt");
    draw_vector(head, &pic, red);
    save_pic(&pic, "vectors.ppm");

    //3) test




    return 0;
}