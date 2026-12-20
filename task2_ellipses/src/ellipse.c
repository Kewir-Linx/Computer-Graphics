#include "ellipse.h"
#include "lines.h"

typedef void (*PixelEmitFn)(long long x, long long y, void *context);

typedef struct {
    int centre_x;
    int centre_y;
    int cell_size;
    Colour colour;
} PlotContext;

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

static void plot_eight_way_symmetry(
    int centre_x,
    int centre_y,
    long long x,
    long long y,
    Colour colour
)
{
    plot_four_way_symmetry(centre_x, centre_y, x, y, colour);
    plot_four_way_symmetry(centre_x, centre_y, y, x, colour);
}

// Midpoint ellipse: emit the first-quadrant points from (0, ry) to (rx, 0).
static void step_midpoint_first_quadrant(
    int radius_x,
    int radius_y,
    PixelEmitFn emit,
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

// Midpoint circle: emit the octant points from (0, radius) to x == y.
static void step_midpoint_circle(
    int radius,
    PixelEmitFn emit,
    void *context
)
{
    if (radius == 0)
    {
        emit(0, 0, context);
        return;
    }

    long long x = 0;
    long long y = radius;
    long long decision = 1 - radius;

    emit(x, y, context);

    while (x < y)
    {
        x++;

        if (decision < 0)
        {
            decision += 2 * x + 1;
        }
        else
        {
            y--;
            decision += 2 * (x - y) + 1;
        }

        emit(x, y, context);
    }
}

static void plot_ellipse_raw(long long x, long long y, void *context)
{
    PlotContext *ctx = (PlotContext *)context;
    plot_four_way_symmetry(ctx->centre_x, ctx->centre_y, x, y, ctx->colour);
}

static void plot_circle_raw(long long x, long long y, void *context)
{
    PlotContext *ctx = (PlotContext *)context;
    plot_eight_way_symmetry(ctx->centre_x, ctx->centre_y, x, y, ctx->colour);
}

static void plot_ellipse_grid(long long x, long long y, void *context)
{
    PlotContext *ctx = (PlotContext *)context;
    int cx = ctx->centre_x;
    int cy = ctx->centre_y;

    draw_grid_pixel(cx + (int)x, cy + (int)y, ctx->cell_size, ctx->colour);
    draw_grid_pixel(cx - (int)x, cy + (int)y, ctx->cell_size, ctx->colour);
    draw_grid_pixel(cx + (int)x, cy - (int)y, ctx->cell_size, ctx->colour);
    draw_grid_pixel(cx - (int)x, cy - (int)y, ctx->cell_size, ctx->colour);
}

static void plot_circle_grid(long long x, long long y, void *context)
{
    PlotContext *ctx = (PlotContext *)context;
    int cx = ctx->centre_x;
    int cy = ctx->centre_y;

    draw_grid_pixel(cx + (int)x, cy + (int)y, ctx->cell_size, ctx->colour);
    draw_grid_pixel(cx - (int)x, cy + (int)y, ctx->cell_size, ctx->colour);
    draw_grid_pixel(cx + (int)x, cy - (int)y, ctx->cell_size, ctx->colour);
    draw_grid_pixel(cx - (int)x, cy - (int)y, ctx->cell_size, ctx->colour);

    draw_grid_pixel(cx + (int)y, cy + (int)x, ctx->cell_size, ctx->colour);
    draw_grid_pixel(cx - (int)y, cy + (int)x, ctx->cell_size, ctx->colour);
    draw_grid_pixel(cx + (int)y, cy - (int)x, ctx->cell_size, ctx->colour);
    draw_grid_pixel(cx - (int)y, cy - (int)x, ctx->cell_size, ctx->colour);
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

    PlotContext ctx = {centre_x, centre_y, 0, colour};
    step_midpoint_first_quadrant(radius_x, radius_y, plot_ellipse_raw, &ctx);
}

void draw_midpoint_circle(
    int centre_x,
    int centre_y,
    int radius,
    Colour colour
)
{
    if (radius < 0)
    {
        return;
    }

    PlotContext ctx = {centre_x, centre_y, 0, colour};
    step_midpoint_circle(radius, plot_circle_raw, &ctx);
}

void draw_ellipse_radii(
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

    for (int x = -radius_x; x <= radius_x; x++)
    {
        plot_if_visible((long long)centre_x + x, (long long)centre_y, colour);
    }

    for (int y = -radius_y; y <= radius_y; y++)
    {
        plot_if_visible((long long)centre_x, (long long)centre_y + y, colour);
    }
}

void draw_midpoint_ellipse_grid(
    int centre_x,
    int centre_y,
    int radius_x,
    int radius_y,
    int cell_size,
    Colour colour
)
{
    if (radius_x < 0 || radius_y < 0 || cell_size <= 0)
    {
        return;
    }

    PlotContext ctx = {centre_x, centre_y, cell_size, colour};
    step_midpoint_first_quadrant(radius_x, radius_y, plot_ellipse_grid, &ctx);
}

void draw_midpoint_circle_grid(
    int centre_x,
    int centre_y,
    int radius,
    int cell_size,
    Colour colour
)
{
    if (radius < 0 || cell_size <= 0)
    {
        return;
    }

    PlotContext ctx = {centre_x, centre_y, cell_size, colour};
    step_midpoint_circle(radius, plot_circle_grid, &ctx);
}

void draw_ellipse_radii_grid(
    int centre_x,
    int centre_y,
    int radius_x,
    int radius_y,
    int cell_size,
    Colour colour
)
{
    if (radius_x < 0 || radius_y < 0 || cell_size <= 0)
    {
        return;
    }

    for (int x = -radius_x; x <= radius_x; x++)
    {
        draw_grid_pixel(centre_x + x, centre_y, cell_size, colour);
    }

    for (int y = -radius_y; y <= radius_y; y++)
    {
        draw_grid_pixel(centre_x, centre_y + y, cell_size, colour);
    }
}
