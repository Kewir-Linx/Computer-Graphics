#ifndef ELLIPSE_H
#define ELLIPSE_H

#include "canvas.h"

// Draw an axis-aligned ellipse with the midpoint ellipse algorithm.
// Equal radii draw a circle; a zero radius draws a horizontal or vertical line.
void draw_midpoint_ellipse(
    int centre_x,
    int centre_y,
    int radius_x,
    int radius_y,
    Colour colour
);

// Draw a circle with the midpoint circle algorithm (8-way symmetry).
void draw_midpoint_circle(
    int centre_x,
    int centre_y,
    int radius,
    Colour colour
);

// Draw the horizontal and vertical radii from the centre to the outline.
// radius_x and radius_y are shared by the circle and the ellipse.
void draw_ellipse_radii(
    int centre_x,
    int centre_y,
    int radius_x,
    int radius_y,
    Colour colour
);

// Pixel-grid versions: logical pixel (0,0) is the cell at the screen centre.
void draw_midpoint_circle_grid(
    int centre_x,
    int centre_y,
    int radius,
    int cell_size,
    Colour colour
);

void draw_midpoint_ellipse_grid(
    int centre_x,
    int centre_y,
    int radius_x,
    int radius_y,
    int cell_size,
    Colour colour
);

void draw_ellipse_radii_grid(
    int centre_x,
    int centre_y,
    int radius_x,
    int radius_y,
    int cell_size,
    Colour colour
);

#endif
