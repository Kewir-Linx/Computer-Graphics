/*
 * COME5101 - Task 6 (part 1): chart plotter
 * Reads a data file ("Label value" per line) and draws, using only our own
 * pixel-level code: axes + ticks, a pattern-filled bar chart, a dashed line
 * graph with point markers, a legend box.  Saves the result as chart.bmp.
 *
 * Build:  gcc -O2 -Wall -o plotter plotter.c -lm
 * Run:    ./plotter rainfall.txt chart.bmp
 *
 * The only "library" things used are: an array of pixels, one-pixel writes
 * (set_pixel) and writing the array to a BMP file.
 * Sections 1-6 are a compact toolkit; replace them with your teammates'
 * Task 1/3/4/5 modules when they are ready (same function ideas).
 */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>
#include <ctype.h>

#define W 900
#define H 600
#define MAXN 31

typedef struct { unsigned char r, g, b; } Colour;
typedef struct { double x, y; } Pt;

/* ================= 1. CANVAS (y increases upwards) ================= */
static Colour img[W * H];                 /* index = y*W + x, row 0 = bottom */

static void set_pixel(int x, int y, Colour c)
{
    if (x < 0 || x >= W || y < 0 || y >= H) return;
    img[y * W + x] = c;
}

static void clear_canvas(Colour c)
{
    for (int i = 0; i < W * H; i++) img[i] = c;
}

static void put32(FILE *f, unsigned v) { for (int i = 0; i < 4; i++) fputc((v >> (8 * i)) & 255, f); }
static void put16(FILE *f, unsigned v) { for (int i = 0; i < 2; i++) fputc((v >> (8 * i)) & 255, f); }

/* BMP stores rows bottom-up, which matches our y-up canvas exactly */
static int save_bmp(const char *fn)
{
    FILE *f = fopen(fn, "wb");
    if (!f) return 0;
    int pad = (4 - (W * 3) % 4) % 4;
    unsigned size = 54 + (W * 3 + pad) * H;
    fputc('B', f); fputc('M', f);
    put32(f, size); put32(f, 0); put32(f, 54);
    put32(f, 40); put32(f, W); put32(f, H);
    put16(f, 1); put16(f, 24); put32(f, 0); put32(f, size - 54);
    put32(f, 2835); put32(f, 2835); put32(f, 0); put32(f, 0);
    for (int y = 0; y < H; y++) {
        for (int x = 0; x < W; x++) {
            Colour c = img[y * W + x];
            fputc(c.b, f); fputc(c.g, f); fputc(c.r, f);
        }
        for (int k = 0; k < pad; k++) fputc(0, f);
    }
    fclose(f);
    return 1;
}

/* ====== 2. STYLED LINES: Bresenham, all octants, integers only ====== */
/* pattern: 16-bit mask, MSB first, repeated (0xFFFF solid, 0xF0F0 dashed,
 * 0xCCCC dotted).  width: thickness in pixels, spans perpendicular to the
 * major axis. */
static void plot_thick(int a, int b, int steep, int w, Colour c)
{
    /* (a,b) are in "major,minor" order; swap back if the line was steep */
    for (int k = -((w - 1) / 2); k <= w / 2; k++) {
        if (steep) set_pixel(b + k, a, c);
        else       set_pixel(a, b + k, c);
    }
}

static void draw_line(int x0, int y0, int x1, int y1, Colour c,
                      unsigned pattern, int w)
{
    int steep = abs(y1 - y0) > abs(x1 - x0);
    if (steep) { int t = x0; x0 = y0; y0 = t; t = x1; x1 = y1; y1 = t; }
    if (x0 > x1) { int t = x0; x0 = x1; x1 = t; t = y0; y0 = y1; y1 = t; }
    int dx = x1 - x0, dy = abs(y1 - y0);
    int ystep = (y0 < y1) ? 1 : -1;
    int p = 2 * dy - dx;                       /* decision parameter p0 */
    int y = y0, step = 0;
    for (int x = x0; x <= x1; x++, step++) {
        if ((pattern >> (15 - step % 16)) & 1) plot_thick(x, y, steep, w, c);
        if (p >= 0) { y += ystep; p += 2 * (dy - dx); }
        else        { p += 2 * dy; }
    }
}

/* ============ 3. CLIPPING: Cohen-Sutherland (lines) ============ */
#define LEFT 1
#define RIGHT 2
#define BOTTOM 4
#define TOP 8

static int region_code(double x, double y, double xmin, double ymin,
                       double xmax, double ymax)
{
    int code = 0;
    if (x < xmin) code |= LEFT;  else if (x > xmax) code |= RIGHT;
    if (y < ymin) code |= BOTTOM; else if (y > ymax) code |= TOP;
    return code;
}

/* returns 1 if (part of) the segment is visible; endpoints are updated */
static int clip_line(double *x0, double *y0, double *x1, double *y1,
                     double xmin, double ymin, double xmax, double ymax)
{
    int c0 = region_code(*x0, *y0, xmin, ymin, xmax, ymax);
    int c1 = region_code(*x1, *y1, xmin, ymin, xmax, ymax);
    for (;;) {
        if (!(c0 | c1)) return 1;              /* trivially accepted */
        if (c0 & c1)    return 0;              /* trivially rejected */
        int out = c0 ? c0 : c1;
        double x, y;
        if (out & TOP) {
            x = *x0 + (*x1 - *x0) * (ymax - *y0) / (*y1 - *y0); y = ymax;
        } else if (out & BOTTOM) {
            x = *x0 + (*x1 - *x0) * (ymin - *y0) / (*y1 - *y0); y = ymin;
        } else if (out & RIGHT) {
            y = *y0 + (*y1 - *y0) * (xmax - *x0) / (*x1 - *x0); x = xmax;
        } else {
            y = *y0 + (*y1 - *y0) * (xmin - *x0) / (*x1 - *x0); x = xmin;
        }
        if (out == c0) { *x0 = x; *y0 = y; c0 = region_code(x, y, xmin, ymin, xmax, ymax); }
        else           { *x1 = x; *y1 = y; c1 = region_code(x, y, xmin, ymin, xmax, ymax); }
    }
}

/* point clipping (for markers) */
static int point_inside(double x, double y, double xmin, double ymin,
                        double xmax, double ymax)
{
    return x >= xmin && x <= xmax && y >= ymin && y <= ymax;
}

/* ========= 4. CLIPPING: Sutherland-Hodgman (polygons) ========= */
#define MAXV 32
static int inside_edge(Pt p, int edge, double v)
{
    switch (edge) {
    case 0:  return p.x >= v;   /* left   */
    case 1:  return p.x <= v;   /* right  */
    case 2:  return p.y >= v;   /* bottom */
    default: return p.y <= v;   /* top    */
    }
}

static Pt edge_intersection(Pt a, Pt b, int edge, double v)
{
    Pt r;
    if (edge < 2) { r.x = v; r.y = a.y + (b.y - a.y) * (v - a.x) / (b.x - a.x); }
    else          { r.y = v; r.x = a.x + (b.x - a.x) * (v - a.y) / (b.y - a.y); }
    return r;
}

static int clip_polygon(const Pt *in, int n, Pt *out,
                        double xmin, double ymin, double xmax, double ymax)
{
    Pt buf1[MAXV], buf2[MAXV];
    double lim[4] = { xmin, xmax, ymin, ymax };
    memcpy(buf1, in, n * sizeof(Pt));
    Pt *src = buf1, *dst = buf2;
    for (int e = 0; e < 4; e++) {
        int m = 0;
        for (int i = 0; i < n && m < MAXV - 2; i++) {
            Pt cur = src[i], prev = src[(i + n - 1) % n];
            if (inside_edge(cur, e, lim[e])) {
                if (!inside_edge(prev, e, lim[e]))
                    dst[m++] = edge_intersection(prev, cur, e, lim[e]);
                dst[m++] = cur;
            } else if (inside_edge(prev, e, lim[e])) {
                dst[m++] = edge_intersection(prev, cur, e, lim[e]);
            }
        }
        n = m;
        Pt *t = src; src = dst; dst = t;
        if (n == 0) break;
    }
    memcpy(out, src, n * sizeof(Pt));
    return n;
}

/* ============ 5. POLYGON FILL (scan-line, even-odd) + PATTERNS ============ */
enum { SOLID, CHECKER, HATCH };

static int pattern_on(int kind, int x, int y)
{
    if (kind == CHECKER) return (((x / 4) + (y / 4)) % 2) == 0;
    if (kind == HATCH)   return ((x + y) % 8) < 2;      /* diagonal stripes */
    return 1;
}

static void fill_polygon(const Pt *p, int n, int kind, Colour fg, Colour bg)
{
    if (n < 3) return;
    double ymin = p[0].y, ymax = p[0].y;
    for (int i = 1; i < n; i++) {
        if (p[i].y < ymin) ymin = p[i].y;
        if (p[i].y > ymax) ymax = p[i].y;
    }
    for (int y = (int)ceil(ymin); y <= (int)floor(ymax); y++) {
        double xs[MAXV]; int k = 0;
        for (int i = 0; i < n; i++) {
            Pt a = p[i], b = p[(i + 1) % n];
            if (a.y == b.y) continue;                    /* skip horizontals */
            double lo = a.y < b.y ? a.y : b.y, hi = a.y < b.y ? b.y : a.y;
            if (y >= lo && y < hi)                        /* half-open rule */
                xs[k++] = a.x + (y - a.y) * (b.x - a.x) / (b.y - a.y);
        }
        for (int i = 1; i < k; i++) {                     /* sort crossings */
            double v = xs[i]; int j = i - 1;
            while (j >= 0 && xs[j] > v) { xs[j + 1] = xs[j]; j--; }
            xs[j + 1] = v;
        }
        for (int j = 0; j + 1 < k; j += 2)                /* even-odd pairs */
            for (int x = (int)ceil(xs[j]); x <= (int)floor(xs[j + 1]); x++)
                set_pixel(x, y, pattern_on(kind, x, y) ? fg : bg);
    }
}

static void draw_outline(const Pt *p, int n, Colour c)
{
    for (int i = 0; i < n; i++) {
        Pt a = p[i], b = p[(i + 1) % n];
        draw_line((int)lround(a.x), (int)lround(a.y),
                  (int)lround(b.x), (int)lround(b.y), c, 0xFFFF, 1);
    }
}

/* ============ 6. WINDOW -> VIEWPORT TRANSFORMATION ============ */
typedef struct {
    double wx0, wy0, wx1, wy1;     /* window   (data units)   */
    double vx0, vy0, vx1, vy1;     /* viewport (pixel units)  */
} Map;

static Pt w2v(const Map *m, double x, double y)
{
    Pt r;
    r.x = m->vx0 + (x - m->wx0) * (m->vx1 - m->vx0) / (m->wx1 - m->wx0);
    r.y = m->vy0 + (y - m->wy0) * (m->vy1 - m->vy0) / (m->wy1 - m->wy0);
    return r;
}

/* ============ 7. TEXT: our own 5x7 bitmap font ============ */
static const char FONT_CHARS[] = "0123456789ABCDEFGHIJKLMNOPQRSTUVWXYZ().- ";
static const unsigned char FONT[][7] = {
 {0x0E,0x11,0x13,0x15,0x19,0x11,0x0E},{0x04,0x0C,0x04,0x04,0x04,0x04,0x0E}, /* 0 1 */
 {0x0E,0x11,0x01,0x02,0x04,0x08,0x1F},{0x1E,0x01,0x01,0x0E,0x01,0x01,0x1E}, /* 2 3 */
 {0x02,0x06,0x0A,0x12,0x1F,0x02,0x02},{0x1F,0x10,0x1E,0x01,0x01,0x11,0x0E}, /* 4 5 */
 {0x06,0x08,0x10,0x1E,0x11,0x11,0x0E},{0x1F,0x01,0x02,0x04,0x08,0x08,0x08}, /* 6 7 */
 {0x0E,0x11,0x11,0x0E,0x11,0x11,0x0E},{0x0E,0x11,0x11,0x0F,0x01,0x02,0x0C}, /* 8 9 */
 {0x0E,0x11,0x11,0x1F,0x11,0x11,0x11},{0x1E,0x11,0x11,0x1E,0x11,0x11,0x1E}, /* A B */
 {0x0E,0x11,0x10,0x10,0x10,0x11,0x0E},{0x1E,0x11,0x11,0x11,0x11,0x11,0x1E}, /* C D */
 {0x1F,0x10,0x10,0x1E,0x10,0x10,0x1F},{0x1F,0x10,0x10,0x1E,0x10,0x10,0x10}, /* E F */
 {0x0E,0x11,0x10,0x17,0x11,0x11,0x0F},{0x11,0x11,0x11,0x1F,0x11,0x11,0x11}, /* G H */
 {0x0E,0x04,0x04,0x04,0x04,0x04,0x0E},{0x07,0x02,0x02,0x02,0x02,0x12,0x0C}, /* I J */
 {0x11,0x12,0x14,0x18,0x14,0x12,0x11},{0x10,0x10,0x10,0x10,0x10,0x10,0x1F}, /* K L */
 {0x11,0x1B,0x15,0x15,0x11,0x11,0x11},{0x11,0x19,0x15,0x13,0x11,0x11,0x11}, /* M N */
 {0x0E,0x11,0x11,0x11,0x11,0x11,0x0E},{0x1E,0x11,0x11,0x1E,0x10,0x10,0x10}, /* O P */
 {0x0E,0x11,0x11,0x11,0x15,0x12,0x0D},{0x1E,0x11,0x11,0x1E,0x14,0x12,0x11}, /* Q R */
 {0x0F,0x10,0x10,0x0E,0x01,0x01,0x1E},{0x1F,0x04,0x04,0x04,0x04,0x04,0x04}, /* S T */
 {0x11,0x11,0x11,0x11,0x11,0x11,0x0E},{0x11,0x11,0x11,0x11,0x11,0x0A,0x04}, /* U V */
 {0x11,0x11,0x11,0x15,0x15,0x1B,0x11},{0x11,0x11,0x0A,0x04,0x0A,0x11,0x11}, /* W X */
 {0x11,0x11,0x0A,0x04,0x04,0x04,0x04},{0x1F,0x01,0x02,0x04,0x08,0x10,0x1F}, /* Y Z */
 {0x02,0x04,0x08,0x08,0x08,0x04,0x02},{0x08,0x04,0x02,0x02,0x02,0x04,0x08}, /* ( ) */
 {0x00,0x00,0x00,0x00,0x00,0x0C,0x0C},{0x00,0x00,0x00,0x1F,0x00,0x00,0x00}, /* . - */
 {0,0,0,0,0,0,0}                                                            /* space */
};

static int text_width(const char *s, int scale)
{
    int n = (int)strlen(s);
    return n ? n * 6 * scale - scale : 0;
}

/* (x,y) = bottom-left corner of the text */
static void draw_text(int x, int y, const char *s, int scale, Colour c)
{
    for (; *s; s++, x += 6 * scale) {
        const char *q = strchr(FONT_CHARS, toupper((unsigned char)*s));
        if (!q) continue;
        const unsigned char *g = FONT[q - FONT_CHARS];
        for (int row = 0; row < 7; row++)
            for (int col = 0; col < 5; col++)
                if (g[row] & (1 << (4 - col)))
                    for (int dy = 0; dy < scale; dy++)
                        for (int dx = 0; dx < scale; dx++)
                            set_pixel(x + col * scale + dx,
                                      y + (6 - row) * scale + dy, c);
    }
}

/* ================= 8. THE PLOTTER ================= */
typedef struct { char label[16]; double value; } Datum;

static int read_data(const char *fn, Datum *d)
{
    FILE *f = fopen(fn, "r");
    if (!f) return -1;
    int n = 0;
    while (n < MAXN && fscanf(f, "%15s %lf", d[n].label, &d[n].value) == 2) n++;
    fclose(f);
    return n;
}

static double nice_step(double range)
{
    double raw = range / 6.0, mag = pow(10, floor(log10(raw)));
    double n = raw / mag;
    return mag * (n < 1.5 ? 1 : n < 3 ? 2 : n < 7 ? 5 : 10);
}

static void marker(const Map *m, double px, double py, Colour c)
{
    /* 7x7 square marker; every pixel is point-clipped to the plot area */
    for (int dy = -3; dy <= 3; dy++)
        for (int dx = -3; dx <= 3; dx++) {
            double x = px + dx, y = py + dy;
            if (point_inside(x, y, m->vx0, m->vy0, m->vx1, m->vy1))
                set_pixel((int)lround(x), (int)lround(y), c);
        }
}

int main(int argc, char **argv)
{
    const char *in  = argc > 1 ? argv[1] : "rainfall.txt";
    const char *out = argc > 2 ? argv[2] : "chart.bmp";
    Datum d[MAXN];
    int n = read_data(in, d);
    if (n < 2) { fprintf(stderr, "Cannot read at least 2 data rows from %s\n", in); return 1; }

    Colour white = {255,255,255}, black = {0,0,0}, grey = {190,190,190};
    Colour blue = {30,90,200}, red = {200,30,30};

    double vmax = 0;
    for (int i = 0; i < n; i++) if (d[i].value > vmax) vmax = d[i].value;
    double step = nice_step(vmax > 0 ? vmax : 1);
    double ymax = (floor(vmax / step) + 1) * step;

    /* window = data space, viewport = plot area in pixels */
    Map m = { 0, 0, (double)n, ymax,   100, 90, 860, 500 };

    clear_canvas(white);

    /* dotted horizontal grid lines at every y tick */
    for (double v = step; v <= ymax + 1e-9; v += step) {
        Pt a = w2v(&m, 0, v), b = w2v(&m, n, v);
        double x0 = a.x, y0 = a.y, x1 = b.x, y1 = b.y;
        if (clip_line(&x0, &y0, &x1, &y1, m.vx0, m.vy0, m.vx1, m.vy1))
            draw_line((int)lround(x0), (int)lround(y0),
                      (int)lround(x1), (int)lround(y1), grey, 0xCCCC, 1);
    }

    /* bars: each bar is a polygon, clipped (Sutherland-Hodgman), then filled */
    for (int i = 0; i < n; i++) {
        Pt bar[4] = { w2v(&m, i + 0.15, 0), w2v(&m, i + 0.85, 0),
                      w2v(&m, i + 0.85, d[i].value), w2v(&m, i + 0.15, d[i].value) };
        Pt clipped[MAXV];
        int k = clip_polygon(bar, 4, clipped, m.vx0, m.vy0, m.vx1, m.vy1);
        fill_polygon(clipped, k, HATCH, blue, white);
        draw_outline(clipped, k, blue);
    }

    /* line graph: dashed segments (Cohen-Sutherland) + point markers */
    Pt prev = {0, 0};
    for (int i = 0; i < n; i++) {
        Pt cur = w2v(&m, i + 0.5, d[i].value);
        if (i > 0) {
            double x0 = prev.x, y0 = prev.y, x1 = cur.x, y1 = cur.y;
            if (clip_line(&x0, &y0, &x1, &y1, m.vx0, m.vy0, m.vx1, m.vy1))
                draw_line((int)lround(x0), (int)lround(y0),
                          (int)lround(x1), (int)lround(y1), red, 0xF0F0, 2);
        }
        prev = cur;
    }
    for (int i = 0; i < n; i++) {
        Pt c = w2v(&m, i + 0.5, d[i].value);
        marker(&m, c.x, c.y, red);
    }

    /* axes: solid, 3 pixels thick */
    draw_line((int)m.vx0, (int)m.vy0, (int)m.vx1, (int)m.vy0, black, 0xFFFF, 3);
    draw_line((int)m.vx0, (int)m.vy0, (int)m.vx0, (int)m.vy1, black, 0xFFFF, 3);

    /* y ticks + labels */
    for (double v = 0; v <= ymax + 1e-9; v += step) {
        Pt p = w2v(&m, 0, v);
        int y = (int)lround(p.y);
        draw_line((int)m.vx0 - 9, y, (int)m.vx0, y, black, 0xFFFF, 1);
        char buf[32]; snprintf(buf, sizeof buf, "%g", v);
        draw_text((int)m.vx0 - 14 - text_width(buf, 2), y - 7, buf, 2, black);
    }
    /* x ticks (at bar centres) + labels */
    for (int i = 0; i < n; i++) {
        Pt p = w2v(&m, i + 0.5, 0);
        int x = (int)lround(p.x);
        draw_line(x, (int)m.vy0 - 9, x, (int)m.vy0, black, 0xFFFF, 1);
        draw_text(x - text_width(d[i].label, 2) / 2, (int)m.vy0 - 28, d[i].label, 2, black);
    }

    /* axis titles and chart title */
    draw_text((int)m.vx0 - 20, (int)m.vy1 + 14, "MM", 2, black);
    draw_text((int)((m.vx0 + m.vx1) / 2) - text_width("MONTH", 2) / 2, 30, "MONTH", 2, black);
    const char *title = "MONTHLY RAINFALL IN BAMENDA (MM)";
    draw_text(W / 2 - text_width(title, 3) / 2, 545, title, 3, black);

    /* legend box (top-left inside the plot, where bars are short) */
    int lx0 = 115, ly0 = 395, lx1 = 365, ly1 = 490;
    Pt box[4] = { {lx0, ly0}, {lx1, ly0}, {lx1, ly1}, {lx0, ly1} };
    fill_polygon(box, 4, SOLID, white, white);
    draw_outline(box, 4, black);
    /* bar sample */
    Pt sw[4] = { {lx0 + 12, ly1 - 32}, {lx0 + 52, ly1 - 32}, {lx0 + 52, ly1 - 14}, {lx0 + 12, ly1 - 14} };
    fill_polygon(sw, 4, HATCH, blue, white);
    draw_outline(sw, 4, blue);
    draw_text(lx0 + 64, ly1 - 30, "RAINFALL (BAR)", 2, black);
    /* line sample */
    draw_line(lx0 + 12, ly0 + 24, lx0 + 52, ly0 + 24, red, 0xF0F0, 2);
    marker(&m, lx0 + 32, ly0 + 24, red);
    draw_text(lx0 + 64, ly0 + 17, "RAINFALL (LINE)", 2, black);

    if (!save_bmp(out)) { fprintf(stderr, "Cannot write %s\n", out); return 1; }
    printf("Read %d values from %s, y-range 0..%g (step %g). Saved %s (%dx%d)\n",
           n, in, ymax, step, out, W, H);
    return 0;
}
