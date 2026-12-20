#ifndef LINES_H
#define LINES_H

#include <stdint.h>
#include "canvas.h"

// Draw a line with the Digital Differential Analyser (DDA) algorithm.
void draw_dda(
    int x0, int y0,
    int x1, int y1,
    Colour colour
);

// Draw a basic Bresenham line.
void draw_bresenham(
    int x0, int y0,
    int x1, int y1,
    Colour colour
);

// Draw dashed or dotted lines.
void draw_styled_line(
    int x0, int y0,
    int x1, int y1,
    uint8_t pattern,
    Colour colour
);

// Draw thick lines.
void draw_thick_line(
    int x0, int y0,
    int x1, int y1,
    int width,
    Colour colour
);

// Pixel grid: every cell is one logical pixel.
// Logical pixel (0,0) is the cell at the centre of the screen.
// The cell for (px,py) covers canvas x in
// [WIDTH/2 + px*cell_size, WIDTH/2 + px*cell_size + cell_size - 1]
// and the same in y (y increases upwards).
void draw_pixel_grid(int cell_size, Colour grid_colour, Colour axis_colour);
void draw_grid_pixel(int pixel_x, int pixel_y, int cell_size, Colour colour);

// DDA and Bresenham lines plotted as filled cells on the pixel grid.
void draw_dda_grid(
    int x0, int y0,
    int x1, int y1,
    int cell_size,
    Colour colour
);

void draw_bresenham_grid(
    int x0, int y0,
    int x1, int y1,
    int cell_size,
    Colour colour
);

// Graph paper with dotted grid lines and thick axes.
void draw_graph_paper(Colour grid_colour, Colour axis_colour);

#endif
