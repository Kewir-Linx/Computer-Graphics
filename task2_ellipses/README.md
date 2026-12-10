# Task 2 - Midpoint ellipses

`draw_midpoint_ellipse()` draws an axis-aligned ellipse using integer
incremental decision parameters and four-way symmetry. Radii must be
non-negative. A zero radius is handled as a horizontal or vertical line; when
both radii are equal, the same routine draws a circle.

## Algorithm outline

1. Start at `(0, radius_y)` and initialize the region 1 decision parameter:
   `p1_scaled = 4*radius_y^2 - 4*radius_x^2*radius_y + radius_x^2`.
   The parameter is scaled by four to keep its quarter-pixel term integral;
   the assignment case's unscaled value is `p1=-332`.
2. While the slope is less than `-1`, increment `x`, update the decision
   parameter, and decrement `y` when the midpoint selects the diagonal pixel.
3. Initialize the region 2 decision parameter at `(x + 1/2, y - 1)`.
4. While `y > 0`, decrement `y`, update the decision parameter,
   and increment `x` when the midpoint selects the diagonal pixel.
5. After each step, plot `(x,y)`, `(-x,y)`, `(x,-y)`, and `(-x,-y)`
   relative to the ellipse centre.

## Verification

Run `make test` from this folder. The test checks the assignment case
`radius_x=8`, `radius_y=6` (whose unscaled region 1 initial decision value is
`p1=-332`), the specified first-quadrant pixels, and four-way symmetry. It
also checks the equal-radii circle case and zero-radius line cases. The passing
scenes are displayed together in the viewer.

The assignment's atom illustration is deferred until the Task 4 transformation
matrices are implemented, as required for rotating the plotted ellipse points.
