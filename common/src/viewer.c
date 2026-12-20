#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "canvas.h"
#include "viewer.h"

#ifdef _WIN32

#define WIN32_LEAN_AND_MEAN
#include <windows.h>

typedef struct {
    char title[128];
    Colour *pixels;
} Frame;

static Frame *frames = NULL;
static int frame_count = 0;
static int frame_capacity = 0;
static int current_frame = 0;

static HWND viewer_window = NULL;
static char window_title[128] = "Canvas";
static unsigned char *render_buffer = NULL;
static ViewerKeyHandler key_handler = NULL;
static int interactive_frame = -1;

void set_frame_key_handler(ViewerKeyHandler handler)
{
    key_handler = handler;
    interactive_frame = (frame_count > 0) ? frame_count - 1 : -1;
}

void add_frame(const char *title)
{
    if (frame_count == frame_capacity)
    {
        int new_capacity = frame_capacity == 0 ? 8 : frame_capacity * 2;
        Frame *grown = realloc(frames, (size_t)new_capacity * sizeof(Frame));

        if (grown == NULL)
        {
            printf("Viewer: out of memory, frame skipped.\n");
            return;
        }

        frames = grown;
        frame_capacity = new_capacity;
    }

    frames[frame_count].pixels = malloc((size_t)WIDTH * HEIGHT * sizeof(Colour));

    if (frames[frame_count].pixels == NULL)
    {
        printf("Viewer: out of memory, frame skipped.\n");
        return;
    }

    snprintf(frames[frame_count].title, sizeof(frames[frame_count].title),
             "%s", title != NULL ? title : "");
    memcpy(frames[frame_count].pixels, canvas_pixels(),
           (size_t)WIDTH * HEIGHT * sizeof(Colour));
    frame_count++;
}

static void update_window(void)
{
    char text[320];

    if (viewer_window == NULL || frame_count == 0)
    {
        return;
    }

    if (frame_count > 1)
    {
        snprintf(text, sizeof(text), "%s  [%d/%d] %s",
                 window_title, current_frame + 1, frame_count,
                 frames[current_frame].title);
    }
    else
    {
        snprintf(text, sizeof(text), "%s  %s",
                 window_title, frames[current_frame].title);
    }

    SetWindowTextA(viewer_window, text);
    InvalidateRect(viewer_window, NULL, TRUE);
}

static void next_frame(void)
{
    if (frame_count == 0)
    {
        return;
    }

    current_frame = (current_frame + 1) % frame_count;
    update_window();
}

static void previous_frame(void)
{
    if (frame_count == 0)
    {
        return;
    }

    current_frame = (current_frame + frame_count - 1) % frame_count;
    update_window();
}

static void paint_window(HWND hwnd)
{
    PAINTSTRUCT paint;
    HDC dc = BeginPaint(hwnd, &paint);

    if (frame_count > 0 && render_buffer != NULL)
    {
        const Colour *source = frames[current_frame].pixels;
        BITMAPINFO info;
        int x, y;

        // Windows expects BGR rows, top row first when biHeight is negative.
        for (y = 0; y < HEIGHT; y++)
        {
            for (x = 0; x < WIDTH; x++)
            {
                const Colour pixel = source[y * WIDTH + x];
                unsigned char *target = render_buffer + (y * WIDTH + x) * 3;

                target[0] = pixel.b;
                target[1] = pixel.g;
                target[2] = pixel.r;
            }
        }

        memset(&info, 0, sizeof(info));
        info.bmiHeader.biSize = sizeof(BITMAPINFOHEADER);
        info.bmiHeader.biWidth = WIDTH;
        info.bmiHeader.biHeight = -HEIGHT;
        info.bmiHeader.biPlanes = 1;
        info.bmiHeader.biBitCount = 24;
        info.bmiHeader.biCompression = BI_RGB;

        SetDIBitsToDevice(dc, 0, 0, WIDTH, HEIGHT, 0, 0, 0, HEIGHT,
                          render_buffer, &info, DIB_RGB_COLORS);
    }

    EndPaint(hwnd, &paint);
}

static LRESULT CALLBACK window_proc(HWND hwnd, UINT message,
                                    WPARAM wparam, LPARAM lparam)
{
    switch (message)
    {
    case WM_PAINT:
        paint_window(hwnd);
        return 0;

    case WM_KEYDOWN:
        if (wparam == VK_ESCAPE)
        {
            DestroyWindow(hwnd);
        }
        else if (key_handler != NULL && current_frame == interactive_frame &&
                 (wparam == VK_LEFT || wparam == VK_RIGHT ||
                  wparam == VK_UP || wparam == VK_DOWN))
        {
            int key = VIEWER_KEY_LEFT;

            if (wparam == VK_RIGHT) key = VIEWER_KEY_RIGHT;
            else if (wparam == VK_UP) key = VIEWER_KEY_UP;
            else if (wparam == VK_DOWN) key = VIEWER_KEY_DOWN;

            key_handler(key);
            memcpy(frames[interactive_frame].pixels, canvas_pixels(),
                   (size_t)WIDTH * HEIGHT * sizeof(Colour));
            update_window();
        }
        else if (wparam == VK_LEFT || wparam == VK_UP || wparam == VK_PRIOR)
        {
            previous_frame();
        }
        else
        {
            next_frame();
        }
        return 0;

    case WM_LBUTTONDOWN:
        next_frame();
        return 0;

    case WM_DESTROY:
        PostQuitMessage(0);
        return 0;
    }

    return DefWindowProcA(hwnd, message, wparam, lparam);
}

void show_frames(const char *title)
{
    WNDCLASSA window_class;
    RECT area;
    MSG message;
    HINSTANCE instance = GetModuleHandleA(NULL);
    int i;

    if (frame_count == 0)
    {
        printf("Viewer: no frames to display.\n");
        return;
    }

    snprintf(window_title, sizeof(window_title), "%s",
             title != NULL ? title : "Canvas");

    memset(&window_class, 0, sizeof(window_class));
    window_class.lpfnWndProc = window_proc;
    window_class.hInstance = instance;
    window_class.hCursor = LoadCursor(NULL, IDC_ARROW);
    window_class.hbrBackground = (HBRUSH)GetStockObject(BLACK_BRUSH);
    window_class.lpszClassName = "CanvasViewerWindow";

    if (RegisterClassA(&window_class) == 0 &&
        GetLastError() != ERROR_CLASS_ALREADY_EXISTS)
    {
        printf("Viewer: could not register the window class.\n");
        return;
    }

    area.left = 0;
    area.top = 0;
    area.right = WIDTH;
    area.bottom = HEIGHT;
    AdjustWindowRect(&area, WS_OVERLAPPEDWINDOW, FALSE);

    viewer_window = CreateWindowExA(
        0, "CanvasViewerWindow", window_title, WS_OVERLAPPEDWINDOW,
        CW_USEDEFAULT, CW_USEDEFAULT,
        area.right - area.left, area.bottom - area.top,
        NULL, NULL, instance, NULL);

    if (viewer_window == NULL)
    {
        printf("Viewer: could not create the window.\n");
        return;
    }

    render_buffer = malloc((size_t)WIDTH * HEIGHT * 3);

    if (render_buffer == NULL)
    {
        printf("Viewer: out of memory, cannot display the canvas.\n");
        DestroyWindow(viewer_window);
        viewer_window = NULL;
        return;
    }

    current_frame = 0;
    printf("Showing %d frame(s). Arrow keys or a mouse click change the frame; "
           "close the window (or press Esc) to continue.\n", frame_count);

    update_window();
    ShowWindow(viewer_window, SW_SHOW);
    UpdateWindow(viewer_window);

    while (GetMessageA(&message, NULL, 0, 0) > 0)
    {
        TranslateMessage(&message);
        DispatchMessageA(&message);
    }

    free(render_buffer);
    render_buffer = NULL;
    viewer_window = NULL;

    for (i = 0; i < frame_count; i++)
    {
        free(frames[i].pixels);
    }

    free(frames);
    frames = NULL;
    frame_count = 0;
    frame_capacity = 0;
    key_handler = NULL;
    interactive_frame = -1;
}

#else /* not Windows */

void add_frame(const char *title)
{
    (void)title;
}

void set_frame_key_handler(ViewerKeyHandler handler)
{
    (void)handler;
}

void show_frames(const char *title)
{
    (void)title;
    printf("Viewer: graphical output needs Windows; nothing was written to disk.\n");
}

#endif
