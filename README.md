# COME5101 - Computer Graphics

Basic 2D drawing toolkit in C: every shape is built from `set_pixel` calls, no
built-in drawing functions.

## Quick start

```bash
make                 # build every task
make test            # run the tests, logs in <task>/output/
make run             # run the demos, results shown in a window
make check-rules     # verify no built-in line/circle/fill/text calls are used
make clean           # remove build artifacts

./play.sh            # build + run task 1 in one step
./play.sh task2_ellipses
```

Builds with GCC from MSYS2 UCRT64 (`gcc`, `make`). Shared code lives in `common/`
and every task compiles it through `mk/common.mk`, so nothing is copied between tasks.

## Layout

```
Makefile            root driver (make all | test | run | check-rules | clean)
play.sh             build + run one task
mk/common.mk        shared build rules used by every task Makefile
common/include      canvas.h, colors.h, common.h, viewer.h - shared by every task
common/src          canvas.c, common.c, viewer.c - compiled into every task
scripts/            rule checker, contribution stats
COLLABORATION.md    team charter: roster, branch naming, logs

task1_styled_lines/ ... task6_plotter/
  include/          the task's own headers
  src/              the task's own implementation
  tests/            test program + reference images
  output/           regenerated images and test logs
  Makefile          include $(ROOT)/mk/common.mk
  README.md         what the task does, results, viva questions
```

## Task status

| Task | Folder | Status |
|---|---|---|
| 1 Styled lines (DDA, Bresenham, pixel grid) | `task1_styled_lines` | implemented, see [README](task1_styled_lines/README.md) |
| 2 Circles and ellipses (midpoint, radii, pixel grid) | `task2_ellipses` | implemented, see [README](task2_ellipses/README.md) |
| 3 Filling | `task3_filling` | implemented, see [README](task3_filling/README.md) |
| 4 Transformations | `task4_transformations` | implemented (matrices, reflection, solar system) |
| 5 Clipping | `task5_clipping` | implemented (Cohen-Sutherland, Sutherland-Hodgman, point clipping, viewports) |
| 6 Plotter | `task6_plotter` | implemented (rainfall bar/line chart, legend, BMP output) |

Each task has its own Makefile and builds through `mk/common.mk`, linking the
shared canvas and viewer. All six tasks are implemented and have test
programs; `make test` runs them and writes logs under each task's `output/`.

## Branches

One branch per piece of work: `feature/task1_styled_lines`, `fix/task3_boundary_fill`,
`docs/task6_plotter_readme`. Details and review rules live in
[COLLABORATION.md](COLLABORATION.md).
