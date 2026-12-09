/* Task 6 - plotter.
 *
 * Placeholder program: it proves the task is wired into the build and links the
 * shared canvas from common/. Replace the drawing calls with the chart plotter
 * when it is implemented.
 */
#include <stdio.h>
#include "canvas.h"
#include "viewer.h"

int main(void)
{
    Colour white = {255, 255, 255};
    Colour black = {0, 0, 0};

    init_canvas(white);
    set_pixel(WIDTH / 2, HEIGHT / 2, black);

    add_frame("Task 6 placeholder");
    show_frames("Task 6 - Plotter");

    printf("task6_plotter: not implemented yet (placeholder build).\n");
    return 0;
}
