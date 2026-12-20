#include <stdio.h>
#include <string.h>
#include "canvas.h"
#include "lines.h"
#include "viewer.h"

typedef struct
{
    int x;
    int y;
} PixelPoint;

typedef void (*GridLineFn)(int, int, int, int, int, Colour);

static const int GRID_CELL = 10;

static Colour white = {255, 255, 255};
static Colour black = {0, 0, 0};
static Colour red = {255, 0, 0};
static Colour blue = {0, 0, 255};
static Colour green = {0, 150, 0};
static Colour grey = {180, 180, 180};
static Colour grid_colour = {210, 210, 210};
static Colour axis_colour = {120, 120, 120};

static int colours_match(Colour a, Colour b)
{
    return a.r == b.r && a.g == b.g && a.b == b.b;
}

// Check the centre pixel of one logical pixel cell on the grid.
static int grid_cell_is(int pixel_x, int pixel_y, int cell_size, Colour expected)
{
    int x = WIDTH / 2 + pixel_x * cell_size + cell_size / 2;
    int y = HEIGHT / 2 + pixel_y * cell_size + cell_size / 2;

    if (x < 0 || x >= WIDTH || y < 0 || y >= HEIGHT)
    {
        return 0;
    }

    const Colour *pixels = canvas_pixels();
    int screen_y = HEIGHT - 1 - y;
    return colours_match(pixels[screen_y * WIDTH + x], expected);
}

static void draw_grid_background(void)
{
    draw_pixel_grid(GRID_CELL, grid_colour, axis_colour);
}

static int is_expected_point(int x, int y, const PixelPoint *points, int count)
{
    for (int i = 0; i < count; i++)
    {
        if (points[i].x == x && points[i].y == y)
        {
            return 1;
        }
    }
    return 0;
}

static int required_line_scene(GridLineFn draw_line, Colour colour, const char *label)
{
    const PixelPoint expected[] = {
        {5, 5}, {6, 6}, {7, 6}, {8, 7}, {9, 7},
        {10, 8}, {11, 9}, {12, 9}, {13, 10},
        {14, 10}, {15, 11}, {16, 11}, {17, 12}
    };
    const int count = (int)(sizeof(expected) / sizeof(expected[0]));
    int drawn_cells = 0;
    int passed = 1;

    clear_canvas(white);
    draw_grid_background();
    draw_line(5, 5, 17, 12, GRID_CELL, colour);

    for (int y = -HEIGHT / (2 * GRID_CELL); y < HEIGHT / (2 * GRID_CELL); y++)
    {
        for (int x = -WIDTH / (2 * GRID_CELL); x < WIDTH / (2 * GRID_CELL); x++)
        {
            if (grid_cell_is(x, y, GRID_CELL, colour))
            {
                drawn_cells++;
                if (!is_expected_point(x, y, expected, count))
                {
                    passed = 0;
                }
            }
        }
    }

    for (int i = 0; i < count; i++)
    {
        if (!grid_cell_is(expected[i].x, expected[i].y, GRID_CELL, colour))
        {
            passed = 0;
        }
    }

    if (drawn_cells != count)
    {
        passed = 0;
    }

    printf("%s: %s\n", label, passed ? "PASS" : "FAIL");
    return passed;
}

static int y_major_line_scene(void)
{
    const PixelPoint expected[] = {
        {5, 5}, {6, 6}, {6, 7}, {7, 8}, {7, 9},
        {8, 10}, {9, 11}, {9, 12}, {10, 13}, {10, 14},
        {11, 15}, {11, 16}, {12, 17}
    };
    const int count = (int)(sizeof(expected) / sizeof(expected[0]));
    int drawn_cells = 0;
    int passed = 1;

    clear_canvas(white);
    draw_grid_background();
    draw_bresenham_grid(5, 5, 12, 17, GRID_CELL, red);

    for (int y = -HEIGHT / (2 * GRID_CELL); y < HEIGHT / (2 * GRID_CELL); y++)
    {
        for (int x = -WIDTH / (2 * GRID_CELL); x < WIDTH / (2 * GRID_CELL); x++)
        {
            if (grid_cell_is(x, y, GRID_CELL, red))
            {
                drawn_cells++;
                if (!is_expected_point(x, y, expected, count))
                {
                    passed = 0;
                }
            }
        }
    }

    for (int i = 0; i < count; i++)
    {
        if (!grid_cell_is(expected[i].x, expected[i].y, GRID_CELL, red))
        {
            passed = 0;
        }
    }

    if (drawn_cells != count)
    {
        passed = 0;
    }

    printf("Y-major Bresenham grid line (5,5)-(12,17): %s\n", passed ? "PASS" : "FAIL");
    return passed;
}

// Draw the same line with DDA and with Bresenham and compare every pixel.
static int dda_matches_bresenham(
    int x0, int y0,
    int x1, int y1)
{
    static Colour dda_canvas[WIDTH * HEIGHT];
    int same = 1;

    clear_canvas(white);
    draw_dda_grid(x0, y0, x1, y1, GRID_CELL, black);
    memcpy(dda_canvas, canvas_pixels(), sizeof(dda_canvas));

    clear_canvas(white);
    draw_bresenham_grid(x0, y0, x1, y1, GRID_CELL, black);

    const Colour *bresenham_canvas = canvas_pixels();
    for (int i = 0; i < WIDTH * HEIGHT; i++)
    {
        if (!colours_match(dda_canvas[i], bresenham_canvas[i]))
        {
            same = 0;
            break;
        }
    }

    return same;
}

int main(int argc, char **argv)
{
    int skip_viewer = (argc > 1 && strcmp(argv[1], "--no-viewer") == 0);
    int all_passed = 1;

    // =========================================
    // TEST 1: CANVAS AND INDIVIDUAL PIXELS
    // =========================================
    init_canvas(white);

    set_pixel(100, 100, black);
    set_pixel(150, 150, red);
    set_pixel(200, 200, blue);
    set_pixel(250, 250, green);

    add_frame("Canvas and individual pixels");

    printf("\nCanvas and pixel test completed!\n");


    // =========================================
    // TEST 2: REQUIRED BRESENHAM LINE ON PIXEL GRID
    // From (5,5) to (17,12)
    // =========================================
    // Print the assignment decision-parameter table for (5,5)-(17,12).
    clear_canvas(white);
    draw_bresenham(5, 5, 17, 12, black);

    if (!required_line_scene(
            draw_bresenham_grid, black,
            "Required Bresenham grid line (5,5)-(17,12)"))
    {
        all_passed = 0;
    }
    printf("\nRequired Bresenham test completed!\n");
    add_frame("Bresenham line (5,5)-(17,12) on pixel grid");


    // =========================================
    // TEST 3: REQUIRED DDA LINE ON PIXEL GRID
    // From (5,5) to (17,12)
    // =========================================
    if (!required_line_scene(
            draw_dda_grid, red,
            "Required DDA grid line (5,5)-(17,12)"))
    {
        all_passed = 0;
    }
    add_frame("DDA line (5,5)-(17,12) on pixel grid");


    // =========================================
    // TEST 4: Y-MAJOR BRESENHAM LINE ON PIXEL GRID
    // From (5,5) to (12,17)
    // =========================================
    if (!y_major_line_scene())
    {
        all_passed = 0;
    }
    add_frame("Y-major Bresenham line (5,5)-(12,17) on pixel grid");


    // =========================================
    // TEST 5: DDA AND BRESENHAM IN ALL EIGHT OCTANTS
    // =========================================
    {
        const int lines[][4] = {
            {0, 0, 8, 3},
            {0, 0, 3, 8},
            {0, 0, -3, 8},
            {0, 0, -8, 3},
            {0, 0, -8, -3},
            {0, 0, -3, -8},
            {0, 0, 3, -8},
            {0, 0, 8, -3},
            {5, 5, 17, 12},
            {5, 5, 12, 17},
            {17, 12, 5, 5},
            {12, 17, 5, 5},
            {-5, -5, -17, -12},
            {0, 5, 12, 5},
            {5, 0, 5, 12},
            {0, 0, 0, 0}
        };
        const int line_count = (int)(sizeof(lines) / sizeof(lines[0]));
        int matches = 1;

        for (int i = 0; i < line_count; i++)
        {
            if (!dda_matches_bresenham(
                    lines[i][0], lines[i][1], lines[i][2], lines[i][3]))
            {
                matches = 0;
            }
        }

        printf("DDA and Bresenham draw the same pixels on %d lines: %s\n",
               line_count, matches ? "PASS" : "FAIL");
        if (!matches)
        {
            all_passed = 0;
        }

        clear_canvas(white);
        draw_grid_background();
        draw_dda_grid(0, 0, 8, 3, GRID_CELL, black);
        draw_bresenham_grid(0, 0, 3, 8, GRID_CELL, red);
        draw_dda_grid(0, 0, -3, 8, GRID_CELL, blue);
        draw_bresenham_grid(0, 0, -8, 3, GRID_CELL, green);
        draw_dda_grid(0, 0, -8, -3, GRID_CELL, black);
        draw_bresenham_grid(0, 0, -3, -8, GRID_CELL, red);
        draw_dda_grid(0, 0, 3, -8, GRID_CELL, blue);
        draw_bresenham_grid(0, 0, 8, -3, GRID_CELL, green);
        add_frame("DDA (even) and Bresenham (odd) lines on pixel grid");
    }


    // =========================================
    // TEST 6: SOLID, DASHED AND DOTTED LINES
    // =========================================
    clear_canvas(white);

    // Solid line: 11111111
    draw_styled_line(50, 450, 550, 450, 0xFF, black);

    // Dashed line: 11110000
    draw_styled_line(50, 350, 550, 350, 0xF0, red);

    // Dotted line: 10000000
    draw_styled_line(50, 250, 550, 250, 0x80, blue);

    add_frame("Solid, dashed and dotted lines");

    printf("\nStyled lines test completed!\n");


    // =========================================
    // TEST 7: THICK LINES
    // =========================================
    clear_canvas(white);

    // Width 1
    draw_thick_line(50, 450, 550, 450, 1, black);

    // Width 3
    draw_thick_line(50, 350, 550, 350, 3, red);

    // Width 7
    draw_thick_line(50, 250, 550, 350, 7, blue);

    add_frame("Thick lines (width 1, 3 and 7)");

    printf("\nThick lines test completed!\n");


    // =========================================
    // TEST 8: GRAPH PAPER
    // =========================================
    clear_canvas(white);

    draw_graph_paper(grey, black);

    add_frame("Graph paper");

    printf("\nGraph paper test completed!\n");


    // =========================================
    // TEST 9: ALL EIGHT OCTANTS
    // =========================================
    clear_canvas(white);

    // Upper-right octants
    draw_bresenham(300, 300, 450, 350, black);
    draw_bresenham(300, 300, 350, 450, red);

    // Upper-left octants
    draw_bresenham(300, 300, 250, 450, blue);
    draw_bresenham(300, 300, 150, 350, green);

    // Lower-left octants
    draw_bresenham(300, 300, 150, 250, black);
    draw_bresenham(300, 300, 250, 150, red);

    // Lower-right octants
    draw_bresenham(300, 300, 350, 150, blue);
    draw_bresenham(300, 300, 450, 250, green);

    add_frame("All eight octants");

    printf("\nEight octants test completed!\n");


    // =========================================
    // TEST 10: ADDITIONAL ROBUSTNESS TESTS
    // =========================================
    clear_canvas(white);

    // Horizontal line
    draw_bresenham(50, 100, 100, 100, black);

    // Vertical line
    draw_bresenham(150, 50, 150, 100, red);

    // Reversed line direction
    draw_bresenham(250, 150, 200, 130, blue);

    // Zero-length line
    draw_bresenham(350, 200, 350, 200, green);

    add_frame("Horizontal, vertical, reversed and zero-length lines");

    printf("\nAdditional robustness tests completed!\n");


    // =========================================
    // ALL TESTS FINISHED
    // =========================================
    printf("\n====================================\n");
    printf("%s\n", all_passed ? "ALL GRAPHICS TESTS PASSED!" : "SOME GRAPHICS TESTS FAILED!");
    printf("====================================\n");

    if (!skip_viewer)
    {
        // Show every test result in one window (nothing is saved to disk).
        show_frames("Task 1 - Styled lines");
    }

    return all_passed ? 0 : 1;
}
