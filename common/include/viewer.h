#ifndef VIEWER_H
#define VIEWER_H

// Key values passed to an interactive frame handler.
enum {
    VIEWER_KEY_LEFT = 1,
    VIEWER_KEY_RIGHT,
    VIEWER_KEY_UP,
    VIEWER_KEY_DOWN
};

// Handler called when an arrow key is pressed on the interactive frame.
typedef void (*ViewerKeyHandler)(int key);

// Collect a copy of the current canvas, labelled with a title.
// Call it after drawing each test scene, then call show_frames() once.
void add_frame(const char *title);

// Make the most recently added frame interactive: while it is shown, the
// arrow keys call handler(key) instead of changing frames, then the current
// canvas is copied into that frame and redrawn. Call after add_frame().
void set_frame_key_handler(ViewerKeyHandler handler);

// Open one window and display the collected frames. Blocks until the window
// is closed: arrow keys / mouse clicks step through the frames, Esc closes it.
// Nothing is written to disk.
void show_frames(const char *window_title);

#endif
