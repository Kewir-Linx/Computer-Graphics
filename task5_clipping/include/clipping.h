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

/* Cohen-Sutherland region code bits. */
enum {
    CLIP_INSIDE = 0,
    CLIP_LEFT   = 1,
    CLIP_RIGHT  = 2,
    CLIP_BOTTOM = 4,
    CLIP_TOP    = 8
};

/* Return the 4-bit Cohen-Sutherland region code of point (x, y). */
int clip_region_code(ClipRect rect, double x, double y);

/* Cohen-Sutherland line clipping against a rectangular window.
 * Returns 1 if any segment of (x0, y0) -> (x1, y1) lies inside rect,
 * updating the endpoints in place; returns 0 if completely outside.
 */
int cohen_sutherland_clip(ClipRect rect,
                          double *x0, double *y0,
                          double *x1, double *y1);

/* Point clipping for markers.
 * Returns 1 (and keeps the point unchanged) if it lies inside rect,
 * returns 0 if it lies outside.
 */
int clip_point(ClipRect rect, double *x, double *y);

/* Combined clipping and window-to-viewport mapping for a line segment.
 * Clips the segment against window, then maps both endpoints into viewport.
 * Returns 1 if a visible segment remains, 0 if it was rejected.
 */
int clip_line_to_viewport(ClipRect window, ClipRect viewport,
                          double *x0, double *y0,
                          double *x1, double *y1);

/* Window-to-viewport transformation.
 * Maps point (wx, wy) from the world window to the viewport rectangle.
 */
ClipPoint window_to_viewport(ClipRect window, ClipRect viewport,
                             double wx, double wy);

/* Sutherland-Hodgman polygon clipping against a rectangular window.
 * Writes clipped vertices into out_poly (up to max_out points) and returns
 * the resulting vertex count (0 if completely outside).
 */
size_t sutherland_hodgman_clip(ClipRect rect,
                               const ClipPoint *in_poly, size_t in_count,
                               ClipPoint *out_poly, size_t max_out);

/* Same as sutherland_hodgman_clip, and also prints the intermediate
 * polygon after clipping against each window edge (left, right, bottom, top).
 */
size_t sutherland_hodgman_clip_trace(ClipRect rect,
                                     const ClipPoint *in_poly, size_t in_count,
                                     ClipPoint *out_poly, size_t max_out);

#endif
