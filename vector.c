# include "vector.h"


vector* create_vector(double x1, double y1, double x2, double y2, vector* head) {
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
    vector* head = NULL;
    FILE* file = fopen(filename, "r");
    if (file == NULL) {
        perror("Erreur ouverture fichier de vecteurs");
        return NULL;
    }
    double x1, y1, x2, y2;
    while (fscanf(file, "%lf %lf %lf %lf", &x1, &y1, &x2, &y2) == 4) {
        vector* new_vector = create_vector(x1, y1, x2, y2, head);
        if (head == NULL) {
            head = new_vector;
            tmp = head;
        } else {
            tmp->next = new_vector;
            tmp = tmp->next;
        }
    }
    fclose(file);
    return head;
}

void draw_vector(vector* head, picture* pic, color c){
    vector* current = head;
    while (current != NULL) {
        draw_line(pic, (int)(current->x1), (int)(current->y1), (int)(current->x2), (int)(current->y2), c);
        current = current->next;
    }
}