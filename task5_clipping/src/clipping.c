#include "clipping.h"
#include <math.h>

enum {
    OUT_INSIDE = 0,
    OUT_LEFT   = 1,
    OUT_RIGHT  = 2,
    OUT_BOTTOM = 4,
    OUT_TOP    = 8
};

static int compute_outcode(ClipRect r, double x, double y)
{
    int code = OUT_INSIDE;
    if (x < r.xmin)      code |= OUT_LEFT;
    else if (x > r.xmax) code |= OUT_RIGHT;

    if (y < r.ymin)      code |= OUT_BOTTOM;
    else if (y > r.ymax) code |= OUT_TOP;

    return code;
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

        if (out_pick & OUT_TOP) {
            if (fabs(*y1 - *y0) < 1e-12) return 0;
            x = *x0 + (*x1 - *x0) * (rect.ymax - *y0) / (*y1 - *y0);
            y = rect.ymax;
        } else if (out_pick & OUT_BOTTOM) {
            if (fabs(*y1 - *y0) < 1e-12) return 0;
            x = *x0 + (*x1 - *x0) * (rect.ymin - *y0) / (*y1 - *y0);
            y = rect.ymin;
        } else if (out_pick & OUT_RIGHT) {
            if (fabs(*x1 - *x0) < 1e-12) return 0;
            y = *y0 + (*y1 - *y0) * (rect.xmax - *x0) / (*x1 - *x0);
            x = rect.xmax;
        } else if (out_pick & OUT_LEFT) {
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

size_t sutherland_hodgman_clip(ClipRect rect,
                               const ClipPoint *in_poly, size_t in_count,
                               ClipPoint *out_poly, size_t max_out)
{
    if (!in_poly || !out_poly || in_count < 3 || max_out < 3 ||
        rect.xmin > rect.xmax || rect.ymin > rect.ymax) {
        return 0;
    }

    ClipPoint buf_a[128];
    ClipPoint buf_b[128];
    size_t cap = (max_out < 128) ? max_out : 128;

    size_t n = clip_against_edge(rect, in_poly, in_count, buf_a, cap, EDGE_LEFT);
    if (n == 0) return 0;

    n = clip_against_edge(rect, buf_a, n, buf_b, cap, EDGE_RIGHT);
    if (n == 0) return 0;

    n = clip_against_edge(rect, buf_b, n, buf_a, cap, EDGE_BOTTOM);
    if (n == 0) return 0;

    n = clip_against_edge(rect, buf_a, n, out_poly, max_out, EDGE_TOP);
    return n;
}