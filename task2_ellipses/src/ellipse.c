#include <math.h>
#include <stddef.h>
#include <stdlib.h>
#include "ellipse.h"
#include "filling.h"
#include "transformation.h"

typedef struct {
    long long x;
    long long y;
} QuadrantPoint;

typedef struct {
    QuadrantPoint *points;
    size_t count;
    size_t capacity;
} PointBuffer;

typedef void (*QuadrantPointFn)(long long x, long long y, void *context);

static void plot_if_visible(long long x, long long y, Colour colour)
{
    if (x >= 0 && x < WIDTH && y >= 0 && y < HEIGHT)
    {
        set_pixel((int)x, (int)y, colour);
    }
}

static void plot_four_way_symmetry(
    int centre_x,
    int centre_y,
    long long x,
    long long y,
    Colour colour
)
{
    plot_if_visible((long long)centre_x + x, (long long)centre_y + y, colour);
    plot_if_visible((long long)centre_x - x, (long long)centre_y + y, colour);
    plot_if_visible((long long)centre_x + x, (long long)centre_y - y, colour);
    plot_if_visible((long long)centre_x - x, (long long)centre_y - y, colour);
}

static void step_midpoint_first_quadrant(
    int radius_x,
    int radius_y,
    QuadrantPointFn emit,
    void *context
)
{
    if (radius_x == 0)
    {
        for (long long y = radius_y; y >= 0; y--)
        {
            emit(0, y, context);
        }
        return;
    }

    if (radius_y == 0)
    {
        for (long long x = 0; x <= radius_x; x++)
        {
            emit(x, 0, context);
        }
        return;
    }

    const long long rx = radius_x;
    const long long ry = radius_y;
    const long long rx_squared = rx * rx;
    const long long ry_squared = ry * ry;
    long long x = 0;
    long long y = ry;
    long long dx = 0;
    long long dy = 2 * rx_squared * y;
    long long decision_region_one_times_four =
        4 * ry_squared - 4 * rx_squared * ry + rx_squared;

    emit(x, y, context);

    while (dx < dy)
    {
        x++;
        dx += 2 * ry_squared;

        if (decision_region_one_times_four < 0)
        {
            decision_region_one_times_four += 4 * (dx + ry_squared);
        }
        else
        {
            y--;
            dy -= 2 * rx_squared;
            decision_region_one_times_four += 4 * (dx - dy + ry_squared);
        }

        emit(x, y, context);
    }

    long long decision_region_two_times_four =
        ry_squared * (4 * x * x + 4 * x + 1)
        + 4 * rx_squared * (y - 1) * (y - 1)
        - 4 * rx_squared * ry_squared;

    while (y > 0)
    {
        y--;
        dy -= 2 * rx_squared;

        if (decision_region_two_times_four > 0)
        {
            decision_region_two_times_four += 4 * (rx_squared - dy);
        }
        else
        {
            x++;
            dx += 2 * ry_squared;
            decision_region_two_times_four += 4 * (dx - dy + rx_squared);
        }

        emit(x, y, context);
    }
}

typedef struct {
    int centre_x;
    int centre_y;
    Colour colour;
} DirectPlotContext;

static void plot_direct_callback(long long x, long long y, void *context)
{
    DirectPlotContext *ctx = (DirectPlotContext *)context;
    plot_four_way_symmetry(ctx->centre_x, ctx->centre_y, x, y, ctx->colour);
}

static void collect_point_callback(long long x, long long y, void *context)
{
    PointBuffer *buf = (PointBuffer *)context;
    if (buf->count < buf->capacity)
    {
        buf->points[buf->count].x = x;
        buf->points[buf->count].y = y;
        buf->count++;
    }
}

static int transform_point(
    Matrix3 transform,
    long long x,
    long long y,
    int *out_x,
    int *out_y
)
{
    Point2D src = {(double)x, (double)y};
    Point2D dst;

    if (!matrix_apply(transform, src, &dst))
    {
        return 0;
    }

    *out_x = (int)lround(dst.x);
    *out_y = (int)lround(dst.y);
    return 1;
}

/* Bridge occasional 1-pixel rounding gaps between consecutive rotated points. */
static void plot_segment(int x0, int y0, int x1, int y1, Colour colour)
{
    int dx = abs(x1 - x0);
    int dy = abs(y1 - y0);
    int sx = (x0 < x1) ? 1 : -1;
    int sy = (y0 < y1) ? 1 : -1;
    int err = dx - dy;

    while (1)
    {
        plot_if_visible(x0, y0, colour);
        if (x0 == x1 && y0 == y1)
        {
            break;
        }
        int twice_err = 2 * err;
        if (twice_err > -dy)
        {
            err -= dy;
            x0 += sx;
        }
        if (twice_err < dx)
        {
            err += dx;
            y0 += sy;
        }
    }
}

static void advance_rotated_trace(
    Matrix3 transform,
    long long x,
    long long y,
    int *prev_x,
    int *prev_y,
    Colour colour
)
{
    int curr_x;
    int curr_y;

    if (!transform_point(transform, x, y, &curr_x, &curr_y))
    {
        return;
    }

    if (abs(curr_x - *prev_x) <= 1 && abs(curr_y - *prev_y) <= 1)
    {
        plot_if_visible(curr_x, curr_y, colour);
    }
    else
    {
        plot_segment(*prev_x, *prev_y, curr_x, curr_y, colour);
    }

    *prev_x = curr_x;
    *prev_y = curr_y;
}

void draw_midpoint_ellipse(
    int centre_x,
    int centre_y,
    int radius_x,
    int radius_y,
    Colour colour
)
{
    if (radius_x < 0 || radius_y < 0)
    {
        return;
    }

    DirectPlotContext ctx = {centre_x, centre_y, colour};
    step_midpoint_first_quadrant(radius_x, radius_y, plot_direct_callback, &ctx);
}

void draw_rotated_ellipse(
    int centre_x,
    int centre_y,
    int radius_x,
    int radius_y,
    double angle_degrees,
    Colour colour
)
{
    if (radius_x < 0 || radius_y < 0)
    {
        return;
    }

    const size_t capacity = (size_t)radius_x + (size_t)radius_y + 4u;
    PointBuffer buf;
    buf.points = malloc(capacity * sizeof(*buf.points));
    if (buf.points == NULL)
    {
        return;
    }
    buf.count = 0;
    buf.capacity = capacity;

    step_midpoint_first_quadrant(radius_x, radius_y, collect_point_callback, &buf);
    if (buf.count == 0)
    {
        free(buf.points);
        return;
    }

    const double radians = angle_degrees * (acos(-1.0) / 180.0);
    const Matrix3 transform = matrix_multiply(
        matrix_translation((double)centre_x, (double)centre_y),
        matrix_rotation(radians)
    );

    int prev_x = 0;
    int prev_y = 0;
    if (!transform_point(
            transform, buf.points[0].x, buf.points[0].y, &prev_x, &prev_y))
    {
        free(buf.points);
        return;
    }
    plot_if_visible(prev_x, prev_y, colour);

    for (size_t i = 1; i < buf.count; i++)
    {
        advance_rotated_trace(
            transform, buf.points[i].x, buf.points[i].y,
            &prev_x, &prev_y, colour
        );
    }

    for (size_t i = buf.count - 1; i > 0; i--)
    {
        size_t idx = i - 1;
        advance_rotated_trace(
            transform, buf.points[idx].x, -buf.points[idx].y,
            &prev_x, &prev_y, colour
        );
    }

    for (size_t i = 1; i < buf.count; i++)
    {
        advance_rotated_trace(
            transform, -buf.points[i].x, -buf.points[i].y,
            &prev_x, &prev_y, colour
        );
    }

    for (size_t i = buf.count - 1; i > 0; i--)
    {
        size_t idx = i - 1;
        advance_rotated_trace(
            transform, -buf.points[idx].x, buf.points[idx].y,
            &prev_x, &prev_y, colour
        );
    }

    free(buf.points);
}

void draw_atom(
    int centre_x,
    int centre_y,
    int orbit_radius_x,
    int orbit_radius_y,
    int nucleus_radius,
    Colour orbit_colour,
    Colour nucleus_fill,
    Colour nucleus_outline
)
{
    if (orbit_radius_x < 0 || orbit_radius_y < 0 || nucleus_radius < 0)
    {
        return;
    }

    draw_midpoint_ellipse(
        centre_x, centre_y, nucleus_radius, nucleus_radius, nucleus_outline
    );
    if (nucleus_radius > 0)
    {
        seed_fill_span(centre_x, centre_y, nucleus_fill, nucleus_outline);
    }

    static const double angles_deg[3] = {0.0, 60.0, 120.0};
    for (size_t i = 0; i < 3; i++)
    {
        draw_rotated_ellipse(
            centre_x, centre_y,
            orbit_radius_x, orbit_radius_y,
            angles_deg[i], orbit_colour
        );
    }
}
