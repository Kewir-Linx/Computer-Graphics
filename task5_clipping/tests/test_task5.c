/* Task 5 - clipping.
 *
 * Placeholder program: it proves the task is wired into the build and links the
 * shared canvas from common/. Replace the drawing calls with Cohen-Sutherland
 * and Sutherland-Hodgman when they are implemented.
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

    add_frame("Task 5 placeholder");
    show_frames("Task 5 - Clipping");

    printf("task5_clipping: not implemented yet (placeholder build).\n");
    return 0;
}
