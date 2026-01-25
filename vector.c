# include "vector.h"


vector* create_vector(double x1, double y1, double x2, double y2, vector* vec) {
    vector* new_vector = (vector*)malloc(sizeof(vector));
    if (new_vector != NULL) {
        new_vector->x1 = x1;
        new_vector->y1 = y1;
        new_vector->x2 = x2;
        new_vector->y2 = y2;
        new_vector->next = NULL;
    }
    return new_vector;
}

vector* read_vector_file(char const* filename) {
    vector* tmp = NULL;
    vector* vec = NULL;
    FILE* file = fopen(filename, "r");
    if (file == NULL) {
        perror("Erreur ouverture fichier de vecteurs");
        return NULL;
    }
    double x1, y1, x2, y2;
    while (fscanf(file, "%lf %lf %lf %lf", &x1, &y1, &x2, &y2) == 4) {
        vector* new_vector = create_vector(x1, y1, x2, y2, vec);
        if (vec == NULL) {
            vec = new_vector;
            tmp = vec;
        } else {
            tmp->next = new_vector;
            tmp = tmp->next;
        }
    }
    fclose(file);
    return vec;
}

void draw_vector(vector* vec, picture* pic, color c){
    vector* current = vec;
    while (current != NULL) {
        draw_line(pic, (int)(current->x1), (int)(current->y1), (int)(current->x2), (int)(current->y2), c);
        current = current->next;
    }
}

void scale_vector(vector* vec, double scale) {
    vector* current = vec;
    while (current != NULL) {
        current->x1 *= scale;
        current->y1 *= scale;
        current->x2 *= scale;
        current->y2 *= scale;
        current = current->next;
    }
}

void shift_vector(vector* vec, double x, double y){
    vector* current = vec;
    while (current != NULL) {
        current->x1 += x;
        current->y1 += y;
        current->x2 += x;
        current->y2 += y;
        current = current->next;
    }
}

void flip_vector(vector* vec){
    vector* current = vec;
    while (current != NULL) {
        current->x1 = -current->x1;
        current->x2 = -current->x2;
        current = current->next;
    }
}

vector* duplicate_vector(vector* vec){
    if (vec == NULL) {
        return NULL;
    }

    vector* new_vec = create_vector(vec->x1, vec->y1, vec->x2, vec->y2, NULL);
    vector* current_old = vec->next;
    vector* current_new = new_vec;

    while (current_old != NULL) {
        vector* new_vector = create_vector(current_old->x1, current_old->y1, current_old->x2, current_old->y2, NULL);
        current_new->next = new_vector;
        current_new = current_new->next;
        current_old = current_old->next;
    }

    return new_vec;
}

void free_vector(vector* vec){
    vector* current = vec;
    vector* next;
    while (current != NULL) {
        next = current->next;
        free(current);
        current = next;
    }
}

    