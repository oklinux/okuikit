#ifndef OKUIKIT_H
#define OKUIKIT_H

#include <stdint.h>
#include <stddef.h>

#ifdef __cplusplus
extern "C" {
#endif

/* ------------------------------------------------------------------ */
/* Basic types                                                         */
/* ------------------------------------------------------------------ */
typedef uint32_t OkPixel; /* 0x00RRGGBB */

typedef struct OkSurface {
    int w, h;
    OkPixel *px;
} OkSurface;

typedef struct OkColor {
    uint8_t r, g, b, a;
} OkColor;

#define OK_COLOR(r, g, b, a) ((OkColor){(uint8_t)(r), (uint8_t)(g), (uint8_t)(b), (uint8_t)(a)})
#define OK_RGB(r, g, b) ((OkColor){(uint8_t)(r), (uint8_t)(g), (uint8_t)(b), 255})
#define OK_HEX(v) OK_RGB(((v) >> 16) & 255, ((v) >> 8) & 255, (v) & 255)

typedef struct OkRect {
    int x, y, w, h;
} OkRect;

static inline int ok_rect_contains(OkRect r, int x, int y) {
    return x >= r.x && y >= r.y && x < r.x + r.w && y < r.y + r.h;
}
static inline int ok_rect_empty(OkRect r) { return r.w <= 0 || r.h <= 0; }
OkRect ok_rect_inset(OkRect r, int d);
OkRect ok_rect_intersect(OkRect a, OkRect b);
OkRect ok_rect_union(OkRect a, OkRect b);

typedef struct OkAssetPack OkAssetPack;
typedef struct OkFont OkFont;
typedef struct OkTheme OkTheme;
typedef struct OkUiContext OkUiContext;
typedef struct OkWidget OkWidget;
typedef struct OkWindow OkWindow;

/* ------------------------------------------------------------------ */
/* Surface / drawing primitives                                        */
/* ------------------------------------------------------------------ */
void ok_surface_init(OkSurface *s, int w, int h, OkPixel *pixels);
void ok_surface_fill(OkSurface *s, int x, int y, int w, int h, OkColor c);
void ok_surface_hline(OkSurface *s, int x, int y, int w, OkColor c);
void ok_surface_vline(OkSurface *s, int x, int y, int h, OkColor c);
void ok_surface_frame(OkSurface *s, int x, int y, int w, int h, OkColor c);
void ok_surface_gradient_h(OkSurface *s, int x, int y, int w, int h,
                           OkColor c0, OkColor c1);
void ok_surface_gradient_v(OkSurface *s, int x, int y, int w, int h,
                           OkColor c0, OkColor c1);
void ok_surface_gradient_h3(OkSurface *s, int x, int y, int w, int h,
                            OkColor c0, OkColor cmid, float mid_pos, OkColor c1);
void ok_surface_gradient_v3(OkSurface *s, int x, int y, int w, int h,
                            OkColor c0, OkColor cmid, float mid_pos, OkColor c1);
void ok_surface_fill_round(OkSurface *s, int x, int y, int w, int h,
                           int radius, OkColor c);
void ok_surface_fill_circle(OkSurface *s, int cx, int cy, int r, OkColor c);
OkColor ok_color_mix(OkColor a, OkColor b, float t);

/* ------------------------------------------------------------------ */
/* Asset atlas (.okui)                                                 */
/* ------------------------------------------------------------------ */
OkAssetPack *ok_asset_pack_load(const char *path);
void ok_asset_pack_free(OkAssetPack *pack);
void ok_asset_draw_9slice(OkSurface *s, OkAssetPack *pack, const char *name,
                          int dx, int dy, int dw, int dh, OkColor tint);

/* ------------------------------------------------------------------ */
/* Fonts (FreeType)                                                    */
/* ------------------------------------------------------------------ */
OkFont *ok_font_load(const char *path, int face_index, int px_size);
void ok_font_free(OkFont *font);
int ok_font_px(OkFont *font);
int ok_font_text_width(OkFont *font, const char *utf8);
void ok_font_draw_text(OkSurface *s, OkFont *font, int x, int baseline_y,
                       const char *utf8, OkColor color);

/* ------------------------------------------------------------------ */
/* Theme tokens (ok-de classic blue)                                   */
/* ------------------------------------------------------------------ */
struct OkTheme {
    const char *name;       /* token id, e.g. "redflag-classic" */
    const char *label;      /* display name */
    uint32_t wall[4];       /* desktop wallpaper gradient stops */

    OkColor rf_deep, rf_mid, rf_light, rf_highlight;
    OkColor panel_bg, panel_bg2, panel_border, panel_text;
    OkColor window_bg, window_border;
    OkColor title_from, title_mid, title_to, title_bottom, title_text;
    OkColor accent, accent_dark;
    OkColor input_bg, entry_border, text_muted, header_text;
    OkColor selection_bg, hover_bg;
    OkColor btn_top, btn_bottom, btn_hover_top, btn_hover_bottom, btn_pressed;
    OkColor btn_border, btn_hover_border, btn_text, btn_disabled_bg, btn_disabled_text;
    OkColor status_bg, status_border;
};

int ok_theme_count(void);
const OkTheme *ok_theme_at(int index);
const OkTheme *ok_theme_by_name(const char *name);
const OkTheme *ok_theme_default(void);

/* ------------------------------------------------------------------ */
/* Widgets / UI context                                                */
/* ------------------------------------------------------------------ */
typedef enum OkWidgetType {
    OK_WIDGET_PANEL,
    OK_WIDGET_LABEL,
    OK_WIDGET_BUTTON,
    OK_WIDGET_ENTRY,
    OK_WIDGET_CHECKBOX,
    OK_WIDGET_RADIO,
    OK_WIDGET_SWITCH,
    OK_WIDGET_PROGRESS,
    OK_WIDGET_SLIDER,
    OK_WIDGET_SEPARATOR,
    OK_WIDGET_FRAME,
    OK_WIDGET_NOTEBOOK,
    OK_WIDGET_LIST,
    OK_WIDGET_COMBO
} OkWidgetType;

typedef enum OkAlign {
    OK_ALIGN_LEFT = 0,
    OK_ALIGN_CENTER = 1,
    OK_ALIGN_RIGHT = 2
} OkAlign;

/* Normalized key codes delivered to custom widgets through OkWidget.on_key. */
typedef enum OkKey {
    OK_KEY_NONE = 0,
    OK_KEY_CHAR,
    OK_KEY_BACKSPACE,
    OK_KEY_DELETE,
    OK_KEY_RETURN,
    OK_KEY_LEFT,
    OK_KEY_RIGHT,
    OK_KEY_UP,
    OK_KEY_DOWN,
    OK_KEY_HOME,
    OK_KEY_END
} OkKey;

struct OkWidget {
    OkWidgetType type;
    int id;
    OkRect rect;
    int visible;
    int enabled;
    int focusable;
    int focused;
    int hovered;
    int pressed;
    int interactive;

    char text[256];
    size_t text_len;
    OkColor text_color;
    int text_align;
    int checked;
    int group;
    double value;
    double min_value;
    double max_value;
    double step;

    /* Notebook tabs / list rows / combo options (UTF-8, NUL-terminated). */
    char options[16][64];
    int option_count;
    int active;        /* notebook current tab / combo active option */
    int selected;      /* list selected row / combo selected option (-1 = none) */
    int scroll;        /* list first visible row */
    int hover_index;   /* list row under pointer / combo popup hover row */
    int vertical;      /* separator orientation / progress-bar style flag */

    void (*on_click)(OkWidget *w);
    void (*on_toggle)(OkWidget *w);
    void (*on_changed)(OkWidget *w);
    void (*on_value_changed)(OkWidget *w);
    void (*on_activate)(OkWidget *w);
    void (*on_select)(OkWidget *w);
    void (*on_key)(OkWidget *w, int key, uint32_t codepoint);
    void (*on_mouse_down)(OkWidget *w, int x, int y);
    void (*on_mouse_move)(OkWidget *w, int x, int y);
    void (*on_mouse_up)(OkWidget *w, int x, int y);
    void (*on_mouse_hover)(OkWidget *w, int x, int y);
    int (*on_wheel)(OkWidget *w, int x, int y, int delta);
    void (*draw)(OkWidget *w, OkUiContext *ctx, OkSurface *s);
    void *user_data;

    OkUiContext *ctx;
    OkWidget *next;
};

struct OkUiContext {
    OkSurface surface;
    OkAssetPack *assets;
    OkFont *font;
    const OkTheme *theme;
    OkWidget *widgets;
    OkWidget *hover;
    OkWidget *pressed_widget;
    OkWidget *capture;
    OkWidget *focused;
    OkWidget *popup;      /* open combo/list popup, drawn above all widgets */
    int width, height;
    int running;
    void (*on_resize)(OkUiContext *ctx);
    void (*on_render)(OkUiContext *ctx);
    int (*on_close_request)(OkUiContext *ctx); /* return non-zero to block close */
};

void ok_ui_init(OkUiContext *ctx, OkAssetPack *assets, OkFont *font);
void ok_ui_init_theme(OkUiContext *ctx, OkFont *font, const OkTheme *theme);
void ok_ui_set_theme(OkUiContext *ctx, const OkTheme *theme);

OkWidget *ok_ui_add_widget(OkUiContext *ctx, OkWidgetType type, OkRect rect);
void ok_ui_set_text(OkWidget *w, const char *utf8);
void ok_ui_set_value(OkWidget *w, double value);
void ok_ui_set_checked(OkWidget *w, int checked);
void ok_ui_set_options(OkWidget *w, const char *const *options, int count);
void ok_ui_set_active(OkWidget *w, int index);
void ok_ui_set_selected(OkWidget *w, int index);
void ok_ui_close_popup(OkUiContext *ctx);
int ok_ui_popup_open(OkUiContext *ctx);

void ok_ui_render(OkUiContext *ctx);
void ok_ui_pointer_motion(OkUiContext *ctx, int x, int y);
void ok_ui_pointer_down(OkUiContext *ctx, int x, int y);
void ok_ui_pointer_up(OkUiContext *ctx, int x, int y);
void ok_ui_key_char(OkUiContext *ctx, uint32_t codepoint);
void ok_ui_key_backspace(OkUiContext *ctx);
void ok_ui_key_tab(OkUiContext *ctx, int shift);
void ok_ui_key_activate(OkUiContext *ctx);
int ok_ui_wheel(OkUiContext *ctx, int x, int y, int delta);
void ok_ui_resize(OkUiContext *ctx, int w, int h);

/* ------------------------------------------------------------------ */
/* Layout helpers                                                      */
/* ------------------------------------------------------------------ */
/* Fixed widget sizes are preserved; widgets with size 0 along the main
 * axis share the remaining space equally. */
void ok_layout_vbox(OkRect area, int padding, int gap, OkWidget **widgets, int count);
void ok_layout_hbox(OkRect area, int padding, int gap, OkWidget **widgets, int count);

/* ------------------------------------------------------------------ */
/* X11 window / event loop                                             */
/* ------------------------------------------------------------------ */
OkWindow *ok_window_open(OkUiContext *ctx, int w, int h, const char *title);
OkWindow *ok_window_open_ex(OkUiContext *ctx, int w, int h, const char *title,
                            int borderless);
void ok_window_run(OkWindow *win);
void ok_window_destroy(OkWindow *win);
void ok_window_present(OkWindow *win);
void ok_window_move(OkWindow *win, int x, int y);
void ok_window_get_root_xy(OkWindow *win, int *x, int *y);
/* Process at most one pending event; wait up to timeout_ms (0 = poll, -1 = block).
 * Returns 1 if an event was handled, 0 on timeout/no pending event, -1 on error. */
int ok_window_step(OkWindow *win, int timeout_ms);
void ok_window_hide(OkWindow *win);
void ok_window_show(OkWindow *win);
int ok_window_pending(OkWindow *win);

#ifdef __cplusplus
}
#endif
#endif

#include "okuikit_std.h"
