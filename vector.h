#ifndef VECTOR_H
#define VECTOR_H

#include "pic.h"

typedef struct vector {
    double x1, y1, x2, y2;
    struct vector* next;
} vector;


vector* create_vector(double x1, double y1, double x2, double y2, vector* head);
vector* read_vector_file(char const* filename);
void draw_vector(vector* head, picture* pic, color c);

void scale_vector(vector* head, double scale);
void shift_vector(vector* head, double x, double y);
void flip_vector(vector* head);

vector* duplicate_vector(vector* head);
void free_vector(vector* head);


#endif // VECTOR_H