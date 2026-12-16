/* Task 5 - clipping and viewports.
 *
 * Demonstrates:
 *   1. Cohen-Sutherland line clipping
 *   2. Sutherland-Hodgman polygon clipping with intermediate steps
 *   3. Point clipping for markers
 *   4. Window-to-viewport transformation and two side-by-side viewports
 *      (overview + movable zoom window controlled by the arrow keys)
 */
#include <stdio.h>
#include "canvas.h"
#include "clipping.h"
#include "lines.h"
#include "viewer.h"

static Colour white = {255, 255, 255};
static Colour black = {0, 0, 0};
static Colour red   = {220, 0, 0};
static Colour green = {0, 150, 0};
static Colour blue  = {0, 0, 220};
static Colour orange = {230, 130, 0};
static Colour grey  = {120, 120, 120};

static int iround(double v)
{
    return (int)(v >= 0.0 ? v + 0.5 : v - 0.5);
}

static void draw_line(int x0, int y0, int x1, int y1, Colour colour)
{
    draw_styled_line(x0, y0, x1, y1, 0xFF, colour);
}

static void format_code(int code, char out[5])
{
    out[0] = (code & 8) ? '1' : '0';
    out[1] = (code & 4) ? '1' : '0';
    out[2] = (code & 2) ? '1' : '0';
    out[3] = (code & 1) ? '1' : '0';
    out[4] = '\0';
}

static void draw_world_line(ClipRect view, ClipRect vp,
                            double x0, double y0, double x1, double y1,
                            Colour colour)
{
    ClipPoint a = window_to_viewport(view, vp, x0, y0);
    ClipPoint b = window_to_viewport(view, vp, x1, y1);
    draw_line(iround(a.x), iround(a.y), iround(b.x), iround(b.y), colour);
}

static void draw_world_dashed(ClipRect view, ClipRect vp,
                              double x0, double y0, double x1, double y1,
                              Colour colour)
{
    ClipPoint a = window_to_viewport(view, vp, x0, y0);
    ClipPoint b = window_to_viewport(view, vp, x1, y1);
    draw_styled_line(iround(a.x), iround(a.y), iround(b.x), iround(b.y),
                     0xF0, colour);
}

static void draw_world_rect(ClipRect view, ClipRect vp, ClipRect world,
                            Colour colour)
{
    draw_world_line(view, vp, world.xmin, world.ymin, world.xmax, world.ymin, colour);
    draw_world_line(view, vp, world.xmax, world.ymin, world.xmax, world.ymax, colour);
    draw_world_line(view, vp, world.xmax, world.ymax, world.xmin, world.ymax, colour);
    draw_world_line(view, vp, world.xmin, world.ymax, world.xmin, world.ymin, colour);
}

static void draw_pixel_rect(ClipRect r, Colour colour)
{
    int x0 = iround(r.xmin);
    int y0 = iround(r.ymin);
    int x1 = iround(r.xmax);
    int y1 = iround(r.ymax);

    draw_line(x0, y0, x1, y0, colour);
    draw_line(x1, y0, x1, y1, colour);
    draw_line(x1, y1, x0, y1, colour);
    draw_line(x0, y1, x0, y0, colour);
}

static void draw_marker(int cx, int cy, int half, Colour colour)
{
    for (int dy = -half; dy <= half; ++dy) {
        for (int dx = -half; dx <= half; ++dx) {
            set_pixel(cx + dx, cy + dy, colour);
        }
    }
}

static void draw_cross(int cx, int cy, int half, Colour colour)
{
    draw_line(cx - half, cy - half, cx + half, cy + half, colour);
    draw_line(cx - half, cy + half, cx + half, cy - half, colour);
}

static void print_polygon(const char *label, const ClipPoint *poly, size_t count)
{
    printf("  %s (%zu vertices):", label, count);
    for (size_t i = 0; i < count; ++i) {
        printf(" (%.2f, %.2f)", poly[i].x, poly[i].y);
    }
    printf("\n");
}

/* ----------------------------------------------------------------------- */
/* Scene used by the two side-by-side viewports                            */
/* ----------------------------------------------------------------------- */

static const ClipPoint scene_poly[] = {
    {10.0, 20.0}, {90.0, 20.0}, {90.0, 110.0}, {60.0, 110.0},
    {50.0, 175.0}, {40.0, 110.0}, {10.0, 110.0}
};

static const double scene_lines[][4] = {
    {-30.0, 20.0, 130.0, 180.0},
    {130.0, 10.0, -30.0, 150.0},
    {10.0, -20.0, 90.0, 220.0},
    {0.0, 100.0, 100.0, 100.0}
};

static double zoom_cx = 50.0;
static double zoom_cy = 100.0;

static void draw_scene_clipped(ClipRect window, ClipRect vp,
                               Colour line_colour, Colour poly_colour,
                               Colour marker_colour)
{
    size_t line_count = sizeof(scene_lines) / sizeof(scene_lines[0]);

    for (size_t i = 0; i < line_count; ++i) {
        double x0 = scene_lines[i][0];
        double y0 = scene_lines[i][1];
        double x1 = scene_lines[i][2];
        double y1 = scene_lines[i][3];

        if (clip_line_to_viewport(window, vp, &x0, &y0, &x1, &y1)) {
            draw_line(iround(x0), iround(y0), iround(x1), iround(y1),
                           line_colour);
        }
    }

    ClipPoint clipped[64];
    size_t poly_count = sutherland_hodgman_clip(
        window, scene_poly, sizeof(scene_poly) / sizeof(scene_poly[0]),
        clipped, sizeof(clipped) / sizeof(clipped[0]));

    for (size_t i = 0; i < poly_count; ++i) {
        ClipPoint a = window_to_viewport(window, vp, clipped[i].x, clipped[i].y);
        ClipPoint b = window_to_viewport(window, vp,
                                         clipped[(i + 1) % poly_count].x,
                                         clipped[(i + 1) % poly_count].y);
        draw_line(iround(a.x), iround(a.y), iround(b.x), iround(b.y),
                       poly_colour);
    }

    for (int gy = 10; gy <= 190; gy += 30) {
        for (int gx = 10; gx <= 90; gx += 20) {
            double px = gx;
            double py = gy;
            if (clip_point(window, &px, &py)) {
                ClipPoint m = window_to_viewport(window, vp, px, py);
                draw_marker(iround(m.x), iround(m.y), 2, marker_colour);
            }
        }
    }
}

static void draw_two_viewports(void)
{
    ClipRect scene = {0.0, 0.0, 100.0, 200.0};
    ClipRect left_vp = {20.0, 30.0, 290.0, 570.0};
    ClipRect right_vp = {310.0, 30.0, 580.0, 570.0};
    ClipRect zoom = {zoom_cx - 25.0, zoom_cy - 50.0,
                     zoom_cx + 25.0, zoom_cy + 50.0};

    init_canvas(white);

    /* Left: overview of the whole scene. */
    draw_scene_clipped(scene, left_vp, black, green, blue);
    draw_pixel_rect(left_vp, grey);

    /* Show the current zoom window inside the overview. */
    draw_world_rect(scene, left_vp, zoom, orange);

    /* Right: the same scene clipped to the zoom window. */
    draw_scene_clipped(zoom, right_vp, black, red, green);
    draw_pixel_rect(right_vp, grey);
}

static void on_zoom_key(int key)
{
    const double step = 5.0;

    if (key == VIEWER_KEY_LEFT)       zoom_cx -= step;
    else if (key == VIEWER_KEY_RIGHT) zoom_cx += step;
    else if (key == VIEWER_KEY_UP)    zoom_cy += step;
    else if (key == VIEWER_KEY_DOWN)  zoom_cy -= step;

    if (zoom_cx < 25.0) zoom_cx = 25.0;
    if (zoom_cx > 75.0) zoom_cx = 75.0;
    if (zoom_cy < 50.0) zoom_cy = 50.0;
    if (zoom_cy > 150.0) zoom_cy = 150.0;

    draw_two_viewports();
    printf("Zoom window: x in [%.1f, %.1f], y in [%.1f, %.1f]\n",
           zoom_cx - 25.0, zoom_cx + 25.0, zoom_cy - 50.0, zoom_cy + 50.0);
}

int main(void)
{
    char code_a[5];
    char code_b[5];
    char code_and[5];

    printf("====================================\n");
    printf("TASK 5 - CLIPPING AND VIEWPORTS\n");
    printf("====================================\n\n");

    ClipRect window = {10.0, 10.0, 30.0, 25.0};
    printf("Clip window: xmin=%.2f ymin=%.2f xmax=%.2f ymax=%.2f\n\n",
           window.xmin, window.ymin, window.xmax, window.ymax);

    /* =================================================================== */
    /* TEST 1: Cohen-Sutherland line clipping (required cases)             */
    /* =================================================================== */
    printf("--- Cohen-Sutherland line clipping ---\n");

    struct {
        double x0, y0, x1, y1;
    } line_cases[] = {
        {5.0, 15.0, 35.0, 30.0},
        {0.0, 0.0, 8.0, 30.0}
    };

    for (size_t i = 0; i < sizeof(line_cases) / sizeof(line_cases[0]); ++i) {
        double x0 = line_cases[i].x0;
        double y0 = line_cases[i].y0;
        double x1 = line_cases[i].x1;
        double y1 = line_cases[i].y1;

        int c0 = clip_region_code(window, x0, y0);
        int c1 = clip_region_code(window, x1, y1);
        format_code(c0, code_a);
        format_code(c1, code_b);

        printf("Segment (%.2f, %.2f) - (%.2f, %.2f)\n", x0, y0, x1, y1);
        printf("  region codes: %s and %s\n", code_a, code_b);

        if (cohen_sutherland_clip(window, &x0, &y0, &x1, &y1)) {
            printf("  clipped to (%.2f, %.2f) - (%.2f, %.2f)\n",
                   x0, y0, x1, y1);
        } else {
            format_code(c0 & c1, code_and);
            printf("  AND = %s -> trivially rejected\n", code_and);
        }
        printf("\n");
    }

    /* =================================================================== */
    /* TEST 2: Sutherland-Hodgman polygon clipping (required case)         */
    /* =================================================================== */
    printf("--- Sutherland-Hodgman polygon clipping ---\n");

    const ClipPoint triangle[] = {
        {15.0, 5.0}, {35.0, 20.0}, {20.0, 30.0}
    };
    ClipPoint hexagon[64];

    print_polygon("input triangle", triangle, 3);
    size_t hex_count = sutherland_hodgman_clip_trace(
        window, triangle, 3, hexagon, sizeof(hexagon) / sizeof(hexagon[0]));
    print_polygon("clipped polygon", hexagon, hex_count);
    printf("\n");

    /* =================================================================== */
    /* TEST 3: Point clipping for markers                                  */
    /* =================================================================== */
    printf("--- Point clipping for markers ---\n");

    const ClipPoint markers[] = {
        {15.0, 15.0}, {20.0, 17.5}, {30.0, 25.0}, {10.0, 10.0},
        {5.0, 15.0}, {35.0, 30.0}, {20.0, 30.0}, {20.0, 5.0}
    };

    for (size_t i = 0; i < sizeof(markers) / sizeof(markers[0]); ++i) {
        double px = markers[i].x;
        double py = markers[i].y;
        int inside = clip_point(window, &px, &py);
        printf("Marker (%.2f, %.2f): %s\n",
               markers[i].x, markers[i].y,
               inside ? "inside -> keep" : "outside -> reject");
    }
    printf("\n");

    /* =================================================================== */
    /* TEST 4: Window-to-viewport transformation                           */
    /* =================================================================== */
    printf("--- Window-to-viewport transformation ---\n");
    ClipRect vp_test = {0.0, 0.0, 400.0, 300.0};
    printf("Window (%.2f, %.2f)-(%.2f, %.2f) -> viewport (%.2f, %.2f)-(%.2f, %.2f)\n",
           window.xmin, window.ymin, window.xmax, window.ymax,
           vp_test.xmin, vp_test.ymin, vp_test.xmax, vp_test.ymax);

    const ClipPoint map_points[] = {
        {10.0, 10.0}, {20.0, 17.5}, {30.0, 25.0}
    };
    for (size_t i = 0; i < sizeof(map_points) / sizeof(map_points[0]); ++i) {
        ClipPoint p = window_to_viewport(window, vp_test,
                                         map_points[i].x, map_points[i].y);
        printf("  (%.2f, %.2f) -> (%.2f, %.2f)\n",
               map_points[i].x, map_points[i].y, p.x, p.y);
    }
    printf("\n");

    /* =================================================================== */
    /* Drawing frames                                                      */
    /* =================================================================== */
    ClipRect view = {-10.0, -5.0, 45.0, 40.0};
    ClipRect pixel_area = {50.0, 80.0, 550.0, 490.0};

    /* Frame 1: line clipping */
    init_canvas(white);
    draw_world_rect(view, pixel_area, window, grey);
    draw_world_dashed(view, pixel_area, 5.0, 15.0, 35.0, 30.0, red);
    double lx0 = 5.0, ly0 = 15.0, lx1 = 35.0, ly1 = 30.0;
    if (cohen_sutherland_clip(window, &lx0, &ly0, &lx1, &ly1)) {
        draw_world_line(view, pixel_area, lx0, ly0, lx1, ly1, black);
    }
    draw_world_dashed(view, pixel_area, 0.0, 0.0, 8.0, 30.0, red);
    lx0 = 0.0; ly0 = 0.0; lx1 = 8.0; ly1 = 30.0;
    if (cohen_sutherland_clip(window, &lx0, &ly0, &lx1, &ly1)) {
        draw_world_line(view, pixel_area, lx0, ly0, lx1, ly1, black);
    }
    add_frame("Cohen-Sutherland: window, original (dashed), clipped (solid)");

    /* Frame 2: polygon clipping */
    init_canvas(white);
    draw_world_rect(view, pixel_area, window, grey);
    for (size_t i = 0; i < 3; ++i) {
        ClipPoint a = triangle[i];
        ClipPoint b = triangle[(i + 1) % 3];
        draw_world_dashed(view, pixel_area, a.x, a.y, b.x, b.y, red);
    }
    if (hex_count > 0) {
        for (size_t i = 0; i < hex_count; ++i) {
            ClipPoint a = hexagon[i];
            ClipPoint b = hexagon[(i + 1) % hex_count];
            draw_world_line(view, pixel_area, a.x, a.y, b.x, b.y, black);
        }
    }
    add_frame("Sutherland-Hodgman: triangle (dashed), clipped polygon (solid)");

    /* Frame 3: point clipping */
    init_canvas(white);
    draw_world_rect(view, pixel_area, window, grey);
    for (size_t i = 0; i < sizeof(markers) / sizeof(markers[0]); ++i) {
        double px = markers[i].x;
        double py = markers[i].y;
        ClipPoint m = window_to_viewport(view, pixel_area, markers[i].x, markers[i].y);
        if (clip_point(window, &px, &py)) {
            draw_marker(iround(m.x), iround(m.y), 4, green);
        } else {
            draw_cross(iround(m.x), iround(m.y), 5, red);
        }
    }
    add_frame("Point clipping: inside markers (green), rejected markers (red X)");

    /* Frame 4: two viewports, interactive zoom */
    draw_two_viewports();
    add_frame("Two viewports: overview + zoom window (arrow keys move zoom)");
    set_frame_key_handler(on_zoom_key);

    printf("--- Two viewports ---\n");
    printf("Left: overview of the whole scene. Right: zoomed window.\n");
    printf("Use the arrow keys on the last frame to move the zoom window.\n");
    printf("Zoom window starts at x in [%.1f, %.1f], y in [%.1f, %.1f]\n",
           zoom_cx - 25.0, zoom_cx + 25.0, zoom_cy - 50.0, zoom_cy + 50.0);
    printf("\n====================================\n");
    printf("ALL CLIPPING TESTS COMPLETED!\n");
    printf("====================================\n");

    show_frames("Task 5 - Clipping and viewports");
    return 0;
}
