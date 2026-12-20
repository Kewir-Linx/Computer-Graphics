# Task 6 - Chart plotter

`plotter` reads a small `Label value` data file (monthly rainfall in Bamenda,
`rainfall.txt`) and draws a chart on the shared canvas:

- axes with tick marks, labels, a title and dotted grid lines;
- a bar chart with pattern-filled bars (Task 3 hatch pattern);
- a dashed line graph of the same data with point markers (Task 1 lines);
- a legend box with a bar sample and a line sample.

The data window `0..count` by `0..ymax` is mapped to the plot viewport with
Task 5's `window_to_viewport()`. Bars are clipped with Sutherland-Hodgman,
lines are clipped with Cohen-Sutherland (`clip_line_to_viewport`), and marker
pixels are point-clipped with `clip_point()`, so nothing is drawn outside the
plot area. Text uses a small 5x7 bitmap font drawn with `set_pixel()` only.

## Build and run

From the repository root:

```sh
make -C task6_plotter          # build tests and plotter
make -C task6_plotter test     # run tests + write output/chart.bmp
make -C task6_plotter run      # write chart.bmp and show the chart window
```

Or run the plotter directly:

```sh
task6_plotter/build/plotter task6_plotter/rainfall.txt task6_plotter/output/chart.bmp
```

## Tests

`make test` runs `task6_tests` (without the viewer) and then the plotter:

- reads 12 data rows and checks that the values are positive;
- checks that the x and y axes are drawn;
- checks that hatched blue bars and the red dashed line/markers exist;
- checks that all bar/line/marker pixels stay inside the plot area;
- checks the point marker at the first data point.

Outputs in `task6_plotter/output/`:

- `test_results.txt`
- `chart.bmp` (600 x 600 chart image)
