#ifndef PLOTTER_H
#define PLOTTER_H

#include "canvas.h"

#define PLOTTER_MAX_ITEMS 32

/* One row of the data file: a label and a numeric value. */
typedef struct {
    char label[16];
    double value;
} PlotDatum;

/* Read "Label value" rows from a file.
 * Returns the number of rows, or -1 if the file cannot be opened.
 */
int plotter_read_data(const char *filename, PlotDatum *items, int max_items);

/* Draw the full chart on the current canvas: axes with tick marks,
 * pattern-filled bars, dashed line graph with point markers, and a legend.
 * The data is mapped with the Task 5 window-to-viewport transform and
 * clipped to the plot area with the Task 5 clipping routines.
 */
void plotter_draw_chart(const PlotDatum *items, int count);

/* Read the data file, draw the chart, and save it as a BMP image.
 * Returns the number of rows used, or -1 on error.
 */
int plotter_render(const char *data_file, const char *bmp_file);

#endif
