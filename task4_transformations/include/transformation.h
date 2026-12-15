#ifndef TRANSFORMATION_H
#define TRANSFORMATION_H

#include <stddef.h>

typedef struct {
    double x;
    double y;
} Point2D;

typedef struct {
    double m[3][3];
} Matrix3;

Matrix3 matrix_identity(void);
Matrix3 matrix_translation(double tx, double ty);
Matrix3 matrix_rotation(double radians);
Matrix3 matrix_scaling(double sx, double sy);
Matrix3 matrix_shear(double shx, double shy);
Matrix3 matrix_multiply(Matrix3 left, Matrix3 right);

/* Return 1 on success and 0 for a singular matrix or invalid output pointer. */
int matrix_inverse(Matrix3 matrix, Matrix3 *inverse);
int matrix_inverse_composite(const Matrix3 *factors, size_t count,
                             Matrix3 *inverse);
int matrix_apply(Matrix3 matrix, Point2D point, Point2D *result);

/* Reflect across y = slope*x + intercept. */
int reflect_about_line(double slope, double intercept, Matrix3 *reflection);

/* Draw one deterministic frame of the Task 4 hierarchical solar system. */
void render_solar_system_frame(unsigned frame_index);

#define SOLAR_SYSTEM_FRAME_COUNT 36u

#endif
