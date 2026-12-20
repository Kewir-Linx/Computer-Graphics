#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "canvas.h"
#include "ellipse.h"
#include "lines.h"
#include "viewer.h"

typedef struct
{
    int x;
    int y;
} PixelPoint;

static const int GRID_CELL = 20;

static const Colour white = {255, 255, 255};
static const Colour black = {0, 0, 0};
static const Colour red = {255, 0, 0};
static const Colour blue = {0, 0, 255};
static const Colour green = {0, 150, 0};
static const Colour grid_colour = {210, 210, 210};
static const Colour axis_colour = {120, 120, 120};

static int colours_match(Colour a, Colour b)
{
    return a.r == b.r && a.g == b.g && a.b == b.b;
}

static int pixel_is(int x, int y, Colour expected)
{
    if (x < 0 || x >= WIDTH || y < 0 || y >= HEIGHT)
    {
        return 0;
    }

    const Colour *pixels = canvas_pixels();
    int screen_y = HEIGHT - 1 - y;
    return colours_match(pixels[screen_y * WIDTH + x], expected);
}

// Check the centre pixel of one logical pixel cell on the grid.
static int grid_pixel_is(int pixel_x, int pixel_y, int cell_size, Colour expected)
{
    int x = WIDTH / 2 + pixel_x * cell_size + cell_size / 2;
    int y = HEIGHT / 2 + pixel_y * cell_size + cell_size / 2;
    return pixel_is(x, y, expected);
}

static void draw_grid_background(int cell_size)
{
    draw_pixel_grid(cell_size, grid_colour, axis_colour);
}

static int is_expected_point(int x, int y, const PixelPoint *points, int count)
{
    for (int i = 0; i < count; i++)
    {
        if (points[i].x == x && points[i].y == y)
        {
            return 1;
        }
    }
    return 0;
}

static int test_assignment_ellipse_grid(Colour background)
{
    const int centre_x = 0;
    const int centre_y = 0;
    const int radius_x = 8;
    const int radius_y = 6;
    const int p1_unscaled =
        radius_y * radius_y
        - radius_x * radius_x * radius_y
        + (radius_x * radius_x) / 4;
    const PixelPoint expected[] = {
        {0, 6},
        {1, 6}, {2, 6}, {3, 6}, {4, 5},
        {5, 5}, {6, 4}, {7, 3},
        {8, 2}, {8, 1}, {8, 0}
    };
    const int expected_count = (int)(sizeof(expected) / sizeof(expected[0]));
    int passed = 1;

    clear_canvas(background);
    draw_grid_background(GRID_CELL);
    draw_midpoint_ellipse_grid(
        centre_x, centre_y, radius_x, radius_y, GRID_CELL, black
    );

    printf("Assignment case rx=%d, ry=%d: p1 = %d\n",
           radius_x, radius_y, p1_unscaled);

    for (int y = -radius_y - 1; y <= radius_y + 1; y++)
    {
        for (int x = -radius_x - 1; x <= radius_x + 1; x++)
        {
            int should_be_drawn =
                abs(x) <= radius_x && abs(y) <= radius_y
                && is_expected_point(abs(x), abs(y), expected, expected_count);
            if (grid_pixel_is(
                    centre_x + x, centre_y + y, GRID_CELL, black)
                != should_be_drawn)
            {
                passed = 0;
            }
        }
    }

    save_canvas_bmp("midpoint_ellipse_8x6.bmp");
    add_frame("Midpoint ellipse rx=8, ry=6 on pixel grid");
    return passed;
}

static int test_circle_grid(Colour background)
{
    const int centre_x = 0;
    const int centre_y = 0;
    const int radius = 10;
    int passed = 1;

    clear_canvas(background);
    draw_grid_background(GRID_CELL);

    // Radii first, outline second, so the outline stays on top at the tips.
    draw_ellipse_radii_grid(
        centre_x, centre_y, radius, radius, GRID_CELL, red
    );
    draw_midpoint_circle_grid(
        centre_x, centre_y, radius, GRID_CELL, blue
    );

    for (int y = -radius - 1; y <= radius + 1; y++)
    {
        for (int x = -radius - 1; x <= radius + 1; x++)
        {
            int drawn = grid_pixel_is(
                centre_x + x, centre_y + y, GRID_CELL, blue
            );

            if (abs(x) > radius || abs(y) > radius)
            {
                if (drawn)
                {
                    passed = 0;
                }
                continue;
            }

            if (drawn != grid_pixel_is(
                    centre_x - x, centre_y + y, GRID_CELL, blue)
                || drawn != grid_pixel_is(
                    centre_x + x, centre_y - y, GRID_CELL, blue)
                || drawn != grid_pixel_is(
                    centre_x - x, centre_y - y, GRID_CELL, blue)
                || drawn != grid_pixel_is(
                    centre_x + y, centre_y + x, GRID_CELL, blue)
                || drawn != grid_pixel_is(
                    centre_x - y, centre_y + x, GRID_CELL, blue)
                || drawn != grid_pixel_is(
                    centre_x + y, centre_y - x, GRID_CELL, blue)
                || drawn != grid_pixel_is(
                    centre_x - y, centre_y - x, GRID_CELL, blue))
            {
                passed = 0;
            }
        }
    }

    if (!grid_pixel_is(centre_x + radius, centre_y, GRID_CELL, blue)
        || !grid_pixel_is(centre_x - radius, centre_y, GRID_CELL, blue)
        || !grid_pixel_is(centre_x, centre_y + radius, GRID_CELL, blue)
        || !grid_pixel_is(centre_x, centre_y - radius, GRID_CELL, blue))
    {
        passed = 0;
    }

    // Radii: the centre and the inside of both axes are red.
    if (!grid_pixel_is(centre_x, centre_y, GRID_CELL, red)
        || !grid_pixel_is(centre_x + radius / 2, centre_y, GRID_CELL, red)
        || !grid_pixel_is(centre_x - radius / 2, centre_y, GRID_CELL, red)
        || !grid_pixel_is(centre_x, centre_y + radius / 2, GRID_CELL, red)
        || !grid_pixel_is(centre_x, centre_y - radius / 2, GRID_CELL, red))
    {
        passed = 0;
    }

    save_canvas_bmp("circle_with_radii.bmp");
    add_frame("Midpoint circle radius 10 with radii on pixel grid");
    return passed;
}

static int test_ellipse_grid(Colour background)
{
    const int centre_x = 0;
    const int centre_y = 0;
    const int radius_x = 12;
    const int radius_y = 7;
    int passed = 1;

    clear_canvas(background);
    draw_grid_background(GRID_CELL);

    draw_ellipse_radii_grid(
        centre_x, centre_y, radius_x, radius_y, GRID_CELL, red
    );
    draw_midpoint_ellipse_grid(
        centre_x, centre_y, radius_x, radius_y, GRID_CELL, green
    );

    for (int y = -radius_y - 1; y <= radius_y + 1; y++)
    {
        for (int x = -radius_x - 1; x <= radius_x + 1; x++)
        {
            int drawn = grid_pixel_is(
                centre_x + x, centre_y + y, GRID_CELL, green
            );

            if (abs(x) > radius_x || abs(y) > radius_y)
            {
                if (drawn)
                {
                    passed = 0;
                }
                continue;
            }

            if (drawn != grid_pixel_is(
                    centre_x - x, centre_y + y, GRID_CELL, green)
                || drawn != grid_pixel_is(
                    centre_x + x, centre_y - y, GRID_CELL, green)
                || drawn != grid_pixel_is(
                    centre_x - x, centre_y - y, GRID_CELL, green))
            {
                passed = 0;
            }
        }
    }

    if (!grid_pixel_is(centre_x + radius_x, centre_y, GRID_CELL, green)
        || !grid_pixel_is(centre_x - radius_x, centre_y, GRID_CELL, green)
        || !grid_pixel_is(centre_x, centre_y + radius_y, GRID_CELL, green)
        || !grid_pixel_is(centre_x, centre_y - radius_y, GRID_CELL, green))
    {
        passed = 0;
    }

    if (!grid_pixel_is(centre_x, centre_y, GRID_CELL, red)
        || !grid_pixel_is(centre_x + radius_x / 2, centre_y, GRID_CELL, red)
        || !grid_pixel_is(centre_x - radius_x / 2, centre_y, GRID_CELL, red)
        || !grid_pixel_is(centre_x, centre_y + radius_y / 2, GRID_CELL, red)
        || !grid_pixel_is(centre_x, centre_y - radius_y / 2, GRID_CELL, red))
    {
        passed = 0;
    }

    save_canvas_bmp("ellipse_with_radii.bmp");
    add_frame("Midpoint ellipse rx=12, ry=7 with radii on pixel grid");
    return passed;
}

static int test_equal_radii_ellipse(Colour background, Colour outline)
{
    const int centre_x = 300;
    const int centre_y = 300;
    const int radius = 30;
    int passed = 1;

    clear_canvas(background);
    draw_midpoint_ellipse(centre_x, centre_y, radius, radius, outline);

    for (int y = -radius - 1; y <= radius + 1; y++)
    {
        for (int x = -radius - 1; x <= radius + 1; x++)
        {
            int drawn = pixel_is(centre_x + x, centre_y + y, outline);
            if (abs(x) > radius || abs(y) > radius)
            {
                if (drawn)
                {
                    passed = 0;
                }
                continue;
            }

            if (drawn != pixel_is(centre_x - x, centre_y + y, outline)
                || drawn != pixel_is(centre_x + x, centre_y - y, outline)
                || drawn != pixel_is(centre_x + y, centre_y + x, outline))
            {
                passed = 0;
            }
        }
    }

    if (!pixel_is(centre_x + radius, centre_y, outline)
        || !pixel_is(centre_x - radius, centre_y, outline)
        || !pixel_is(centre_x, centre_y + radius, outline)
        || !pixel_is(centre_x, centre_y - radius, outline)
        || pixel_is(centre_x, centre_y, outline))
    {
        passed = 0;
    }

    save_canvas_bmp("circle_special_case.bmp");
    add_frame("Equal-radii ellipse: circle radius 30");
    return passed;
}

static int test_midpoint_circle_raw(Colour background, Colour outline)
{
    const int centre_x = 300;
    const int centre_y = 300;
    const int radius = 30;
    int passed = 1;

    clear_canvas(background);
    draw_midpoint_circle(centre_x, centre_y, radius, outline);

    for (int y = -radius - 1; y <= radius + 1; y++)
    {
        for (int x = -radius - 1; x <= radius + 1; x++)
        {
            int drawn = pixel_is(centre_x + x, centre_y + y, outline);
            if (abs(x) > radius || abs(y) > radius)
            {
                if (drawn)
                {
                    passed = 0;
                }
                continue;
            }

            if (drawn != pixel_is(centre_x - x, centre_y + y, outline)
                || drawn != pixel_is(centre_x + x, centre_y - y, outline)
                || drawn != pixel_is(centre_x - x, centre_y - y, outline)
                || drawn != pixel_is(centre_x + y, centre_y + x, outline)
                || drawn != pixel_is(centre_x - y, centre_y + x, outline)
                || drawn != pixel_is(centre_x + y, centre_y - x, outline)
                || drawn != pixel_is(centre_x - y, centre_y - x, outline))
            {
                passed = 0;
            }
        }
    }

    if (!pixel_is(centre_x + radius, centre_y, outline)
        || !pixel_is(centre_x - radius, centre_y, outline)
        || !pixel_is(centre_x, centre_y + radius, outline)
        || !pixel_is(centre_x, centre_y - radius, outline)
        || pixel_is(centre_x, centre_y, outline))
    {
        passed = 0;
    }

    add_frame("Midpoint circle radius 30");
    return passed;
}

static int test_raw_radii(Colour background, Colour radii_colour, Colour fill)
{
    const int centre_x = 300;
    const int centre_y = 300;
    const int radius_x = 60;
    const int radius_y = 40;
    int passed = 1;

    clear_canvas(background);
    draw_ellipse_radii(
        centre_x, centre_y, radius_x, radius_y, radii_colour
    );
    draw_midpoint_ellipse(
        centre_x, centre_y, radius_x, radius_y, fill
    );

    // Radii inside the ellipse.
    for (int x = -radius_x + 1; x <= radius_x - 1; x++)
    {
        if (!pixel_is(centre_x + x, centre_y, radii_colour))
        {
            passed = 0;
        }
    }

    for (int y = -radius_y + 1; y <= radius_y - 1; y++)
    {
        if (!pixel_is(centre_x, centre_y + y, radii_colour))
        {
            passed = 0;
        }
    }

    // Outline tips drawn after the radii stay on the outline colour.
    if (!pixel_is(centre_x + radius_x, centre_y, fill)
        || !pixel_is(centre_x - radius_x, centre_y, fill)
        || !pixel_is(centre_x, centre_y + radius_y, fill)
        || !pixel_is(centre_x, centre_y - radius_y, fill))
    {
        passed = 0;
    }

    add_frame("Ellipse rx=60, ry=40 with radii");
    return passed;
}

static int test_zero_radius_cases(Colour background, Colour outline)
{
    const int centre_x = 300;
    const int centre_y = 300;
    int passed = 1;

    clear_canvas(background);
    draw_midpoint_ellipse(centre_x, centre_y, 4, 0, outline);
    draw_midpoint_ellipse(centre_x, centre_y + 20, 0, 4, outline);
    draw_midpoint_circle(centre_x, centre_y + 40, 0, outline);

    for (int offset = -5; offset <= 5; offset++)
    {
        int should_be_drawn = offset >= -4 && offset <= 4;
        if (pixel_is(centre_x + offset, centre_y, outline) != should_be_drawn)
        {
            passed = 0;
        }
        if (pixel_is(centre_x, centre_y + 20 + offset, outline) != should_be_drawn)
        {
            passed = 0;
        }
    }

    if (!pixel_is(centre_x, centre_y + 40, outline))
    {
        passed = 0;
    }

    save_canvas_bmp("zero_radius_ellipses.bmp");
    add_frame("Degenerate ellipses: zero radius");
    return passed;
}

static int test_negative_radii_ignored(Colour background)
{
    const Colour outline = {0, 0, 0};
    const Colour radii_colour = {255, 0, 0};
    int passed = 1;

    clear_canvas(background);
    draw_midpoint_ellipse(300, 300, -4, 5, outline);
    draw_midpoint_ellipse(300, 300, 4, -5, outline);
    draw_midpoint_circle(300, 300, -10, outline);
    draw_ellipse_radii(300, 300, -4, 5, radii_colour);

    const Colour *pixels = canvas_pixels();
    for (int i = 0; i < WIDTH * HEIGHT; i++)
    {
        if (!colours_match(pixels[i], background))
        {
            passed = 0;
            break;
        }
    }

    return passed;
}

int main(int argc, char **argv)
{
    int skip_viewer = (argc > 1 && strcmp(argv[1], "--no-viewer") == 0);
    int assignment_passed;
    int circle_grid_passed;
    int ellipse_grid_passed;
    int equal_radii_passed;
    int circle_raw_passed;
    int raw_radii_passed;
    int zero_radius_passed;
    int negative_passed;

    init_canvas(white);

    assignment_passed = test_assignment_ellipse_grid(white);
    circle_grid_passed = test_circle_grid(white);
    ellipse_grid_passed = test_ellipse_grid(white);
    equal_radii_passed = test_equal_radii_ellipse(white, black);
    circle_raw_passed = test_midpoint_circle_raw(white, black);
    raw_radii_passed = test_raw_radii(white, red, black);
    zero_radius_passed = test_zero_radius_cases(white, black);
    negative_passed = test_negative_radii_ignored(white);

    printf("Assignment ellipse on pixel grid: %s\n",
           assignment_passed ? "PASS" : "FAIL");
    printf("Midpoint circle with radii on pixel grid: %s\n",
           circle_grid_passed ? "PASS" : "FAIL");
    printf("Midpoint ellipse with radii on pixel grid: %s\n",
           ellipse_grid_passed ? "PASS" : "FAIL");
    printf("Equal-radii ellipse test: %s\n",
           equal_radii_passed ? "PASS" : "FAIL");
    printf("Midpoint circle raw test: %s\n",
           circle_raw_passed ? "PASS" : "FAIL");
    printf("Ellipse radii raw test: %s\n",
           raw_radii_passed ? "PASS" : "FAIL");
    printf("Zero-radius tests: %s\n",
           zero_radius_passed ? "PASS" : "FAIL");
    printf("Negative-radius tests: %s\n",
           negative_passed ? "PASS" : "FAIL");

    if (!assignment_passed || !circle_grid_passed || !ellipse_grid_passed
        || !equal_radii_passed || !circle_raw_passed || !raw_radii_passed
        || !zero_radius_passed || !negative_passed)
    {
        return 1;
    }

    if (!skip_viewer)
    {
        show_frames("Task 2 - Circles and ellipses");
    }

    return 0;
}
