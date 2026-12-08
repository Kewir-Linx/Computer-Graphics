/* Task 3 - filling.
 *
 * Placeholder program: it proves the task is wired into the build and links the
 * shared canvas from common/. Replace the drawing calls with the scan-line and
 * seed fill algorithms when they are implemented.
 */
#include <stdio.h>
#include "canvas.h"

int main(void)
{
    Colour white = {255, 255, 255};
    Colour black = {0, 0, 0};

    init_canvas(white);
    set_pixel(WIDTH / 2, HEIGHT / 2, black);

    save_canvas_bmp("task3_placeholder.bmp");

    printf("task3_filling: not implemented yet (placeholder build).\n");
    return 0;
}
