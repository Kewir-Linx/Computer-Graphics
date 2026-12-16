# Task 2 - Midpoint ellipses and atom demo

`draw_midpoint_ellipse()` draws an axis-aligned ellipse using integer
incremental decision parameters and four-way symmetry. Radii must be
non-negative. A zero radius is handled as a horizontal or vertical line; when
both radii are equal, the same routine draws a circle.

`draw_rotated_ellipse()` generates the first-quadrant midpoint ellipse points,
traces the four symmetric quadrants in order, and transforms each point using
Task 4's `3 x 3` homogeneous matrices (`T(centre_x, centre_y) * R(angle)` via
`matrix_apply()`), bridging occasional 1-pixel rounding gaps between
consecutive rotated points. `draw_atom()` draws a nucleus circle filled with
Task 3's `seed_fill_span()` and three orbital ellipses rotated by `0`, `60`, and
`120` degrees.

## Algorithm outline

1. Start at `(0, radius_y)` and initialize the region 1 decision parameter:
   `p1_scaled = 4*radius_y^2 - 4*radius_x^2*radius_y + radius_x^2`.
   The parameter is scaled by four to keep its quarter-pixel term integral;
   the assignment case's unscaled value is `p1 = -332`.
2. While `2*radius_y^2*x < 2*radius_x^2*y`, increment `x`, update the decision
   parameter, and decrement `y` when the midpoint selects the diagonal pixel.
3. Initialize the region 2 decision parameter at `(x + 1/2, y - 1)`.
4. While `y > 0`, decrement `y`, update the decision parameter,
   and increment `x` when the midpoint selects the diagonal pixel.
5. For axis-aligned ellipses, plot `(x, y)`, `(-x, y)`, `(x, -y)`, and `(-x, -y)`
   relative to the ellipse centre.
6. For rotated ellipses (`draw_rotated_ellipse`), collect the first-quadrant
   points, walk the closed four-quadrant perimeter, apply `T(cx, cy) * R(theta)`
   via `matrix_apply()`, and round each transformed coordinate to pixels.
7. For the atom illustration (`draw_atom`), draw the nucleus outline with
   `draw_midpoint_ellipse()`, fill its interior with `seed_fill_span()`, and
   draw the three orbital ellipses at `0`, `60`, and `120` degrees.

## Verification

From the repository root:

```sh
make -C task2_ellipses test
make check-rules
```

The test program verifies:
- The assignment case `radius_x = 8`, `radius_y = 6` (`p1 = -332`), all
  specified first-quadrant pixels, and four-way symmetry.
- Equal-radii circle symmetry (`radius_x = radius_y = 30`).
- Zero-radius horizontal and vertical degenerate ellipses.
- Rotated ellipses (`0` and `90` degrees) and the atom picture (`0`, `60`,
  `120` degree orbital ellipses plus Task 3 span-filled nucleus).

Generated outputs in `task2_ellipses/output/`:
- `test_results.txt`
- `midpoint_ellipse_8x6.bmp`
- `circle_special_case.bmp`
- `zero_radius_ellipses.bmp`
- `atom_picture.bmp`

Pass `--no-viewer` to `task2_tests.exe` to run the checks and regenerate the
BMPs without opening the interactive viewer window.
