#include <stdlib.h>

#include "filling.h"

/* One polygon edge as stored in the edge table and active edge table. */
typedef struct Edge {
    int y_max;          /* scan-line where the edge stops being active */
    double x;           /* current intersection with the scan-line */
    double dxdy;        /* 1 / slope, added to x for each scan-line */
    int direction;      /* +1 if the edge points up, -1 if down */
    struct Edge *next;  /* next edge in the same edge-table bucket */
} Edge;

static int colours_equal(Colour a, Colour b)
{
    return a.r == b.r && a.g == b.g && a.b == b.b;
}

/* Read a pixel back in the shared y-up system. canvas_pixels() keeps row 0
 * at the top, so the y axis is flipped the same way set_pixel() flips it. */
static Colour read_pixel(int x, int y)
{
    const Colour *pixels = canvas_pixels();
    return pixels[(HEIGHT - 1 - y) * WIDTH + x];
}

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

/* Round a real intersection up/down to the pixel centres it covers. */
static int ceil_to_int(double value)
{
    int truncated = (int)value;
    return (value > (double)truncated) ? truncated + 1 : truncated;
}

static int floor_to_int(double value)
{
    int truncated = (int)value;
    return (value < (double)truncated) ? truncated - 1 : truncated;
}

/* Decide whether the fill pattern paints the pixel (x, y). */
static int pattern_is_on(int x, int y, Pattern pattern)
{
    switch (pattern)
    {
    case PATTERN_CHECKER:
        /* Checkerboard: 4x4 squares, alternate colour. */
        return (((x / 4) + (y / 4)) % 2) == 0;

    case PATTERN_HATCH:
        /* Diagonal hatch: four pixels on, four pixels off. */
        return ((x + y) % 8) < 4;

    case PATTERN_SOLID:
    default:
        return 1;
    }
}

/* Fill the pixels between two intersections on one scan-line. */
static void fill_span(int y, double left, double right, Colour colour,
                      Pattern pattern)
{
    int x_start = ceil_to_int(left);
    int x_end = floor_to_int(right);
    int x;

    for (x = x_start; x <= x_end; x++)
    {
        if (x >= 0 && x < WIDTH && y >= 0 && y < HEIGHT &&
            pattern_is_on(x, y, pattern))
        {
            set_pixel(x, y, colour);
        }
    }
}

void fill_polygon_scanline(const Point *vertices, int count, Colour colour,
                           FillRule rule, Pattern pattern)
{
    Edge *edges;
    Edge *edge_table[HEIGHT + 1];
    Edge **active;
    int edge_count = 0;
    int active_count = 0;
    int i;
    int y;

    if (vertices == NULL || count < 3)
    {
        return;
    }

    edges = malloc((size_t)count * sizeof(Edge));
    active = malloc((size_t)count * sizeof(Edge *));

    if (edges == NULL || active == NULL)
    {
        free(edges);
        free(active);
        return;
    }

    for (y = 0; y <= HEIGHT; y++)
    {
        edge_table[y] = NULL;
    }

    /* Build the edge table, one bucket per scan-line where an edge starts. */
    for (i = 0; i < count; i++)
    {
        const Point *a = &vertices[i];
        const Point *b = &vertices[(i + 1) % count];
        int y_low;
        int y_high;
        double x_low;
        double x_high;
        double dxdy;
        Edge *edge;

        /* Horizontal edges never enter the tables. */
        if (a->y == b->y)
        {
            continue;
        }

        if (a->y < b->y)
        {
            y_low = a->y;
            x_low = a->x;
            y_high = b->y;
            x_high = b->x;
        }
        else
        {
            y_low = b->y;
            x_low = b->x;
            y_high = a->y;
            x_high = a->x;
        }

        if (y_high <= 0 || y_low >= HEIGHT)
        {
            continue;
        }

        dxdy = (x_high - x_low) / (double)(y_high - y_low);

        /* Clip the edge to the canvas height without changing its slope. */
        if (y_low < 0)
        {
            x_low += (0 - y_low) * dxdy;
            y_low = 0;
        }

        if (y_high > HEIGHT)
        {
            y_high = HEIGHT;
        }

        edge = &edges[edge_count++];
        edge->y_max = y_high;
        edge->x = x_low;
        edge->dxdy = dxdy;
        edge->direction = (b->y > a->y) ? 1 : -1;
        edge->next = edge_table[y_low];
        edge_table[y_low] = edge;
    }

    /* Sweep the scan-lines, maintaining the active edge table. */
    for (y = 0; y < HEIGHT; y++)
    {
        int keep = 0;
        int parity = 0;
        int winding = 0;
        Edge *edge;

        /* Remove edges that end before this scan-line (y_max is exclusive). */
        for (i = 0; i < active_count; i++)
        {
            if (active[i]->y_max > y)
            {
                active[keep++] = active[i];
            }
        }
        active_count = keep;

        /* Add the edges that begin on this scan-line. */
        for (edge = edge_table[y]; edge != NULL; edge = edge->next)
        {
            active[active_count++] = edge;
        }

        /* Keep the active edges ordered by their intersection with x. */
        for (i = 1; i < active_count; i++)
        {
            Edge *moving = active[i];
            int j = i - 1;

            while (j >= 0 && active[j]->x > moving->x)
            {
                active[j + 1] = active[j];
                j--;
            }
            active[j + 1] = moving;
        }

        for (i = 0; i < active_count; i++)
        {
            parity ^= 1;
            winding += active[i]->direction;

            if (i + 1 < active_count)
            {
                int inside = (rule == FILL_EVEN_ODD) ? parity : (winding != 0);

                if (inside)
                {
                    fill_span(y, active[i]->x, active[i + 1]->x, colour,
                              pattern);
                }
            }

            /* Advance the intersection to the next scan-line. */
            active[i]->x += active[i]->dxdy;
        }
    }

    free(active);
    free(edges);
}

/* True when (x, y) is on the canvas and not yet boundary or fill. */
static int seed_is_open(int x, int y, Colour fill, Colour boundary)
{
    Colour here;

    if (x < 0 || x >= WIDTH || y < 0 || y >= HEIGHT)
    {
        return 0;
    }

    here = read_pixel(x, y);
    return !colours_equal(here, boundary) && !colours_equal(here, fill);
}

void seed_fill_span(int x, int y, Colour fill, Colour boundary)
{
    Point *stack;
    int capacity = 1024;
    int top = 0;

    stack = malloc((size_t)capacity * sizeof(Point));

    if (stack == NULL)
    {
        return;
    }

    stack[top].x = x;
    stack[top].y = y;
    top++;

    while (top > 0)
    {
        Point seed;
        int x_left;
        int x_right;
        int xi;
        int ny;

        top--;
        seed = stack[top];

        if (!seed_is_open(seed.x, seed.y, fill, boundary))
        {
            continue;
        }

        /* Grow the run as far as possible in both horizontal directions. */
        x_left = seed.x;
        while (seed_is_open(x_left - 1, seed.y, fill, boundary))
        {
            x_left--;
        }

        x_right = seed.x;
        while (seed_is_open(x_right + 1, seed.y, fill, boundary))
        {
            x_right++;
        }

        for (xi = x_left; xi <= x_right; xi++)
        {
            set_pixel(xi, seed.y, fill);
        }

        /* Push one seed for each run on the lines above and below. */
        for (ny = seed.y - 1; ny <= seed.y + 1; ny += 2)
        {
            xi = x_left;

            while (xi <= x_right)
            {
                if (seed_is_open(xi, ny, fill, boundary))
                {
                    if (top == capacity)
                    {
                        int grown_capacity = capacity * 2;
                        Point *grown = realloc(
                            stack, (size_t)grown_capacity * sizeof(Point));

                        if (grown == NULL)
                        {
                            free(stack);
                            return;
                        }

                        stack = grown;
                        capacity = grown_capacity;
                    }

                    stack[top].x = xi;
                    stack[top].y = ny;
                    top++;

                    /* Skip the rest of this already-seeded run. */
                    while (xi <= x_right &&
                           seed_is_open(xi, ny, fill, boundary))
                    {
                        xi++;
                    }
                }
                else
                {
                    xi++;
                }
            }
        }
    }

    free(stack);
}
