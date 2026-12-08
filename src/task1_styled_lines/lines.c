#include <stdlib.h>
#include <stdio.h>
#include "lines.h"

void draw_bresenham(
    int x0, int y0,
    int x1, int y1,
    Colour colour)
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

            if (p >= 0)
            {
                y += sy;
                p -= 2 * dx;
            }

            x += sx;
            p += 2 * dy;
        }

        for (int i = 0; i <= dx; i++)
        {
            set_pixel(x, y, colour);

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
