# Task 4 - Transformations and hierarchy

Task 4 implements 3 x 3 homogeneous matrices, composite inversion, reflection
about `y = mx + c`, and a 36-frame hierarchical solar-system demo. It reuses
Task 1's styled line routine for dashed orbits and Task 3's polygon filling and
outline routines for the bodies. No built-in drawing APIs are used.

## Matrix convention

Points are column vectors `[x, y, 1]^T`. A product `A * B` applies `B` first,
then `A`. The y-axis follows the shared canvas convention and increases
upwards.

The module provides translation, rotation (radians), scaling, shear,
multiplication, point application, and inversion. For factors `M0 ... Mn`, the
composite is `M0 * ... * Mn`; its inverse is computed as
`inverse(Mn) * ... * inverse(M0)`.

## Reflection pseudocode

```text
theta = atan(m)
reflect_x = scaling(1, -1)
reflection = translation(0, c)
             * rotation(theta)
             * reflect_x
             * rotation(-theta)
             * translation(0, -c)
```

For `y = x + 1`, the expected matrix is
`[[0, 1, -1], [1, 0, 1], [0, 0, 1]]`. Applying it to `(4, 1)` gives `(0, 5)`;
applying it again restores `(4, 1)`.

## Solar-system hierarchy

Each frame uses a sun-centred transform. The planet transform is
`T_sun * R_orbit * T_planet_orbit`; the moon transform is
`planet_transform * R_moon * T_moon_orbit`. Each body is formed from 64 points
on a unit circle, transformed into an ellipse, then filled and outlined using
Task 3. Task 1 draws the dashed orbit paths.

Task 2's ellipse header and implementation are currently empty, so this demo
uses polygonal ellipses locally rather than calling a not-yet-available midpoint
ellipse function. The Task 2 files are not changed by this task.

## Tests and running

The test program checks the required reflection matrix and point, composite
inverse order, singular-matrix rejection, and the sun/planet/moon pixels in
frame 0. It also saves and displays 36 frames.

From the repository root:

```sh
make -C task4_transformations test
make -C task4_transformations run
```

The generated BMP frames and `test_results.txt` are written under
`task4_transformations/output/`.
