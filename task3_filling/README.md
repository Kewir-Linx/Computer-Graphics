# TASK 3 – POLYGON FILLING WITH RULES AND PATTERNS

## 1. Project Overview

This task implements polygon filling on the shared pixel canvas. It provides a
scan-line fill that uses an edge table and an active edge table, supports the
even–odd and non-zero winding rules, fills with solid, checkerboard and
diagonal-hatch patterns, and adds a non-recursive, span-based seed fill.

Every pixel is written through `set_pixel()`; no built-in drawing or filling
routine is used.

## 2. Objectives

- Build an edge table (ET) and an active edge table (AET) from a polygon.
- Fill polygons with the even–odd rule.
- Fill polygons with the non-zero winding rule.
- Choose the fill pattern from the pixel position (solid, checkerboard, hatch).
- Implement a span-based seed fill that stores only one seed per run and does
  not use recursion.
- Verify the result against the assignment's five-pointed-star test case.

## 3. Technologies Used

- **Programming Language:** C
- **Compiler:** GCC
- **Development Environment:** Visual Studio Code
- **Compiler Environment:** MSYS2 UCRT64
- **Display:** Win32 window (shared viewer in `common/src/viewer.c`)

## 4. Project Structure

```text
task3_filling/
├── include/
│   └── filling.h      Point, FillRule, Pattern and the public functions
├── src/
│   └── filling.c      scan-line fill, patterns, seed fill, outline
├── tests/
│   └── test_task3.c   star rule tests, pattern and seed-fill demos
├── output/
│   └── test_results.txt   written by `make test`
├── Makefile           include $(ROOT)/mk/common.mk
└── README.md
```

The canvas, colours and viewer come from `common/` and are compiled into the
task through `mk/common.mk`.

## 5. Implementation Details

### 5.1 Reading pixels

The canvas only exposes `canvas_pixels()`, and that buffer keeps row 0 at the
top of the image. Because `set_pixel()` stores `y` flipped, the fill code reads
a pixel back with the same flip:

```text
read_pixel(x, y) = canvas_pixels()[(HEIGHT - 1 - y) * WIDTH + x]
```

### 5.2 Edge table and active edge table

For each polygon edge that is not horizontal:

- take the lower and upper endpoints by `y`;
- store `y_max`, the `x` at the lower endpoint, `dx/dy`, and the direction
  (`+1` if the edge points up, `-1` if it points down);
- place the edge in the edge-table bucket for its lower `y`.

The fill then sweeps the scan-lines from bottom to top:

```text
for each scan-line y:
    remove active edges whose y_max <= y
    add the edges stored in edge_table[y]
    sort the active edges by their current x
    fill the spans between successive intersections
    advance every active x by dx/dy
```

### 5.3 Fill rules

Inside one scan-line the intersections are walked from left to right. Each edge
crossed toggles the parity and updates the winding count.

```text
parity  = 0
winding = 0
for each active edge i:
    parity  = parity XOR 1
    winding = winding + direction(i)
    if there is a next edge:
        inside = even-odd ? parity : (winding != 0)
        if inside: fill_span(x[i], x[i+1])
```

- **Even–odd:** a point is inside when the number of crossings to its left is
  odd.
- **Non-zero:** a point is inside when the summed edge directions around it are
  not zero.

### 5.4 Patterns

The pattern is a function of the pixel position, evaluated for every filled
pixel:

| Pattern | Rule |
|---|---|
| Solid | always paint |
| Checkerboard | `((x / 4) + (y / 4)) % 2 == 0` |
| Diagonal hatch | `((x + y) % 8) < 4` |

### 5.5 Span-based seed fill

The seed fill floods a whole horizontal run at a time and stores seeds on an
explicit stack, so it never recurses:

```text
push(start)
while stack is not empty:
    pop a seed
    if the seed is not an open pixel: continue
    walk left and right to the ends of the run
    fill the run
    for the lines above and below:
        push one seed for each open run
```

A pixel counts as open when it lies on the canvas and is neither the boundary
colour nor the fill colour.

## 6. Testing and Verification

The test program builds the assignment's five-pointed star, scaled by 20 for
display:

```text
(10,0) (16,18) (1,7) (19,7) (4,18)
```

| Test | Expected result | Observed |
|---|---|---|
| Winding number at centre (200,180) | 2 | 2 |
| Even–odd rule at the centre | central pentagon empty | EMPTY |
| Non-zero rule at the centre | central pentagon filled | FILLED |
| Checkerboard pattern | 4×4 alternating squares | drawn |
| Diagonal hatch pattern | repeating diagonal bands | drawn |
| Span seed fill inside a triangle | interior filled | FILLED |

The centre of the star is `(10,9)`; scaled by 20 it is `(200,180)`. A ray to the
right crosses two edges of the pentagram, both pointing the same way, so the
winding number is 2. The even–odd rule therefore treats the centre as outside
(2 is even), while the non-zero rule treats it as inside (2 is not zero). The
program reads the centre pixel back from the canvas after each fill and reports
`EMPTY - OK` / `FILLED - OK`, and the output is saved to `output/test_results.txt`
by `make test`.

## 7. Compilation and Execution

From the repository root:

```bash
make task3_filling     # build
make test              # run every task's tests (log in task3_filling/output/)
./play.sh task3_filling  # build + run task 3
```

From this task folder:

```bash
make        # build build/task3_tests
make test   # run the tests, log in output/test_results.txt
make run    # run the demo and show the results in a window
```

The program saves each scene as a BMP and collects the five scenes with
`add_frame()`, then shows them together with `show_frames()`.

## 8. Output Images and Window

`make run` and `make test` run the program from inside `output/`, so each scene
is written there as a BMP:

```text
star_even_odd.bmp    star_nonzero.bmp    star_checkerboard.bmp
star_hatch.bmp       seed_fill.bmp
```

The same five scenes are collected with `add_frame()` and displayed in a single
window by `show_frames()`; arrow keys or a mouse click change the frame, and Esc
or the close button ends the program. On systems without the Win32 viewer the
window is skipped, but the BMP files are still written because the canvas saves
itself in plain C.

## 9. Conclusion

Task 3 provides an edge-table/active-edge-table scan-line fill with the
even–odd and non-zero rules, position-based solid, checkerboard and diagonal
hatch patterns, and a non-recursive span-based seed fill. All required test
cases pass, and the module is ready to be used by the plotter in Task 6.
