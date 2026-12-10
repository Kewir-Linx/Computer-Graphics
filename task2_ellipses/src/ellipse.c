#include "ellipse.h"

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

    if (radius_x == 0)
    {
        for (long long y = 0; y <= radius_y; y++)
        {
            plot_if_visible(centre_x, (long long)centre_y + y, colour);
            if (y > 0)
            {
                plot_if_visible(centre_x, (long long)centre_y - y, colour);
            }
        }
        return;
    }

    if (radius_y == 0)
    {
        for (long long x = 0; x <= radius_x; x++)
        {
            plot_if_visible((long long)centre_x + x, centre_y, colour);
            if (x > 0)
            {
                plot_if_visible((long long)centre_x - x, centre_y, colour);
            }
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

    plot_four_way_symmetry(centre_x, centre_y, x, y, colour);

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

        plot_four_way_symmetry(centre_x, centre_y, x, y, colour);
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

        plot_four_way_symmetry(centre_x, centre_y, x, y, colour);
    }
}
