#ifndef FILLING_H
#define FILLING_H

#include "canvas.h"

/* A polygon vertex in the shared y-up canvas coordinate system. */
typedef struct {
    int x;
    int y;
} Point;

/* Scan-line fill rule. */
typedef enum {
    FILL_EVEN_ODD,
    FILL_NON_ZERO
} FillRule;

/* Fill pattern, chosen from the pixel position. */
typedef enum {
    PATTERN_SOLID,
    PATTERN_CHECKER,
    PATTERN_HATCH
} Pattern;

/* Draw the outline of a closed polygon using our own line routine. */
void draw_polygon_outline(const Point *vertices, int count, Colour colour);

/* Winding number of a closed polygon around the point (px, py). */
int winding_number_at(const Point *vertices, int count, int px, int py);

#endif
