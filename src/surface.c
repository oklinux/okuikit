#include "internal.h"

#include <math.h>
#include <string.h>

uint32_t ok__rgb32(OkColor c) {
    return ((uint32_t)c.r << 16) | ((uint32_t)c.g << 8) | (uint32_t)c.b;
}

OkRect ok_rect_inset(OkRect r, int d) {
    OkRect out = { r.x + d, r.y + d, r.w - 2 * d, r.h - 2 * d };
    if (out.w < 0) out.w = 0;
    if (out.h < 0) out.h = 0;
    return out;
}

OkRect ok_rect_intersect(OkRect a, OkRect b) {
    int x0 = a.x > b.x ? a.x : b.x;
    int y0 = a.y > b.y ? a.y : b.y;
    int x1 = (a.x + a.w) < (b.x + b.w) ? (a.x + a.w) : (b.x + b.w);
    int y1 = (a.y + a.h) < (b.y + b.h) ? (a.y + a.h) : (b.y + b.h);
    OkRect out = { x0, y0, x1 - x0, y1 - y0 };
    if (out.w < 0) out.w = 0;
    if (out.h < 0) out.h = 0;
    return out;
}

OkRect ok_rect_union(OkRect a, OkRect b) {
    if (ok_rect_empty(a)) return b;
    if (ok_rect_empty(b)) return a;
    int x0 = a.x < b.x ? a.x : b.x;
    int y0 = a.y < b.y ? a.y : b.y;
    int x1 = (a.x + a.w) > (b.x + b.w) ? (a.x + a.w) : (b.x + b.w);
    int y1 = (a.y + a.h) > (b.y + b.h) ? (a.y + a.h) : (b.y + b.h);
    OkRect out = { x0, y0, x1 - x0, y1 - y0 };
    return out;
}

void ok_surface_init(OkSurface *s, int w, int h, OkPixel *pixels) {
    s->w = w;
    s->h = h;
    s->px = pixels;
}

void ok__put_pixel(OkSurface *s, int x, int y, OkColor c) {
    if (!s || !s->px || x < 0 || y < 0 || x >= s->w || y >= s->h || c.a == 0) return;
    OkPixel *p = &s->px[y * s->w + x];
    if (c.a == 255) {
        *p = ok__rgb32(c);
        return;
    }
    unsigned a = c.a;
    unsigned dr = (*p >> 16) & 255;
    unsigned dg = (*p >> 8) & 255;
    unsigned db = *p & 255;
    unsigned r = ((unsigned)c.r * a + dr * (255 - a)) / 255;
    unsigned g = ((unsigned)c.g * a + dg * (255 - a)) / 255;
    unsigned b = ((unsigned)c.b * a + db * (255 - a)) / 255;
    *p = (r << 16) | (g << 8) | b;
}

static int clip_rect(OkSurface *s, int *x, int *y, int *w, int *h) {
    if (*w <= 0 || *h <= 0) return 0;
    if (*x < 0) { *w += *x; *x = 0; }
    if (*y < 0) { *h += *y; *y = 0; }
    if (*x + *w > s->w) *w = s->w - *x;
    if (*y + *h > s->h) *h = s->h - *y;
    return *w > 0 && *h > 0;
}

void ok_surface_fill(OkSurface *s, int x, int y, int w, int h, OkColor c) {
    if (!s || !s->px || !clip_rect(s, &x, &y, &w, &h)) return;
    if (c.a == 255) {
        OkPixel p = ok__rgb32(c);
        for (int yy = y; yy < y + h; yy++) {
            OkPixel *row = &s->px[yy * s->w + x];
            for (int xx = 0; xx < w; xx++) row[xx] = p;
        }
    } else {
        for (int yy = y; yy < y + h; yy++)
            for (int xx = x; xx < x + w; xx++) ok__put_pixel(s, xx, yy, c);
    }
}

void ok_surface_hline(OkSurface *s, int x, int y, int w, OkColor c) {
    ok_surface_fill(s, x, y, w, 1, c);
}

void ok_surface_vline(OkSurface *s, int x, int y, int h, OkColor c) {
    ok_surface_fill(s, x, y, 1, h, c);
}

void ok_surface_frame(OkSurface *s, int x, int y, int w, int h, OkColor c) {
    if (w <= 0 || h <= 0) return;
    ok_surface_hline(s, x, y, w, c);
    ok_surface_hline(s, x, y + h - 1, w, c);
    ok_surface_vline(s, x, y, h, c);
    ok_surface_vline(s, x + w - 1, y, h, c);
}

OkColor ok_color_mix(OkColor a, OkColor b, float t) {
    if (t < 0) t = 0;
    if (t > 1) t = 1;
    OkColor c;
    c.r = (uint8_t)(a.r + ((float)b.r - (float)a.r) * t + 0.5f);
    c.g = (uint8_t)(a.g + ((float)b.g - (float)a.g) * t + 0.5f);
    c.b = (uint8_t)(a.b + ((float)b.b - (float)a.b) * t + 0.5f);
    c.a = (uint8_t)(a.a + ((float)b.a - (float)a.a) * t + 0.5f);
    return c;
}

void ok_surface_gradient_h(OkSurface *s, int x, int y, int w, int h,
                           OkColor c0, OkColor c1) {
    if (!s || !s->px) return;
    int x0 = x, y0 = y, w0 = w, h0 = h;
    if (!clip_rect(s, &x, &y, &w, &h)) return;
    for (int xx = 0; xx < w; xx++) {
        int ox = (x + xx) - x0;
        float t = (w0 <= 1) ? 0.0f : (float)ox / (float)(w0 - 1);
        OkColor c = ok_color_mix(c0, c1, t);
        for (int yy = 0; yy < h; yy++) ok__put_pixel(s, x + xx, y + yy, c);
    }
    (void)y0; (void)h0;
}

void ok_surface_gradient_v(OkSurface *s, int x, int y, int w, int h,
                           OkColor c0, OkColor c1) {
    if (!s || !s->px) return;
    int oy0 = y, h0 = h;
    if (!clip_rect(s, &x, &y, &w, &h)) return;
    for (int yy = 0; yy < h; yy++) {
        int oy = (y + yy) - oy0;
        float t = (h0 <= 1) ? 0.0f : (float)oy / (float)(h0 - 1);
        ok_surface_fill(s, x, y + yy, w, 1, ok_color_mix(c0, c1, t));
    }
}

void ok_surface_gradient_h3(OkSurface *s, int x, int y, int w, int h,
                            OkColor c0, OkColor cmid, float mid_pos, OkColor c1) {
    for (int xx = 0; xx < w; xx++) {
        float t = (w <= 1) ? 0.0f : (float)xx / (float)(w - 1);
        OkColor c;
        if (t <= mid_pos) c = ok_color_mix(c0, cmid, mid_pos > 0 ? t / mid_pos : 0);
        else c = ok_color_mix(cmid, c1, mid_pos < 1 ? (t - mid_pos) / (1 - mid_pos) : 1);
        ok_surface_fill(s, x + xx, y, 1, h, c);
    }
}

void ok_surface_gradient_v3(OkSurface *s, int x, int y, int w, int h,
                            OkColor c0, OkColor cmid, float mid_pos, OkColor c1) {
    for (int yy = 0; yy < h; yy++) {
        float t = (h <= 1) ? 0.0f : (float)yy / (float)(h - 1);
        OkColor c;
        if (t <= mid_pos) c = ok_color_mix(c0, cmid, mid_pos > 0 ? t / mid_pos : 0);
        else c = ok_color_mix(cmid, c1, mid_pos < 1 ? (t - mid_pos) / (1 - mid_pos) : 1);
        ok_surface_fill(s, x, y + yy, w, 1, c);
    }
}

void ok_surface_fill_round(OkSurface *s, int x, int y, int w, int h,
                           int radius, OkColor c) {
    if (radius <= 0 || w <= 2 * radius || h <= 2 * radius) {
        ok_surface_fill(s, x, y, w, h, c);
        return;
    }
    for (int yy = 0; yy < h; yy++) {
        int d = yy;
        if (h - 1 - yy < d) d = h - 1 - yy;
        int inset = 0;
        if (d < radius) {
            float dy = (float)radius - (float)d - 0.5f;
            float k = (float)radius * (float)radius - dy * dy;
            inset = radius - (int)(sqrtf(k) + 0.5f);
            if (inset < 0) inset = 0;
        }
        ok_surface_fill(s, x + inset, y + yy, w - inset * 2, 1, c);
    }
}

static void circle_rows(OkSurface *s, int cx, int cy, int r, OkColor c) {
    for (int yy = -r; yy <= r; yy++) {
        int half = (int)sqrtf((float)(r * r - yy * yy));
        ok_surface_fill(s, cx - half, cy + yy, half * 2 + 1, 1, c);
    }
}

void ok_surface_fill_circle(OkSurface *s, int cx, int cy, int r, OkColor c) {
    if (r < 0) return;
    if (c.a == 255) { circle_rows(s, cx, cy, r, c); return; }
    for (int yy = -r; yy <= r; yy++) {
        for (int xx = -r; xx <= r; xx++) {
            if (xx * xx + yy * yy <= r * r) ok__put_pixel(s, cx + xx, cy + yy, c);
        }
    }
}