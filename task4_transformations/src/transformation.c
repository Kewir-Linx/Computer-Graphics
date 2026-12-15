#include <math.h>
#include <stddef.h>

#include "canvas.h"
#include "filling.h"
#include "lines.h"
#include "transformation.h"

#define PI 3.14159265358979323846
#define ELLIPSE_SEGMENTS 64

Matrix3 matrix_identity(void)
{
    Matrix3 result = {{{1.0, 0.0, 0.0},
                       {0.0, 1.0, 0.0},
                       {0.0, 0.0, 1.0}}};
    return result;
}

Matrix3 matrix_translation(double tx, double ty)
{
    Matrix3 result = matrix_identity();
    result.m[0][2] = tx;
    result.m[1][2] = ty;
    return result;
}

Matrix3 matrix_rotation(double radians)
{
    Matrix3 result = matrix_identity();
    double cosine = cos(radians);
    double sine = sin(radians);

    result.m[0][0] = cosine;
    result.m[0][1] = -sine;
    result.m[1][0] = sine;
    result.m[1][1] = cosine;
    return result;
}

Matrix3 matrix_scaling(double sx, double sy)
{
    Matrix3 result = matrix_identity();
    result.m[0][0] = sx;
    result.m[1][1] = sy;
    return result;
}

Matrix3 matrix_shear(double shx, double shy)
{
    Matrix3 result = matrix_identity();
    result.m[0][1] = shx;
    result.m[1][0] = shy;
    return result;
}

Matrix3 matrix_multiply(Matrix3 left, Matrix3 right)
{
    Matrix3 result = {{{0.0, 0.0, 0.0},
                       {0.0, 0.0, 0.0},
                       {0.0, 0.0, 0.0}}};
    int row;
    int column;
    int term;

    for (row = 0; row < 3; row++)
    {
        for (column = 0; column < 3; column++)
        {
            for (term = 0; term < 3; term++)
            {
                result.m[row][column] +=
                    left.m[row][term] * right.m[term][column];
            }
        }
    }

    return result;
}

int matrix_inverse(Matrix3 matrix, Matrix3 *inverse)
{
    double a = matrix.m[0][0];
    double b = matrix.m[0][1];
    double c = matrix.m[0][2];
    double d = matrix.m[1][0];
    double e = matrix.m[1][1];
    double f = matrix.m[1][2];
    double g = matrix.m[2][0];
    double h = matrix.m[2][1];
    double i = matrix.m[2][2];
    double determinant;
    Matrix3 result;

    if (inverse == NULL)
    {
        return 0;
    }

    determinant = a * (e * i - f * h) -
                  b * (d * i - f * g) +
                  c * (d * h - e * g);

    if (!isfinite(determinant) || determinant == 0.0)
    {
        return 0;
    }

    result.m[0][0] = (e * i - f * h) / determinant;
    result.m[0][1] = (c * h - b * i) / determinant;
    result.m[0][2] = (b * f - c * e) / determinant;
    result.m[1][0] = (f * g - d * i) / determinant;
    result.m[1][1] = (a * i - c * g) / determinant;
    result.m[1][2] = (c * d - a * f) / determinant;
    result.m[2][0] = (d * h - e * g) / determinant;
    result.m[2][1] = (b * g - a * h) / determinant;
    result.m[2][2] = (a * e - b * d) / determinant;

    *inverse = result;
    return 1;
}

int matrix_inverse_composite(const Matrix3 *factors, size_t count,
                             Matrix3 *inverse)
{
    Matrix3 result = matrix_identity();
    size_t index;

    if ((count > 0 && factors == NULL) || inverse == NULL)
    {
        return 0;
    }

    index = count;
    while (index > 0)
    {
        Matrix3 factor_inverse;
        index--;

        if (!matrix_inverse(factors[index], &factor_inverse))
        {
            return 0;
        }

        result = matrix_multiply(result, factor_inverse);
    }

    *inverse = result;
    return 1;
}

int matrix_apply(Matrix3 matrix, Point2D point, Point2D *result)
{
    double x;
    double y;
    double w;

    if (result == NULL)
    {
        return 0;
    }

    x = matrix.m[0][0] * point.x + matrix.m[0][1] * point.y +
        matrix.m[0][2];
    y = matrix.m[1][0] * point.x + matrix.m[1][1] * point.y +
        matrix.m[1][2];
    w = matrix.m[2][0] * point.x + matrix.m[2][1] * point.y +
        matrix.m[2][2];

    if (!isfinite(x) || !isfinite(y) || !isfinite(w) || w == 0.0)
    {
        return 0;
    }

    result->x = x / w;
    result->y = y / w;
    return isfinite(result->x) && isfinite(result->y);
}

int reflect_about_line(double slope, double intercept, Matrix3 *reflection)
{
    Matrix3 factors[5];
    double angle;

    if (reflection == NULL || !isfinite(slope) || !isfinite(intercept))
    {
        return 0;
    }

    angle = atan(slope);
    factors[0] = matrix_translation(0.0, intercept);
    factors[1] = matrix_rotation(angle);
    factors[2] = matrix_scaling(1.0, -1.0);
    factors[3] = matrix_rotation(-angle);
    factors[4] = matrix_translation(0.0, -intercept);

    *reflection = factors[0];
    {
        size_t index;
        for (index = 1; index < 5; index++)
        {
            *reflection = matrix_multiply(*reflection, factors[index]);
        }
    }

    return 1;
}

static int transformed_pixel(Matrix3 transform, double x, double y,
                             int *pixel_x, int *pixel_y)
{
    Point2D point = {x, y};
    Point2D transformed;

    if (pixel_x == NULL || pixel_y == NULL ||
        !matrix_apply(transform, point, &transformed))
    {
        return 0;
    }

    *pixel_x = (int)lround(transformed.x);
    *pixel_y = (int)lround(transformed.y);
    return 1;
}

static void draw_ellipse(Matrix3 center_transform, double radius_x,
                         double radius_y, Colour fill, Colour outline)
{
    Point vertices[ELLIPSE_SEGMENTS];
    Matrix3 transform = matrix_multiply(
        center_transform, matrix_scaling(radius_x, radius_y));
    int index;

    for (index = 0; index < ELLIPSE_SEGMENTS; index++)
    {
        double angle = 2.0 * PI * (double)index / ELLIPSE_SEGMENTS;
        int x;
        int y;

        if (!transformed_pixel(transform, cos(angle), sin(angle), &x, &y))
        {
            return;
        }

        vertices[index].x = x;
        vertices[index].y = y;
    }

    fill_polygon_scanline(vertices, ELLIPSE_SEGMENTS, fill,
                          FILL_NON_ZERO, PATTERN_SOLID);
    draw_polygon_outline(vertices, ELLIPSE_SEGMENTS, outline);
}

static void draw_orbit(Matrix3 center_transform, double radius,
                       Colour colour)
{
    int index;
    int previous_x;
    int previous_y;

    if (!transformed_pixel(
            matrix_multiply(center_transform, matrix_scaling(radius, radius)),
            1.0, 0.0, &previous_x, &previous_y))
    {
        return;
    }

    for (index = 1; index <= ELLIPSE_SEGMENTS; index++)
    {
        double angle = 2.0 * PI * (double)index / ELLIPSE_SEGMENTS;
        int x;
        int y;

        if (!transformed_pixel(
                matrix_multiply(center_transform,
                                matrix_scaling(radius, radius)),
                cos(angle), sin(angle), &x, &y))
        {
            return;
        }

        draw_styled_line(previous_x, previous_y, x, y, 0xF0, colour);
        previous_x = x;
        previous_y = y;
    }
}

void render_solar_system_frame(unsigned frame_index)
{
    Colour background = {12, 16, 36};
    Colour orbit_colour = {100, 110, 145};
    Colour sun_fill = {255, 190, 30};
    Colour sun_outline = {255, 235, 120};
    Colour planet_fill = {50, 145, 245};
    Colour planet_outline = {190, 225, 255};
    Colour moon_fill = {205, 215, 225};
    Colour moon_outline = {255, 255, 255};
    Matrix3 system_center = matrix_translation(WIDTH / 2.0, HEIGHT / 2.0);
    double frame_angle =
        2.0 * PI * (double)(frame_index % SOLAR_SYSTEM_FRAME_COUNT) /
        SOLAR_SYSTEM_FRAME_COUNT;
    double moon_angle = 3.0 * frame_angle;
    Matrix3 planet_center;
    Matrix3 moon_center;

    init_canvas(background);

    draw_orbit(system_center, 150.0, orbit_colour);
    draw_ellipse(system_center, 35.0, 35.0, sun_fill, sun_outline);

    planet_center = matrix_multiply(
        system_center,
        matrix_multiply(matrix_rotation(frame_angle),
                        matrix_translation(150.0, 0.0)));
    draw_orbit(planet_center, 38.0, orbit_colour);
    draw_ellipse(planet_center, 19.0, 19.0, planet_fill, planet_outline);

    moon_center = matrix_multiply(
        planet_center,
        matrix_multiply(matrix_rotation(moon_angle),
                        matrix_translation(38.0, 0.0)));
    draw_ellipse(moon_center, 8.0, 8.0, moon_fill, moon_outline);
}
