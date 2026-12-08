
#ifndef LINES_H
#define LINES_H

#include <stdint.h>
#include "canvas.h"

// Draw a basic Bresenham line
void draw_bresenham(
    int x0, int y0,
    int x1, int y1,
    Colour colour
);

// Draw dashed or dotted lines
void draw_styled_line(
    int x0, int y0,
    int x1, int y1,
    uint8_t pattern,
    Colour colour
);

// Draw thick lines
void draw_thick_line(
    int x0, int y0,
    int x1, int y1,
    int width,
    Colour colour
);

#endif
void draw_graph_paper(Colour grid_colour, Colour axis_colour);