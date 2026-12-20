/* Task 6 - chart plotter.
 *
 * Draws a rainfall chart from a "Label value" data file:
 *   - axes with tick marks, grid lines, labels and a title
 *   - a bar chart with pattern-filled bars (Task 3)
 *   - a dashed line graph with point markers (Task 1)
 *   - a legend box
 * The data window is mapped to the plot area with Task 5's
 * window_to_viewport(), and lines, polygons and markers are clipped to the
 * data window / plot area with Task 5's clipping routines.
 */
#include <ctype.h>
#include <math.h>
#include <stdio.h>
#include <string.h>

#include "canvas.h"
#include "clipping.h"
#include "filling.h"
#include "lines.h"
#include "plotter.h"

/* Plot area (viewport) in canvas pixels. */
#define PLOT_X0 70.0
#define PLOT_Y0 90.0
#define PLOT_X1 560.0
#define PLOT_Y1 470.0

static const Colour WHITE = {255, 255, 255};
static const Colour BLACK = {0, 0, 0};
static const Colour GREY = {180, 180, 180};
static const Colour BLUE = {30, 90, 200};
static const Colour RED = {200, 30, 30};

static int iround(double value)
{
    return (int)(value >= 0.0 ? value + 0.5 : value - 0.5);
}

/* ---- 5x7 bitmap font drawn with set_pixel only ---- */

static const char FONT_CHARS[] = "0123456789ABCDEFGHIJKLMNOPQRSTUVWXYZ().- ";
static const unsigned char FONT[][7] = {
 {0x0E,0x11,0x13,0x15,0x19,0x11,0x0E},{0x04,0x0C,0x04,0x04,0x04,0x04,0x0E}, /* 0 1 */
 {0x0E,0x11,0x01,0x02,0x04,0x08,0x1F},{0x1E,0x01,0x01,0x0E,0x01,0x01,0x1E}, /* 2 3 */
 {0x02,0x06,0x0A,0x12,0x1F,0x02,0x02},{0x1F,0x10,0x1E,0x01,0x01,0x11,0x0E}, /* 4 5 */
 {0x06,0x08,0x10,0x1E,0x11,0x11,0x0E},{0x1F,0x01,0x02,0x04,0x08,0x08,0x08}, /* 6 7 */
 {0x0E,0x11,0x11,0x0E,0x11,0x11,0x0E},{0x0E,0x11,0x11,0x0F,0x01,0x02,0x0C}, /* 8 9 */
 {0x0E,0x11,0x11,0x1F,0x11,0x11,0x11},{0x1E,0x11,0x11,0x1E,0x11,0x11,0x1E}, /* A B */
 {0x0E,0x11,0x10,0x10,0x10,0x11,0x0E},{0x1E,0x11,0x11,0x11,0x11,0x11,0x1E}, /* C D */
 {0x1F,0x10,0x10,0x1E,0x10,0x10,0x1F},{0x1F,0x10,0x10,0x1E,0x10,0x10,0x10}, /* E F */
 {0x0E,0x11,0x10,0x17,0x11,0x11,0x0F},{0x11,0x11,0x11,0x1F,0x11,0x11,0x11}, /* G H */
 {0x0E,0x04,0x04,0x04,0x04,0x04,0x0E},{0x07,0x02,0x02,0x02,0x02,0x12,0x0C}, /* I J */
 {0x11,0x12,0x14,0x18,0x14,0x12,0x11},{0x10,0x10,0x10,0x10,0x10,0x10,0x1F}, /* K L */
 {0x11,0x1B,0x15,0x15,0x11,0x11,0x11},{0x11,0x19,0x15,0x13,0x11,0x11,0x11}, /* M N */
 {0x0E,0x11,0x11,0x11,0x11,0x11,0x0E},{0x1E,0x11,0x11,0x1E,0x10,0x10,0x10}, /* O P */
 {0x0E,0x11,0x11,0x11,0x15,0x12,0x0D},{0x1E,0x11,0x11,0x1E,0x14,0x12,0x11}, /* Q R */
 {0x0F,0x10,0x10,0x0E,0x01,0x01,0x1E},{0x1F,0x04,0x04,0x04,0x04,0x04,0x04}, /* S T */
 {0x11,0x11,0x11,0x11,0x11,0x11,0x0E},{0x11,0x11,0x11,0x11,0x11,0x0A,0x04}, /* U V */
 {0x11,0x11,0x11,0x15,0x15,0x1B,0x11},{0x11,0x11,0x0A,0x04,0x0A,0x11,0x11}, /* W X */
 {0x11,0x11,0x0A,0x04,0x04,0x04,0x04},{0x1F,0x01,0x02,0x04,0x08,0x10,0x1F}, /* Y Z */
 {0x02,0x04,0x08,0x08,0x08,0x04,0x02},{0x08,0x04,0x02,0x02,0x02,0x04,0x08}, /* ( ) */
 {0x00,0x00,0x00,0x00,0x00,0x0C,0x0C},{0x00,0x00,0x00,0x1F,0x00,0x00,0x00}, /* . - */
 {0,0,0,0,0,0,0}                                                            /* space */
};

static int text_width(const char *text, int scale)
{
    int length = (int)strlen(text);
    return length > 0 ? length * 6 * scale - scale : 0;
}

/* (x, y) is the bottom-left corner of the text. */
static void draw_text(int x, int y, const char *text, int scale, Colour colour)
{
    for (; *text; text++, x += 6 * scale)
    {
        const char *found = strchr(FONT_CHARS, toupper((unsigned char)*text));
        const unsigned char *glyph;
        int row, column, dx, dy;

        if (found == NULL)
        {
            continue;
        }

        glyph = FONT[found - FONT_CHARS];
        for (row = 0; row < 7; row++)
        {
            for (column = 0; column < 5; column++)
            {
                if (glyph[row] & (1u << (4 - column)))
                {
                    for (dy = 0; dy < scale; dy++)
                    {
                        for (dx = 0; dx < scale; dx++)
                        {
                            set_pixel(x + column * scale + dx,
                                      y + (6 - row) * scale + dy, colour);
                        }
                    }
                }
            }
        }
    }
}

/* ---- data and small helpers ---- */

static double nice_step(double range)
{
    double raw;
    double magnitude;
    double normalized;

    if (range <= 0.0)
    {
        return 1.0;
    }

    raw = range / 6.0;
    magnitude = pow(10.0, floor(log10(raw)));
    normalized = raw / magnitude;
    return magnitude * (normalized < 1.5 ? 1.0 :
                        normalized < 3.0 ? 2.0 :
                        normalized < 7.0 ? 5.0 : 10.0);
}

int plotter_read_data(const char *filename, PlotDatum *items, int max_items)
{
    FILE *file;
    int count = 0;

    if (filename == NULL || items == NULL || max_items <= 0)
    {
        return -1;
    }

    file = fopen(filename, "r");
    if (file == NULL)
    {
        return -1;
    }

    while (count < max_items &&
           fscanf(file, "%15s %lf", items[count].label, &items[count].value) == 2)
    {
        count++;
    }

    fclose(file);
    return count;
}

/* 7x7 square marker; every pixel is point-clipped to the plot area. */
static void draw_marker(ClipRect plot, int cx, int cy, Colour colour)
{
    int dy, dx;

    for (dy = -3; dy <= 3; dy++)
    {
        for (dx = -3; dx <= 3; dx++)
        {
            double px = (double)(cx + dx);
            double py = (double)(cy + dy);

            if (clip_point(plot, &px, &py))
            {
                set_pixel(iround(px), iround(py), colour);
            }
        }
    }
}

/* ---- the chart ---- */

void plotter_draw_chart(const PlotDatum *items, int count)
{
    ClipRect plot = {PLOT_X0, PLOT_Y0, PLOT_X1, PLOT_Y1};
    ClipRect data_window;
    double vmax = 0.0;
    double step;
    double ymax;
    double value;
    int i;

    if (items == NULL || count < 2)
    {
        return;
    }

    for (i = 0; i < count; i++)
    {
        if (items[i].value > vmax)
        {
            vmax = items[i].value;
        }
    }
    if (vmax <= 0.0)
    {
        vmax = 1.0;
    }

    step = nice_step(vmax);
    ymax = (floor(vmax / step) + 1.0) * step;

    data_window.xmin = 0.0;
    data_window.ymin = 0.0;
    data_window.xmax = (double)count;
    data_window.ymax = ymax;

    init_canvas(WHITE);

    /* Dotted horizontal grid lines at every y tick (clipped and mapped). */
    for (value = step; value <= ymax + 1e-9; value += step)
    {
        double x0 = 0.0, y0 = value, x1 = (double)count, y1 = value;

        if (clip_line_to_viewport(data_window, plot, &x0, &y0, &x1, &y1))
        {
            draw_styled_line(iround(x0), iround(y0), iround(x1), iround(y1),
                             0xCC, GREY);
        }
    }

    /* Bars: each bar is a data-space rectangle, clipped with Sutherland-
     * Hodgman, mapped to the viewport and filled with a hatch pattern. */
    for (i = 0; i < count; i++)
    {
        ClipPoint bar[4];
        ClipPoint clipped[16];
        Point polygon[16];
        size_t clipped_count;
        size_t j;

        bar[0].x = i + 0.15;
        bar[0].y = 0.0;
        bar[1].x = i + 0.85;
        bar[1].y = 0.0;
        bar[2].x = i + 0.85;
        bar[2].y = items[i].value;
        bar[3].x = i + 0.15;
        bar[3].y = items[i].value;

        clipped_count = sutherland_hodgman_clip(
            data_window, bar, 4, clipped, sizeof(clipped) / sizeof(clipped[0]));
        if (clipped_count < 3)
        {
            continue;
        }

        for (j = 0; j < clipped_count; j++)
        {
            ClipPoint mapped = window_to_viewport(
                data_window, plot, clipped[j].x, clipped[j].y);
            polygon[j].x = iround(mapped.x);
            polygon[j].y = iround(mapped.y);
        }

        fill_polygon_scanline(polygon, (int)clipped_count, BLUE,
                              FILL_EVEN_ODD, PATTERN_HATCH);
        draw_polygon_outline(polygon, (int)clipped_count, BLUE);
    }

    /* Dashed line graph through the bar centres (clipped and mapped). */
    for (i = 1; i < count; i++)
    {
        double x0 = (i - 1) + 0.5;
        double y0 = items[i - 1].value;
        double x1 = i + 0.5;
        double y1 = items[i].value;

        if (clip_line_to_viewport(data_window, plot, &x0, &y0, &x1, &y1))
        {
            draw_styled_line(iround(x0), iround(y0), iround(x1), iround(y1),
                             0xF0, RED);
        }
    }

    /* Point markers at every data point (point-clipped to the plot area). */
    for (i = 0; i < count; i++)
    {
        ClipPoint mapped = window_to_viewport(
            data_window, plot, i + 0.5, items[i].value);
        draw_marker(plot, iround(mapped.x), iround(mapped.y), RED);
    }

    /* Axes: solid, 3 pixels thick (Task 1 thick line). */
    draw_thick_line(iround(PLOT_X0), iround(PLOT_Y0),
                    iround(PLOT_X1), iround(PLOT_Y0), 3, BLACK);
    draw_thick_line(iround(PLOT_X0), iround(PLOT_Y0),
                    iround(PLOT_X0), iround(PLOT_Y1), 3, BLACK);

    /* Y ticks and labels. */
    for (value = 0.0; value <= ymax + 1e-9; value += step)
    {
        ClipPoint mapped = window_to_viewport(data_window, plot, 0.0, value);
        int y = iround(mapped.y);
        char label[32];

        draw_styled_line(iround(PLOT_X0) - 10, y,
                         iround(PLOT_X0) - 2, y, 0xFF, BLACK);
        snprintf(label, sizeof(label), "%g", value);
        draw_text(iround(PLOT_X0) - 14 - text_width(label, 2), y - 7,
                  label, 2, BLACK);
    }

    /* X ticks (at bar centres) and month labels. */
    for (i = 0; i < count; i++)
    {
        ClipPoint mapped = window_to_viewport(
            data_window, plot, i + 0.5, 0.0);
        int x = iround(mapped.x);

        draw_styled_line(x, iround(PLOT_Y0) - 10,
                         x, iround(PLOT_Y0) - 2, 0xFF, BLACK);
        draw_text(x - text_width(items[i].label, 2) / 2,
                  iround(PLOT_Y0) - 30, items[i].label, 2, BLACK);
    }

    /* Axis titles and chart title. */
    draw_text(iround(PLOT_X0), iround(PLOT_Y1) + 14, "RAINFALL (MM)", 2, BLACK);
    draw_text((iround(PLOT_X0) + iround(PLOT_X1)) / 2 -
                  text_width("MONTH", 2) / 2,
              28, "MONTH", 2, BLACK);
    draw_text(WIDTH / 2 - text_width("MONTHLY RAINFALL IN BAMENDA (MM)", 2) / 2,
              550, "MONTHLY RAINFALL IN BAMENDA (MM)", 2, BLACK);

    /* Legend box (top-left inside the plot, above the short bars). */
    {
        int lx0 = 88, ly0 = 382, lx1 = 280, ly1 = 458;
        Point box[4] = {
            {lx0, ly0}, {lx1, ly0}, {lx1, ly1}, {lx0, ly1}
        };
        Point bar_sample[4] = {
            {lx0 + 12, ly1 - 34}, {lx0 + 52, ly1 - 34},
            {lx0 + 52, ly1 - 14}, {lx0 + 12, ly1 - 14}
        };

        fill_polygon_scanline(box, 4, WHITE, FILL_EVEN_ODD, PATTERN_SOLID);
        draw_polygon_outline(box, 4, BLACK);

        fill_polygon_scanline(bar_sample, 4, BLUE, FILL_EVEN_ODD, PATTERN_HATCH);
        draw_polygon_outline(bar_sample, 4, BLUE);
        draw_text(lx0 + 62, ly1 - 28, "BARS", 2, BLACK);

        draw_styled_line(lx0 + 12, ly0 + 24, lx0 + 52, ly0 + 24, 0xF0, RED);
        draw_marker(plot, lx0 + 32, ly0 + 24, RED);
        draw_text(lx0 + 62, ly0 + 17, "LINE GRAPH", 2, BLACK);
    }
}

int plotter_render(const char *data_file, const char *bmp_file)
{
    PlotDatum items[PLOTTER_MAX_ITEMS];
    int count = plotter_read_data(data_file, items, PLOTTER_MAX_ITEMS);

    if (count < 2 || bmp_file == NULL)
    {
        return -1;
    }

    init_canvas(WHITE);
    plotter_draw_chart(items, count);
    save_canvas_bmp(bmp_file);
    return count;
}
