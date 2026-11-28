#include <stdio.h>
#include <stdlib.h>
#include "functions.h"

void readPoint(struct Point *point) {
    printf("Enter x coordinate: ");
    scanf("%d", &point->x);
    printf("Enter y coordinate: ");
    scanf("%d", &point->y);
}

void clearGrid(struct Grid *grid) {
    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            grid->grid_array[y][x] = EMPTY;
        }
    }
}

void drawLine(struct Grid *grid, struct Point *start, struct Point *end) {

    int dx = abs(end->x - start->x);
    int dy = abs(end->y - start->y);

    int sx; // направление
    int sy; // направление

    if (start->x < end->x) {
        sx = 1;
    }
    else {
        sx = -1;
    }

    if (start->y < end->y) {
        sy = 1;
    }
    else {
        sy = -1;
    }

    int P_0;
    int Pk;
    int Pk_plus_1;

    int x = start->x;
    int y = start->y;

    grid->grid_array[y][x] = BORDER;

    if (dx >= dy) {
        P_0 = 2*dy - dx;
        Pk = P_0;

        while (x != end->x || y != end->y) {

            if (Pk > 0) {
                Pk_plus_1 = Pk + 2*dy - 2*dx;
                x += sx;
                y += sy;
            }
            else {
                Pk_plus_1 = Pk + 2*dy;
                x += sx;
            }

            grid->grid_array[y][x] = BORDER;
            Pk = Pk_plus_1;
        }
    }

    else {
        P_0 = 2*dx - dy;
        Pk = P_0;

        while (x != end->x || y != end->y) {

            if (Pk > 0) {
                Pk_plus_1 = Pk + 2*dx - 2*dy;
                x += sx;
                y += sy;
            }
            else {
                Pk_plus_1 = Pk + 2*dx;
                y += sy;
            }

            grid->grid_array[y][x] = BORDER;
            Pk = Pk_plus_1;
        }
    }
}

void printGrid(struct Grid *grid) {
    printf("\n");

    for (int y = HEIGHT - 1; y >= 0; y--) {

        for (int x = 0; x < WIDTH; x++) {
            printf("%c", grid->grid_array[y][x]);
        }

        printf("\n");
    }

}

void scanlineFill(struct Grid *grid, struct Point *a, struct Point *b, struct Point *c) {

    struct Point *points[3] = {a, b, c};

    int minY = a->y;
    int maxY = a->y;

    if (b->y < minY) {
        minY = b->y;
    }

    if (c->y < minY) {
        minY = c->y;
    }

    if (b->y > maxY) {
        maxY = b->y;
    }

    if (c->y > maxY) {
        maxY = c->y;
    }

    for (int y = minY + 1; y < maxY; y++) {

        double intersections[2];
        int count = 0;

        for (int i = 0; i < 3; i++) {

            int j = (i + 1) % 3;

            int x1 = points[i]->x;
            int y1 = points[i]->y;

            int x2 = points[j]->x;
            int y2 = points[j]->y;

            if (y >= (y1 < y2 ? y1 : y2) &&
                y < (y1 > y2 ? y1 : y2)) {

                double x = x1 + (double)(y - y1) * (x2 - x1) / (y2 - y1);

                intersections[count] = x;
                count++;
            }
        }

        if (intersections[0] > intersections[1]) {
            double temp = intersections[0];
            intersections[0] = intersections[1];
            intersections[1] = temp;
        }

        for (int x = 0; x < WIDTH; x++) {

            if (x > intersections[0] && x < intersections[1] && grid->grid_array[y][x] == EMPTY) {
                grid->grid_array[y][x] = FILL;
            }
        }

    }
}

int pointsDifferent(struct Point *a, struct Point *b) {
    if ((a->x == b->x) && (a->y == b->y)) {
        return 0;
    }
    return 1;
}

int isValidTriangle(struct Point *a, struct Point *b, struct Point *c) {
    if (pointsDifferent(a, b) == 1 && pointsDifferent(b, c) == 1 && pointsDifferent(c, a) == 1) {
        if (((b->x - a->x)*(c->y - a->y) - (b->y - a->y)*(c->x - a->x)) != 0) {
            return 1;
        }
    }
    return 0;
}