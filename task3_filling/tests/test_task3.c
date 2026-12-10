/* Task 3 - polygon filling.
 *
 * Verifies the even-odd and non-zero rules on the assignment's five-pointed
 * star (scaled by 20 for display) and shows each result in the viewer.
 */
#include <stdio.h>
#include "canvas.h"
#include "filling.h"
#include "viewer.h"

#define SCALE 20

static int colours_equal(Colour a, Colour b)
{
    return a.r == b.r && a.g == b.g && a.b == b.b;
}

static Colour read_pixel(int x, int y)
{
    const Colour *pixels = canvas_pixels();
    return pixels[(HEIGHT - 1 - y) * WIDTH + x];
}

int main(void)
{
    Colour white = {255, 255, 255};
    Colour black = {0, 0, 0};
    Colour red = {220, 40, 40};
    Colour green = {0, 150, 0};
    Colour blue = {40, 80, 220};

    Point star[5] = {
        {10 * SCALE, 0 * SCALE},
        {16 * SCALE, 18 * SCALE},
        {1 * SCALE, 7 * SCALE},
        {19 * SCALE, 7 * SCALE},
        {4 * SCALE, 18 * SCALE}
    };

    int centre_x = 10 * SCALE;
    int centre_y = 9 * SCALE;
    int winding = winding_number_at(star, 5, centre_x, centre_y);

    printf("Task 3 - Polygon filling\n");
    printf("Star vertices scaled by %d\n", SCALE);
    printf("Winding number at centre (%d, %d) = %d (expected 2)\n",
           centre_x, centre_y, winding);

    /* ---- Even-odd rule: the central pentagon stays empty. ---- */
    init_canvas(white);
    fill_polygon_scanline(star, 5, red, FILL_EVEN_ODD, PATTERN_SOLID);
    draw_polygon_outline(star, 5, black);
    printf("Even-odd  centre is %s (expected background)\n",
           colours_equal(read_pixel(centre_x, centre_y), white)
               ? "EMPTY - OK"
               : "FILLED - FAIL");
    save_canvas_bmp("star_even_odd.bmp");
    add_frame("Star: even-odd rule (hollow centre)");

    /* ---- Non-zero rule: the central pentagon is filled. ---- */
    init_canvas(white);
    fill_polygon_scanline(star, 5, green, FILL_NON_ZERO, PATTERN_SOLID);
    draw_polygon_outline(star, 5, black);
    printf("Non-zero centre is %s (expected filled)\n",
           colours_equal(read_pixel(centre_x, centre_y), green)
               ? "FILLED - OK"
               : "EMPTY - FAIL");
    save_canvas_bmp("star_nonzero.bmp");
    add_frame("Star: non-zero rule (filled centre)");

    /* ---- Pattern fills chosen from the pixel position. ---- */
    init_canvas(white);
    fill_polygon_scanline(star, 5, red, FILL_NON_ZERO, PATTERN_CHECKER);
    draw_polygon_outline(star, 5, black);
    save_canvas_bmp("star_checkerboard.bmp");
    add_frame("Star: checkerboard pattern");

    init_canvas(white);
    fill_polygon_scanline(star, 5, blue, FILL_NON_ZERO, PATTERN_HATCH);
    draw_polygon_outline(star, 5, black);
    save_canvas_bmp("star_hatch.bmp");
    add_frame("Star: diagonal hatch pattern");

    /* ---- Span-based seed fill inside a triangle boundary. ---- */
    Point triangle[3] = {
        {300, 100},
        {200, 250},
        {400, 250}
    };

    init_canvas(white);
    draw_polygon_outline(triangle, 3, black);
    seed_fill_span(300, 200, blue, black);
    printf("Seed fill centre is %s (expected filled)\n",
           colours_equal(read_pixel(300, 200), blue)
               ? "FILLED - OK"
               : "EMPTY - FAIL");
    save_canvas_bmp("seed_fill.bmp");
    add_frame("Span-based seed fill");

    printf("Rendering 5 frames; close the window to finish.\n");
    show_frames("Task 3 - Polygon filling");

    return 0;
}
