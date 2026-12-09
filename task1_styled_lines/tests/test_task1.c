#include <stdio.h>
#include "canvas.h"
#include "lines.h"
#include "viewer.h"

int main()
{
    // Colours used in the tests
    Colour white = {255, 255, 255};
    Colour black = {0, 0, 0};
    Colour red = {255, 0, 0};
    Colour blue = {0, 0, 255};
    Colour green = {0, 150, 0};
    Colour grey = {180, 180, 180};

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
    // TEST 2: REQUIRED BRESENHAM LINE
    // From (5,5) to (17,12)
    // =========================================
    clear_canvas(white);

    draw_bresenham(5, 5, 17, 12, black);

    add_frame("Required Bresenham line (5,5) to (17,12)");

    printf("\nRequired Bresenham test completed!\n");


    // =========================================
    // TEST 3: Y-MAJOR BRESENHAM LINE
    // From (5,5) to (12,17)
    // =========================================
    clear_canvas(white);

    draw_bresenham(5, 5, 12, 17, red);

    add_frame("Y-major Bresenham line (5,5) to (12,17)");

    printf("\nY-major Bresenham test completed!\n");


    // =========================================
    // TEST 4: SOLID, DASHED AND DOTTED LINES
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
    // TEST 5: THICK LINES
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
    // TEST 6: GRAPH PAPER
    // =========================================
    clear_canvas(white);

    draw_graph_paper(grey, black);

    add_frame("Graph paper");

    printf("\nGraph paper test completed!\n");


    // =========================================
    // TEST 7: ALL EIGHT OCTANTS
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
    // TEST 8: ADDITIONAL ROBUSTNESS TESTS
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
    printf("ALL GRAPHICS TESTS COMPLETED!\n");
    printf("====================================\n");

    // Show every test result in one window (nothing is saved to disk).
    show_frames("Task 1 - Styled lines");

    return 0;
}