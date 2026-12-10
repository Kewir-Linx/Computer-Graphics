#include <stdio.h>
#include <stdlib.h>
#include "canvas.h"
#include "ellipse.h"
#include "viewer.h"

typedef struct
{
    int x;
    int y;
} Point;

static int pixel_is(int x, int y, Colour expected)
{
    if (x < 0 || x >= WIDTH || y < 0 || y >= HEIGHT)
    {
        return 0;
    }

    const Colour *pixels = canvas_pixels();
    int screen_y = HEIGHT - 1 - y;
    Colour actual = pixels[screen_y * WIDTH + x];

    return actual.r == expected.r
        && actual.g == expected.g
        && actual.b == expected.b;
}

static int is_expected_ellipse_pixel(
    int x,
    int y,
    const Point *points,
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

static int test_assignment_ellipse(Colour background, Colour outline)
{
    const int centre_x = 100;
    const int centre_y = 100;
    const int radius_x = 8;
    const int radius_y = 6;
    const Point expected[] = {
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

    add_frame("Degenerate ellipses: zero radius");
    return passed;
}

int main(void)
{
    const Colour white = {255, 255, 255};
    const Colour black = {0, 0, 0};
    int assignment_passed;
    int circle_passed;
    int degenerate_passed;

    init_canvas(white);
    assignment_passed = test_assignment_ellipse(white, black);
    circle_passed = test_circle_case(white, black);
    degenerate_passed = test_zero_radius_cases(white, black);

    printf("Assignment ellipse test: %s\n", assignment_passed ? "PASS" : "FAIL");
    printf("Equal-radii circle test: %s\n", circle_passed ? "PASS" : "FAIL");
    printf("Zero-radius tests: %s\n", degenerate_passed ? "PASS" : "FAIL");

    if (!assignment_passed || !circle_passed || !degenerate_passed)
    {
        return 1;
    }

    show_frames("Task 2 - Ellipses");
    return 0;
}
