#include <stdlib.h>
#include <stdio.h>
#include "lines.h"

typedef void (*LinePlotFn)(int x, int y, void *context);

typedef struct {
    int cell_size;
    Colour colour;
} GridPlotContext;

typedef struct {
    Colour colour;
} RawPlotContext;

// Round numerator / denominator to the nearest integer.
// Exact halves round toward +infinity, the same tie rule as Bresenham below.
static int round_divide(long long numerator, long long denominator)
{
    long long top = 2 * numerator + denominator;
    long long bottom = 2 * denominator;
    long long result = top / bottom;

    if (top % bottom < 0)
    {
        result--;
    }

    return (int)result;
}

static void plot_raw_pixel(int x, int y, void *context)
{
    RawPlotContext *ctx = (RawPlotContext *)context;
    set_pixel(x, y, ctx->colour);
}

static void plot_grid_cell(int x, int y, void *context)
{
    GridPlotContext *ctx = (GridPlotContext *)context;
    draw_grid_pixel(x, y, ctx->cell_size, ctx->colour);
}

// DDA: step along the major axis and round the other coordinate each step.
static void trace_dda(
    int x0, int y0,
    int x1, int y1,
    LinePlotFn plot,
    void *context)
{
    int dx = x1 - x0;
    int dy = y1 - y0;
    int abs_dx = abs(dx);
    int abs_dy = abs(dy);
    int steps = (abs_dx > abs_dy) ? abs_dx : abs_dy;

    if (steps == 0)
    {
        plot(x0, y0, context);
        return;
    }

    // x(i) = x0 + i * dx / steps, y(i) = y0 + i * dy / steps.
    // Integer arithmetic keeps the half-pixel rounding exact at every step.
    for (int i = 0; i <= steps; i++)
    {
        long long x_numerator = (long long)x0 * steps + (long long)dx * i;
        long long y_numerator = (long long)y0 * steps + (long long)dy * i;
        plot(
            round_divide(x_numerator, steps),
            round_divide(y_numerator, steps),
            context
        );
    }
}

// Bresenham without console output, used by the pixel grid variants.
static void normalise_direction(int *x0, int *y0, int *x1, int *y1)
{
    int dx = abs(*x1 - *x0);
    int dy = abs(*y1 - *y0);
    int swap = (dx >= dy) ? (*x0 > *x1) : (*y0 > *y1);

    if (swap)
    {
        int temp = *x0;
        *x0 = *x1;
        *x1 = temp;
        temp = *y0;
        *y0 = *y1;
        *y1 = temp;
    }
}

static void trace_bresenham(
    int x0, int y0,
    int x1, int y1,
    LinePlotFn plot,
    void *context)
{
    // Pick the same pixels whichever endpoint is given first.
    normalise_direction(&x0, &y0, &x1, &y1);

    int dx = abs(x1 - x0);
    int dy = abs(y1 - y0);
    int sx = (x0 < x1) ? 1 : -1;
    int sy = (y0 < y1) ? 1 : -1;
    int x = x0;
    int y = y0;

    if (dx >= dy)
    {
        int p = 2 * dy - dx;
        int step_on_tie = (sy > 0);

        for (int i = 0; i <= dx; i++)
        {
            plot(x, y, context);

            if (p > 0 || (p == 0 && step_on_tie))
            {
                y += sy;
                p -= 2 * dx;
            }

            x += sx;
            p += 2 * dy;
        }
    }
    else
    {
        int p = 2 * dx - dy;
        int step_on_tie = (sx > 0);

        for (int i = 0; i <= dy; i++)
        {
            plot(x, y, context);

            if (p > 0 || (p == 0 && step_on_tie))
            {
                x += sx;
                p -= 2 * dy;
            }

            y += sy;
            p += 2 * dx;
        }
    }
}

void draw_dda(
    int x0, int y0,
    int x1, int y1,
    Colour colour)
{
    RawPlotContext ctx = {colour};
    trace_dda(x0, y0, x1, y1, plot_raw_pixel, &ctx);
}

void draw_bresenham(
    int x0, int y0,
    int x1, int y1,
    Colour colour)
{
    // Pick the same pixels whichever endpoint is given first.
    normalise_direction(&x0, &y0, &x1, &y1);

    int dx = abs(x1 - x0);
    int dy = abs(y1 - y0);

    int sx = (x0 < x1) ? 1 : -1;
    int sy = (y0 < y1) ? 1 : -1;

    int x = x0;
    int y = y0;

    // X-major line
    if (dx >= dy)
    {

        int p = 2 * dy - dx;
        int step_on_tie = (sy > 0);

        printf("\nBRESENHAM LINE TEST\n");
        printf("Starting point: (%d, %d)\n", x0, y0);
        printf("Ending point: (%d, %d)\n", x1, y1);
        printf("dx = %d, dy = %d\n", dx, dy);
        printf("Initial decision parameter = %d\n\n", p);

        printf("Step\tPixel\t\tDecision Parameter\n");

        for (int i = 0; i <= dx; i++)
        {
            printf("%d\t(%d, %d)\t\t%d\n", i + 1, x, y, p);

            set_pixel(x, y, colour);

            if (p > 0 || (p == 0 && step_on_tie))
            {
                y += sy;
                p -= 2 * dx;
            }

            x += sx;
            p += 2 * dy;
        }
    }

    // Y-major line
    else
    {
        int p = 2 * dx - dy;
        int step_on_tie = (sx > 0);
        printf("\nBRESENHAM LINE TEST\n");
        printf("Starting point: (%d, %d)\n", x0, y0);
        printf("Ending point: (%d, %d)\n", x1, y1);
        printf("dx = %d, dy = %d\n", dx, dy);
        printf("Initial decision parameter = %d\n\n", p);

        printf("Step\tPixel\t\tDecision Parameter\n");

        for (int i = 0; i <= dy; i++)
        {
            printf("%d\t(%d, %d)\t\t%d\n", i + 1, x, y, p);

            set_pixel(x, y, colour);

            if (p > 0 || (p == 0 && step_on_tie))
            {
                x += sx;
                p -= 2 * dy;
            }

            y += sy;
            p += 2 * dx;
        }
    }
}


void draw_styled_line(
    int x0, int y0,
    int x1, int y1,
    uint8_t pattern,
    Colour colour
)
{
    int dx = abs(x1 - x0);
    int dy = abs(y1 - y0);

    int sx = (x0 < x1) ? 1 : -1;
    int sy = (y0 < y1) ? 1 : -1;

    int x = x0;
    int y = y0;

    // X-major line
    if (dx >= dy)
    {
        int p = 2 * dy - dx;

        for (int i = 0; i <= dx; i++)
        {
            // Check the current pattern bit
            int bit_position = 7 - (i % 8);
            int draw = (pattern >> bit_position) & 1;

            if (draw == 1)
            {
                set_pixel(x, y, colour);
            }

            if (p >= 0)
            {
                y += sy;
                p -= 2 * dx;
            }

            x += sx;
            p += 2 * dy;
        }
    }

    // Y-major line
    else
    {
        int p = 2 * dx - dy;

        for (int i = 0; i <= dy; i++)
        {
            // Check the current pattern bit
            int bit_position = 7 - (i % 8);
            int draw = (pattern >> bit_position) & 1;

            if (draw == 1)
            {
                set_pixel(x, y, colour);
            }

            if (p >= 0)
            {
                x += sx;
                p -= 2 * dy;
            }

            y += sy;
            p += 2 * dx;
        }
    }
}

void draw_thick_line(
    int x0, int y0,
    int x1, int y1,
    int width,
    Colour colour
)
{
    if (width <= 0)
    {
        return;
    }

    int dx = abs(x1 - x0);
    int dy = abs(y1 - y0);

    int sx = (x0 < x1) ? 1 : -1;
    int sy = (y0 < y1) ? 1 : -1;

    int x = x0;
    int y = y0;

    int offset = -(width / 2);

    if (dx >= dy)
    {
        int p = 2 * dy - dx;

        for (int i = 0; i <= dx; i++)
        {
            for (int j = 0; j < width; j++)
            {
                set_pixel(x, y + offset + j, colour);
            }

            if (p >= 0)
            {
                y += sy;
                p -= 2 * dx;
            }

            x += sx;
            p += 2 * dy;
        }
    }
    else
    {
        int p = 2 * dx - dy;

        for (int i = 0; i <= dy; i++)
        {
            for (int j = 0; j < width; j++)
            {
                set_pixel(x + offset + j, y, colour);
            }

            if (p >= 0)
            {
                x += sx;
                p -= 2 * dy;
            }

            y += sy;
            p += 2 * dx;
        }
    }
}

void draw_grid_pixel(int pixel_x, int pixel_y, int cell_size, Colour colour)
{
    if (cell_size <= 0)
    {
        return;
    }

    int x0 = WIDTH / 2 + pixel_x * cell_size;
    int y0 = HEIGHT / 2 + pixel_y * cell_size;

    if (x0 >= WIDTH || x0 + cell_size <= 0 || y0 >= HEIGHT || y0 + cell_size <= 0)
    {
        return;
    }

    // Leave the left and bottom cell border free so the grid lines stay visible.
    int inset = (cell_size >= 4) ? 1 : 0;

    for (int y = y0 + inset; y < y0 + cell_size; y++)
    {
        for (int x = x0 + inset; x < x0 + cell_size; x++)
        {
            set_pixel(x, y, colour);
        }
    }
}

void draw_pixel_grid(int cell_size, Colour grid_colour, Colour axis_colour)
{
    if (cell_size <= 0)
    {
        return;
    }

    // Grid lines run through the cell boundaries so the origin (0,0) cell
    // sits just above and to the right of the screen centre.
    for (int x = (WIDTH / 2) % cell_size; x < WIDTH; x += cell_size)
    {
        for (int y = 0; y < HEIGHT; y++)
        {
            set_pixel(x, y, grid_colour);
        }
    }

    for (int y = (HEIGHT / 2) % cell_size; y < HEIGHT; y += cell_size)
    {
        for (int x = 0; x < WIDTH; x++)
        {
            set_pixel(x, y, grid_colour);
        }
    }

    // Axes at the grid origin.
    for (int x = 0; x < WIDTH; x++)
    {
        set_pixel(x, HEIGHT / 2, axis_colour);
    }

    for (int y = 0; y < HEIGHT; y++)
    {
        set_pixel(WIDTH / 2, y, axis_colour);
    }
}

void draw_dda_grid(
    int x0, int y0,
    int x1, int y1,
    int cell_size,
    Colour colour)
{
    if (cell_size <= 0)
    {
        return;
    }

    GridPlotContext ctx = {cell_size, colour};
    trace_dda(x0, y0, x1, y1, plot_grid_cell, &ctx);
}

void draw_bresenham_grid(
    int x0, int y0,
    int x1, int y1,
    int cell_size,
    Colour colour)
{
    if (cell_size <= 0)
    {
        return;
    }

    GridPlotContext ctx = {cell_size, colour};
    trace_bresenham(x0, y0, x1, y1, plot_grid_cell, &ctx);
}

void draw_graph_paper(Colour grid_colour, Colour axis_colour)
{
    int spacing = 20;

    // Draw vertical dotted grid lines
    for (int x = 0; x < WIDTH; x += spacing)
    {
        draw_styled_line(x, 0, x, HEIGHT - 1, 0x80, grid_colour);
    }

    // Draw horizontal dotted grid lines
    for (int y = 0; y < HEIGHT; y += spacing)
    {
        draw_styled_line(0, y, WIDTH - 1, y, 0x80, grid_colour);
    }

    // Draw horizontal x-axis (3 pixels thick)
    draw_thick_line(0, HEIGHT / 2, WIDTH - 1, HEIGHT / 2,
                    3, axis_colour);

    // Draw vertical y-axis (3 pixels thick)
    draw_thick_line(WIDTH / 2, 0, WIDTH / 2, HEIGHT - 1,
                    3, axis_colour);
}
