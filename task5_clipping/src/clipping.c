#include "clipping.h"
#include <math.h>
#include <stdio.h>

int clip_region_code(ClipRect r, double x, double y)
{
    int code = CLIP_INSIDE;
    if (x < r.xmin)      code |= CLIP_LEFT;
    else if (x > r.xmax) code |= CLIP_RIGHT;

    if (y < r.ymin)      code |= CLIP_BOTTOM;
    else if (y > r.ymax) code |= CLIP_TOP;

    return code;
}

static int compute_outcode(ClipRect r, double x, double y)
{
    return clip_region_code(r, x, y);
}

int cohen_sutherland_clip(ClipRect rect,
                          double *x0, double *y0,
                          double *x1, double *y1)
{
    if (!x0 || !y0 || !x1 || !y1 || rect.xmin > rect.xmax || rect.ymin > rect.ymax) {
        return 0;
    }

    int out0 = compute_outcode(rect, *x0, *y0);
    int out1 = compute_outcode(rect, *x1, *y1);

    for (;;) {
        if ((out0 | out1) == 0) {
            return 1; /* Trivial accept */
        }
        if ((out0 & out1) != 0) {
            return 0; /* Trivial reject */
        }

        int out_pick = out0 ? out0 : out1;
        double x = 0.0;
        double y = 0.0;

        if (out_pick & CLIP_TOP) {
            if (fabs(*y1 - *y0) < 1e-12) return 0;
            x = *x0 + (*x1 - *x0) * (rect.ymax - *y0) / (*y1 - *y0);
            y = rect.ymax;
        } else if (out_pick & CLIP_BOTTOM) {
            if (fabs(*y1 - *y0) < 1e-12) return 0;
            x = *x0 + (*x1 - *x0) * (rect.ymin - *y0) / (*y1 - *y0);
            y = rect.ymin;
        } else if (out_pick & CLIP_RIGHT) {
            if (fabs(*x1 - *x0) < 1e-12) return 0;
            y = *y0 + (*y1 - *y0) * (rect.xmax - *x0) / (*x1 - *x0);
            x = rect.xmax;
        } else if (out_pick & CLIP_LEFT) {
            if (fabs(*x1 - *x0) < 1e-12) return 0;
            y = *y0 + (*y1 - *y0) * (rect.xmin - *x0) / (*x1 - *x0);
            x = rect.xmin;
        }

        if (out_pick == out0) {
            *x0 = x;
            *y0 = y;
            out0 = compute_outcode(rect, *x0, *y0);
        } else {
            *x1 = x;
            *y1 = y;
            out1 = compute_outcode(rect, *x1, *y1);
        }
    }
}

int clip_point(ClipRect rect, double *x, double *y)
{
    if (!x || !y || rect.xmin > rect.xmax || rect.ymin > rect.ymax) {
        return 0;
    }

    return (clip_region_code(rect, *x, *y) == CLIP_INSIDE) ? 1 : 0;
}

ClipPoint window_to_viewport(ClipRect window, ClipRect viewport,
                             double wx, double wy)
{
    ClipPoint out = {0.0, 0.0};
    double w_width = window.xmax - window.xmin;
    double w_height = window.ymax - window.ymin;

    if (fabs(w_width) < 1e-12 || fabs(w_height) < 1e-12) {
        return out;
    }

    out.x = viewport.xmin +
            (wx - window.xmin) * (viewport.xmax - viewport.xmin) / w_width;
    out.y = viewport.ymin +
            (wy - window.ymin) * (viewport.ymax - viewport.ymin) / w_height;
    return out;
}

int clip_line_to_viewport(ClipRect window, ClipRect viewport,
                          double *x0, double *y0,
                          double *x1, double *y1)
{
    if (!cohen_sutherland_clip(window, x0, y0, x1, y1)) {
        return 0;
    }

    ClipPoint p0 = window_to_viewport(window, viewport, *x0, *y0);
    ClipPoint p1 = window_to_viewport(window, viewport, *x1, *y1);
    *x0 = p0.x;
    *y0 = p0.y;
    *x1 = p1.x;
    *y1 = p1.y;
    return 1;
}

typedef enum {
    EDGE_LEFT,
    EDGE_RIGHT,
    EDGE_BOTTOM,
    EDGE_TOP
} ClipEdge;

static int is_inside(ClipRect r, ClipPoint p, ClipEdge edge)
{
    switch (edge) {
        case EDGE_LEFT:   return p.x >= r.xmin;
        case EDGE_RIGHT:  return p.x <= r.xmax;
        case EDGE_BOTTOM: return p.y >= r.ymin;
        case EDGE_TOP:    return p.y <= r.ymax;
    }
    return 0;
}

static ClipPoint intersect_edge(ClipRect r, ClipPoint s, ClipPoint p, ClipEdge edge)
{
    ClipPoint out = {0.0, 0.0};
    double dx = p.x - s.x;
    double dy = p.y - s.y;

    switch (edge) {
        case EDGE_LEFT:
            out.x = r.xmin;
            out.y = (fabs(dx) > 1e-12) ? s.y + dy * (r.xmin - s.x) / dx : s.y;
            break;
        case EDGE_RIGHT:
            out.x = r.xmax;
            out.y = (fabs(dx) > 1e-12) ? s.y + dy * (r.xmax - s.x) / dx : s.y;
            break;
        case EDGE_BOTTOM:
            out.y = r.ymin;
            out.x = (fabs(dy) > 1e-12) ? s.x + dx * (r.ymin - s.y) / dy : s.x;
            break;
        case EDGE_TOP:
            out.y = r.ymax;
            out.x = (fabs(dy) > 1e-12) ? s.x + dx * (r.ymax - s.y) / dy : s.x;
            break;
    }
    return out;
}

static size_t clip_against_edge(ClipRect r,
                                const ClipPoint *in, size_t in_count,
                                ClipPoint *out, size_t max_out,
                                ClipEdge edge)
{
    if (!in || !out || in_count == 0 || max_out == 0) {
        return 0;
    }

    size_t out_count = 0;
    ClipPoint s = in[in_count - 1];
    int s_in = is_inside(r, s, edge);

    for (size_t i = 0; i < in_count; ++i) {
        ClipPoint p = in[i];
        int p_in = is_inside(r, p, edge);

        if (p_in) {
            if (!s_in && out_count < max_out) {
                out[out_count++] = intersect_edge(r, s, p, edge);
            }
            if (out_count < max_out) {
                out[out_count++] = p;
            }
        } else if (s_in && out_count < max_out) {
            out[out_count++] = intersect_edge(r, s, p, edge);
        }

        s = p;
        s_in = p_in;
    }

    return out_count;
}

static void print_stage(const char *edge_name, const ClipPoint *poly, size_t count)
{
    printf("  after %s edge (%zu vertices):", edge_name, count);
    for (size_t i = 0; i < count; ++i) {
        printf(" (%.2f, %.2f)", poly[i].x, poly[i].y);
    }
    printf("\n");
}

static size_t clip_polygon(ClipRect rect,
                           const ClipPoint *in_poly, size_t in_count,
                           ClipPoint *out_poly, size_t max_out,
                           int trace)
{
    if (!in_poly || !out_poly || in_count < 3 || max_out < 3 ||
        rect.xmin > rect.xmax || rect.ymin > rect.ymax) {
        return 0;
    }

    ClipPoint buf_a[128];
    ClipPoint buf_b[128];
    size_t cap = (max_out < 128) ? max_out : 128;

    size_t n = clip_against_edge(rect, in_poly, in_count, buf_a, cap, EDGE_LEFT);
    if (trace) print_stage("left", buf_a, n);
    if (n == 0) return 0;

    n = clip_against_edge(rect, buf_a, n, buf_b, cap, EDGE_RIGHT);
    if (trace) print_stage("right", buf_b, n);
    if (n == 0) return 0;

    n = clip_against_edge(rect, buf_b, n, buf_a, cap, EDGE_BOTTOM);
    if (trace) print_stage("bottom", buf_a, n);
    if (n == 0) return 0;

    n = clip_against_edge(rect, buf_a, n, out_poly, max_out, EDGE_TOP);
    if (trace) print_stage("top", out_poly, n);
    return n;
}

size_t sutherland_hodgman_clip(ClipRect rect,
                               const ClipPoint *in_poly, size_t in_count,
                               ClipPoint *out_poly, size_t max_out)
{
    return clip_polygon(rect, in_poly, in_count, out_poly, max_out, 0);
}

size_t sutherland_hodgman_clip_trace(ClipRect rect,
                                     const ClipPoint *in_poly, size_t in_count,
                                     ClipPoint *out_poly, size_t max_out)
{
    return clip_polygon(rect, in_poly, in_count, out_poly, max_out, 1);
}
