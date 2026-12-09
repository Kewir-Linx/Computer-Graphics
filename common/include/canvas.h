
#ifndef CANVAS_H
#define CANVAS_H

#define WIDTH 600
#define HEIGHT 600

// Represents a colour using RGB values
typedef struct {
    unsigned char r;
    unsigned char g;
    unsigned char b;
} Colour;

// Canvas functions
void init_canvas(Colour background);
void set_pixel(int x, int y, Colour colour);
void save_canvas(const char *filename);
void save_canvas_bmp(const char *filename);
void clear_canvas(Colour background);

// Read-only access to the canvas pixels, row 0 at the top of the image.
const Colour *canvas_pixels(void);

#endif
