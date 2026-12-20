/* Task 6 - command-line plotter.
 * Usage: plotter <data-file> <output-bmp>
 */
#include <stdio.h>

#include "canvas.h"
#include "plotter.h"

int main(int argc, char **argv)
{
    const char *input = argc > 1 ? argv[1] : "rainfall.txt";
    const char *output = argc > 2 ? argv[2] : "chart.bmp";
    int count = plotter_render(input, output);

    if (count < 2)
    {
        fprintf(stderr, "Cannot read at least 2 data rows from %s\n", input);
        return 1;
    }

    printf("Read %d values from %s. Saved %s (%dx%d)\n",
           count, input, output, WIDTH, HEIGHT);
    return 0;
}
