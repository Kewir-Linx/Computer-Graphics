#include <stdlib.h>

#include "filling.h"

/* Integer-only Bresenham line, used to outline polygons. The task forbids
 * built-in graphics calls, so every pixel is set through set_pixel(). */
static void plot_line(int x0, int y0, int x1, int y1, Colour colour)
{
    int dx = abs(x1 - x0);
    int dy = abs(y1 - y0);
    int sx = (x0 < x1) ? 1 : -1;
    int sy = (y0 < y1) ? 1 : -1;
    int error = dx - dy;

    for (;;)
    {
        set_pixel(x0, y0, colour);

        if (x0 == x1 && y0 == y1)
        {
            break;
        }

        int doubled = 2 * error;

        if (doubled > -dy)
        {
            error -= dy;
            x0 += sx;
        }

        if (doubled < dx)
        {
            error += dx;
            y0 += sy;
        }
    }
}

void draw_polygon_outline(const Point *vertices, int count, Colour colour)
{
    int i;

    if (vertices == NULL || count < 2)
    {
        return;
    }

    for (i = 0; i < count; i++)
    {
        const Point *start = &vertices[i];
        const Point *end = &vertices[(i + 1) % count];

        plot_line(start->x, start->y, end->x, end->y, colour);
    }
}

int winding_number_at(const Point *vertices, int count, int px, int py)
{
    int winding = 0;
    int i;

    if (vertices == NULL || count < 3)
    {
        return 0;
    }

    for (i = 0; i < count; i++)
    {
        const Point *start = &vertices[i];
        const Point *end = &vertices[(i + 1) % count];

        /* Sign of the cross product: is (px, py) left of the edge? */
        long cross = (long)(end->x - start->x) * (py - start->y) -
                     (long)(px - start->x) * (end->y - start->y);

        if (start->y <= py)
        {
            if (end->y > py && cross > 0)
            {
                winding++;
            }
        }
        else if (end->y <= py && cross < 0)
        {
            winding--;
        }
    }

    return winding;
}
