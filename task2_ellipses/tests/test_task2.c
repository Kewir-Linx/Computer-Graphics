#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "canvas.h"
#include "ellipse.h"
#include "transformation.h"
#include "viewer.h"

typedef struct
{
    int x;
    int y;
} PixelPoint;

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

static int is_expected_ellipse_pixel(
    int x,
    int y,
    const PixelPoint *points,
    int point_count
)
{
    for (int i = 0; i < point_count; i++)
    {
        if (points[i].x == x && points[i].y == y)
        {
            return 1;
        }
    }
    return 0;
}

static int rotated_tip_drawn(
    int centre_x,
    int centre_y,
    double local_x,
    double local_y,
    double angle_degrees,
    Colour expected
)
{
    double radians = angle_degrees * (acos(-1.0) / 180.0);
    Matrix3 transform = matrix_multiply(
        matrix_translation((double)centre_x, (double)centre_y),
        matrix_rotation(radians)
    );
    Point2D src = {local_x, local_y};
    Point2D dst;

    if (!matrix_apply(transform, src, &dst))
    {
        return 0;
    }

    return pixel_is((int)lround(dst.x), (int)lround(dst.y), expected);
}

static int test_assignment_ellipse(Colour background, Colour outline)
{
    const int centre_x = 100;
    const int centre_y = 100;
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
    draw_midpoint_ellipse(
        centre_x, centre_y, radius_x, radius_y, outline
    );

    printf("Assignment case rx=%d, ry=%d: p1 = %d\n",
           radius_x, radius_y, p1_unscaled);

    for (int y = -radius_y - 1; y <= radius_y + 1; y++)
    {
        for (int x = -radius_x - 1; x <= radius_x + 1; x++)
        {
            int should_be_drawn =
                abs(x) <= radius_x && abs(y) <= radius_y
                && is_expected_ellipse_pixel(
                    abs(x), abs(y), expected, expected_count
                );
            if (pixel_is(centre_x + x, centre_y + y, outline) != should_be_drawn)
            {
                passed = 0;
            }
        }
    }

    save_canvas_bmp("midpoint_ellipse_8x6.bmp");
    add_frame("Midpoint ellipse: radii 8 and 6");
    return passed;
}

static int test_circle_case(Colour background, Colour outline)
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
    add_frame("Circle special case: equal radii");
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

    save_canvas_bmp("zero_radius_ellipses.bmp");
    add_frame("Degenerate ellipses: zero radius");
    return passed;
}

static int test_rotated_ellipse(Colour background, Colour outline)
{
    const int centre_x = 300;
    const int centre_y = 300;
    const int rx = 80;
    const int ry = 30;
    int passed = 1;

    clear_canvas(background);
    draw_rotated_ellipse(centre_x, centre_y, rx, ry, 90.0, outline);

    if (!pixel_is(centre_x, centre_y + rx, outline)
        || !pixel_is(centre_x, centre_y - rx, outline)
        || !pixel_is(centre_x + ry, centre_y, outline)
        || !pixel_is(centre_x - ry, centre_y, outline)
        || pixel_is(centre_x + rx, centre_y, outline)
        || pixel_is(centre_x, centre_y, outline))
    {
        passed = 0;
    }

    clear_canvas(background);
    draw_rotated_ellipse(centre_x, centre_y, rx, ry, 0.0, outline);
    if (!pixel_is(centre_x + rx, centre_y, outline)
        || !pixel_is(centre_x - rx, centre_y, outline)
        || !pixel_is(centre_x, centre_y + ry, outline)
        || !pixel_is(centre_x, centre_y - ry, outline))
    {
        passed = 0;
    }

    return passed;
}

static int test_atom_scene(Colour background)
{
    const int centre_x = 300;
    const int centre_y = 300;
    const int orbit_rx = 200;
    const int orbit_ry = 65;
    const int nucleus_r = 28;
    const Colour orbit_blue = {30, 95, 200};
    const Colour nucleus_fill = {235, 110, 35};
    const Colour nucleus_outline = {130, 45, 10};
    const double angles[3] = {0.0, 60.0, 120.0};
    int passed = 1;

    clear_canvas(background);
    draw_atom(
        centre_x, centre_y,
        orbit_rx, orbit_ry, nucleus_r,
        orbit_blue, nucleus_fill, nucleus_outline
    );

    if (!pixel_is(centre_x, centre_y, nucleus_fill)
        || !pixel_is(centre_x + 12, centre_y + 12, nucleus_fill)
        || !pixel_is(centre_x - 12, centre_y - 12, nucleus_fill)
        || !pixel_is(centre_x + nucleus_r, centre_y, nucleus_outline)
        || !pixel_is(centre_x - nucleus_r, centre_y, nucleus_outline)
        || !pixel_is(centre_x, centre_y + nucleus_r, nucleus_outline)
        || !pixel_is(centre_x, centre_y - nucleus_r, nucleus_outline))
    {
        passed = 0;
    }

    for (int i = 0; i < 3; i++)
    {
        if (!rotated_tip_drawn(
                centre_x, centre_y, (double)orbit_rx, 0.0, angles[i], orbit_blue)
            || !rotated_tip_drawn(
                centre_x, centre_y, -(double)orbit_rx, 0.0, angles[i], orbit_blue)
            || !rotated_tip_drawn(
                centre_x, centre_y, 0.0, (double)orbit_ry, angles[i], orbit_blue)
            || !rotated_tip_drawn(
                centre_x, centre_y, 0.0, -(double)orbit_ry, angles[i], orbit_blue))
        {
            passed = 0;
        }
    }

    save_canvas_bmp("atom_picture.bmp");
    add_frame("Atom: 0, 60, 120 deg ellipses + filled nucleus");
    return passed;
}

int main(int argc, char **argv)
{
    const Colour white = {255, 255, 255};
    const Colour black = {0, 0, 0};
    int skip_viewer = (argc > 1 && strcmp(argv[1], "--no-viewer") == 0);
    int assignment_passed;
    int circle_passed;
    int degenerate_passed;
    int rotated_passed;
    int atom_passed;

    init_canvas(white);
    assignment_passed = test_assignment_ellipse(white, black);
    circle_passed = test_circle_case(white, black);
    degenerate_passed = test_zero_radius_cases(white, black);
    rotated_passed = test_rotated_ellipse(white, black);
    atom_passed = test_atom_scene(white);

    printf("Assignment ellipse test: %s\n", assignment_passed ? "PASS" : "FAIL");
    printf("Equal-radii circle test: %s\n", circle_passed ? "PASS" : "FAIL");
    printf("Zero-radius tests: %s\n", degenerate_passed ? "PASS" : "FAIL");
    printf("Rotated ellipse test: %s\n", rotated_passed ? "PASS" : "FAIL");
    printf("Atom scene test: %s\n", atom_passed ? "PASS" : "FAIL");

    if (!assignment_passed || !circle_passed || !degenerate_passed
        || !rotated_passed || !atom_passed)
    {
        return 1;
    }

    if (!skip_viewer)
    {
        show_frames("Task 2 - Ellipses");
    }

    return 0;
}
