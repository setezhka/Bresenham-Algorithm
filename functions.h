#ifndef FUNCTIONS_H
#define FUNCTIONS_H

#define WIDTH 40
#define HEIGHT 20
#define EMPTY '.'
#define BORDER '#'
#define FILL '*'

struct Point {
    int x;
    int y;
};

struct Grid {
    char grid_array[HEIGHT][WIDTH];
};

void readPoint(struct Point *point);
void clearGrid(struct Grid *grid);
void drawLine(struct Grid *grid, struct Point *start, struct Point *end);
void printGrid(struct Grid *grid);
void scanlineFill(struct Grid *grid, struct Point *a, struct Point *b, struct Point *c);
int pointsDifferent(struct Point *a, struct Point *b);
int isValidTriangle(struct Point *a, struct Point *b, struct Point *c);

#endif