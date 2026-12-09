/* Task 4 - transformations.
 *
 * Placeholder program: it proves the task is wired into the build and links the
 * shared canvas from common/. Replace the drawing calls with the matrix
 * transformations and scene demo when they are implemented.
 */
#include <stdio.h>
#include "canvas.h"

int main(void)
{
    Colour white = {255, 255, 255};
    Colour black = {0, 0, 0};

    init_canvas(white);
    set_pixel(WIDTH / 2, HEIGHT / 2, black);

    save_canvas_bmp("task4_placeholder.bmp");

    printf("task4_transformations: not implemented yet (placeholder build).\n");
    return 0;
}
