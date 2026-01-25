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
    /*draw_image(&pic, "cat.txt", red);
    save_pic(&pic, "cat.ppm");*/

    //2) test
    vector* head = read_vector_file("cat.txt");
    draw_vector(head, &pic, red);
    save_pic(&pic, "cat_vectors.ppm");

    
    //3) test
    //scale_vector()
    for (int y = 0; y < height; y++) {
        for (int x = 0; x < width; x++) {
            set_pixel(&pic, x, y, white);
        }
    }
    vector* cat_scaled = read_vector_file("cat.txt");
    scale_vector(cat_scaled, 0.5);
    draw_vector(cat_scaled, &pic, red);
    save_pic(&pic, "cat_scaled.ppm");

    //shift_vector()
    for (int y = 0; y < height; y++) {
        for (int x = 0; x < width; x++) {
            set_pixel(&pic, x, y, white);
        }
    }
    vector* cat_shifted = read_vector_file("cat.txt");
    shift_vector(cat_shifted, 150, 100);
    draw_vector(cat_shifted, &pic, red);
    save_pic(&pic, "cat_shifted.ppm");

    //flip_vector()
    for (int y = 0; y < height; y++) {
        for (int x = 0; x < width; x++) {
            set_pixel(&pic, x, y, white);
        }
    }
    vector* cat_flipped = read_vector_file("cat.txt");
    flip_vector(cat_flipped);
    shift_vector(cat_flipped, 400, 100);
    draw_vector(cat_flipped, &pic, red);
    save_pic(&pic, "cat_flipped.ppm");

    //deux chats qui se font face 
    for (int y = 0; y < height; y++) {
        for (int x = 0; x < width; x++) {
            set_pixel(&pic, x, y, white);
        }
    }
    vector* chat1 = read_vector_file("cat.txt");
    scale_vector(chat1, 0.5);
    shift_vector(chat1, 30, 200);
    draw_vector(chat1, &pic, red);
    
    vector* chat2 = read_vector_file("cat.txt");
    scale_vector(chat2, 0.5);
    flip_vector(chat2);
    shift_vector(chat2, 470, 200);
    color green = {0, 255, 0};
    draw_vector(chat2, &pic, green);
    save_pic(&pic, "two_cats_facing.ppm");

    //pavage kangourou
    for (int y = 0; y < height; y++) {
        for (int x = 0; x < width; x++) {
            set_pixel(&pic, x, y, white);
        }
    }
    color black = {0, 0, 0};
    
    // Ligne 1 : y=0
    vector* kang1 = read_vector_file("kang.txt");
    shift_vector(kang1, 0, 0);
    draw_vector(kang1, &pic, black);
    
    vector* kang2 = read_vector_file("kang.txt");
    shift_vector(kang2, 100, 0);
    draw_vector(kang2, &pic, black);
    
    vector* kang3 = read_vector_file("kang.txt");
    shift_vector(kang3, 200, 0);
    draw_vector(kang3, &pic, black);
    
    vector* kang4 = read_vector_file("kang.txt");
    shift_vector(kang4, 300, 0);
    draw_vector(kang4, &pic, black);
    
    // ligne 2 : y=100 (miroir)
    vector* kang5 = read_vector_file("kang.txt");
    flip_vector(kang5);
    shift_vector(kang5, 50, 100);
    draw_vector(kang5, &pic, black);
    
    vector* kang6 = read_vector_file("kang.txt");
    flip_vector(kang6);
    shift_vector(kang6, 150, 100);
    draw_vector(kang6, &pic, black);
    
    vector* kang7 = read_vector_file("kang.txt");
    flip_vector(kang7);
    shift_vector(kang7, 250, 100);
    draw_vector(kang7, &pic, black);
    
    // ligne 3 : y=200
    vector* kang8 = read_vector_file("kang.txt");
    shift_vector(kang8, 0, 200);
    draw_vector(kang8, &pic, black);
    
    vector* kang9 = read_vector_file("kang.txt");
    shift_vector(kang9, 100, 200);
    draw_vector(kang9, &pic, black);
    
    vector* kang10 = read_vector_file("kang.txt");
    shift_vector(kang10, 200, 200);
    draw_vector(kang10, &pic, black);
    
    vector* kang11 = read_vector_file("kang.txt");
    shift_vector(kang11, 300, 200);
    draw_vector(kang11, &pic, black);
    
    save_pic(&pic, "kangourou_pavage.ppm");

    //4) tests
    //pavage kangourou_optimise
    for (int y = 0; y < height; y++) {
        for (int x = 0; x < width; x++) {
            set_pixel(&pic, x, y, white);
        }
    }
    
    vector* kang_base = read_vector_file("kang.txt");
    
    // ligne 1
    for (int i = 0; i < 4; i++) {
        vector* k = duplicate_vector(kang_base);
        shift_vector(k, i * 100, 0);
        draw_vector(k, &pic, black);
        free_vector(k);
    }
    
    // ligne 2 (miroir)
    flip_vector(kang_base);
    for (int i = 0; i < 3; i++) {
        vector* k = duplicate_vector(kang_base);
        shift_vector(k, 50 + i * 100, 100);
        draw_vector(k, &pic, black);
        free_vector(k);
    }
    
    // ligne 3 (remettre normal)
    flip_vector(kang_base);
    for (int i = 0; i < 4; i++) {
        vector* k = duplicate_vector(kang_base);
        shift_vector(k, i * 100, 200);
        draw_vector(k, &pic, black);
        free_vector(k);
    }
    
    free_vector(kang_base);
    save_pic(&pic, "kangourou_pavage_optimise.ppm");

    return 0;
}