#ifndef CLIPPING_H
#define CLIPPING_H

#include <stddef.h>

typedef struct {
    double x;
    double y;
} ClipPoint;

typedef struct {
    double xmin;
    double ymin;
    double xmax;
    double ymax;
} ClipRect;

/* Cohen-Sutherland line clipping against a rectangular window.
 * Returns 1 if any segment of (x0, y0) -> (x1, y1) lies inside rect,
 * updating the endpoints in place; returns 0 if completely outside.
 */
int cohen_sutherland_clip(ClipRect rect,
                          double *x0, double *y0,
                          double *x1, double *y1);

/* Sutherland-Hodgman polygon clipping against a rectangular window.
 * Writes clipped vertices into out_poly (up to max_out points) and returns
 * the resulting vertex count (0 if completely outside).
 */
size_t sutherland_hodgman_clip(ClipRect rect,
                               const ClipPoint *in_poly, size_t in_count,
                               ClipPoint *out_poly, size_t max_out);

#endif