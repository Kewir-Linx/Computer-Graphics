# Task 2 - Midpoint circle, ellipse and radii

`draw_midpoint_ellipse()` draws an axis-aligned ellipse using integer
incremental decision parameters and four-way symmetry. Radii must be
non-negative. A zero radius is handled as a horizontal or vertical line; when
both radii are equal, the same routine draws a circle.

`draw_midpoint_circle()` draws a circle with the midpoint circle algorithm and
eight-way symmetry. `draw_ellipse_radii()` draws the horizontal and vertical
radii from the centre to the outline.

The pixel grid from Task 1 is reused to show every logical pixel as one cell:
`draw_midpoint_circle_grid()`, `draw_midpoint_ellipse_grid()` and
`draw_ellipse_radii_grid()` plot the shapes in logical pixel coordinates.

## Algorithm outline

### Midpoint ellipse

1. Start at `(0, radius_y)` and initialize the region 1 decision parameter:
   `p1_scaled = 4*radius_y^2 - 4*radius_x^2*radius_y + radius_x^2`.
   The parameter is scaled by four to keep its quarter-pixel term integral;
   the assignment case's unscaled value is `p1 = -332`.
2. While `2*radius_y^2*x < 2*radius_x^2*y`, increment `x`, update the decision
   parameter, and decrement `y` when the midpoint selects the diagonal pixel.
3. Initialize the region 2 decision parameter at `(x + 1/2, y - 1)`.
4. While `y > 0`, decrement `y`, update the decision parameter,
   and increment `x` when the midpoint selects the diagonal pixel.
5. Plot `(x, y)`, `(-x, y)`, `(x, -y)`, and `(-x, -y)` relative to the
   ellipse centre.

### Midpoint circle

1. Start at `(0, radius)` with decision parameter `d = 1 - radius`.
2. While `x < y`, increment `x`. If `d < 0`, add `2*x + 1`; else decrement `y`
   and add `2*(x - y) + 1`.
3. Plot each point with eight-way symmetry:
   `(±x, ±y)` and `(±y, ±x)` relative to the centre.

### Radii

`draw_ellipse_radii()` draws the horizontal segment from `(cx - rx, cy)` to
`(cx + rx, cy)` and the vertical segment from `(cx, cy - ry)` to `(cx, cy + ry)`.
For a circle both radii are equal to the circle radius.

### Pixel grid

- `draw_pixel_grid()` draws a cell grid over the screen (Task 1).
- Logical pixel `(0,0)` is the cell just above and to the right of the screen
  centre; the tests use cell size 20 pixels.
- Radii are drawn first and the outline second, so the outline stays on top at
  the tips of the axes.

## Verification

From the repository root:

```sh
make -C task2_ellipses test
make check-rules
```

The test program verifies:
- The assignment case `radius_x = 8`, `radius_y = 6` (`p1 = -332`), all
  specified first-quadrant pixels, and four-way symmetry, on the pixel grid.
- Midpoint circle radius 10 on the pixel grid with radii: eight-way symmetry
  and all radius cells.
- Midpoint ellipse radii 12 and 7 on the pixel grid with radii: four-way
  symmetry and all radius cells.
- Equal-radii ellipse circle (`radius = 30`) and midpoint circle (`radius = 30`)
  on the plain canvas.
- Ellipse radii on the plain canvas (`radius_x = 60`, `radius_y = 40`).
- Zero-radius horizontal, vertical and point cases.
- Negative radii are ignored and draw nothing.

Generated outputs in `task2_ellipses/output/`:
- `test_results.txt`
- `midpoint_ellipse_8x6.bmp`
- `circle_with_radii.bmp`
- `ellipse_with_radii.bmp`
- `circle_special_case.bmp`
- `zero_radius_ellipses.bmp`

Pass `--no-viewer` to `task2_tests.exe` to run the checks and regenerate the
BMPs without opening the interactive viewer window.
