#include <stdio.h>
#include "functions.h"

int main() {
    struct Grid grid;

    struct Point start;
    struct Point end;

    struct Point a;
    struct Point b;
    struct Point c;

    clearGrid(&grid);

    printf("task 1 - Bresenhams algorithm\n");

    printf("Enter start point of line:\n");
    readPoint(&start);

    printf("Enter end point of line:\n");
    readPoint(&end);

    drawLine(&grid, &start, &end);

    printf("Line draw result:\n");
    printGrid(&grid);

    printf("task 2 - triangle \n");

    printf("First point:\n");
    readPoint(&a);

    printf("Second point:\n");
    readPoint(&b);

    printf("Third point:\n");
    readPoint(&c);

    if (isValidTriangle(&a, &b, &c) == 0) {
        printf("Error! it is not triangle\n");
        return 0;
    }

    clearGrid(&grid);

    drawLine(&grid, &a, &b);
    drawLine(&grid, &b, &c);
    drawLine(&grid, &c, &a);

    printf("triangle:\n");
    printGrid(&grid);

    printf("task 3. Scanline fill\n");

    scanlineFill(&grid, &a, &b, &c);

    printf("Result after fill:\n");
    printGrid(&grid);

    return 0;
}
