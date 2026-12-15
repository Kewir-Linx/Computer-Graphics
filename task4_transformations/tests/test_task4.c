#include <math.h>
#include <stdio.h>

#include "canvas.h"
#include "transformation.h"
#include "viewer.h"

#define EPSILON 1e-9

static int close_to(double actual, double expected)
{
    return fabs(actual - expected) < EPSILON;
}

static int matrices_close(Matrix3 actual, Matrix3 expected)
{
    int row;
    int column;

    for (row = 0; row < 3; row++)
    {
        for (column = 0; column < 3; column++)
        {
            if (!close_to(actual.m[row][column],
                          expected.m[row][column]))
            {
                return 0;
            }
        }
    }

    return 1;
}

static int colour_at(int x, int y, Colour expected)
{
    const Colour *pixels = canvas_pixels();
    Colour actual = pixels[(HEIGHT - 1 - y) * WIDTH + x];

    return actual.r == expected.r &&
           actual.g == expected.g &&
           actual.b == expected.b;
}

static int test_reflection(void)
{
    Matrix3 reflection;
    Matrix3 expected = {{{0.0, 1.0, -1.0},
                         {1.0, 0.0, 1.0},
                         {0.0, 0.0, 1.0}}};
    Point2D point = {4.0, 1.0};
    Point2D reflected;
    Point2D restored;

    if (!reflect_about_line(1.0, 1.0, &reflection) ||
        !matrices_close(reflection, expected))
    {
        printf("FAIL: reflection matrix for y = x + 1\n");
        return 0;
    }

    if (!matrix_apply(reflection, point, &reflected) ||
        !close_to(reflected.x, 0.0) ||
        !close_to(reflected.y, 5.0))
    {
        printf("FAIL: reflecting (4,1) should give (0,5)\n");
        return 0;
    }

    if (!matrix_apply(reflection, reflected, &restored) ||
        !close_to(restored.x, point.x) ||
        !close_to(restored.y, point.y))
    {
        printf("FAIL: applying the reflection twice should restore (4,1)\n");
        return 0;
    }

    printf("PASS: reflection matrix and assignment point test\n");
    return 1;
}

static int test_matrix_primitives(void)
{
    Point2D point = {3.0, 4.0};
    Point2D transformed;
    Matrix3 transform = matrix_multiply(
        matrix_translation(5.0, -2.0),
        matrix_multiply(matrix_rotation(acos(-1.0) / 2.0),
                        matrix_scaling(2.0, 3.0)));
    Matrix3 shear = matrix_shear(2.0, -1.0);

    if (!matrix_apply(transform, point, &transformed) ||
        !close_to(transformed.x, -7.0) ||
        !close_to(transformed.y, 4.0))
    {
        printf("FAIL: translation/rotation/scaling composition\n");
        return 0;
    }

    if (!matrix_apply(shear, point, &transformed) ||
        !close_to(transformed.x, 11.0) ||
        !close_to(transformed.y, 1.0))
    {
        printf("FAIL: shear transformation\n");
        return 0;
    }

    printf("PASS: translation, rotation, scaling, multiplication, and shear\n");
    return 1;
}

static int test_inverse_composite(void)
{
    Matrix3 factors[3] = {
        {{{1.0, 0.0, 7.0}, {0.0, 1.0, -2.0}, {0.0, 0.0, 1.0}}},
        {{{0.0, -1.0, 0.0}, {1.0, 0.0, 0.0}, {0.0, 0.0, 1.0}}},
        {{{2.0, 0.0, 0.0}, {0.0, 3.0, 0.0}, {0.0, 0.0, 1.0}}}
    };
    Matrix3 composite = matrix_identity();
    Matrix3 inverse;
    Matrix3 identity;
    int index;

    for (index = 0; index < 3; index++)
    {
        composite = matrix_multiply(composite, factors[index]);
    }

    if (!matrix_inverse_composite(factors, 3, &inverse))
    {
        printf("FAIL: inverse of composite transforms\n");
        return 0;
    }

    identity = matrix_multiply(composite, inverse);
    if (!matrices_close(identity, matrix_identity()))
    {
        printf("FAIL: composite multiplied by inverse is not identity\n");
        return 0;
    }

    identity = matrix_multiply(inverse, composite);
    if (!matrices_close(identity, matrix_identity()))
    {
        printf("FAIL: inverse multiplied by composite is not identity\n");
        return 0;
    }

    factors[2] = matrix_scaling(0.0, 1.0);
    if (matrix_inverse_composite(factors, 3, &inverse))
    {
        printf("FAIL: singular composite was accepted\n");
        return 0;
    }

    printf("PASS: composite inverse order and singular matrix rejection\n");
    return 1;
}

static int test_solar_system_frame(void)
{
    Colour sun = {255, 190, 30};
    Colour planet = {50, 145, 245};
    Colour moon = {205, 215, 225};

    render_solar_system_frame(0);

    if (!colour_at(WIDTH / 2, HEIGHT / 2, sun) ||
        !colour_at(WIDTH / 2 + 150, HEIGHT / 2, planet) ||
        !colour_at(WIDTH / 2 + 150 + 38, HEIGHT / 2, moon))
    {
        printf("FAIL: expected sun, planet, and moon in frame 0\n");
        return 0;
    }

    printf("PASS: hierarchical solar system frame 0\n");
    return 1;
}

int main(void)
{
    unsigned frame;
    int passed = 0;
    int total = 4;
    char filename[40];
    char title[40];

    printf("Task 4 - Transformations\n");
    passed += test_reflection();
    passed += test_matrix_primitives();
    passed += test_inverse_composite();
    passed += test_solar_system_frame();

    for (frame = 0; frame < SOLAR_SYSTEM_FRAME_COUNT; frame++)
    {
        render_solar_system_frame(frame);
        snprintf(filename, sizeof(filename), "solar_system_%02u.bmp", frame);
        snprintf(title, sizeof(title), "Solar system frame %u/%u",
                 frame + 1, SOLAR_SYSTEM_FRAME_COUNT);
        save_canvas_bmp(filename);
        add_frame(title);
    }

    printf("Tests passed: %d/%d\n", passed, total);
    printf("Rendered %u animation frames.\n", SOLAR_SYSTEM_FRAME_COUNT);
    show_frames("Task 4 - Solar System Animation");

    return passed == total ? 0 : 1;
}
