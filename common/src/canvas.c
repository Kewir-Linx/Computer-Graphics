
#include <stdio.h>
#include "canvas.h"

// Store all pixels of the canvas
static Colour pixels[HEIGHT][WIDTH];

// Initialize the canvas with a background colour
void init_canvas(Colour background)
{
    clear_canvas(background);
}

// Clear the canvas
void clear_canvas(Colour background)
{
    int x, y;

    for (y = 0; y < HEIGHT; y++)
    {
        for (x = 0; x < WIDTH; x++)
        {
            pixels[y][x] = background;
        }
    }
}

// Read-only access to the canvas pixels, row 0 at the top of the image
const Colour *canvas_pixels(void)
{
    return &pixels[0][0];
}

// Draw one pixel at a given coordinate
void set_pixel(int x, int y, Colour colour)
{
    // Check whether the coordinates are inside the canvas
    if (x < 0 || x >= WIDTH || y < 0 || y >= HEIGHT)
    {
        return;
    }

    // Convert mathematical y-coordinate to image y-coordinate
    int screen_y = HEIGHT - 1 - y;

    pixels[screen_y][x] = colour;
}

// Save the canvas as a PPM image
void save_canvas(const char *filename)
{
    FILE *file = fopen(filename, "w");

    if (file == NULL)
    {
        printf("Error: Could not save image.\n");
        return;
    }

    // PPM image header
    fprintf(file, "P3\n");
    fprintf(file, "%d %d\n", WIDTH, HEIGHT);
    fprintf(file, "255\n");

    // Write pixel colour values
    int x, y;

    for (y = 0; y < HEIGHT; y++)
    {
        for (x = 0; x < WIDTH; x++)
        {
            fprintf(file, "%d %d %d ",
                    pixels[y][x].r,
                    pixels[y][x].g,
                    pixels[y][x].b);
        }

        fprintf(file, "\n");
    }

    fclose(file);

    printf("Image saved successfully: %s\n", filename);
}

void save_canvas_bmp(const char *filename)
{
    FILE *file = fopen(filename, "wb");

    if (file == NULL)
    {
        printf("Error: Could not save BMP image.\n");
        return;
    }

    int row_size = (WIDTH * 3 + 3) & ~3;
    int image_size = row_size * HEIGHT;
    int file_size = 54 + image_size;

    unsigned char header[54] = {0};

    header[0] = 'B';
    header[1] = 'M';

    header[2] = file_size;
    header[3] = file_size >> 8;
    header[4] = file_size >> 16;
    header[5] = file_size >> 24;

    header[10] = 54;
    header[14] = 40;

    header[18] = WIDTH & 0xFF;
    header[19] = (WIDTH >> 8) & 0xFF;

    header[22] = HEIGHT & 0xFF;
    header[23] = (HEIGHT >> 8) & 0xFF;

    header[26] = 1;
    header[28] = 24;

    header[34] = image_size;
    header[35] = image_size >> 8;
    header[36] = image_size >> 16;
    header[37] = image_size >> 24;

    fwrite(header, 1, 54, file);

    unsigned char padding[3] = {0, 0, 0};
    int padding_size = row_size - WIDTH * 3;

    /* BMP stores rows bottom-up, so write the last (bottom) row first. */
    for (int y = HEIGHT - 1; y >= 0; y--)
    {
        for (int x = 0; x < WIDTH; x++)
        {
            Colour pixel = pixels[y][x];

            unsigned char bgr[3] = {
                pixel.b, pixel.g, pixel.r};

            fwrite(bgr, 1, 3, file);
        }

        fwrite(padding, 1, padding_size, file);
    }

    fclose(file);

    printf("BMP image saved successfully: %s\n", filename);
}