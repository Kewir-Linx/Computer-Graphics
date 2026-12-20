#ifndef ELLIPSE_H
#define ELLIPSE_H

#include "canvas.h"

void draw_midpoint_ellipse(
    int centre_x,
    int centre_y,
    int radius_x,
    int radius_y,
    Colour colour
);

void draw_rotated_ellipse(
    int centre_x,
    int centre_y,
    int radius_x,
    int radius_y,
    double angle_degrees,
    Colour colour
);

void draw_atom(
    int centre_x,
    int centre_y,
    int orbit_radius_x,
    int orbit_radius_y,
    int nucleus_radius,
    Colour orbit_colour,
    Colour nucleus_fill,
    Colour nucleus_outline
);

#endif
