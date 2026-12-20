# Task 5 - Clipping and viewports

`clipping.c` implements:

- Cohen-Sutherland line clipping with exposed 4-bit region codes
  (`CLIP_LEFT=1`, `CLIP_RIGHT=2`, `CLIP_BOTTOM=4`, `CLIP_TOP=8`);
- Sutherland-Hodgman polygon clipping against a rectangular window, with a
  `sutherland_hodgman_clip_trace()` variant that prints the intermediate
  polygon after each edge (left, right, bottom, top);
- point clipping (`clip_point`) for markers;
- the window-to-viewport transformation (`window_to_viewport`) and
  `clip_line_to_viewport()`, which clips a line to a window and maps it.

The test program checks the assignment cases and shows four frames:

1. Cohen-Sutherland line clipping with printed region codes.
2. Sutherland-Hodgman polygon clipping with every intermediate polygon.
3. Point clipping for markers (inside markers green, rejected markers red X).
4. Two side-by-side viewports: the whole scene overview on the left and a
   zoomed window on the right. On this last frame the arrow keys move the zoom
   window; the orange rectangle in the overview shows its position.

## Build and run

From the repository root:

```sh
make -C task5_clipping test     # run tests, log in output/test_results.txt
make -C task5_clipping run      # run the interactive demo
```

The viewer is shared (`common/src/viewer.c`). Arrow keys normally change
frames; on the last frame they call the task's zoom callback instead.
