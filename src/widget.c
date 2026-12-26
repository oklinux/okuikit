#include "internal.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>

static int g_next_id = 100;

static const OkTheme *theme_or_default(OkUiContext *ctx) {
    return (ctx && ctx->theme) ? ctx->theme : ok_theme_default();
}

void ok_ui_init(OkUiContext *ctx, OkAssetPack *assets, OkFont *font) {
    memset(ctx, 0, sizeof(*ctx));
    ctx->assets = assets;
    ctx->font = font;
    ctx->theme = NULL;
    ctx->running = 1;
}

void ok_ui_init_theme(OkUiContext *ctx, OkFont *font, const OkTheme *theme) {
    memset(ctx, 0, sizeof(*ctx));
    ctx->font = font;
    ctx->theme = theme ? theme : ok_theme_default();
    ctx->running = 1;
}

void ok_ui_set_theme(OkUiContext *ctx, const OkTheme *theme) {
    if (!ctx) return;
    ctx->theme = theme ? theme : ok_theme_default();
}

static int widget_is_interactive(OkWidgetType type) {
    switch (type) {
        case OK_WIDGET_BUTTON:
        case OK_WIDGET_ENTRY:
        case OK_WIDGET_CHECKBOX:
        case OK_WIDGET_RADIO:
        case OK_WIDGET_SWITCH:
        case OK_WIDGET_SLIDER:
            return 1;
        default:
            return 0;
    }
}

OkWidget *ok_ui_add_widget(OkUiContext *ctx, OkWidgetType type, OkRect rect) {
    OkWidget *w = calloc(1, sizeof(*w));
    if (!w) return NULL;
    w->type = type;
    w->id = g_next_id++;
    w->rect = rect;
    w->visible = 1;
    w->enabled = 1;
    w->interactive = widget_is_interactive(type);
    w->focusable = w->interactive;
    w->text_align = (type == OK_WIDGET_BUTTON) ? OK_ALIGN_CENTER : OK_ALIGN_LEFT;
    w->min_value = 0;
    w->max_value = 100;
    w->value = 0;
    w->step = 0;
    w->text_color = (OkColor){ 0, 0, 0, 0 };
    w->ctx = ctx;
    if (!ctx->widgets) ctx->widgets = w;
    else {
        OkWidget *t = ctx->widgets;
        while (t->next) t = t->next;
        t->next = w;
    }
    return w;
}

void ok_ui_set_text(OkWidget *w, const char *utf8) {
    if (!w || !utf8) return;
    snprintf(w->text, sizeof(w->text), "%s", utf8);
    w->text_len = strlen(w->text);
}

void ok_ui_set_value(OkWidget *w, double value) {
    if (!w) return;
    if (value < w->min_value) value = w->min_value;
    if (value > w->max_value) value = w->max_value;
    w->value = value;
}

void ok_ui_set_checked(OkWidget *w, int checked) {
    if (!w) return;
    if (w->type == OK_WIDGET_RADIO && checked && w->ctx && w->group != 0) {
        for (OkWidget *o = w->ctx->widgets; o; o = o->next)
            if (o != w && o->type == OK_WIDGET_RADIO && o->group == w->group)
                o->checked = 0;
    }
    w->checked = checked ? 1 : 0;
}

static OkWidget *hit_test(OkUiContext *ctx, int x, int y) {
    OkWidget *hit = NULL;
    for (OkWidget *w = ctx->widgets; w; w = w->next)
        if (w->visible && w->interactive && w->enabled && ok_rect_contains(w->rect, x, y))
            hit = w;
    return hit;
}

static void set_focus(OkUiContext *ctx, OkWidget *target) {
    if (ctx->focused == target) return;
    for (OkWidget *w = ctx->widgets; w; w = w->next) w->focused = (w == target);
    ctx->focused = target;
}

static void set_hover(OkUiContext *ctx, OkWidget *target) {
    if (ctx->hover == target) return;
    for (OkWidget *w = ctx->widgets; w; w = w->next)
        w->hovered = (w == target && w->interactive);
    ctx->hover = target;
}

static void slider_update_from_x(OkWidget *w, int x) {
    int x0 = w->rect.x + 6;
    int x1 = w->rect.x + w->rect.w - 6;
    double ratio = (x1 > x0) ? (double)(x - x0) / (double)(x1 - x0) : 0.0;
    if (ratio < 0) ratio = 0;
    if (ratio > 1) ratio = 1;
    double v = w->min_value + ratio * (w->max_value - w->min_value);
    if (w->step > 0) {
        v = w->min_value + floor((v - w->min_value) / w->step + 0.5) * w->step;
        if (v > w->max_value) v = w->max_value;
        if (v < w->min_value) v = w->min_value;
    }
    if (fabs(v - w->value) > 1e-9) {
        w->value = v;
        if (w->on_value_changed) w->on_value_changed(w);
    }
}

static void activate_widget(OkWidget *w) {
    if (!w || !w->enabled) return;
    switch (w->type) {
        case OK_WIDGET_BUTTON:
            if (w->on_click) w->on_click(w);
            break;
        case OK_WIDGET_CHECKBOX:
        case OK_WIDGET_SWITCH:
            w->checked = !w->checked;
            if (w->on_toggle) w->on_toggle(w);
            if (w->on_click) w->on_click(w);
            break;
        case OK_WIDGET_RADIO:
            ok_ui_set_checked(w, 1);
            if (w->on_toggle) w->on_toggle(w);
            if (w->on_click) w->on_click(w);
            break;
        default:
            break;
    }
}

void ok_ui_pointer_motion(OkUiContext *ctx, int x, int y) {
    if (ctx->capture && ctx->capture->type == OK_WIDGET_SLIDER) {
        slider_update_from_x(ctx->capture, x);
        return;
    }
    set_hover(ctx, hit_test(ctx, x, y));
}

void ok_ui_pointer_down(OkUiContext *ctx, int x, int y) {
    OkWidget *hit = hit_test(ctx, x, y);
    if (!hit) return;
    if (hit->focusable) set_focus(ctx, hit);
    ctx->pressed_widget = hit;
    if (hit->type == OK_WIDGET_SLIDER) {
        ctx->capture = hit;
        hit->pressed = 1;
        slider_update_from_x(hit, x);
    } else {
        hit->pressed = 1;
    }
}

void ok_ui_pointer_up(OkUiContext *ctx, int x, int y) {
    if (ctx->capture && ctx->capture->type == OK_WIDGET_SLIDER) {
        ctx->capture->pressed = 0;
        ctx->capture = NULL;
        ctx->pressed_widget = NULL;
        return;
    }
    OkWidget *pw = ctx->pressed_widget;
    ctx->pressed_widget = NULL;
    if (!pw) return;
    pw->pressed = 0;
    if (!pw->enabled) return;
    OkWidget *hit = hit_test(ctx, x, y);
    if (hit != pw) return;
    activate_widget(pw);
}

void ok_ui_key_char(OkUiContext *ctx, uint32_t cp) {
    OkWidget *w = ctx->focused;
    if (!w || w->type != OK_WIDGET_ENTRY || !w->enabled) return;
    char buf[5];
    int n = 0;
    if (cp < 0x80) buf[n++] = (char)cp;
    else if (cp < 0x800) {
        buf[n++] = (char)(0xC0 | (cp >> 6));
        buf[n++] = (char)(0x80 | (cp & 0x3F));
    } else if (cp < 0x10000) {
        buf[n++] = (char)(0xE0 | (cp >> 12));
        buf[n++] = (char)(0x80 | ((cp >> 6) & 0x3F));
        buf[n++] = (char)(0x80 | (cp & 0x3F));
    } else {
        buf[n++] = (char)(0xF0 | (cp >> 18));
        buf[n++] = (char)(0x80 | ((cp >> 12) & 0x3F));
        buf[n++] = (char)(0x80 | ((cp >> 6) & 0x3F));
        buf[n++] = (char)(0x80 | (cp & 0x3F));
    }
    if (w->text_len + (size_t)n >= sizeof(w->text)) return;
    memcpy(w->text + w->text_len, buf, (size_t)n);
    w->text_len += (size_t)n;
    w->text[w->text_len] = 0;
    if (w->on_changed) w->on_changed(w);
}

void ok_ui_key_backspace(OkUiContext *ctx) {
    OkWidget *w = ctx->focused;
    if (!w || w->type != OK_WIDGET_ENTRY || w->text_len == 0) return;
    size_t i = w->text_len - 1;
    while (i > 0 && ((unsigned char)w->text[i] & 0xC0) == 0x80) i--;
    w->text_len = i;
    w->text[w->text_len] = 0;
    if (w->on_changed) w->on_changed(w);
}

void ok_ui_key_tab(OkUiContext *ctx, int shift) {
    OkWidget *first = NULL, *last = NULL;
    for (OkWidget *w = ctx->widgets; w; w = w->next) {
        if (!w->visible || !w->enabled || !w->focusable) continue;
        if (!first) first = w;
        last = w;
    }
    if (!first) return;
    OkWidget *cur = ctx->focused;
    if (!cur) { set_focus(ctx, first); return; }
    if (!shift) {
        OkWidget *next = NULL;
        for (OkWidget *w = ctx->widgets; w; w = w->next) {
            if (!w->visible || !w->enabled || !w->focusable) continue;
            if (w == cur) {
                for (OkWidget *n = w->next; n; n = n->next)
                    if (n->visible && n->enabled && n->focusable) { next = n; break; }
                break;
            }
        }
        set_focus(ctx, next ? next : first);
    } else {
        OkWidget *prev = NULL;
        for (OkWidget *w = ctx->widgets; w; w = w->next) {
            if (!w->visible || !w->enabled || !w->focusable) continue;
            if (w == cur) break;
            prev = w;
        }
        set_focus(ctx, prev ? prev : last);
    }
}

void ok_ui_key_activate(OkUiContext *ctx) {
    OkWidget *w = ctx->focused;
    if (!w || !w->enabled) return;
    activate_widget(w);
}

void ok_ui_resize(OkUiContext *ctx, int w, int h) {
    ctx->width = w;
    ctx->height = h;
    if (ctx->on_resize) ctx->on_resize(ctx);
}

/* ------------------------------------------------------------------ */
/* Drawing helpers                                                     */
/* ------------------------------------------------------------------ */
static int baseline_for(OkUiContext *ctx, OkRect r) {
    int fh = ctx->font ? ok_font_px(ctx->font) : 13;
    return r.y + r.h / 2 + (fh * 2) / 5;
}

static void draw_text_clipped(OkSurface *s, OkFont *f, OkRect clip,
                              const char *txt, OkColor color, int align, int pad) {
    if (!f || !txt || !txt[0]) return;
    int tw = ok_font_text_width(f, txt);
    int fh = ok_font_px(f);
    int x = clip.x + pad;
    if (align == OK_ALIGN_CENTER) x = clip.x + (clip.w - tw) / 2;
    else if (align == OK_ALIGN_RIGHT) x = clip.x + clip.w - pad - tw;
    int baseline = clip.y + clip.h / 2 + (fh * 2) / 5;
    ok__font_draw_clipped(s, f, x, baseline, txt, color,
                          clip.x + 1, clip.y + 1, clip.w - 2, clip.h - 2);
}

static void dotted_frame(OkSurface *s, int x, int y, int w, int h, OkColor c) {
    if (w <= 0 || h <= 0) return;
    for (int i = 0; i < w; i += 2) {
        ok_surface_fill(s, x + i, y, 1, 1, c);
        ok_surface_fill(s, x + i, y + h - 1, 1, 1, c);
    }
    for (int i = 0; i < h; i += 2) {
        ok_surface_fill(s, x, y + i, 1, 1, c);
        ok_surface_fill(s, x + w - 1, y + i, 1, 1, c);
    }
}

/* ------------------------------------------------------------------ */
/* Theme-aware widget drawing (ok-de classic blue)                     */
/* ------------------------------------------------------------------ */
static void draw_theme_panel(OkWidget *w, OkUiContext *ctx, OkSurface *s) {
    const OkTheme *t = theme_or_default(ctx);
    OkColor c = t->window_bg;
    if (w->text_color.a) c = w->text_color;
    ok_surface_fill(s, w->rect.x, w->rect.y, w->rect.w, w->rect.h, c);
}

static void draw_theme_label(OkWidget *w, OkUiContext *ctx, OkSurface *s) {
    const OkTheme *t = theme_or_default(ctx);
    OkColor c = w->text_color.a ? w->text_color : t->panel_text;
    draw_text_clipped(s, ctx->font, w->rect, w->text, c, w->text_align, 0);
}

static void draw_theme_button(OkWidget *w, OkUiContext *ctx, OkSurface *s) {
    const OkTheme *t = theme_or_default(ctx);
    OkRect r = w->rect;
    OkColor top, bot, border, text;
    int pressed = w->pressed;
    if (!w->enabled) {
        top = bot = t->btn_disabled_bg;
        border = t->btn_border;
        text = t->btn_disabled_text;
    } else if (pressed) {
        top = bot = t->btn_pressed;
        border = t->btn_border;
        text = t->btn_text;
    } else if (w->hovered) {
        top = t->btn_hover_top;
        bot = t->btn_hover_bottom;
        border = t->btn_hover_border;
        text = t->btn_text;
    } else {
        top = t->btn_top;
        bot = t->btn_bottom;
        border = t->btn_border;
        text = t->btn_text;
    }
    if (pressed) {
        ok_surface_fill_round(s, r.x, r.y, r.w, r.h, 2, top);
        ok_surface_hline(s, r.x + 1, r.y, r.w - 2, border);
        ok_surface_vline(s, r.x, r.y + 1, r.h - 2, border);
        ok_surface_hline(s, r.x + 1, r.y + r.h - 1, r.w - 2, OK_RGB(255, 255, 255));
        ok_surface_vline(s, r.x + r.w - 1, r.y + 1, r.h - 2, OK_RGB(255, 255, 255));
    } else if (w->hovered) {
        for (int yy = 0; yy < r.h; yy++) {
            int inset = (yy == 0 || yy == r.h - 1) ? 1 : 0;
            OkColor row = ok_color_mix(top, bot, r.h > 1 ? (float)yy / (float)(r.h - 1) : 0);
            ok_surface_fill(s, r.x + inset, r.y + yy, r.w - inset * 2, 1, row);
        }
        ok_surface_frame(s, r.x, r.y, r.w, r.h, border);
    } else {
        for (int yy = 0; yy < r.h; yy++) {
            int inset = (yy == 0 || yy == r.h - 1) ? 1 : 0;
            OkColor row = ok_color_mix(top, bot, r.h > 1 ? (float)yy / (float)(r.h - 1) : 0);
            ok_surface_fill(s, r.x + inset, r.y + yy, r.w - inset * 2, 1, row);
        }
        ok_surface_hline(s, r.x + 1, r.y, r.w - 2, OK_RGB(255, 255, 255));
        ok_surface_vline(s, r.x, r.y + 1, r.h - 2, OK_RGB(255, 255, 255));
        ok_surface_hline(s, r.x + 1, r.y + r.h - 1, r.w - 2, border);
        ok_surface_vline(s, r.x + r.w - 1, r.y + 1, r.h - 2, border);
    }
    draw_text_clipped(s, ctx->font, r, w->text, text, OK_ALIGN_CENTER, 3);
    if (w->focused && w->enabled)
        dotted_frame(s, r.x + 4, r.y + 4, r.w - 8, r.h - 8, t->rf_mid);
}

static void draw_theme_entry(OkWidget *w, OkUiContext *ctx, OkSurface *s) {
    const OkTheme *t = theme_or_default(ctx);
    OkRect r = w->rect;
    ok_surface_fill(s, r.x, r.y, r.w, r.h, t->input_bg);
    ok_surface_frame(s, r.x, r.y, r.w, r.h, w->focused ? t->rf_mid : t->entry_border);
    OkFont *f = ctx->font;
    if (f && w->text[0]) {
        int baseline = baseline_for(ctx, r);
        ok__font_draw_clipped(s, f, r.x + 7, baseline, w->text, t->panel_text,
                              r.x + 3, r.y + 3, r.w - 6, r.h - 6);
    }
    if (w->focused && f) {
        int tw = ok_font_text_width(f, w->text);
        int xx = r.x + 7 + tw + 1;
        if (xx < r.x + r.w - 3)
            ok_surface_vline(s, xx, r.y + 6, r.h - 12, t->panel_text);
    }
}

static void draw_theme_checkbox(OkWidget *w, OkUiContext *ctx, OkSurface *s) {
    const OkTheme *t = theme_or_default(ctx);
    OkRect r = w->rect;
    int bx = r.x + 1, by = r.y + (r.h - 13) / 2;
    ok_surface_fill(s, bx, by, 13, 13, t->input_bg);
    ok_surface_frame(s, bx, by, 13, 13, t->entry_border);
    if (w->checked) {
        for (int i = 0; i < 4; i++)
            ok_surface_fill(s, bx + 2 + i, by + 6 + i, 2, 2, t->rf_deep);
        for (int i = 0; i < 5; i++)
            ok_surface_fill(s, bx + 5 + i, by + 9 - i, 2, 2, t->rf_deep);
    }
    if (ctx->font && w->text[0]) {
        OkRect tr = { bx + 18, r.y, r.w - 19, r.h };
        draw_text_clipped(s, ctx->font, tr, w->text,
                          w->enabled ? t->panel_text : t->text_muted, OK_ALIGN_LEFT, 0);
    }
    if (w->focused) dotted_frame(s, r.x - 1, r.y, r.w + 2, r.h, t->rf_mid);
}

static void draw_theme_radio(OkWidget *w, OkUiContext *ctx, OkSurface *s) {
    const OkTheme *t = theme_or_default(ctx);
    OkRect r = w->rect;
    int cx = r.x + 7, cy = r.y + r.h / 2;
    ok_surface_fill_circle(s, cx, cy, 7, t->entry_border);
    ok_surface_fill_circle(s, cx, cy, 6, t->input_bg);
    if (w->checked) ok_surface_fill_circle(s, cx, cy, 3, t->rf_deep);
    if (ctx->font && w->text[0]) {
        OkRect tr = { r.x + 18, r.y, r.w - 18, r.h };
        draw_text_clipped(s, ctx->font, tr, w->text,
                          w->enabled ? t->panel_text : t->text_muted, OK_ALIGN_LEFT, 0);
    }
    if (w->focused) dotted_frame(s, r.x - 1, r.y, r.w + 2, r.h, t->rf_mid);
}

static void draw_theme_switch(OkWidget *w, OkUiContext *ctx, OkSurface *s) {
    const OkTheme *t = theme_or_default(ctx);
    OkRect r = w->rect;
    int tx = r.x + 1, ty = r.y + (r.h - 18) / 2, tw = 34, th = 18;
    OkColor track = w->checked ? t->rf_light : t->btn_disabled_bg;
    ok_surface_fill_round(s, tx, ty, tw, th, 8, track);
    ok_surface_frame(s, tx, ty, tw, th, t->panel_border);
    int kx = w->checked ? tx + tw - 9 : tx + 9;
    ok_surface_fill_circle(s, kx, ty + th / 2, 8, t->panel_border);
    ok_surface_fill_circle(s, kx, ty + th / 2, 7, OK_RGB(255, 255, 255));
    if (ctx->font && w->text[0]) {
        OkRect tr = { tx + tw + 7, r.y, r.w - tw - 8, r.h };
        draw_text_clipped(s, ctx->font, tr, w->text,
                          w->enabled ? t->panel_text : t->text_muted, OK_ALIGN_LEFT, 0);
    }
    if (w->focused) dotted_frame(s, r.x - 1, r.y, r.w + 2, r.h, t->rf_mid);
}

static double norm_value(OkWidget *w) {
    double range = w->max_value - w->min_value;
    if (range <= 0) return 0;
    double v = (w->value - w->min_value) / range;
    if (v < 0) v = 0;
    if (v > 1) v = 1;
    return v;
}

static void draw_theme_progress(OkWidget *w, OkUiContext *ctx, OkSurface *s) {
    const OkTheme *t = theme_or_default(ctx);
    OkRect r = w->rect;
    ok_surface_fill(s, r.x, r.y, r.w, r.h, t->status_bg);
    ok_surface_frame(s, r.x, r.y, r.w, r.h, t->panel_border);
    int iw = r.w - 2, ih = r.h - 2;
    int fw = (int)(norm_value(w) * iw + 0.5);
    if (fw > 0)
        ok_surface_gradient_h(s, r.x + 1, r.y + 1, fw, ih, t->rf_mid, t->rf_light);
    if (ctx->font && w->text[0]) {
        OkRect tr = { r.x, r.y, r.w - 4, r.h };
        draw_text_clipped(s, ctx->font, tr, w->text, t->panel_text, OK_ALIGN_RIGHT, 4);
    }
}

static void draw_theme_slider(OkWidget *w, OkUiContext *ctx, OkSurface *s) {
    const OkTheme *t = theme_or_default(ctx);
    OkRect r = w->rect;
    int tx = r.x + 6, tw = r.w - 12;
    int ty = r.y + r.h / 2 - 2;
    ok_surface_fill(s, tx, ty, tw, 4, t->status_bg);
    ok_surface_frame(s, tx, ty, tw, 4, t->panel_border);
    int fillw = (int)(norm_value(w) * (tw - 2) + 0.5);
    if (fillw > 0) ok_surface_fill(s, tx + 1, ty + 1, fillw, 2, t->rf_mid);
    int thumb_x = tx + (int)(norm_value(w) * (tw - 12));
    int thumb_y = r.y + (r.h - 18) / 2;
    ok_surface_gradient_v3(s, thumb_x, thumb_y, 12, 18, t->btn_top, t->btn_bottom, 0.5f, t->btn_bottom);
    ok_surface_hline(s, thumb_x + 1, thumb_y, 10, OK_RGB(255, 255, 255));
    ok_surface_vline(s, thumb_x, thumb_y + 1, 16, OK_RGB(255, 255, 255));
    ok_surface_hline(s, thumb_x + 1, thumb_y + 17, 10, t->btn_border);
    ok_surface_vline(s, thumb_x + 11, thumb_y + 1, 16, t->btn_border);
    for (int i = 0; i < 3; i++)
        ok_surface_vline(s, thumb_x + 4 + i * 2, thumb_y + 5, 8, t->panel_border);
    if (w->focused) dotted_frame(s, r.x - 1, r.y, r.w + 2, r.h, t->rf_mid);
}

/* ------------------------------------------------------------------ */
/* Legacy atlas-based drawing (kept for the first experiment)          */
/* ------------------------------------------------------------------ */
static void draw_asset_panel(OkWidget *w, OkUiContext *ctx, OkSurface *s) {
    ok_asset_draw_9slice(s, ctx->assets, "panel.bg",
                         w->rect.x, w->rect.y, w->rect.w, w->rect.h,
                         OK_COLOR(255, 255, 255, 255));
}

static void draw_asset_button(OkWidget *w, OkUiContext *ctx, OkSurface *s) {
    const char *asset = "button.normal";
    if (w->pressed && w->hovered) asset = "button.pressed";
    else if (w->hovered) asset = "button.hover";
    ok_asset_draw_9slice(s, ctx->assets, asset,
                         w->rect.x, w->rect.y, w->rect.w, w->rect.h,
                         OK_COLOR(255, 255, 255, 255));
    if (w->focused) ok_surface_frame(s, w->rect.x + 5, w->rect.y + 5,
                                     w->rect.w - 10, w->rect.h - 10, OK_COLOR(222, 64, 48, 210));
    OkColor tc = w->text_color.a ? w->text_color : OK_RGB(246, 240, 228);
    draw_text_clipped(s, ctx->font, w->rect, w->text, tc, OK_ALIGN_CENTER, 0);
}

static void draw_asset_entry(OkWidget *w, OkUiContext *ctx, OkSurface *s) {
    ok_asset_draw_9slice(s, ctx->assets, "entry.bg",
                         w->rect.x, w->rect.y, w->rect.w, w->rect.h,
                         OK_COLOR(255, 255, 255, 255));
    OkColor tc = w->text_color.a ? w->text_color : OK_RGB(40, 34, 28);
    OkRect tr = ok_rect_inset(w->rect, 16);
    draw_text_clipped(s, ctx->font, tr, w->text, tc, OK_ALIGN_LEFT, 2);
    if (w->focused && ctx->font) {
        int tw = ok_font_text_width(ctx->font, w->text);
        int xx = w->rect.x + 18 + tw + 2;
        if (xx < w->rect.x + w->rect.w - 18)
            ok_surface_vline(s, xx, w->rect.y + 18, w->rect.h - 36, OK_COLOR(60, 46, 38, 230));
    }
}

static void draw_asset_label(OkWidget *w, OkUiContext *ctx, OkSurface *s) {
    OkColor tc = w->text_color.a ? w->text_color : OK_RGB(240, 240, 240);
    draw_text_clipped(s, ctx->font, w->rect, w->text, tc, w->text_align, 0);
}

void ok_ui_render(OkUiContext *ctx) {
    OkSurface *s = &ctx->surface;
    if (!s->px) return;
    ok_surface_fill(s, 0, 0, s->w, s->h,
                    ctx->theme ? ctx->theme->window_bg : OK_RGB(38, 42, 49));
    if (ctx->on_render) ctx->on_render(ctx);
    for (OkWidget *w = ctx->widgets; w; w = w->next) {
        if (!w->visible) continue;
        if (w->draw) { w->draw(w, ctx, s); continue; }
        if (w->type == OK_WIDGET_PANEL) {
            if (ctx->theme) draw_theme_panel(w, ctx, s);
            else draw_asset_panel(w, ctx, s);
        } else if (w->type == OK_WIDGET_LABEL) {
            if (ctx->theme) draw_theme_label(w, ctx, s);
            else draw_asset_label(w, ctx, s);
        } else if (w->type == OK_WIDGET_BUTTON) {
            if (ctx->theme) draw_theme_button(w, ctx, s);
            else draw_asset_button(w, ctx, s);
        } else if (w->type == OK_WIDGET_ENTRY) {
            if (ctx->theme) draw_theme_entry(w, ctx, s);
            else draw_asset_entry(w, ctx, s);
        } else if (w->type == OK_WIDGET_CHECKBOX) {
            draw_theme_checkbox(w, ctx, s);
        } else if (w->type == OK_WIDGET_RADIO) {
            draw_theme_radio(w, ctx, s);
        } else if (w->type == OK_WIDGET_SWITCH) {
            draw_theme_switch(w, ctx, s);
        } else if (w->type == OK_WIDGET_PROGRESS) {
            draw_theme_progress(w, ctx, s);
        } else if (w->type == OK_WIDGET_SLIDER) {
            draw_theme_slider(w, ctx, s);
        }
    }
}