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

#endif // VECTOR_H