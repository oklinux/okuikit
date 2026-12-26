/* cairo_compat.c — minimal software Cairo subset drawn directly onto okuikit surfaces */
#include "gtk_internal.h"
#include <cairo.h>
#include <math.h>
#include <stdlib.h>
#include <string.h>

typedef struct CairoRect { double x, y, w, h; } CairoRect;
typedef struct CairoArc { double cx, cy, r, a1, a2; } CairoArc;

struct _cairo {
    OkSurface *s;
    int ox, oy;
    double r, g, b, a;
    double line_width;
    double font_size;
    double tx, ty, sx, sy;
    double cur_x, cur_y;
    int has_cur;
    CairoRect rects[64];
    int n_rects;
    double px[256], py[256];
    int n_points;
    CairoArc arcs[16];
    int n_arcs;
    double st_r, st_g, st_b, st_a, st_lw, st_fs, st_tx, st_ty, st_sx, st_sy;
    struct { double r, g, b, a, lw, fs, tx, ty, sx, sy; } stack[8];
    int sp;
};

struct _cairo_pattern {
    double r, g, b, a;
};

static OkColor cr_color(cairo_t *cr) {
    double r = cr->r, g = cr->g, b = cr->b, a = cr->a;
    if (r < 0) r = 0;
    if (r > 1) r = 1;
    if (g < 0) g = 0;
    if (g > 1) g = 1;
    if (b < 0) b = 0;
    if (b > 1) b = 1;
    if (a < 0) a = 0;
    if (a > 1) a = 1;
    return OK_COLOR((int)(r * 255.0 + 0.5), (int)(g * 255.0 + 0.5),
                    (int)(b * 255.0 + 0.5), (int)(a * 255.0 + 0.5));
}

static void cr_map(cairo_t *cr, double x, double y, int *out_x, int *out_y) {
    double dx = cr->ox + cr->tx + x * cr->sx;
    double dy = cr->oy + cr->ty + y * cr->sy;
    *out_x = (int)lround(dx);
    *out_y = (int)lround(dy);
}

static void cr_fill_rect_px(cairo_t *cr, int x, int y, int w, int h, OkColor c) {
    if (!cr->s || !cr->s->px || w <= 0 || h <= 0) return;
    ok_surface_fill(cr->s, x, y, w, h, c);
}

static int cr_lw(cairo_t *cr) {
    int lw = (int)lround(cr->line_width);
    return lw < 1 ? 1 : lw;
}

static void cr_stroke_seg(cairo_t *cr, double x1, double y1, double x2, double y2, OkColor c) {
    int ax, ay, bx, by;
    cr_map(cr, x1, y1, &ax, &ay);
    cr_map(cr, x2, y2, &bx, &by);
    int lw = cr_lw(cr);
    if (ay == by) {
        int x = ax < bx ? ax : bx, w = (ax < bx ? bx - ax : ax - bx) + 1;
        cr_fill_rect_px(cr, x, ay - lw / 2, w, lw, c);
        return;
    }
    if (ax == bx) {
        int y = ay < by ? ay : by, h = (ay < by ? by - ay : ay - by) + 1;
        cr_fill_rect_px(cr, ax - lw / 2, y, lw, h, c);
        return;
    }
    int dx = bx - ax, dy = by - ay;
    int steps = abs(dx) > abs(dy) ? abs(dx) : abs(dy);
    if (steps < 1) steps = 1;
    for (int i = 0; i <= steps; i++) {
        int x = ax + dx * i / steps, y = ay + dy * i / steps;
        cr_fill_rect_px(cr, x - lw / 2, y - lw / 2, lw, lw, c);
    }
}

static void cr_stroke_arc(cairo_t *cr, CairoArc *a, OkColor c) {
    if (a->r <= 0) return;
    int steps = (int)(a->r * 2.0) + 16;
    if (steps > 240) steps = 240;
    if (steps < 12) steps = 12;
    double a1 = a->a1, a2 = a->a2;
    double prev_x = a->cx + a->r * cos(a1), prev_y = a->cy + a->r * sin(a1);
    for (int i = 1; i <= steps; i++) {
        double t = a1 + (a2 - a1) * (double)i / (double)steps;
        double x = a->cx + a->r * cos(t), y = a->cy + a->r * sin(t);
        cr_stroke_seg(cr, prev_x, prev_y, x, y, c);
        prev_x = x; prev_y = y;
    }
}

static void cr_clear_path(cairo_t *cr) {
    cr->n_rects = 0;
    cr->n_points = 0;
    cr->n_arcs = 0;
    cr->has_cur = 0;
}

static void cr_fill_polygon(cairo_t *cr, OkColor c) {
    if (cr->n_points < 3) return;
    int n = cr->n_points;
    int xs[256], ys[256];
    int miny = 1 << 30, maxy = -(1 << 30);
    for (int i = 0; i < n; i++) {
        cr_map(cr, cr->px[i], cr->py[i], &xs[i], &ys[i]);
        if (ys[i] < miny) miny = ys[i];
        if (ys[i] > maxy) maxy = ys[i];
    }
    if (maxy - miny > 4096) maxy = miny + 4096;
    for (int y = miny; y <= maxy; y++) {
        int xi[64];
        int cnt = 0;
        for (int i = 0; i < n && cnt < 64; i++) {
            int j = (i + 1) % n;
            int y1 = ys[i], y2 = ys[j], x1 = xs[i], x2 = xs[j];
            if ((y1 <= y && y2 > y) || (y2 <= y && y1 > y)) {
                double t = (double)(y - y1) / (double)(y2 - y1);
                xi[cnt++] = (int)lround(x1 + t * (x2 - x1));
            }
        }
        for (int a = 0; a < cnt - 1; a++) for (int b = a + 1; b < cnt; b++)
            if (xi[b] < xi[a]) { int tmp = xi[a]; xi[a] = xi[b]; xi[b] = tmp; }
        for (int k = 0; k + 1 < cnt; k += 2) {
            int x0 = xi[k], x1 = xi[k + 1];
            if (x1 >= x0) cr_fill_rect_px(cr, x0, y, x1 - x0 + 1, 1, c);
        }
    }
}

static void cr_do_fill(cairo_t *cr) {
    if (!cr || !cr->s) return;
    OkColor c = cr_color(cr);
    for (int i = 0; i < cr->n_rects; i++) {
        CairoRect *r = &cr->rects[i];
        int x, y;
        cr_map(cr, r->x, r->y, &x, &y);
        int w = (int)lround(r->w * cr->sx), h = (int)lround(r->h * cr->sy);
        cr_fill_rect_px(cr, x, y, w, h, c);
    }
    for (int i = 0; i < cr->n_arcs; i++) {
        CairoArc *a = &cr->arcs[i];
        int cx, cy;
        cr_map(cr, a->cx, a->cy, &cx, &cy);
        int rad = (int)lround(a->r * cr->sx);
        if (rad > 0) ok_surface_fill_circle(cr->s, cx, cy, rad, c);
    }
    if (cr->n_points >= 3) cr_fill_polygon(cr, c);
}

static void cr_do_stroke(cairo_t *cr) {
    if (!cr || !cr->s) return;
    OkColor c = cr_color(cr);
    for (int i = 0; i < cr->n_rects; i++) {
        CairoRect *r = &cr->rects[i];
        cr_stroke_seg(cr, r->x, r->y, r->x + r->w, r->y, c);
        cr_stroke_seg(cr, r->x + r->w, r->y, r->x + r->w, r->y + r->h, c);
        cr_stroke_seg(cr, r->x + r->w, r->y + r->h, r->x, r->y + r->h, c);
        cr_stroke_seg(cr, r->x, r->y + r->h, r->x, r->y, c);
    }
    for (int i = 0; i < cr->n_arcs; i++) cr_stroke_arc(cr, &cr->arcs[i], c);
    for (int i = 0; i + 1 < cr->n_points; i++)
        cr_stroke_seg(cr, cr->px[i], cr->py[i], cr->px[i + 1], cr->py[i + 1], c);
}

cairo_t *okcairo_create_for_surface(void *surface, int origin_x, int origin_y) {
    cairo_t *cr = (cairo_t *)calloc(1, sizeof(cairo_t));
    if (!cr) return NULL;
    cr->s = (OkSurface *)surface;
    cr->ox = origin_x;
    cr->oy = origin_y;
    cr->r = cr->g = cr->b = 0.0;
    cr->a = 1.0;
    cr->line_width = 1.0;
    cr->font_size = 12.0;
    cr->sx = cr->sy = 1.0;
    return cr;
}

cairo_t *cairo_create(cairo_surface_t *target) {
    (void)target;
    return NULL;
}

void cairo_destroy(cairo_t *cr) {
    if (!cr) return;
    cr->s = NULL;
    free(cr);
}

void cairo_save(cairo_t *cr) {
    if (!cr || cr->sp >= 8) return;
    cr->stack[cr->sp].r = cr->r; cr->stack[cr->sp].g = cr->g; cr->stack[cr->sp].b = cr->b;
    cr->stack[cr->sp].a = cr->a; cr->stack[cr->sp].lw = cr->line_width;
    cr->stack[cr->sp].fs = cr->font_size; cr->stack[cr->sp].tx = cr->tx;
    cr->stack[cr->sp].ty = cr->ty; cr->stack[cr->sp].sx = cr->sx; cr->stack[cr->sp].sy = cr->sy;
    cr->sp++;
}

void cairo_restore(cairo_t *cr) {
    if (!cr || cr->sp <= 0) return;
    cr->sp--;
    cr->r = cr->stack[cr->sp].r; cr->g = cr->stack[cr->sp].g; cr->b = cr->stack[cr->sp].b;
    cr->a = cr->stack[cr->sp].a; cr->line_width = cr->stack[cr->sp].lw;
    cr->font_size = cr->stack[cr->sp].fs; cr->tx = cr->stack[cr->sp].tx;
    cr->ty = cr->stack[cr->sp].ty; cr->sx = cr->stack[cr->sp].sx; cr->sy = cr->stack[cr->sp].sy;
}

void cairo_set_source_rgba(cairo_t *cr, double red, double green, double blue, double alpha) {
    if (!cr) return;
    cr->r = red; cr->g = green; cr->b = blue; cr->a = alpha;
}
void cairo_set_source_rgb(cairo_t *cr, double red, double green, double blue) {
    cairo_set_source_rgba(cr, red, green, blue, 1.0);
}
void cairo_set_source(cairo_t *cr, cairo_pattern_t *source) {
    if (cr && source) cairo_set_source_rgba(cr, source->r, source->g, source->b, source->a);
}
void cairo_set_source_surface(cairo_t *cr, cairo_surface_t *surface, double x, double y) {
    (void)cr; (void)surface; (void)x; (void)y;
}
void cairo_set_line_width(cairo_t *cr, double width) { if (cr) cr->line_width = width > 0 ? width : 1.0; }
double cairo_get_line_width(cairo_t *cr) { return cr ? cr->line_width : 0; }
void cairo_set_line_cap(cairo_t *cr, cairo_line_cap_t line_cap) { (void)cr; (void)line_cap; }
void cairo_set_line_join(cairo_t *cr, cairo_line_join_t line_join) { (void)cr; (void)line_join; }
void cairo_set_antialias(cairo_t *cr, cairo_antialias_t antialias) { (void)cr; (void)antialias; }
void cairo_set_operator(cairo_t *cr, cairo_operator_t op) { (void)cr; (void)op; }
void cairo_set_dash(cairo_t *cr, const double *dashes, int num_dashes, double offset) {
    (void)cr; (void)dashes; (void)num_dashes; (void)offset;
}
void cairo_translate(cairo_t *cr, double tx, double ty) { if (cr) { cr->tx += tx; cr->ty += ty; } }
void cairo_scale(cairo_t *cr, double sx, double sy) { if (cr) { cr->sx *= sx; cr->sy *= sy; } }
void cairo_rotate(cairo_t *cr, double angle) { (void)cr; (void)angle; }
void cairo_new_path(cairo_t *cr) { if (cr) cr_clear_path(cr); }
void cairo_new_sub_path(cairo_t *cr) { (void)cr; }
void cairo_close_path(cairo_t *cr) {
    if (cr && cr->has_cur && cr->n_points > 0) {
        if (cr->px[cr->n_points - 1] != cr->cur_x || cr->py[cr->n_points - 1] != cr->cur_y) {
            if (cr->n_points < 256) {
                cr->px[cr->n_points] = cr->cur_x;
                cr->py[cr->n_points] = cr->cur_y;
                cr->n_points++;
            }
        }
    }
}
void cairo_move_to(cairo_t *cr, double x, double y) {
    if (!cr) return;
    cr->cur_x = x; cr->cur_y = y; cr->has_cur = 1;
    if (cr->n_points < 256) {
        cr->px[cr->n_points] = x; cr->py[cr->n_points] = y; cr->n_points++;
    }
}
void cairo_line_to(cairo_t *cr, double x, double y) {
    if (!cr) return;
    cr->cur_x = x; cr->cur_y = y; cr->has_cur = 1;
    if (cr->n_points < 256) {
        cr->px[cr->n_points] = x; cr->py[cr->n_points] = y; cr->n_points++;
    }
}
void cairo_curve_to(cairo_t *cr, double x1, double y1, double x2, double y2, double x3, double y3) {
    (void)x1; (void)y1; (void)x2; (void)y2;
    cairo_line_to(cr, x3, y3);
}
void cairo_rectangle(cairo_t *cr, double x, double y, double width, double height) {
    if (!cr || cr->n_rects >= 64) return;
    cr->rects[cr->n_rects].x = x; cr->rects[cr->n_rects].y = y;
    cr->rects[cr->n_rects].w = width; cr->rects[cr->n_rects].h = height;
    cr->n_rects++;
}
void cairo_arc(cairo_t *cr, double xc, double yc, double radius, double angle1, double angle2) {
    if (!cr || cr->n_arcs >= 16) return;
    cr->arcs[cr->n_arcs].cx = xc; cr->arcs[cr->n_arcs].cy = yc;
    cr->arcs[cr->n_arcs].r = radius; cr->arcs[cr->n_arcs].a1 = angle1;
    cr->arcs[cr->n_arcs].a2 = angle2;
    cr->n_arcs++;
}
void cairo_arc_negative(cairo_t *cr, double xc, double yc, double radius, double angle1, double angle2) {
    cairo_arc(cr, xc, yc, radius, angle1, angle2);
}
void cairo_fill_preserve(cairo_t *cr) { cr_do_fill(cr); }
void cairo_fill(cairo_t *cr) { cr_do_fill(cr); if (cr) cr_clear_path(cr); }
void cairo_stroke_preserve(cairo_t *cr) { cr_do_stroke(cr); }
void cairo_stroke(cairo_t *cr) { cr_do_stroke(cr); if (cr) cr_clear_path(cr); }
void cairo_clip(cairo_t *cr) { (void)cr; }
void cairo_clip_preserve(cairo_t *cr) { (void)cr; }
void cairo_paint(cairo_t *cr) {
    if (!cr || !cr->s) return;
    OkColor c = cr_color(cr);
    ok_surface_fill(cr->s, 0, 0, cr->s->w, cr->s->h, c);
}
void cairo_paint_with_alpha(cairo_t *cr, double alpha) {
    if (!cr) return;
    double old = cr->a;
    cr->a = old * alpha;
    cairo_paint(cr);
    cr->a = old;
}
void cairo_select_font_face(cairo_t *cr, const char *family, cairo_font_slant_t slant, cairo_font_weight_t weight) {
    (void)cr; (void)family; (void)slant; (void)weight;
}
void cairo_set_font_size(cairo_t *cr, double size) { if (cr) cr->font_size = size > 0 ? size : 12.0; }
void cairo_show_text(cairo_t *cr, const char *utf8) {
    if (!cr || !cr->s || !utf8) return;
    OkFont *f = okgtk_font();
    if (!f) return;
    int x, y;
    cr_map(cr, cr->cur_x, cr->cur_y, &x, &y);
    ok_font_draw_text(cr->s, f, x, y, utf8, cr_color(cr));
    cr->cur_x += (double)ok_font_text_width(f, utf8) / (cr->sx != 0 ? cr->sx : 1.0);
}
void cairo_text_extents(cairo_t *cr, const char *utf8, cairo_text_extents_t *extents) {
    if (!extents) return;
    memset(extents, 0, sizeof(*extents));
    OkFont *f = okgtk_font();
    if (!f || !utf8) return;
    double w = (double)ok_font_text_width(f, utf8) * (cr ? cr->sx : 1.0);
    double h = (double)ok_font_px(f) * (cr ? cr->sy : 1.0);
    extents->width = w;
    extents->height = h;
    extents->x_advance = w;
    extents->y_advance = 0;
}
void cairo_font_extents(cairo_t *cr, cairo_font_extents_t *extents) {
    if (!extents) return;
    memset(extents, 0, sizeof(*extents));
    OkFont *f = okgtk_font();
    double h = f ? (double)ok_font_px(f) : 12.0;
    if (cr && cr->sy > 0) h *= cr->sy;
    extents->ascent = h * 0.8;
    extents->descent = h * 0.2;
    extents->height = h;
}
cairo_pattern_t *cairo_pattern_create_rgba(double red, double green, double blue, double alpha) {
    cairo_pattern_t *p = (cairo_pattern_t *)calloc(1, sizeof(cairo_pattern_t));
    if (p) { p->r = red; p->g = green; p->b = blue; p->a = alpha; }
    return p;
}
cairo_pattern_t *cairo_pattern_create_rgb(double red, double green, double blue) {
    return cairo_pattern_create_rgba(red, green, blue, 1.0);
}
void cairo_pattern_destroy(cairo_pattern_t *pattern) { free(pattern); }
void cairo_surface_destroy(cairo_surface_t *surface) { (void)surface; }
void cairo_surface_flush(cairo_surface_t *surface) { (void)surface; }
void cairo_surface_mark_dirty(cairo_surface_t *surface) { (void)surface; }
