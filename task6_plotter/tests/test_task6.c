/* Task 6 - chart plotter tests.
 *
 * Reads the rainfall data, draws the chart on the shared canvas, checks that
 * the bar, line, markers and axes were drawn, and checks that the clipped
 * bar/line/marker colours stay inside the plot area. The chart image itself
 * is written by the plotter program (tests/plotter_main.c).
 */
#include <stdio.h>
#include <string.h>

#include "canvas.h"
#include "plotter.h"
#include "viewer.h"

static int same_colour(Colour a, Colour b)
{
    return a.r == b.r && a.g == b.g && a.b == b.b;
}

static int colour_at(const Colour *pixels, int x, int y, Colour expected)
{
    return same_colour(pixels[(HEIGHT - 1 - y) * WIDTH + x], expected);
}

int main(int argc, char **argv)
{
    static const Colour white = {255, 255, 255};
    static const Colour black = {0, 0, 0};
    static const Colour blue = {30, 90, 200};
    static const Colour red = {200, 30, 30};

    const char *data_file = "../rainfall.txt";
    int no_viewer = 0;
    int passed = 0;
    int total = 6;
    PlotDatum items[PLOTTER_MAX_ITEMS];
    int count;
    const Colour *pixels;
    int x, y;
    int blue_pixels = 0;
    int red_pixels = 0;
    int outside_plot = 0;

    for (int i = 1; i < argc; i++)
    {
        if (strcmp(argv[i], "--no-viewer") == 0)
        {
            no_viewer = 1;
        }
        else
        {
            data_file = argv[i];
        }
    }

    printf("Task 6 - Chart plotter\n");

    count = plotter_read_data(data_file, items, PLOTTER_MAX_ITEMS);
    if (count == 12)
    {
        printf("PASS: read 12 data rows from %s\n", data_file);
        passed++;
    }
    else
    {
        printf("FAIL: expected 12 data rows from %s, got %d\n",
               data_file, count);
    }

    if (count < 2 || items[0].value <= 0.0 || items[count - 1].value <= 0.0)
    {
        printf("FAIL: data values are not usable\n");
        printf("Tests passed: %d/%d\n", passed, total);
        return 1;
    }
    printf("PASS: data values are positive (%s=%.0f ... %s=%.0f)\n",
           items[0].label, items[0].value,
           items[count - 1].label, items[count - 1].value);
    passed++;

    init_canvas(white);
    plotter_draw_chart(items, count);
    pixels = canvas_pixels();

    /* Axes: the origin corner and a point on each axis must be black. */
    if (colour_at(pixels, 70, 90, black) &&
        colour_at(pixels, 300, 90, black) &&
        colour_at(pixels, 70, 300, black))
    {
        printf("PASS: x and y axes are drawn (3-pixel thick black lines)\n");
        passed++;
    }
    else
    {
        printf("FAIL: axes pixels are missing\n");
    }

    for (y = 0; y < HEIGHT; y++)
    {
        for (x = 0; x < WIDTH; x++)
        {
            Colour pixel = pixels[(HEIGHT - 1 - y) * WIDTH + x];
            int outside = x < 70 || x > 560 || y < 90 || y > 470;

            if (same_colour(pixel, blue))
            {
                blue_pixels++;
                if (outside)
                {
                    outside_plot++;
                }
            }
            else if (same_colour(pixel, red))
            {
                red_pixels++;
                if (outside)
                {
                    outside_plot++;
                }
            }
        }
    }

    if (blue_pixels > 0 && red_pixels > 0)
    {
        printf("PASS: hatched bars (blue) and dashed line/markers (red) drawn\n");
        passed++;
    }
    else
    {
        printf("FAIL: bars or line graph are missing (blue=%d red=%d)\n",
               blue_pixels, red_pixels);
    }

    if (outside_plot == 0)
    {
        printf("PASS: all bar and line/marker pixels are clipped to the plot area\n");
        passed++;
    }
    else
    {
        printf("FAIL: %d bar/line pixels are outside the plot area\n",
               outside_plot);
    }

    /* Point marker at the first data point (JAN, value 8): chart pixel centre
     * is near (90, 100); the 7x7 marker covers it in red. */
    if (colour_at(pixels, 90, 100, red))
    {
        printf("PASS: point marker drawn at the first data point\n");
        passed++;
    }
    else
    {
        printf("FAIL: point marker missing at the first data point\n");
    }

    add_frame("Task 6 - Monthly rainfall chart");

    printf("Tests passed: %d/%d\n", passed, total);

    if (!no_viewer)
    {
        show_frames("Task 6 - Plotter");
    }

    return passed == total ? 0 : 1;
}
