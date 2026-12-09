#ifndef VIEWER_H
#define VIEWER_H

// Collect a copy of the current canvas, labelled with a title.
// Call it after drawing each test scene, then call show_frames() once.
void add_frame(const char *title);

// Open one window and display the collected frames. Blocks until the window
// is closed: arrow keys / mouse clicks step through the frames, Esc closes it.
// Nothing is written to disk.
void show_frames(const char *window_title);

#endif
