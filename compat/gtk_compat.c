/* gtk_compat.c — GTK3 source-level compatibility layer on top of okuikit */
#include "gtk_internal.h"
#include <math.h>
#include <unistd.h>
#include <limits.h>

/* core internal drawing helper (defined in src/font.c) */
extern void ok__font_draw_clipped(OkSurface *s, OkFont *f, int x, int baseline,
                                  const char *utf8, OkColor color,
                                  int cx, int cy, int cw, int ch);

/* ------------------------------------------------------------------ */
/* Global state                                                        */
/* ------------------------------------------------------------------ */
static OkFont *g_okgtk_font = NULL;
static int g_init_done = 0;
static int g_quit_flag = 0;
static int g_dirty = 1;
static int g_app_hold = 0;
static GtkApplication *g_current_app = NULL;

static GtkWidget **g_tops = NULL;
static int g_n_tops = 0, g_cap_tops = 0;

static GSList *g_radio_groups[64];
static int g_radio_next_id = 100;

static int gtk_on_close_request(OkUiContext *ctx);

static void set_string(char **dst, const char *src) {
    if (*dst == src) return;
    g_free(*dst);
    *dst = src ? g_strdup(src) : NULL;
}

static int text_width(const char *s) {
    OkFont *f = okgtk_font();
    if (!f || !s || !*s) return 0;
    /* multi-line: max line width */
    int maxw = 0;
    const char *p = s;
    while (p) {
        const char *nl = strchr(p, '\n');
        char *line = nl ? g_strndup(p, (gsize)(nl - p)) : g_strdup(p);
        int w = ok_font_text_width(f, line);
        if (w > maxw) maxw = w;
        g_free(line);
        p = nl ? nl + 1 : NULL;
    }
    return maxw;
}

static int text_width_len(const char *s, size_t n) {
    char *tmp = g_strndup(s, n);
    int w = text_width(tmp);
    g_free(tmp);
    return w;
}

static int font_px(void) {
    OkFont *f = okgtk_font();
    return f ? ok_font_px(f) : 13;
}

static char *strip_markup(const char *s) {
    if (!s) return g_strdup("");
    GString *out = g_string_new("");
    int in_tag = 0;
    for (const char *p = s; *p; p++) {
        if (*p == '<') { in_tag = 1; continue; }
        if (*p == '>') { in_tag = 0; continue; }
        if (!in_tag) g_string_append_c(out, *p);
    }
    char *ret = out->str;
    out->str = NULL;
    g_string_free(out, FALSE);
    return ret;
}

static char *strip_mnemonic(const char *s) {
    if (!s) return g_strdup("");
    GString *out = g_string_new("");
    for (const char *p = s; *p; p++) {
        if (*p == '_') {
            if (p[1] == '_') { g_string_append_c(out, '_'); p++; }
            continue;
        }
        g_string_append_c(out, *p);
    }
    char *ret = out->str;
    out->str = NULL;
    g_string_free(out, FALSE);
    return ret;
}

static int is_toplevel(GtkWidget *w) {
    return w && (w->kind == OKGTK_KIND_WINDOW || w->kind == OKGTK_KIND_DIALOG);
}

static int is_container_only(OkGtkKind k) {
    switch (k) {
        case OKGTK_KIND_WINDOW:
        case OKGTK_KIND_DIALOG:
        case OKGTK_KIND_BOX:
        case OKGTK_KIND_GRID:
        case OKGTK_KIND_FIXED:
        case OKGTK_KIND_OVERLAY:
        case OKGTK_KIND_SCROLLED_WINDOW:
        case OKGTK_KIND_REVEALER:
        case OKGTK_KIND_STACK:
        case OKGTK_KIND_STACK_SWITCHER:
        case OKGTK_KIND_SPIN_BUTTON:
        case OKGTK_KIND_APPLICATION:
            return 1;
        default:
            return 0;
    }
}

static void register_top(GtkWidget *w) {
    if (g_n_tops == g_cap_tops) {
        g_cap_tops = g_cap_tops ? g_cap_tops * 2 : 8;
        g_tops = g_realloc(g_tops, sizeof(GtkWidget *) * (size_t)g_cap_tops);
    }
    g_tops[g_n_tops++] = w;
}

static void forget_top(GtkWidget *w) {
    for (int i = 0; i < g_n_tops; i++) {
        if (g_tops[i] == w) {
            g_tops[i] = g_tops[--g_n_tops];
            return;
        }
    }
}

static GtkWidget *find_top_by_ctx(OkUiContext *ctx) {
    for (int i = 0; i < g_n_tops; i++) {
        if (g_tops[i]->uictx == ctx) return g_tops[i];
    }
    return NULL;
}

static int count_shown_tops(void) {
    int n = 0;
    for (int i = 0; i < g_n_tops; i++)
        if (g_tops[i]->shown && g_tops[i]->okwin && !g_tops[i]->closed) n++;
    return n;
}

static GtkWidget *first_shown_top(void) {
    for (int i = 0; i < g_n_tops; i++)
        if (g_tops[i]->shown && g_tops[i]->okwin && !g_tops[i]->closed) return g_tops[i];
    return NULL;
}

GtkWidget *okgtk_window_of(GtkWidget *w) {
    if (!w) return NULL;
    while (w->parent) w = w->parent;
    return w;
}

/* ------------------------------------------------------------------ */
/* Font / init                                                         */
/* ------------------------------------------------------------------ */
void okgtk_ensure_init(void) {
    if (g_init_done) return;
    g_init_done = 1;
    static const char *candidates[] = {
        "/usr/share/fonts/opentype/noto/NotoSansCJK-Regular.ttc",
        "/usr/share/fonts/noto-cjk/NotoSansCJK-Regular.ttc",
        "/usr/share/fonts/truetype/dejavu/DejaVuSans.ttf",
        "/usr/share/fonts/truetype/liberation/LiberationSans-Regular.ttf",
        NULL
    };
    for (int i = 0; candidates[i] && !g_okgtk_font; i++)
        g_okgtk_font = ok_font_load(candidates[i], 2, 13);
    for (int i = 0; candidates[i] && !g_okgtk_font; i++)
        g_okgtk_font = ok_font_load(candidates[i], 0, 13);
    if (!g_okgtk_font) {
        /* let core fall back to built-in bitmap-ish rendering if no font found */
        g_warning("no usable font found for okuikit-gtk");
    }
}
OkFont *okgtk_font(void) {
    if (!g_init_done) okgtk_ensure_init();
    return g_okgtk_font;
}

/* ------------------------------------------------------------------ */
/* Signals                                                             */
/* ------------------------------------------------------------------ */
typedef void (*VoidFunc)(GObject *, gpointer);
typedef gboolean (*BoolFunc)(GObject *, gboolean, gpointer);

void okgtk_emit_void(GObject *obj, const char *name) {
    if (!obj || !name) return;
    int n = 0;
    OkGtkHandler *hs = okgo_handlers_begin(obj, &n);
    for (int i = 0; i < n; i++) {
        OkGtkHandler *h = &hs[i];
        if (strcmp(h->name, name) != 0) continue;
        if (h->swapped) ((void (*)(gpointer))h->cb)(h->data);
        else ((VoidFunc)h->cb)(obj, h->data);
    }
}

void okgtk_emit_notify(GObject *obj, const char *prop) {
    if (!obj) return;
    char full[160];
    if (prop) snprintf(full, sizeof(full), "notify::%s", prop);
    else full[0] = 0;
    int n = 0;
    OkGtkHandler *hs = okgo_handlers_begin(obj, &n);
    for (int i = 0; i < n; i++) {
        OkGtkHandler *h = &hs[i];
        int match = (prop && strcmp(h->name, full) == 0) || strcmp(h->name, "notify") == 0;
        if (!match) continue;
        if (h->swapped) ((void (*)(gpointer, GObject *, GParamSpec *))h->cb)(h->data, obj, NULL);
        else ((void (*)(GObject *, GParamSpec *, gpointer))h->cb)(obj, NULL, h->data);
    }
}

gboolean okgtk_emit_bool(GObject *obj, const char *name, gboolean value) {
    if (!obj || !name) return FALSE;
    gboolean ret = FALSE;
    int n = 0;
    OkGtkHandler *hs = okgo_handlers_begin(obj, &n);
    for (int i = 0; i < n; i++) {
        OkGtkHandler *h = &hs[i];
        if (strcmp(h->name, name) != 0) continue;
        gboolean r;
        if (h->swapped) r = ((gboolean (*)(gpointer, GObject *, gboolean))h->cb)(h->data, obj, value);
        else r = ((BoolFunc)h->cb)(obj, value, h->data);
        if (r) ret = TRUE;
    }
    return ret;
}

void okgtk_emit_response(GtkWidget *dlg, int response) {
    if (!dlg) return;
    int n = 0;
    OkGtkHandler *hs = okgo_handlers_begin((GObject *)dlg, &n);
    for (int i = 0; i < n; i++) {
        OkGtkHandler *h = &hs[i];
        if (strcmp(h->name, "response") != 0) continue;
        if (h->swapped) ((void (*)(gpointer, GObject *, gint))h->cb)(h->data, (GObject *)dlg, response);
        else ((void (*)(GObject *, gint, gpointer))h->cb)((GObject *)dlg, response, h->data);
    }
}

void okgtk_emit_switch_page(GtkWidget *nb, GtkWidget *page, guint page_num) {
    if (!nb) return;
    int n = 0;
    OkGtkHandler *hs = okgo_handlers_begin((GObject *)nb, &n);
    for (int i = 0; i < n; i++) {
        OkGtkHandler *h = &hs[i];
        if (strcmp(h->name, "switch-page") != 0) continue;
        if (h->swapped)
            ((void (*)(gpointer, GObject *, GtkWidget *, guint))h->cb)(h->data, (GObject *)nb, page, page_num);
        else
            ((void (*)(GObject *, GtkWidget *, guint, gpointer))h->cb)((GObject *)nb, page, page_num, h->data);
    }
}

void okgtk_widget_emit_destroy(GtkWidget *w) {
    if (!w) return;
    int n = 0;
    OkGtkHandler *hs = okgo_handlers_begin((GObject *)w, &n);
    for (int i = 0; i < n; i++) {
        OkGtkHandler *h = &hs[i];
        if (strcmp(h->name, "destroy") != 0) continue;
        if (h->swapped) ((void (*)(gpointer))h->cb)(h->data);
        else ((void (*)(GObject *, gpointer))h->cb)((GObject *)w, h->data);
    }
}

/* returns TRUE if a delete-event handler blocked the close */
static gboolean dispatch_delete_event(GtkWidget *w) {
    int n = 0;
    OkGtkHandler *hs = okgo_handlers_begin((GObject *)w, &n);
    gboolean blocked = FALSE;
    for (int i = 0; i < n; i++) {
        OkGtkHandler *h = &hs[i];
        if (strcmp(h->name, "delete-event") != 0) continue;
        gboolean r;
        if (h->swapped) r = ((gboolean (*)(gpointer, GObject *, GdkEvent *))h->cb)(h->data, (GObject *)w, NULL);
        else r = ((gboolean (*)(GObject *, GdkEvent *, gpointer))h->cb)((GObject *)w, NULL, h->data);
        if (r) blocked = TRUE;
    }
    return blocked;
}

void okgtk_emit_by_name(GObject *obj, const char *name, va_list ap) {
    if (!obj || !name) return;
    if (strcmp(name, "clicked") == 0 || strcmp(name, "toggled") == 0 ||
        strcmp(name, "changed") == 0 || strcmp(name, "activate") == 0 ||
        strcmp(name, "value-changed") == 0 || strcmp(name, "destroy") == 0 ||
        strcmp(name, "close") == 0) {
        okgtk_emit_void(obj, name);
    } else if (strncmp(name, "notify::", 8) == 0) {
        okgtk_emit_notify(obj, name + 8);
    } else if (strcmp(name, "notify") == 0) {
        okgtk_emit_notify(obj, NULL);
    } else if (strcmp(name, "response") == 0) {
        int response = va_arg(ap, int);
        okgtk_emit_response((GtkWidget *)obj, response);
    } else if (strcmp(name, "switch-page") == 0) {
        GtkWidget *page = va_arg(ap, GtkWidget *);
        guint num = va_arg(ap, guint);
        okgtk_emit_switch_page((GtkWidget *)obj, page, num);
    } else if (strcmp(name, "state-set") == 0) {
        gboolean state = va_arg(ap, gboolean);
        okgtk_emit_bool(obj, "state-set", state);
    }
}

/* ------------------------------------------------------------------ */
/* Constructors / finalize                                             */
/* ------------------------------------------------------------------ */
static void hide_subtree_okws(GtkWidget *w) {
    if (!w) return;
    if (w->okw) w->okw->visible = 0;
    for (int i = 0; i < w->n_children; i++) hide_subtree_okws(w->children[i]);
    if (w->child) hide_subtree_okws(w->child);
    for (int i = 0; i < w->n_grid; i++) hide_subtree_okws(w->grid[i].child);
    for (int i = 0; i < w->n_pages; i++) hide_subtree_okws(w->pages[i].child);
    if (w->kind == OKGTK_KIND_DIALOG) {
        hide_subtree_okws(w->dialog_content);
        hide_subtree_okws(w->dialog_action);
    }
}

static void gw_finalize(GObject *obj) {
    GtkWidget *w = (GtkWidget *)obj;
    if (w->okwin) ok_window_hide(w->okwin);
    forget_top(w);
    set_string(&w->text, NULL);
    set_string(&w->subtitle, NULL);
    set_string(&w->icon_name, NULL);
    g_free(w->children);
    g_free(w->grid);
    for (int i = 0; i < w->n_pages; i++) {
        g_free(w->pages[i].title);
        g_free(w->pages[i].id);
    }
    for (int i = 0; i < w->n_options; i++) {
        g_free(w->options[i].id);
        g_free(w->options[i].text);
    }
    g_free(w);
}

static GtkWidget *gw_alloc(OkGtkKind kind) {
    GtkWidget *w = g_malloc0(sizeof(GtkWidget));
    okgo_object_init(&w->parent_instance, 0, gw_finalize);
    w->kind = kind;
    w->visible = 1;
    w->sensitive = 1;
    w->halign = GTK_ALIGN_FILL;
    w->valign = GTK_ALIGN_FILL;
    w->width_req = -1;
    w->height_req = -1;
    w->default_w = 400;
    w->default_h = 300;
    w->decorated = 1;
    w->resizable = 1;
    w->label_xalign = 0.0f;
    w->range_min = 0;
    w->range_max = 100;
    w->range_step = 1;
    w->range_value = 0;
    w->switch_state = -1;
    w->active = -1;
    w->pixel_size = 24;
    w->width_chars = 0;
    return w;
}

void okgtk_append_child(GtkWidget *parent, GtkWidget *child) {
    if (!parent || !child) return;
    if (parent->n_children == parent->cap_children) {
        parent->cap_children = parent->cap_children ? parent->cap_children * 2 : 4;
        parent->children = g_realloc(parent->children, sizeof(GtkWidget *) * (size_t)parent->cap_children);
    }
    parent->children[parent->n_children++] = child;
    child->parent = parent;
}

void okgtk_remove_child(GtkWidget *parent, GtkWidget *child) {
    if (!parent || !child) return;
    for (int i = 0; i < parent->n_children; i++) {
        if (parent->children[i] == child) {
            memmove(&parent->children[i], &parent->children[i + 1],
                    sizeof(GtkWidget *) * (size_t)(parent->n_children - i - 1));
            parent->n_children--;
            break;
        }
    }
    for (int i = 0; i < parent->n_grid; i++) {
        if (parent->grid[i].child == child) {
            memmove(&parent->grid[i], &parent->grid[i + 1],
                    sizeof(OkGtkGridChild) * (size_t)(parent->n_grid - i - 1));
            parent->n_grid--;
            break;
        }
    }
    if (child->parent == parent) child->parent = NULL;
}

/* ------------------------------------------------------------------ */
/* Drawing helpers for custom widgets                                  */
/* ------------------------------------------------------------------ */
static void draw_text_in(OkSurface *s, OkUiContext *ctx, OkRect r, const char *txt,
                         OkColor color, int align, int pad) {
    OkFont *f = ctx ? ctx->font : NULL;
    if (!f || !txt || !txt[0]) return;
    int tw = ok_font_text_width(f, txt);
    int fh = ok_font_px(f);
    int x = r.x + pad;
    if (align == OK_ALIGN_CENTER) x = r.x + (r.w - tw) / 2;
    else if (align == OK_ALIGN_RIGHT) x = r.x + r.w - pad - tw;
    int baseline = r.y + r.h / 2 + (fh * 2) / 5;
    ok__font_draw_clipped(s, f, x, baseline, txt, color,
                          r.x + 1, r.y + 1, r.w - 2, r.h - 2);
}

static void draw_toggle_custom(OkWidget *ow, OkUiContext *ctx, OkSurface *s) {
    const OkTheme *t = ctx->theme ? ctx->theme : ok_theme_default();
    GtkWidget *gw = ow->user_data;
    int active = gw ? gw->active_flag : ow->checked;
    OkRect r = ow->rect;
    OkColor top, bot, border, text;
    if (!ow->enabled) {
        top = bot = t->btn_disabled_bg; border = t->btn_border; text = t->btn_disabled_text;
    } else if (active) {
        top = bot = t->btn_pressed; border = t->btn_border; text = t->btn_text;
    } else if (ow->hovered) {
        top = t->btn_hover_top; bot = t->btn_hover_bottom; border = t->btn_hover_border; text = t->btn_text;
    } else {
        top = t->btn_top; bot = t->btn_bottom; border = t->btn_border; text = t->btn_text;
    }
    if (active) {
        ok_surface_fill_round(s, r.x, r.y, r.w, r.h, 2, top);
        ok_surface_hline(s, r.x + 1, r.y, r.w - 2, border);
        ok_surface_vline(s, r.x, r.y + 1, r.h - 2, border);
        ok_surface_hline(s, r.x + 1, r.y + r.h - 1, r.w - 2, OK_RGB(255, 255, 255));
        ok_surface_vline(s, r.x + r.w - 1, r.y + 1, r.h - 2, OK_RGB(255, 255, 255));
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
    draw_text_in(s, ctx, r, ow->text, text, OK_ALIGN_CENTER, 3);
}

static void draw_entry_custom(OkWidget *ow, OkUiContext *ctx, OkSurface *s) {
    const OkTheme *t = ctx->theme ? ctx->theme : ok_theme_default();
    GtkWidget *gw = ow->user_data;
    OkRect r = ow->rect;
    ok_surface_fill(s, r.x, r.y, r.w, r.h, t->input_bg);
    ok_surface_frame(s, r.x, r.y, r.w, r.h, ow->focused ? t->rf_mid : t->entry_border);
    OkFont *f = ctx->font;
    if (f) {
        int baseline = r.y + r.h / 2 + (ok_font_px(f) * 2) / 5;
        if (ow->text[0]) {
            ok__font_draw_clipped(s, f, r.x + 7, baseline, ow->text, t->panel_text,
                                  r.x + 3, r.y + 3, r.w - 6, r.h - 6);
        } else if (gw && gw->subtitle && gw->subtitle[0]) {
            ok__font_draw_clipped(s, f, r.x + 7, baseline, gw->subtitle, t->text_muted,
                                  r.x + 3, r.y + 3, r.w - 6, r.h - 6);
        }
        if (ow->focused) {
            int tw = ow->text[0] ? ok_font_text_width(f, ow->text) : 0;
            int xx = r.x + 7 + tw + 1;
            if (xx < r.x + r.w - 3)
                ok_surface_vline(s, xx, r.y + 6, r.h - 12, t->panel_text);
        }
    }
}

static void draw_image_custom(OkWidget *ow, OkUiContext *ctx, OkSurface *s) {
    const OkTheme *t = ctx->theme ? ctx->theme : ok_theme_default();
    GtkWidget *gw = ow->user_data;
    OkRect r = ow->rect;
    int side = r.w < r.h ? r.w : r.h;
    if (side < 8) side = 8;
    int ix = r.x + (r.w - side) / 2, iy = r.y + (r.h - side) / 2;
    OkColor bg = ok_color_mix(t->input_bg, t->rf_light, 0.25f);
    ok_surface_fill_round(s, ix, iy, side, side, 3, bg);
    ok_surface_frame(s, ix, iy, side, side, t->entry_border);
    /* small "image" glyph: mountain and sun */
    int bx = ix + 3, by = iy + 3, bw = side - 6, bh = side - 6;
    if (bw > 4 && bh > 4) {
        ok_surface_fill(s, bx + bw - 5, by + 2, 3, 3, t->rf_light);
        for (int k = 0; k < bw / 2; k++) {
            int hh = k + 1;
            if (hh > bh - 2) hh = bh - 2;
            ok_surface_vline(s, bx + bw / 3 + k, by + bh - 1 - hh, hh, t->rf_mid);
            ok_surface_vline(s, bx + bw / 3 - k, by + bh - 1 - hh, hh, t->rf_mid);
        }
        ok_surface_hline(s, bx, by + bh - 1, bw, t->panel_border);
    }
    (void)gw;
}

static void draw_expander_custom(OkWidget *ow, OkUiContext *ctx, OkSurface *s) {
    const OkTheme *t = ctx->theme ? ctx->theme : ok_theme_default();
    GtkWidget *gw = ow->user_data;
    OkRect r = ow->rect;
    if (r.w <= 0 || r.h <= 0) return;
    ok_surface_fill(s, r.x, r.y, r.w, r.h, t->window_bg);
    ok_surface_hline(s, r.x, r.y + r.h - 1, r.w, ok_color_mix(t->window_bg, t->panel_border, 0.55f));
    int cy = r.y + r.h / 2;
    int ax = r.x + 13;
    int expanded = gw ? gw->expanded : 0;
    if (expanded) {
        ok_surface_hline(s, ax - 1, cy - 1, 7, t->panel_text);
        ok_surface_hline(s, ax, cy, 5, t->panel_text);
        ok_surface_hline(s, ax + 1, cy + 1, 3, t->panel_text);
        ok_surface_hline(s, ax + 2, cy + 2, 1, t->panel_text);
    } else {
        ok_surface_vline(s, ax + 2, cy - 3, 7, t->panel_text);
        ok_surface_vline(s, ax + 3, cy - 2, 5, t->panel_text);
        ok_surface_vline(s, ax + 4, cy - 1, 3, t->panel_text);
        ok_surface_vline(s, ax + 5, cy, 1, t->panel_text);
    }
    OkRect tr = { r.x + 26, r.y, r.w - 30, r.h };
    draw_text_in(s, ctx, tr, ow->text, t->panel_text, OK_ALIGN_LEFT, 0);
}

static void draw_headerbar_custom(OkWidget *ow, OkUiContext *ctx, OkSurface *s) {
    const OkTheme *t = ctx->theme ? ctx->theme : ok_theme_default();
    GtkWidget *gw = ow->user_data;
    OkRect r = ow->rect;
    if (r.w <= 0 || r.h <= 0) return;
    ok_surface_fill(s, r.x, r.y, r.w, r.h, t->window_bg);
    ok_surface_hline(s, r.x, r.y + r.h - 1, r.w, t->panel_border);
    const char *title = (gw && gw->text) ? gw->text : "";
    const char *subtitle = (gw && gw->subtitle) ? gw->subtitle : "";
    OkFont *f = ctx->font;
    if (!f) return;
    int fh = ok_font_px(f);
    int cx = r.x + r.w / 2;
    if (title[0]) {
        int tw = ok_font_text_width(f, title);
        int ty = subtitle[0] ? r.y + 9 : r.y + (r.h - fh) / 2 + fh;
        ok__font_draw_clipped(s, f, cx - tw / 2, ty, title, t->panel_text,
                              r.x + 2, r.y + 1, r.w - 4, r.h - 2);
    }
    if (subtitle[0]) {
        int sw = ok_font_text_width(f, subtitle);
        ok__font_draw_clipped(s, f, cx - sw / 2, r.y + 9 + fh + 5, subtitle, t->text_muted,
                              r.x + 2, r.y + 1, r.w - 4, r.h - 2);
    }
}

static void on_expander_click_cb(OkWidget *ow) {
    GtkWidget *gw = ow->user_data;
    if (!gw) return;
    gw->expanded = !gw->expanded;
    okgtk_request_redraw(gw);
    okgtk_emit_void((GObject *)gw, "activate");
    okgtk_emit_notify((GObject *)gw, "expanded");
}

static void spin_format_value(GtkWidget *spin, char *buf, size_t bufsz) {
    int digits = spin->digits;
    if (digits < 0) digits = 0;
    if (digits > 6) digits = 6;
    g_snprintf(buf, bufsz, "%.*f", digits, spin->range_value);
}

static void spin_sync_text(GtkWidget *spin) {
    if (!spin || spin->kind != OKGTK_KIND_SPIN_BUTTON || spin->n_children < 1) return;
    GtkWidget *entry = spin->children[0];
    if (!entry) return;
    char buf[64];
    spin_format_value(spin, buf, sizeof(buf));
    gtk_entry_set_text(GTK_ENTRY(entry), buf);
}

static void spin_normalize(GtkWidget *spin) {
    if (!spin) return;
    double v = spin->range_value;
    if (v < spin->range_min) v = spin->range_min;
    if (v > spin->range_max) v = spin->range_max;
    double step = spin->range_step;
    if (step > 0) {
        double k = floor((v - spin->range_min) / step + 0.5);
        v = spin->range_min + k * step;
        if (v > spin->range_max) v = spin->range_max;
    }
    spin->range_value = v;
}

static void on_spin_step(GtkWidget *spin, double delta) {
    if (!spin || spin->kind != OKGTK_KIND_SPIN_BUTTON) return;
    double old = spin->range_value;
    spin->range_value += delta;
    spin_normalize(spin);
    if (spin->range_value != old) {
        spin_sync_text(spin);
        okgtk_emit_void((GObject *)spin, "value-changed");
        okgtk_request_redraw(spin);
    } else {
        spin_sync_text(spin);
    }
}

static void on_spin_up_clicked(GtkButton *btn, gpointer user_data) {
    (void)btn;
    GtkWidget *spin = user_data;
    on_spin_step(spin, spin->range_step);
}

static void on_spin_down_clicked(GtkButton *btn, gpointer user_data) {
    (void)btn;
    GtkWidget *spin = user_data;
    on_spin_step(spin, -spin->range_step);
}

static void on_spin_entry_activate(GtkEntry *entry, gpointer user_data) {
    GtkWidget *spin = user_data;
    if (!spin || spin->kind != OKGTK_KIND_SPIN_BUTTON) return;
    const char *txt = gtk_entry_get_text(entry);
    double old = spin->range_value;
    char *end = NULL;
    double v = txt && txt[0] ? g_ascii_strtod(txt, &end) : old;
    if (!txt || !txt[0] || (end && end == txt)) v = old;
    spin->range_value = v;
    spin_normalize(spin);
    spin_sync_text(spin);
    if (spin->range_value != old)
        okgtk_emit_void((GObject *)spin, "value-changed");
    okgtk_emit_void((GObject *)spin, "activate");
    okgtk_request_redraw(spin);
}

static void stack_switcher_rebuild(GtkWidget *sw, int force);

static void on_stack_switcher_btn_clicked(GtkButton *btn, gpointer user_data) {
    GtkWidget *sw = user_data;
    GtkWidget *stack = sw ? sw->target : NULL;
    if (!sw || !stack) return;
    int idx = -1;
    for (int i = 0; i < sw->n_children; i++) {
        if (sw->children[i] == (GtkWidget *)btn) { idx = i; break; }
    }
    if (idx < 0 || idx >= stack->n_pages) return;
    if (stack->nb_current != idx) {
        stack->nb_current = idx;
        okgtk_emit_notify((GObject *)stack, "visible-child");
        okgtk_emit_notify((GObject *)stack, "visible-child-name");
    }
    okgtk_request_redraw(sw);
}

static void stack_switcher_rebuild(GtkWidget *sw, int force) {
    if (!sw || sw->kind != OKGTK_KIND_STACK_SWITCHER) return;
    GtkWidget *stack = sw->target;
    if (!force && stack && stack->kind == OKGTK_KIND_STACK && sw->n_children == stack->n_pages)
        return;
    while (sw->n_children > 0) {
        GtkWidget *old = sw->children[sw->n_children - 1];
        okgtk_remove_child(sw, old);
        gtk_widget_destroy(old);
    }
    if (!stack || stack->kind != OKGTK_KIND_STACK) return;
    for (int i = 0; i < stack->n_pages; i++) {
        const char *title = stack->pages[i].title && stack->pages[i].title[0]
                                ? stack->pages[i].title
                                : (stack->pages[i].id ? stack->pages[i].id : "");
        GtkWidget *btn = gtk_toggle_button_new_with_label(title);
        okgtk_append_child(sw, btn);
        g_signal_connect(btn, "clicked", G_CALLBACK(on_stack_switcher_btn_clicked), sw);
    }
    GtkWidget *top = okgtk_window_of(sw);
    if (top && top->shown && top->uictx) {
        for (int i = 0; i < sw->n_children; i++) okgtk_realize_tree(sw->children[i], top->uictx);
    }
    okgtk_request_redraw(sw);
}

/* ------------------------------------------------------------------ */
/* Realization                                                         */
/* ------------------------------------------------------------------ */
static void on_clicked_cb(OkWidget *ow) {
    GtkWidget *gw = ow->user_data;
    if (!gw) return;
    okgtk_emit_void((GObject *)gw, "clicked");
}
static void on_toggle_btn_cb(OkWidget *ow) {
    GtkWidget *gw = ow->user_data;
    if (!gw) return;
    gw->active_flag = !gw->active_flag;
    if (ow->type == OK_WIDGET_CHECKBOX || ow->type == OK_WIDGET_RADIO)
        gw->active_flag = ow->checked ? 1 : 0;
    okgtk_emit_void((GObject *)gw, "toggled");
    okgtk_emit_notify((GObject *)gw, "active");
    okgtk_emit_void((GObject *)gw, "clicked");
}
static void on_radio_cb(OkWidget *ow) {
    GtkWidget *gw = ow->user_data;
    if (!gw) return;
    int grp = gw->radio_group;
    GSList *list = g_radio_groups[grp & 63];
    for (GSList *l = list; l; l = l->next) {
        GtkWidget *o = l->data;
        if (o == gw) {
            o->active_flag = 1;
            if (o->okw) ok_ui_set_checked(o->okw, 1);
        } else if (o->active_flag) {
            o->active_flag = 0;
            if (o->okw) ok_ui_set_checked(o->okw, 0);
        }
    }
    okgtk_emit_void((GObject *)gw, "toggled");
    okgtk_emit_notify((GObject *)gw, "active");
    okgtk_emit_void((GObject *)gw, "clicked");
}
static void on_entry_changed_cb(OkWidget *ow) {
    GtkWidget *gw = ow->user_data;
    if (!gw) return;
    set_string(&gw->text, ow->text);
    okgtk_emit_void((GObject *)gw, "changed");
    okgtk_emit_notify((GObject *)gw, "text");
}
static void on_entry_activate_cb(OkWidget *ow) {
    GtkWidget *gw = ow->user_data;
    if (!gw) return;
    set_string(&gw->text, ow->text);
    okgtk_emit_void((GObject *)gw, "activate");
}
static void on_switch_cb(OkWidget *ow) {
    GtkWidget *gw = ow->user_data;
    if (!gw) return;
    gboolean newstate = ow->checked ? TRUE : FALSE;
    if (okgtk_emit_bool((GObject *)gw, "state-set", newstate)) {
        /* handler blocked the change */
        ow->checked = gw->active_flag;
        return;
    }
    gw->active_flag = newstate ? 1 : 0;
    okgtk_emit_notify((GObject *)gw, "active");
}
static void on_slider_changed_cb(OkWidget *ow) {
    GtkWidget *gw = ow->user_data;
    if (!gw) return;
    gw->range_value = ow->value;
    okgtk_emit_void((GObject *)gw, "value-changed");
    okgtk_emit_notify((GObject *)gw, "value");
}
static void on_combo_select_cb(OkWidget *ow) {
    GtkWidget *gw = ow->user_data;
    if (!gw) return;
    gw->active = ow->active;
    okgtk_emit_void((GObject *)gw, "changed");
    okgtk_emit_notify((GObject *)gw, "active");
}
static void on_notebook_select_cb(OkWidget *ow) {
    GtkWidget *gw = ow->user_data;
    if (!gw) return;
    int idx = ow->active;
    if (idx < 0 || idx >= gw->n_pages) return;
    gw->nb_current = idx;
    GtkWidget *page = gw->pages[idx].child;
    okgtk_emit_switch_page(gw, page, (guint)idx);
    g_dirty = 1;
}

static OkWidgetType okw_type_for(OkGtkKind kind) {
    switch (kind) {
        case OKGTK_KIND_LABEL: return OK_WIDGET_LABEL;
        case OKGTK_KIND_BUTTON:
        case OKGTK_KIND_TOGGLE_BUTTON: return OK_WIDGET_BUTTON;
        case OKGTK_KIND_CHECK_BUTTON: return OK_WIDGET_CHECKBOX;
        case OKGTK_KIND_RADIO_BUTTON: return OK_WIDGET_RADIO;
        case OKGTK_KIND_ENTRY: return OK_WIDGET_ENTRY;
        case OKGTK_KIND_SWITCH: return OK_WIDGET_SWITCH;
        case OKGTK_KIND_PROGRESS_BAR: return OK_WIDGET_PROGRESS;
        case OKGTK_KIND_SCALE: return OK_WIDGET_SLIDER;
        case OKGTK_KIND_SEPARATOR: return OK_WIDGET_SEPARATOR;
        case OKGTK_KIND_FRAME: return OK_WIDGET_FRAME;
        case OKGTK_KIND_NOTEBOOK: return OK_WIDGET_NOTEBOOK;
        case OKGTK_KIND_COMBO_BOX_TEXT: return OK_WIDGET_COMBO;
        case OKGTK_KIND_IMAGE: return OK_WIDGET_PANEL;
        case OKGTK_KIND_EXPANDER: return OK_WIDGET_BUTTON;
        case OKGTK_KIND_HEADERBAR: return OK_WIDGET_PANEL;
        default: return OK_WIDGET_PANEL;
    }
}

static void realize_widget_self(GtkWidget *w, OkUiContext *ctx) {
    if (!w || w->closed) return;
    w->uictx = ctx;
    if (!w->okw && !is_container_only(w->kind)) {
        OkRect r = { 0, 0, 0, 0 };
        OkWidget *ow = ok_ui_add_widget(ctx, okw_type_for(w->kind), r);
        if (!ow) return;
        w->okw = ow;
        ow->user_data = w;
        switch (w->kind) {
            case OKGTK_KIND_LABEL:
                ok_ui_set_text(ow, w->text ? w->text : "");
                break;
            case OKGTK_KIND_BUTTON:
                ok_ui_set_text(ow, w->text ? w->text : "");
                ow->on_click = on_clicked_cb;
                break;
            case OKGTK_KIND_TOGGLE_BUTTON:
                ok_ui_set_text(ow, w->text ? w->text : "");
                ow->on_click = on_toggle_btn_cb;
                ow->draw = draw_toggle_custom;
                break;
            case OKGTK_KIND_CHECK_BUTTON:
                ok_ui_set_text(ow, w->text ? w->text : "");
                ow->on_toggle = on_toggle_btn_cb;
                ow->on_click = on_toggle_btn_cb; /* on_toggle already handles click via core; see note */
                ow->on_click = NULL;
                ow->checked = w->active_flag ? 1 : 0;
                break;
            case OKGTK_KIND_RADIO_BUTTON:
                ok_ui_set_text(ow, w->text ? w->text : "");
                ow->group = w->radio_group;
                ow->checked = w->active_flag ? 1 : 0;
                ow->on_toggle = on_radio_cb;
                break;
            case OKGTK_KIND_ENTRY:
                ok_ui_set_text(ow, w->text ? w->text : "");
                ow->on_changed = on_entry_changed_cb;
                ow->on_activate = on_entry_activate_cb;
                ow->draw = draw_entry_custom;
                break;
            case OKGTK_KIND_SWITCH:
                ow->checked = w->active_flag ? 1 : 0;
                ow->on_toggle = on_switch_cb;
                break;
            case OKGTK_KIND_PROGRESS_BAR:
                ow->min_value = 0;
                ow->max_value = 100;
                ow->value = w->fraction * 100.0;
                if (ow->value < 0) ow->value = 0;
                if (ow->value > 100) ow->value = 100;
                break;
            case OKGTK_KIND_SCALE:
                if (!w->range_inited) {
                    w->range_min = 0; w->range_max = 100; w->range_step = 1; w->range_value = 0;
                    w->range_inited = 1;
                }
                ow->min_value = w->range_min;
                ow->max_value = w->range_max;
                ow->step = w->range_step;
                ow->value = w->range_value;
                ow->on_value_changed = on_slider_changed_cb;
                break;
            case OKGTK_KIND_SEPARATOR:
                ow->vertical = (w->orientation == GTK_ORIENTATION_VERTICAL);
                break;
            case OKGTK_KIND_FRAME:
                ok_ui_set_text(ow, w->text ? w->text : "");
                break;
            case OKGTK_KIND_NOTEBOOK:
                ow->active = w->nb_current;
                ow->on_select = on_notebook_select_cb;
                break;
            case OKGTK_KIND_COMBO_BOX_TEXT: {
                const char *opts[16];
                for (int i = 0; i < w->n_options && i < 16; i++) opts[i] = w->options[i].text;
                ok_ui_set_options(ow, opts, w->n_options > 16 ? 16 : w->n_options);
                ok_ui_set_active(ow, w->active >= 0 ? w->active : 0);
                ow->on_select = on_combo_select_cb;
                ow->on_changed = on_combo_select_cb;
                break;
            }
            case OKGTK_KIND_IMAGE:
                ow->draw = draw_image_custom;
                break;
            case OKGTK_KIND_EXPANDER:
                ok_ui_set_text(ow, w->text ? w->text : "");
                ow->draw = draw_expander_custom;
                ow->on_click = on_expander_click_cb;
                break;
            case OKGTK_KIND_HEADERBAR:
                ow->draw = draw_headerbar_custom;
                break;
            default:
                break;
        }
    }
}

void okgtk_realize_tree(GtkWidget *w, OkUiContext *ctx) {
    if (!w || w->closed) return;
    w->uictx = ctx;
    realize_widget_self(w, ctx);
    switch (w->kind) {
        case OKGTK_KIND_WINDOW:
            if (w->titlebar) okgtk_realize_tree(w->titlebar, ctx);
            if (w->child) okgtk_realize_tree(w->child, ctx);
            break;
        case OKGTK_KIND_DIALOG:
            if (w->dialog_content) okgtk_realize_tree(w->dialog_content, ctx);
            if (w->dialog_action) okgtk_realize_tree(w->dialog_action, ctx);
            break;
        case OKGTK_KIND_GRID:
            for (int i = 0; i < w->n_grid; i++) okgtk_realize_tree(w->grid[i].child, ctx);
            break;
        case OKGTK_KIND_FRAME:
        case OKGTK_KIND_SCROLLED_WINDOW:
        case OKGTK_KIND_REVEALER:
        case OKGTK_KIND_EXPANDER:
            if (w->child) okgtk_realize_tree(w->child, ctx);
            break;
        case OKGTK_KIND_NOTEBOOK:
            for (int i = 0; i < w->n_pages; i++) okgtk_realize_tree(w->pages[i].child, ctx);
            break;
        case OKGTK_KIND_STACK:
            for (int i = 0; i < w->n_pages; i++) okgtk_realize_tree(w->pages[i].child, ctx);
            break;
        case OKGTK_KIND_STACK_SWITCHER:
            stack_switcher_rebuild(w, 0);
            for (int i = 0; i < w->n_children; i++) okgtk_realize_tree(w->children[i], ctx);
            break;
        case OKGTK_KIND_HEADERBAR:
        case OKGTK_KIND_SPIN_BUTTON:
        case OKGTK_KIND_BOX:
        case OKGTK_KIND_OVERLAY:
        case OKGTK_KIND_FIXED:
        default:
            for (int i = 0; i < w->n_children; i++) okgtk_realize_tree(w->children[i], ctx);
            break;
    }
}

/* ------------------------------------------------------------------ */
/* Measurement                                                         */
/* ------------------------------------------------------------------ */
static int child_visible_size_known(GtkWidget *c) { return c && c->visible && !c->closed; }

static void set_okw_rect(GtkWidget *w) {
    if (!w || !w->okw) return;
    int x = w->alloc_x + w->margin_start;
    int y = w->alloc_y + w->margin_top;
    int ww = w->alloc_w - w->margin_start - w->margin_end;
    int hh = w->alloc_h - w->margin_top - w->margin_bottom;
    if (ww < 0) ww = 0;
    if (hh < 0) hh = 0;
    w->okw->rect = (OkRect){ x, y, ww, hh };
}

static void measure_box(GtkWidget *w) {
    int horizontal = (w->orientation == GTK_ORIENTATION_HORIZONTAL);
    int nvis = 0;
    int sum_main = 0, max_cross = 0;
    for (int i = 0; i < w->n_children; i++) {
        GtkWidget *c = w->children[i];
        if (!child_visible_size_known(c)) continue;
        okgtk_measure(c);
        int mw = c->natural_w, mh = c->natural_h;
        if (horizontal) { sum_main += mw; if (mh > max_cross) max_cross = mh; }
        else { sum_main += mh; if (mw > max_cross) max_cross = mw; }
        nvis++;
    }
    if (nvis > 0) sum_main += w->spacing * (nvis - 1);
    if (horizontal) { w->natural_w = sum_main; w->natural_h = max_cross; }
    else { w->natural_w = max_cross; w->natural_h = sum_main; }
}

static void measure_grid(GtkWidget *w) {
    int ncols = 0, nrows = 0;
    for (int i = 0; i < w->n_grid; i++) {
        OkGtkGridChild *g = &w->grid[i];
        if (!child_visible_size_known(g->child)) continue;
        okgtk_measure(g->child);
        int c = g->left + (g->width > 0 ? g->width : 1);
        int r = g->top + (g->height > 0 ? g->height : 1);
        if (c > ncols) ncols = c;
        if (r > nrows) nrows = r;
    }
    if (ncols == 0 || nrows == 0) { w->natural_w = 0; w->natural_h = 0; return; }
    int *cw = g_malloc0(sizeof(int) * (size_t)ncols);
    int *rh = g_malloc0(sizeof(int) * (size_t)nrows);
    for (int i = 0; i < w->n_grid; i++) {
        OkGtkGridChild *g = &w->grid[i];
        if (!child_visible_size_known(g->child)) continue;
        int gw = g->width > 0 ? g->width : 1;
        int gh = g->height > 0 ? g->height : 1;
        if (gw == 1 && g->left < ncols && g->child->natural_w > cw[g->left]) cw[g->left] = g->child->natural_w;
        if (gh == 1 && g->top < nrows && g->child->natural_h > rh[g->top]) rh[g->top] = g->child->natural_h;
        if (gw > 1 || gh > 1) {
            int per_c = g->child->natural_w / gw;
            int per_r = g->child->natural_h / gh;
            for (int k = 0; k < gw && g->left + k < ncols; k++)
                if (per_c > cw[g->left + k]) cw[g->left + k] = per_c;
            for (int k = 0; k < gh && g->top + k < nrows; k++)
                if (per_r > rh[g->top + k]) rh[g->top + k] = per_r;
        }
    }
    int total_w = w->spacing * (ncols - 1), total_h = w->spacing * (nrows - 1);
    for (int i = 0; i < ncols; i++) total_w += cw[i];
    for (int i = 0; i < nrows; i++) total_h += rh[i];
    g_free(cw); g_free(rh);
    w->natural_w = total_w;
    w->natural_h = total_h;
}

void okgtk_measure(GtkWidget *w) {
    if (!w) return;
    int nw = 0, nh = 0;
    int fh = font_px();
    switch (w->kind) {
        case OKGTK_KIND_WINDOW:
            if (w->titlebar) okgtk_measure(w->titlebar);
            if (w->child) okgtk_measure(w->child);
            nw = w->default_w;
            nh = w->default_h;
            break;
        case OKGTK_KIND_DIALOG:
            if (w->dialog_content) okgtk_measure(w->dialog_content);
            if (w->dialog_action) okgtk_measure(w->dialog_action);
            nw = w->default_w;
            nh = w->default_h;
            break;
        case OKGTK_KIND_BOX:
            measure_box(w);
            nw = w->natural_w; nh = w->natural_h;
            break;
        case OKGTK_KIND_GRID:
            measure_grid(w);
            nw = w->natural_w; nh = w->natural_h;
            break;
        case OKGTK_KIND_FIXED: {
            int maxx = 0, maxy = 0;
            for (int i = 0; i < w->n_children; i++) {
                GtkWidget *c = w->children[i];
                if (!child_visible_size_known(c)) continue;
                okgtk_measure(c);
                int ex = c->fixed_x + c->natural_w;
                int ey = c->fixed_y + c->natural_h;
                if (ex > maxx) maxx = ex;
                if (ey > maxy) maxy = ey;
            }
            nw = maxx; nh = maxy;
            break;
        }
        case OKGTK_KIND_OVERLAY: {
            int maxw = 0, maxh = 0;
            for (int i = 0; i < w->n_children; i++) {
                GtkWidget *c = w->children[i];
                if (!child_visible_size_known(c)) continue;
                okgtk_measure(c);
                if (c->natural_w > maxw) maxw = c->natural_w;
                if (c->natural_h > maxh) maxh = c->natural_h;
            }
            nw = maxw; nh = maxh;
            break;
        }
        case OKGTK_KIND_SCROLLED_WINDOW: {
            if (w->child) {
                okgtk_measure(w->child);
                nw = w->child->natural_w; nh = w->child->natural_h;
            }
            if (nw < 120) nw = 120;
            if (nh < 60) nh = 60;
            w->hexpand = 1;
            w->vexpand = 1;
            break;
        }
        case OKGTK_KIND_FRAME: {
            int cw = 0, ch = 0;
            if (w->child) { okgtk_measure(w->child); cw = w->child->natural_w; ch = w->child->natural_h; }
            int header = (w->text && w->text[0]) ? 24 : 4;
            nw = cw + 12;
            int lw = w->text ? text_width(w->text) + 16 : 0;
            if (lw > nw) nw = lw;
            if (nw < 80) nw = 80;
            nh = header + ch + 12;
            if (nh < 40) nh = 40;
            break;
        }
        case OKGTK_KIND_LABEL: {
            const char *txt = w->text ? w->text : "";
            int lines = 1;
            int maxw = 0;
            const char *ls = txt;
            for (const char *p = txt; ; p++) {
                if (*p == '\n' || *p == '\0') {
                    int lw = text_width_len(ls, (size_t)(p - ls));
                    if (lw > maxw) maxw = lw;
                    if (*p == '\0') break;
                    lines++;
                    ls = p + 1;
                }
            }
            nw = maxw;
            nh = lines * (fh + 4) + 2;
            if (nh < 16) nh = 16;
            break;
        }
        case OKGTK_KIND_BUTTON:
        case OKGTK_KIND_TOGGLE_BUTTON: {
            int tw = text_width(w->text ? w->text : "");
            nw = (tw > 0 ? tw : 16) + 26;
            if (nw < 52) nw = 52;
            nh = 30;
            break;
        }
        case OKGTK_KIND_CHECK_BUTTON:
        case OKGTK_KIND_RADIO_BUTTON: {
            int tw = text_width(w->text ? w->text : "");
            nw = 20 + tw + 4;
            nh = 24;
            break;
        }
        case OKGTK_KIND_ENTRY: {
            nw = w->width_chars > 0 ? w->width_chars * 8 + 20 : 160;
            nh = 28;
            break;
        }
        case OKGTK_KIND_SWITCH:
            nw = 44; nh = 24;
            break;
        case OKGTK_KIND_PROGRESS_BAR:
            nw = 180; nh = 20;
            break;
        case OKGTK_KIND_SCALE:
            nw = 180; nh = 24;
            break;
        case OKGTK_KIND_SEPARATOR:
            if (w->orientation == GTK_ORIENTATION_VERTICAL) { nw = 4; nh = 1; w->vexpand = 1; }
            else { nw = 1; nh = 6; w->hexpand = 1; }
            break;
        case OKGTK_KIND_NOTEBOOK: {
            int tw = 0, cw = 0, ch = 0;
            for (int i = 0; i < w->n_pages; i++) {
                tw += text_width(w->pages[i].title) + 24;
                if (w->pages[i].child) {
                    okgtk_measure(w->pages[i].child);
                    if (w->pages[i].child->natural_w > cw) cw = w->pages[i].child->natural_w;
                    if (w->pages[i].child->natural_h > ch) ch = w->pages[i].child->natural_h;
                }
            }
            nw = cw + 8;
            if (tw + 8 > nw) nw = tw + 8;
            if (nw < 160) nw = 160;
            nh = 26 + ch + 8;
            if (nh < 80) nh = 80;
            break;
        }
        case OKGTK_KIND_COMBO_BOX_TEXT: {
            int mw = 0;
            for (int i = 0; i < w->n_options; i++) {
                int tw = text_width(w->options[i].text);
                if (tw > mw) mw = tw;
            }
            nw = mw + 40;
            if (nw < 140) nw = 140;
            nh = 28;
            break;
        }
        case OKGTK_KIND_IMAGE:
            nw = nh = w->pixel_size > 0 ? w->pixel_size : 24;
            break;
        case OKGTK_KIND_EXPANDER: {
            int cw = 0, ch = 0;
            if (w->child) { okgtk_measure(w->child); cw = w->child->natural_w; ch = w->child->natural_h; }
            int hw = text_width(w->text ? w->text : "") + 32;
            nw = hw > cw ? hw : cw;
            if (nw < 120) nw = 120;
            nh = 26 + (w->expanded && w->child ? ch : 0);
            break;
        }
        case OKGTK_KIND_REVEALER: {
            if (w->child) {
                okgtk_measure(w->child);
                if (w->reveal_child) { nw = w->child->natural_w; nh = w->child->natural_h; }
            }
            break;
        }
        case OKGTK_KIND_STACK: {
            int mw = 0, mh = 0;
            for (int i = 0; i < w->n_pages; i++) {
                GtkWidget *c = w->pages[i].child;
                if (!child_visible_size_known(c)) continue;
                okgtk_measure(c);
                if (c->natural_w > mw) mw = c->natural_w;
                if (c->natural_h > mh) mh = c->natural_h;
            }
            nw = mw; nh = mh;
            if (nw < 80) nw = 80;
            if (nh < 40) nh = 40;
            break;
        }
        case OKGTK_KIND_STACK_SWITCHER: {
            int total = 0, mh = 0;
            for (int i = 0; i < w->n_children; i++) {
                GtkWidget *c = w->children[i];
                if (!child_visible_size_known(c)) continue;
                okgtk_measure(c);
                total += c->natural_w;
                if (c->natural_h > mh) mh = c->natural_h;
            }
            if (w->n_children > 1) total += 4 * (w->n_children - 1);
            nw = total > 0 ? total : 80;
            nh = mh > 0 ? mh : 30;
            break;
        }
        case OKGTK_KIND_HEADERBAR: {
            int cw = 0, mh = 0;
            for (int i = 0; i < w->n_children; i++) {
                GtkWidget *c = w->children[i];
                if (!child_visible_size_known(c)) continue;
                okgtk_measure(c);
                cw += c->natural_w + 6;
                if (c->natural_h > mh) mh = c->natural_h;
            }
            int tw = text_width(w->text ? w->text : "");
            int sw = text_width(w->subtitle ? w->subtitle : "");
            if (sw > tw) tw = sw;
            nw = cw + tw + 48;
            if (nw < 180) nw = 180;
            nh = 48;
            if (mh + 12 > nh) nh = mh + 12;
            break;
        }
        case OKGTK_KIND_SPIN_BUTTON: {
            GtkWidget *entry = w->n_children > 0 ? w->children[0] : NULL;
            int ew = 160, eh = 28;
            if (entry) {
                okgtk_measure(entry);
                ew = entry->natural_w;
                eh = entry->natural_h;
            }
            nw = ew + 26;
            nh = eh > 30 ? eh : 30;
            break;
        }
        default:
            nw = 0; nh = 0;
            break;
    }
    if (w->kind == OKGTK_KIND_BOX || w->kind == OKGTK_KIND_GRID) {
        /* keep container naturals computed above */
    }
    if (w->width_req > 0) nw = w->width_req;
    if (w->height_req > 0) nh = w->height_req;
    if (w->kind != OKGTK_KIND_WINDOW && w->kind != OKGTK_KIND_DIALOG &&
        w->kind != OKGTK_KIND_BOX && w->kind != OKGTK_KIND_GRID &&
        w->kind != OKGTK_KIND_FIXED && w->kind != OKGTK_KIND_OVERLAY &&
        w->kind != OKGTK_KIND_SCROLLED_WINDOW && w->kind != OKGTK_KIND_FRAME &&
        w->kind != OKGTK_KIND_NOTEBOOK) {
        /* leaf widgets: margins are added below */
        nw = nw; nh = nh;
    }
    w->natural_w = nw + w->margin_start + w->margin_end;
    w->natural_h = nh + w->margin_top + w->margin_bottom;
}

/* ------------------------------------------------------------------ */
/* Layout                                                              */
/* ------------------------------------------------------------------ */
static int align_offset(GtkAlign a, int avail, int natural) {
    if (a == GTK_ALIGN_CENTER) return (avail - natural) / 2;
    if (a == GTK_ALIGN_END) return avail - natural;
    return 0;
}

static void layout_box(GtkWidget *w, int ix, int iy, int iw, int ih) {
    int horizontal = (w->orientation == GTK_ORIENTATION_HORIZONTAL);
    int n_children = w->n_children;
    GtkWidget **vis = g_malloc0(sizeof(GtkWidget *) * (size_t)(n_children > 0 ? n_children : 1));
    int *main_sz = g_malloc0(sizeof(int) * (size_t)(n_children > 0 ? n_children : 1));
    int n = 0;
    for (int i = 0; i < n_children; i++) {
        GtkWidget *c = w->children[i];
        if (!child_visible_size_known(c)) continue;
        vis[n++] = c;
    }
    if (n == 0) { g_free(vis); g_free(main_sz); return; }
    int spacing = w->spacing;
    int avail_main = horizontal ? iw : ih;
    int avail_cross = horizontal ? ih : iw;
    int total_nat = 0;
    for (int i = 0; i < n; i++) {
        total_nat += horizontal ? vis[i]->natural_w : vis[i]->natural_h;
    }
    int spacing_total = spacing * (n - 1);
    int extra = avail_main - total_nat - spacing_total;
    if (extra < 0) extra = 0;

    if (w->homogeneous) {
        int cell = (avail_main - spacing_total) / n;
        if (cell < 0) cell = 0;
        for (int i = 0; i < n; i++) main_sz[i] = cell;
    } else {
        int n_exp = 0;
        for (int i = 0; i < n; i++) {
            GtkWidget *c = vis[i];
            main_sz[i] = horizontal ? c->natural_w : c->natural_h;
            int exp = horizontal ? c->hexpand : c->vexpand;
            if (exp) n_exp++;
        }
        if (n_exp > 0 && extra > 0) {
            int each = extra / n_exp;
            int rem = extra % n_exp;
            for (int i = 0; i < n; i++) {
                GtkWidget *c = vis[i];
                int exp = horizontal ? c->hexpand : c->vexpand;
                if (exp) {
                    main_sz[i] += each;
                    if (rem > 0) { main_sz[i] += 1; rem--; }
                }
            }
        }
    }

    int cur = horizontal ? ix : iy;
    for (int i = 0; i < n; i++) {
        GtkWidget *c = vis[i];
        int msz = main_sz[i];
        int cnat = horizontal ? c->natural_h : c->natural_w;
        GtkAlign cross_align = horizontal ? c->valign : c->halign;
        int csz = cnat;
        if (cross_align == GTK_ALIGN_FILL) csz = avail_cross;
        else if (csz > avail_cross) csz = avail_cross;
        int coff = align_offset(cross_align, avail_cross, csz);
        if (horizontal) {
            int cy = iy + coff;
            okgtk_layout_tree(c, cur, cy, msz, csz);
        } else {
            int cx = ix + coff;
            okgtk_layout_tree(c, cx, cur, csz, msz);
        }
        cur += msz + spacing;
    }
    g_free(vis);
    g_free(main_sz);
}

static void layout_grid(GtkWidget *w, int ix, int iy, int iw, int ih) {
    int ncols = 0, nrows = 0;
    for (int i = 0; i < w->n_grid; i++) {
        OkGtkGridChild *g = &w->grid[i];
        if (!child_visible_size_known(g->child)) continue;
        int c = g->left + (g->width > 0 ? g->width : 1);
        int r = g->top + (g->height > 0 ? g->height : 1);
        if (c > ncols) ncols = c;
        if (r > nrows) nrows = r;
    }
    if (ncols == 0 || nrows == 0) return;
    int *cw = g_malloc0(sizeof(int) * (size_t)ncols);
    int *rh = g_malloc0(sizeof(int) * (size_t)nrows);
    int *colx = g_malloc0(sizeof(int) * (size_t)(ncols + 1));
    int *rowy = g_malloc0(sizeof(int) * (size_t)(nrows + 1));
    for (int i = 0; i < w->n_grid; i++) {
        OkGtkGridChild *g = &w->grid[i];
        if (!child_visible_size_known(g->child)) continue;
        int gw = g->width > 0 ? g->width : 1;
        int gh = g->height > 0 ? g->height : 1;
        if (gw == 1 && g->child->natural_w > cw[g->left]) cw[g->left] = g->child->natural_w;
        if (gh == 1 && g->child->natural_h > rh[g->top]) rh[g->top] = g->child->natural_h;
    }
    int total_w = w->spacing * (ncols - 1);
    for (int i = 0; i < ncols; i++) total_w += cw[i];
    if (iw > total_w) {
        int extra = iw - total_w;
        int each = extra / ncols, rem = extra % ncols;
        for (int i = 0; i < ncols; i++) { cw[i] += each; if (rem > 0) { cw[i]++; rem--; } }
    }
    int total_h = w->spacing * (nrows - 1);
    for (int i = 0; i < nrows; i++) total_h += rh[i];
    if (ih > total_h) {
        int extra = ih - total_h;
        int each = extra / nrows, rem = extra % nrows;
        for (int i = 0; i < nrows; i++) { rh[i] += each; if (rem > 0) { rh[i]++; rem--; } }
    }
    int x = ix;
    for (int c = 0; c < ncols; c++) { colx[c] = x; x += cw[c] + w->spacing; }
    colx[ncols] = x;
    int y = iy;
    for (int r = 0; r < nrows; r++) { rowy[r] = y; y += rh[r] + w->spacing; }
    rowy[nrows] = y;
    for (int i = 0; i < w->n_grid; i++) {
        OkGtkGridChild *g = &w->grid[i];
        if (!child_visible_size_known(g->child)) continue;
        int gw = g->width > 0 ? g->width : 1;
        int gh = g->height > 0 ? g->height : 1;
        int c0 = g->left, r0 = g->top;
        if (c0 < 0 || r0 < 0 || c0 >= ncols || r0 >= nrows) continue;
        int c1 = c0 + gw; if (c1 > ncols) c1 = ncols;
        int r1 = r0 + gh; if (r1 > nrows) r1 = nrows;
        int ax = colx[c0];
        int ay = rowy[r0];
        int aw = colx[c1] - cw[c1 - 1] - colx[c0] - w->spacing;
        /* recompute width/height from cell sums for clarity */
        aw = 0;
        for (int c = c0; c < c1; c++) aw += cw[c];
        aw += w->spacing * (c1 - c0 - 1);
        int ah = 0;
        for (int r = r0; r < r1; r++) ah += rh[r];
        ah += w->spacing * (r1 - r0 - 1);
        okgtk_layout_tree(g->child, ax, ay, aw, ah);
    }
    g_free(cw); g_free(rh); g_free(colx); g_free(rowy);
}

static void layout_frame(GtkWidget *w, int ix, int iy, int iw, int ih) {
    if (!w->child) return;
    int header = (w->text && w->text[0]) ? 24 : 4;
    int cx = ix + 6, cy = iy + header + 4;
    int cw = iw - 12, ch = ih - header - 8;
    if (cw < 0) cw = 0;
    if (ch < 0) ch = 0;
    okgtk_layout_tree(w->child, cx, cy, cw, ch);
}

static void layout_notebook(GtkWidget *w, int ix, int iy, int iw, int ih) {
    int cur = w->okw ? w->okw->active : w->nb_current;
    if (cur < 0 || cur >= w->n_pages) cur = 0;
    int bx = ix + 1, by = iy + 27, bw = iw - 2, bh = ih - 28;
    if (bw < 0) bw = 0;
    if (bh < 0) bh = 0;
    for (int i = 0; i < w->n_pages; i++) {
        GtkWidget *page = w->pages[i].child;
        if (!page) continue;
        if (i == cur) okgtk_layout_tree(page, bx, by, bw, bh);
        else okgtk_layout_tree(page, 0, 0, 0, 0);
    }
}

static void layout_dialog(GtkWidget *w, int ix, int iy, int iw, int ih) {
    int action_h = 30;
    if (w->dialog_action && w->dialog_action->natural_h > action_h)
        action_h = w->dialog_action->natural_h;
    int content_h = ih - action_h - 8;
    if (content_h < 0) content_h = 0;
    if (w->dialog_content) okgtk_layout_tree(w->dialog_content, ix, iy, iw, content_h);
    if (w->dialog_action) {
        int aw = w->dialog_action->natural_w;
        if (aw > iw) aw = iw;
        if (aw < 1) aw = 1;
        int ah = w->dialog_action->natural_h;
        if (ah > action_h) ah = action_h;
        okgtk_layout_tree(w->dialog_action, ix + iw - aw, iy + ih - ah, aw, ah);
    }
}

static void layout_expander(GtkWidget *w, int ix, int iy, int iw, int ih) {
    int hh = 26;
    if (hh > ih) hh = ih;
    if (w->okw) {
        w->okw->rect.x = ix;
        w->okw->rect.y = iy;
        w->okw->rect.w = iw;
        w->okw->rect.h = hh;
    }
    if (w->child) {
        if (w->expanded) okgtk_layout_tree(w->child, ix, iy + hh, iw, ih > hh ? ih - hh : 0);
        else okgtk_layout_tree(w->child, 0, 0, 0, 0);
    }
}

static void layout_stack(GtkWidget *w, int ix, int iy, int iw, int ih) {
    int cur = w->nb_current;
    if (cur < 0 || cur >= w->n_pages) cur = 0;
    for (int i = 0; i < w->n_pages; i++) {
        GtkWidget *c = w->pages[i].child;
        if (!c) continue;
        if (i == cur) okgtk_layout_tree(c, ix, iy, iw, ih);
        else okgtk_layout_tree(c, 0, 0, 0, 0);
    }
}

static void layout_stack_switcher(GtkWidget *w, int ix, int iy, int iw, int ih) {
    int n = 0;
    for (int i = 0; i < w->n_children; i++)
        if (child_visible_size_known(w->children[i])) n++;
    if (n <= 0) return;
    int k = 0;
    int x = ix;
    for (int i = 0; i < w->n_children; i++) {
        GtkWidget *c = w->children[i];
        if (!child_visible_size_known(c)) continue;
        int cw = (iw - k) / (n - k);
        if (k == n - 1) cw = ix + iw - x;
        if (cw < 0) cw = 0;
        okgtk_layout_tree(c, x, iy, cw, ih);
        x += cw;
        k++;
    }
}

static void layout_headerbar(GtkWidget *w, int ix, int iy, int iw, int ih) {
    int ch_h = 30;
    int y = iy + (ih - ch_h) / 2;
    if (y < iy) y = iy;
    int x = ix + 8;
    for (int i = 0; i < w->n_children; i++) {
        GtkWidget *c = w->children[i];
        if (!c || c->header_end || !child_visible_size_known(c)) continue;
        int cw = c->natural_w;
        if (x + cw > ix + iw - 8) cw = ix + iw - 8 - x;
        if (cw < 0) cw = 0;
        okgtk_layout_tree(c, x, y, cw, ch_h);
        x += cw + 6;
    }
    int right = ix + iw - 8;
    for (int i = 0; i < w->n_children; i++) {
        GtkWidget *c = w->children[i];
        if (!c || !c->header_end || !child_visible_size_known(c)) continue;
        int cw = c->natural_w;
        if (cw > right - (ix + 8)) cw = right - (ix + 8);
        if (cw < 0) cw = 0;
        int cx = right - cw;
        okgtk_layout_tree(c, cx, y, cw, ch_h);
        right = cx - 6;
    }
}

static void layout_spin_button(GtkWidget *w, int ix, int iy, int iw, int ih) {
    int bw = 24;
    if (bw > iw) bw = iw;
    int ew = iw - bw;
    if (w->n_children > 0 && w->children[0])
        okgtk_layout_tree(w->children[0], ix, iy, ew, ih);
    int uh = ih / 2;
    if (w->n_children > 1 && w->children[1])
        okgtk_layout_tree(w->children[1], ix + ew, iy, bw, uh);
    if (w->n_children > 2 && w->children[2])
        okgtk_layout_tree(w->children[2], ix + ew, iy + uh, bw, ih - uh);
}

void okgtk_layout_tree(GtkWidget *w, int x, int y, int width, int height) {
    if (!w) return;
    if (w->closed) { width = 0; height = 0; }
    w->alloc_x = x; w->alloc_y = y; w->alloc_w = width; w->alloc_h = height;
    set_okw_rect(w);
    int ix = x + w->margin_start, iy = y + w->margin_top;
    int iw = width - w->margin_start - w->margin_end;
    int ih = height - w->margin_top - w->margin_bottom;
    if (iw < 0) iw = 0;
    if (ih < 0) ih = 0;
    switch (w->kind) {
        case OKGTK_KIND_WINDOW: {
            int top = 0;
            if (w->titlebar) {
                okgtk_measure(w->titlebar);
                int th = w->titlebar->natural_h;
                if (th > ih) th = ih;
                if (th < 0) th = 0;
                okgtk_layout_tree(w->titlebar, ix, iy, iw, th);
                top = th;
            }
            if (w->child) okgtk_layout_tree(w->child, ix, iy + top, iw, ih - top);
            break;
        }
        case OKGTK_KIND_DIALOG:
            layout_dialog(w, ix, iy, iw, ih);
            break;
        case OKGTK_KIND_BOX:
            layout_box(w, ix, iy, iw, ih);
            break;
        case OKGTK_KIND_GRID:
            layout_grid(w, ix, iy, iw, ih);
            break;
        case OKGTK_KIND_FIXED:
            for (int i = 0; i < w->n_children; i++) {
                GtkWidget *c = w->children[i];
                if (!child_visible_size_known(c)) continue;
                okgtk_layout_tree(c, ix + c->fixed_x, iy + c->fixed_y, c->natural_w, c->natural_h);
            }
            break;
        case OKGTK_KIND_OVERLAY: {
            int k = 0;
            for (int i = 0; i < w->n_children; i++) {
                GtkWidget *c = w->children[i];
                if (!child_visible_size_known(c)) continue;
                if (k == 0) {
                    okgtk_layout_tree(c, ix, iy, iw, ih);
                } else {
                    int cw = c->natural_w, ch = c->natural_h;
                    if (c->halign == GTK_ALIGN_FILL) cw = iw;
                    if (c->valign == GTK_ALIGN_FILL) ch = ih;
                    int cx = ix + align_offset(c->halign, iw, cw);
                    int cy = iy + align_offset(c->valign, ih, ch);
                    okgtk_layout_tree(c, cx, cy, cw, ch);
                }
                k++;
            }
            break;
        }
        case OKGTK_KIND_SCROLLED_WINDOW:
            if (w->child) okgtk_layout_tree(w->child, ix, iy, iw, ih);
            break;
        case OKGTK_KIND_FRAME:
            layout_frame(w, ix, iy, iw, ih);
            break;
        case OKGTK_KIND_NOTEBOOK:
            layout_notebook(w, ix, iy, iw, ih);
            break;
        case OKGTK_KIND_EXPANDER:
            layout_expander(w, ix, iy, iw, ih);
            break;
        case OKGTK_KIND_REVEALER:
            if (w->child) {
                if (w->reveal_child) okgtk_layout_tree(w->child, ix, iy, iw, ih);
                else okgtk_layout_tree(w->child, 0, 0, 0, 0);
            }
            break;
        case OKGTK_KIND_STACK:
            layout_stack(w, ix, iy, iw, ih);
            break;
        case OKGTK_KIND_STACK_SWITCHER:
            layout_stack_switcher(w, ix, iy, iw, ih);
            break;
        case OKGTK_KIND_HEADERBAR:
            layout_headerbar(w, ix, iy, iw, ih);
            break;
        case OKGTK_KIND_SPIN_BUTTON:
            layout_spin_button(w, ix, iy, iw, ih);
            break;
        default:
            break;
    }
}

/* ------------------------------------------------------------------ */
/* Visibility / field sync                                             */
/* ------------------------------------------------------------------ */
static void sync_visibility_rec(GtkWidget *w, int parent_visible) {
    if (!w) return;
    int vis = w->visible && parent_visible && !w->closed;
    if (w->okw) w->okw->visible = vis;
    switch (w->kind) {
        case OKGTK_KIND_WINDOW:
            if (w->titlebar) sync_visibility_rec(w->titlebar, vis);
            if (w->child) sync_visibility_rec(w->child, vis);
            break;
        case OKGTK_KIND_DIALOG:
            if (w->dialog_content) sync_visibility_rec(w->dialog_content, vis);
            if (w->dialog_action) sync_visibility_rec(w->dialog_action, vis);
            break;
        case OKGTK_KIND_GRID:
            for (int i = 0; i < w->n_grid; i++) sync_visibility_rec(w->grid[i].child, vis);
            break;
        case OKGTK_KIND_FRAME:
        case OKGTK_KIND_SCROLLED_WINDOW:
            if (w->child) sync_visibility_rec(w->child, vis);
            break;
        case OKGTK_KIND_REVEALER:
            if (w->child) sync_visibility_rec(w->child, vis && w->reveal_child);
            break;
        case OKGTK_KIND_EXPANDER:
            if (w->child) sync_visibility_rec(w->child, vis && w->expanded);
            break;
        case OKGTK_KIND_STACK: {
            int cur = w->nb_current;
            if (cur < 0 || cur >= w->n_pages) cur = 0;
            for (int i = 0; i < w->n_pages; i++)
                sync_visibility_rec(w->pages[i].child, vis && (i == cur));
            break;
        }
        case OKGTK_KIND_NOTEBOOK: {
            int cur = w->okw ? w->okw->active : w->nb_current;
            if (cur < 0 || cur >= w->n_pages) cur = 0;
            for (int i = 0; i < w->n_pages; i++)
                sync_visibility_rec(w->pages[i].child, vis && (i == cur));
            break;
        }
        default:
            for (int i = 0; i < w->n_children; i++) sync_visibility_rec(w->children[i], vis);
            break;
    }
}

void okgtk_sync_visibility(GtkWidget *w) {
    sync_visibility_rec(w, 1);
}

static void sync_fields_rec(GtkWidget *w, int parent_sensitive) {
    if (!w) return;
    int sens = parent_sensitive && w->sensitive && !w->closed;
    if (w->okw) {
        OkWidget *ow = w->okw;
        ow->enabled = sens ? 1 : 0;
        switch (w->kind) {
            case OKGTK_KIND_LABEL: {
                const char *t = w->text ? w->text : "";
                if (strncmp(ow->text, t, sizeof(ow->text)) != 0) ok_ui_set_text(ow, t);
                ow->text_align = w->label_xalign >= 0.66f ? OK_ALIGN_RIGHT :
                                 (w->label_xalign >= 0.33f ? OK_ALIGN_CENTER : OK_ALIGN_LEFT);
                break;
            }
            case OKGTK_KIND_BUTTON:
            case OKGTK_KIND_TOGGLE_BUTTON: {
                const char *t = w->text ? w->text : "";
                if (strncmp(ow->text, t, sizeof(ow->text)) != 0) ok_ui_set_text(ow, t);
                break;
            }
            case OKGTK_KIND_CHECK_BUTTON:
            case OKGTK_KIND_RADIO_BUTTON: {
                const char *t = w->text ? w->text : "";
                if (strncmp(ow->text, t, sizeof(ow->text)) != 0) ok_ui_set_text(ow, t);
                if (w->kind == OKGTK_KIND_RADIO_BUTTON) ow->group = w->radio_group;
                int want = w->active_flag ? 1 : 0;
                if (ow->checked != want) ok_ui_set_checked(ow, want);
                break;
            }
            case OKGTK_KIND_ENTRY:
                /* entry text is owned by the core widget after realization */
                break;
            case OKGTK_KIND_SWITCH: {
                int want = w->active_flag ? 1 : 0;
                if (ow->checked != want) ow->checked = want;
                break;
            }
            case OKGTK_KIND_PROGRESS_BAR: {
                if (ow->value != w->fraction * 100.0) ok_ui_set_value(ow, w->fraction * 100.0);
                char buf[64];
                if (w->text && w->text[0]) snprintf(buf, sizeof(buf), "%s", w->text);
                else if (w->show_text) snprintf(buf, sizeof(buf), "%d%%", (int)(w->fraction * 100.0 + 0.5));
                else buf[0] = 0;
                if (strncmp(ow->text, buf, sizeof(ow->text)) != 0) ok_ui_set_text(ow, buf);
                break;
            }
            case OKGTK_KIND_SCALE: {
                if (ow->min_value != w->range_min) { ow->min_value = w->range_min; }
                if (ow->max_value != w->range_max) { ow->max_value = w->range_max; }
                ow->step = w->range_step;
                if (fabs(ow->value - w->range_value) > 1e-9) ok_ui_set_value(ow, w->range_value);
                break;
            }
            case OKGTK_KIND_SEPARATOR: {
                int vert = (w->orientation == GTK_ORIENTATION_VERTICAL);
                if (ow->vertical != vert) ow->vertical = vert;
                break;
            }
            case OKGTK_KIND_FRAME: {
                const char *t = w->text ? w->text : "";
                if (strncmp(ow->text, t, sizeof(ow->text)) != 0) ok_ui_set_text(ow, t);
                break;
            }
            case OKGTK_KIND_EXPANDER: {
                const char *t = w->text ? w->text : "";
                if (strncmp(ow->text, t, sizeof(ow->text)) != 0) ok_ui_set_text(ow, t);
                break;
            }
            case OKGTK_KIND_NOTEBOOK: {
                int changed = 0;
                if (ow->option_count != w->n_pages) changed = 1;
                else {
                    for (int i = 0; i < w->n_pages; i++) {
                        const char *tt = w->pages[i].title ? w->pages[i].title : "";
                        if (strcmp(ow->options[i], tt) != 0) { changed = 1; break; }
                    }
                }
                if (changed) {
                    const char *opts[16];
                    for (int i = 0; i < w->n_pages && i < 16; i++) opts[i] = w->pages[i].title ? w->pages[i].title : "";
                    ok_ui_set_options(ow, opts, w->n_pages > 16 ? 16 : w->n_pages);
                }
                if (ow->option_count > 0) {
                    if (w->nb_current < 0 || w->nb_current >= ow->option_count) w->nb_current = 0;
                    if (ow->active != w->nb_current) ok_ui_set_active(ow, w->nb_current);
                }
                break;
            }
            case OKGTK_KIND_COMBO_BOX_TEXT: {
                const char *opts[16];
                int n = w->n_options > 16 ? 16 : w->n_options;
                for (int i = 0; i < n; i++) opts[i] = w->options[i].text;
                int need_update = (ow->option_count != n);
                if (!need_update) {
                    for (int i = 0; i < n; i++)
                        if (strcmp(ow->options[i], opts[i]) != 0) { need_update = 1; break; }
                }
                if (need_update) ok_ui_set_options(ow, opts, n);
                int want = w->active;
                if (want < 0 && n > 0) want = 0;
                if (want >= n) want = n - 1;
                if (want >= 0 && ow->active != want) ok_ui_set_active(ow, want);
                break;
            }
            default:
                break;
        }
    }
    switch (w->kind) {
        case OKGTK_KIND_WINDOW:
            if (w->titlebar) sync_fields_rec(w->titlebar, sens);
            if (w->child) sync_fields_rec(w->child, sens);
            break;
        case OKGTK_KIND_DIALOG:
            if (w->dialog_content) sync_fields_rec(w->dialog_content, sens);
            if (w->dialog_action) sync_fields_rec(w->dialog_action, sens);
            break;
        case OKGTK_KIND_GRID:
            for (int i = 0; i < w->n_grid; i++) sync_fields_rec(w->grid[i].child, sens);
            break;
        case OKGTK_KIND_FRAME:
        case OKGTK_KIND_SCROLLED_WINDOW:
        case OKGTK_KIND_REVEALER:
        case OKGTK_KIND_EXPANDER:
            if (w->child) sync_fields_rec(w->child, sens);
            break;
        case OKGTK_KIND_NOTEBOOK:
        case OKGTK_KIND_STACK:
            for (int i = 0; i < w->n_pages; i++) sync_fields_rec(w->pages[i].child, sens);
            break;
        case OKGTK_KIND_STACK_SWITCHER: {
            GtkWidget *stack = w->target;
            stack_switcher_rebuild(w, 0);
            for (int i = 0; i < w->n_children; i++) {
                GtkWidget *c = w->children[i];
                int active = (stack && stack->kind == OKGTK_KIND_STACK && i == stack->nb_current);
                if (stack && stack->kind == OKGTK_KIND_STACK && (i < stack->n_pages))
                    c->active_flag = active;
                if (c->okw) c->okw->checked = active;
                sync_fields_rec(c, sens);
            }
            break;
        }
        default:
            for (int i = 0; i < w->n_children; i++) sync_fields_rec(w->children[i], sens);
            break;
    }
}

static void gtk_on_render(OkUiContext *ctx) {
    GtkWidget *win = find_top_by_ctx(ctx);
    if (win) okgtk_layout_and_sync(win);
}

void okgtk_layout_and_sync(GtkWidget *win) {
    if (!win || !win->uictx) return;
    OkUiContext *ctx = win->uictx;
    okgtk_measure(win);
    okgtk_layout_tree(win, 0, 0, ctx->width, ctx->height);
    okgtk_sync_visibility(win);
    sync_fields_rec(win, 1);
}

/* ------------------------------------------------------------------ */
/* Window show / hide / close                                          */
/* ------------------------------------------------------------------ */
static void render_window(GtkWidget *w) {
    if (!w || !w->shown || !w->okwin || !w->uictx || w->closed) return;
    ok_ui_render(w->uictx);
    ok_window_present(w->okwin);
}

static void render_all_shown(void) {
    for (int i = 0; i < g_n_tops; i++) {
        if (g_tops[i]->shown && g_tops[i]->okwin && !g_tops[i]->closed) render_window(g_tops[i]);
    }
}

static void gw_show_window(GtkWidget *w) {
    if (!w || w->closed) return;
    w->visible = 1;
    okgtk_ensure_init();
    if (!w->uictx) {
        w->uictx = g_malloc0(sizeof(OkUiContext));
        ok_ui_init_theme(w->uictx, okgtk_font(), ok_theme_default());
        w->uictx->on_render = gtk_on_render;
        w->uictx->on_close_request = gtk_on_close_request;
    }
    OkUiContext *ctx = w->uictx;
    if (!w->okwin) {
        okgtk_realize_tree(w, ctx);
        int ww = w->default_w > 0 ? w->default_w : 480;
        int wh = w->default_h > 0 ? w->default_h : 320;
        okgtk_measure(w);
        if (ww < 120) ww = 120;
        if (wh < 80) wh = 80;
        ctx->width = ww;
        ctx->height = wh;
        w->okwin = ok_window_open_ex(ctx, ww, wh, (w->text && w->text[0]) ? w->text : "okuikit", 0);
        if (!w->okwin) {
            g_warning("failed to open X11 window (DISPLAY missing?)");
            return;
        }
    } else {
        okgtk_realize_tree(w, ctx);
    }
    w->shown = 1;
    ok_window_show(w->okwin);
    ok_ui_render(ctx);
    ok_window_present(w->okwin);
    g_dirty = 0;
}

static void close_window_now(GtkWidget *w) {
    if (!w || w->closed) return;
    w->closed = 1;
    w->shown = 0;
    w->visible = 0;
    hide_subtree_okws(w);
    if (w->uictx) w->uictx->running = 0;
    if (w->okwin) ok_window_hide(w->okwin);
    okgtk_widget_emit_destroy(w);
    g_dirty = 1;
}

static int gtk_on_close_request(OkUiContext *ctx) {
    GtkWidget *w = find_top_by_ctx(ctx);
    if (!w) return 0;
    if (dispatch_delete_event(w)) return 1;
    close_window_now(w);
    return 0;
}

/* ------------------------------------------------------------------ */
/* GLib main loop                                                      */
/* ------------------------------------------------------------------ */
void gtk_init(int *argc, char ***argv) {
    (void)argc; (void)argv;
    okgtk_ensure_init();
}
gboolean gtk_init_check(int *argc, char ***argv) {
    (void)argc; (void)argv;
    okgtk_ensure_init();
    return TRUE;
}

gboolean gtk_events_pending(void) {
    if (g_dirty || okgtk_timers_pending()) return TRUE;
    for (int i = 0; i < g_n_tops; i++) {
        GtkWidget *w = g_tops[i];
        if (w->shown && w->okwin && ok_window_pending(w->okwin)) return TRUE;
    }
    return FALSE;
}

static void main_loop_once(gboolean blocking) {
    if (okgtk_timers_pending()) {
        okgtk_run_timers();
        g_dirty = 1;
    }
    if (g_dirty) {
        GtkWidget *todo = first_shown_top();
        /* Layout all windows first so shared operations settle before present */
        for (int i = 0; i < g_n_tops; i++) {
            GtkWidget *w = g_tops[i];
            if (w->shown && w->okwin && !w->closed) {
                okgtk_layout_and_sync(w);
            }
        }
        for (int i = 0; i < g_n_tops; i++) {
            GtkWidget *w = g_tops[i];
            if (w->shown && w->okwin && !w->closed) {
                ok_ui_render(w->uictx);
                ok_window_present(w->okwin);
            }
        }
        (void)todo;
        g_dirty = 0;
    }
    int n = count_shown_tops();
    if (n == 0) {
        if (blocking && okgtk_timers_pending()) return;
        if (blocking) usleep(5000);
        return;
    }
    int handled = 0;
    GtkWidget *first = first_shown_top();
    for (int i = 0; i < g_n_tops; i++) {
        GtkWidget *w = g_tops[i];
        if (!w->shown || !w->okwin || w->closed) continue;
        int timeout = 0;
        if (blocking && handled == 0 && w == first) {
            if (n == 1) {
                int wait = okgtk_next_timer_ms();
                timeout = wait < 0 ? -1 : wait;
            } else {
                int wait = okgtk_next_timer_ms();
                timeout = (wait < 0 || wait > 8) ? 8 : wait;
            }
        }
        int r = ok_window_step(w->okwin, timeout);
        if (r > 0) handled = 1;
    }
    if (okgtk_timers_pending()) {
        okgtk_run_timers();
        g_dirty = 1;
    }
}

gboolean gtk_main_iteration_do(gboolean blocking) {
    main_loop_once(blocking);
    return TRUE;
}
gboolean gtk_main_iteration(void) {
    main_loop_once(TRUE);
    return TRUE;
}

void gtk_main_quit(void) {
    g_quit_flag = 1;
}

void gtk_main(void) {
    g_quit_flag = 0;
    render_all_shown();
    g_dirty = 0;
    while (!g_quit_flag) {
        if (g_current_app && g_current_app->quit) break;
        int n = count_shown_tops();
        if (n == 0 && !okgtk_timers_pending() && g_app_hold <= 0) break;
        main_loop_once(TRUE);
    }
    g_quit_flag = 0;
}

/* ------------------------------------------------------------------ */
/* GtkApplication                                                      */
/* ------------------------------------------------------------------ */
static void app_finalize(GObject *obj) {
    GtkApplication *app = (GtkApplication *)obj;
    set_string(&app->app_id, NULL);
    g_free(app);
}

GtkApplication *gtk_application_new(const gchar *application_id, GApplicationFlags flags) {
    GtkApplication *app = g_malloc0(sizeof(GtkApplication));
    okgo_object_init(&app->parent_instance, GTK_TYPE_APPLICATION, app_finalize);
    app->app_id = application_id ? g_strdup(application_id) : NULL;
    app->flags = (guint)flags;
    return app;
}
gboolean g_application_set_application_id(GApplication *application, const gchar *application_id) {
    if (!application) return FALSE;
    GtkApplication *app = (GtkApplication *)application;
    set_string(&app->app_id, application_id);
    return TRUE;
}
void g_application_hold(GApplication *application) { (void)application; g_app_hold++; }
void g_application_release(GApplication *application) { (void)application; if (g_app_hold > 0) g_app_hold--; }
void g_application_quit(GApplication *application) {
    if (application) ((GtkApplication *)application)->quit = 1;
    g_quit_flag = 1;
}
int g_application_run(GApplication *application, int argc, char **argv) {
    (void)argc; (void)argv;
    okgtk_ensure_init();
    GtkApplication *app = (GtkApplication *)application;
    if (!app) { gtk_main(); return 0; }
    app->running = 1;
    app->quit = 0;
    g_current_app = app;
    g_quit_flag = 0;
    okgtk_emit_void((GObject *)app, "activate");
    if (count_shown_tops() == 0 && g_app_hold <= 0 && !okgtk_timers_pending()) {
        /* nothing to run */
    } else {
        gtk_main();
    }
    app->running = 0;
    g_current_app = NULL;
    return 0;
}

/* ------------------------------------------------------------------ */
/* Windows                                                             */
/* ------------------------------------------------------------------ */
GtkWidget *gtk_window_new(GtkWindowType type) {
    GtkWidget *w = gw_alloc(OKGTK_KIND_WINDOW);
    w->win_type = type;
    register_top(w);
    return w;
}
GtkWidget *gtk_application_window_new(GtkApplication *application) {
    GtkWidget *w = gtk_window_new(GTK_WINDOW_TOPLEVEL);
    w->app = application;
    return w;
}
void gtk_window_set_title(GtkWindow *window, const gchar *title) {
    GtkWidget *w = (GtkWidget *)window;
    if (!w) return;
    set_string(&w->text, title ? title : "");
    okgtk_request_redraw(w);
}
const gchar *gtk_window_get_title(GtkWindow *window) {
    GtkWidget *w = (GtkWidget *)window;
    return w && w->text ? w->text : "";
}
void gtk_window_set_default_size(GtkWindow *window, gint width, gint height) {
    GtkWidget *w = (GtkWidget *)window;
    if (!w) return;
    if (width > 0) w->default_w = width;
    if (height > 0) w->default_h = height;
}

void gtk_window_set_titlebar(GtkWindow *window, GtkWidget *titlebar) {
    GtkWidget *w = (GtkWidget *)window;
    if (!w) return;
    if (w->titlebar && w->titlebar != titlebar) {
        w->titlebar->parent = NULL;
        gtk_widget_destroy(w->titlebar);
    }
    w->titlebar = titlebar;
    if (titlebar) titlebar->parent = w;
    GtkWidget *top = okgtk_window_of(w);
    if (top && top->shown && top->uictx) {
        if (titlebar) okgtk_realize_tree(titlebar, top->uictx);
        okgtk_request_redraw(w);
    }
}

GtkWidget *gtk_window_get_titlebar(GtkWindow *window) {
    GtkWidget *w = (GtkWidget *)window;
    return w ? w->titlebar : NULL;
}
void gtk_window_set_position(GtkWindow *window, GtkWindowPosition position) { (void)window; (void)position; }
void gtk_window_set_resizable(GtkWindow *window, gboolean resizable) {
    GtkWidget *w = (GtkWidget *)window;
    if (w) w->resizable = resizable ? 1 : 0;
}
gboolean gtk_window_get_resizable(GtkWindow *window) {
    GtkWidget *w = (GtkWidget *)window;
    return w && w->resizable ? TRUE : FALSE;
}
void gtk_window_set_decorated(GtkWindow *window, gboolean setting) {
    GtkWidget *w = (GtkWidget *)window;
    if (w) w->decorated = setting ? 1 : 0;
}
void gtk_window_set_border_width(GtkWindow *window, guint border_width) {
    gtk_container_set_border_width((GtkContainer *)window, border_width);
}
void gtk_window_set_application(GtkWindow *window, GtkApplication *application) {
    GtkWidget *w = (GtkWidget *)window;
    if (w) w->app = application;
}
void gtk_window_present(GtkWindow *window) {
    GtkWidget *w = (GtkWidget *)window;
    if (!w) return;
    if (!w->shown) gw_show_window(w);
    else {
        if (w->okwin) ok_window_show(w->okwin);
        g_dirty = 1;
    }
}
void gtk_window_close(GtkWindow *window) {
    GtkWidget *w = (GtkWidget *)window;
    if (!w) return;
    if (dispatch_delete_event(w)) return;
    close_window_now(w);
}
void gtk_window_move(GtkWindow *window, gint x, gint y) { (void)window; (void)x; (void)y; }
void gtk_window_resize(GtkWindow *window, gint width, gint height) {
    gtk_window_set_default_size(window, width, height);
}
gboolean gtk_window_set_focus(GtkWindow *window, GtkWidget *focus) { (void)window; (void)focus; return FALSE; }
GtkWidget *gtk_window_get_focus(GtkWindow *window) { (void)window; return NULL; }
void gtk_window_set_default(GtkWindow *window, GtkWidget *default_widget) { (void)window; (void)default_widget; }
void gtk_window_add_accel_group(GtkWindow *window, GtkAccelGroup *accel_group) { (void)window; (void)accel_group; }
void gtk_window_set_keep_above(GtkWindow *window, gboolean setting) { (void)window; (void)setting; }
void gtk_window_maximize(GtkWindow *window) { (void)window; }
void gtk_window_set_modal(GtkWindow *window, gboolean modal) { (void)window; (void)modal; }
void gtk_window_set_icon_name(GtkWindow *window, const gchar *name) { (void)window; (void)name; }
void gtk_window_set_type_hint(GtkWindow *window, gint hint) { (void)window; (void)hint; }
void gtk_window_set_skip_taskbar_hint(GtkWindow *window, gboolean setting) { (void)window; (void)setting; }
void gtk_window_set_visual(GtkWindow *window, gpointer visual) { (void)window; (void)visual; }
void gtk_window_set_screen(GtkWindow *window, gpointer screen) { (void)window; (void)screen; }

/* ------------------------------------------------------------------ */
/* Widget base                                                         */
/* ------------------------------------------------------------------ */
void gtk_widget_show(GtkWidget *widget) {
    if (!widget) return;
    if (is_toplevel(widget)) { gw_show_window(widget); return; }
    widget->visible = 1;
    GtkWidget *top = okgtk_window_of(widget);
    if (top && top->shown && top->uictx) {
        okgtk_realize_tree(widget, top->uictx);
        okgtk_request_redraw(widget);
    }
}
void gtk_widget_show_all(GtkWidget *widget) {
    if (!widget) return;
    widget->visible = 1;
    for (int i = 0; i < widget->n_children; i++) gtk_widget_show_all(widget->children[i]);
    for (int i = 0; i < widget->n_grid; i++) gtk_widget_show_all(widget->grid[i].child);
    if (widget->titlebar) gtk_widget_show_all(widget->titlebar);
    if (widget->child) gtk_widget_show_all(widget->child);
    for (int i = 0; i < widget->n_pages; i++) gtk_widget_show_all(widget->pages[i].child);
    if (widget->kind == OKGTK_KIND_DIALOG) {
        if (widget->dialog_content) gtk_widget_show_all(widget->dialog_content);
        if (widget->dialog_action) gtk_widget_show_all(widget->dialog_action);
    }
    if (is_toplevel(widget)) gw_show_window(widget);
    else gtk_widget_show(widget);
}
void gtk_widget_hide(GtkWidget *widget) {
    if (!widget) return;
    widget->visible = 0;
    if (is_toplevel(widget)) {
        if (widget->shown) {
            widget->shown = 0;
            if (widget->uictx) widget->uictx->running = 0;
            if (widget->okwin) ok_window_hide(widget->okwin);
        }
    }
    okgtk_request_redraw(widget);
}
void gtk_widget_set_visible(GtkWidget *widget, gboolean visible) {
    if (!widget) return;
    if (visible) gtk_widget_show(widget); else gtk_widget_hide(widget);
}
gboolean gtk_widget_get_visible(GtkWidget *widget) { return widget && widget->visible ? TRUE : FALSE; }
void gtk_widget_set_sensitive(GtkWidget *widget, gboolean sensitive) {
    if (!widget) return;
    widget->sensitive = sensitive ? 1 : 0;
    okgtk_request_redraw(widget);
}
gboolean gtk_widget_get_sensitive(GtkWidget *widget) { return widget && widget->sensitive ? TRUE : FALSE; }
void gtk_widget_set_can_focus(GtkWidget *widget, gboolean can_focus) { if (widget) widget->can_focus = can_focus ? 1 : 0; }
gboolean gtk_widget_get_can_focus(GtkWidget *widget) { return widget && widget->can_focus ? TRUE : FALSE; }
gboolean gtk_widget_grab_focus(GtkWidget *widget) { (void)widget; return FALSE; }
void gtk_widget_grab_default(GtkWidget *widget) { (void)widget; }
void gtk_widget_show_now(GtkWidget *widget) { gtk_widget_show(widget); }

void gtk_widget_destroy(GtkWidget *widget) {
    if (!widget || widget->closed) return;
    if (widget->parent) {
        GtkWidget *p = widget->parent;
        if (p->child == widget) p->child = NULL;
        for (int i = 0; i < p->n_pages; i++) {
            if (p->pages[i].child == widget) {
                g_free(p->pages[i].title);
                g_free(p->pages[i].id);
                memmove(&p->pages[i], &p->pages[i + 1],
                        sizeof(OkGtkPage) * (size_t)(p->n_pages - i - 1));
                p->n_pages--;
                break;
            }
        }
        okgtk_remove_child(p, widget);
    }
    if (is_toplevel(widget)) {
        close_window_now(widget);
    } else {
        widget->closed = 1;
        widget->visible = 0;
        hide_subtree_okws(widget);
        okgtk_widget_emit_destroy(widget);
        g_dirty = 1;
    }
}

void gtk_widget_set_size_request(GtkWidget *widget, gint width, gint height) {
    if (!widget) return;
    widget->width_req = width > 0 ? width : -1;
    widget->height_req = height > 0 ? height : -1;
    okgtk_request_redraw(widget);
}
void gtk_widget_get_size_request(GtkWidget *widget, gint *width, gint *height) {
    if (width) *width = widget && widget->width_req > 0 ? widget->width_req : -1;
    if (height) *height = widget && widget->height_req > 0 ? widget->height_req : -1;
}
void gtk_widget_set_hexpand(GtkWidget *widget, gboolean expand) { if (widget) { widget->hexpand = expand ? 1 : 0; okgtk_request_redraw(widget); } }
void gtk_widget_set_vexpand(GtkWidget *widget, gboolean expand) { if (widget) { widget->vexpand = expand ? 1 : 0; okgtk_request_redraw(widget); } }
void gtk_widget_set_halign(GtkWidget *widget, GtkAlign align) { if (widget) { widget->halign = align; okgtk_request_redraw(widget); } }
void gtk_widget_set_valign(GtkWidget *widget, GtkAlign align) { if (widget) { widget->valign = align; okgtk_request_redraw(widget); } }
static void set_margin_all(GtkWidget *w, const char *side, gint margin) {
    if (margin < 0) margin = 0;
    if (strcmp(side, "start") == 0 || strcmp(side, "left") == 0) w->margin_start = margin;
    else if (strcmp(side, "end") == 0 || strcmp(side, "right") == 0) w->margin_end = margin;
    else if (strcmp(side, "top") == 0) w->margin_top = margin;
    else if (strcmp(side, "bottom") == 0) w->margin_bottom = margin;
    okgtk_request_redraw(w);
}
void gtk_widget_set_margin_start(GtkWidget *widget, gint margin) { if (widget) set_margin_all(widget, "start", margin); }
void gtk_widget_set_margin_end(GtkWidget *widget, gint margin) { if (widget) set_margin_all(widget, "end", margin); }
void gtk_widget_set_margin_top(GtkWidget *widget, gint margin) { if (widget) set_margin_all(widget, "top", margin); }
void gtk_widget_set_margin_bottom(GtkWidget *widget, gint margin) { if (widget) set_margin_all(widget, "bottom", margin); }
void gtk_widget_set_margin_left(GtkWidget *widget, gint margin) { if (widget) set_margin_all(widget, "left", margin); }
void gtk_widget_set_margin_right(GtkWidget *widget, gint margin) { if (widget) set_margin_all(widget, "right", margin); }

void gtk_widget_set_name(GtkWidget *widget, const gchar *name) { (void)widget; (void)name; }
GtkStyleContext *gtk_widget_get_style_context(GtkWidget *widget) {
    return widget ? &widget->style : NULL;
}
void gtk_style_context_add_class(GtkStyleContext *context, const gchar *class_name) { (void)context; (void)class_name; }
void gtk_style_context_remove_class(GtkStyleContext *context, const gchar *class_name) { (void)context; (void)class_name; }
void gtk_style_context_set_state(GtkStyleContext *context, guint flags) { (void)context; (void)flags; }
GtkWidget *gtk_widget_get_toplevel(GtkWidget *widget) { return okgtk_window_of(widget); }
GtkWidget *gtk_widget_get_parent(GtkWidget *widget) { return widget ? widget->parent : NULL; }
void gtk_widget_queue_draw(GtkWidget *widget) { okgtk_request_redraw(widget); }
void gtk_widget_queue_resize(GtkWidget *widget) { okgtk_request_redraw(widget); }
void gtk_widget_set_can_default(GtkWidget *widget, gboolean can_default) { (void)widget; (void)can_default; }
void gtk_widget_set_focus_on_click(GtkWidget *widget, gboolean focus_on_click) { (void)widget; (void)focus_on_click; }
void gtk_widget_set_tooltip_text(GtkWidget *widget, const gchar *text) { (void)widget; (void)text; }
GtkWidget *gtk_widget_get_ancestor(GtkWidget *widget, GType widget_type) { (void)widget_type; return widget ? widget->parent : NULL; }
gboolean gtk_widget_is_visible(GtkWidget *widget) { return widget && widget->visible ? TRUE : FALSE; }
void gtk_widget_add_events(GtkWidget *widget, gint events) { (void)widget; (void)events; }
void gtk_widget_set_events(GtkWidget *widget, gint events) { (void)widget; (void)events; }
void gtk_widget_realize(GtkWidget *widget) {
    if (!widget) return;
    GtkWidget *top = okgtk_window_of(widget);
    if (top && top->uictx) okgtk_realize_tree(widget, top->uictx);
    else {
        /* realize early with a fresh context if no window yet */
        GtkWidget *root = widget;
        if (!root->uictx) {
            root->uictx = g_malloc0(sizeof(OkUiContext));
            ok_ui_init_theme(root->uictx, okgtk_font(), ok_theme_default());
            root->uictx->on_render = gtk_on_render;
            root->uictx->on_close_request = gtk_on_close_request;
        }
        okgtk_realize_tree(widget, root->uictx);
    }
}
void gtk_widget_set_opacity(GtkWidget *widget, gdouble opacity) { (void)widget; (void)opacity; }
void gtk_widget_get_allocation(GtkWidget *widget, void *allocation) {
    if (!allocation) return;
    int *a = (int *)allocation;
    if (widget) { a[0] = widget->alloc_x; a[1] = widget->alloc_y; a[2] = widget->alloc_w; a[3] = widget->alloc_h; }
}
void gtk_widget_set_app_paintable(GtkWidget *widget, gboolean app_paintable) { (void)widget; (void)app_paintable; }
void gtk_widget_set_no_show_all(GtkWidget *widget, gboolean no_show_all) { (void)widget; (void)no_show_all; }
void gtk_widget_set_has_window(GtkWidget *widget, gboolean has_window) { (void)widget; (void)has_window; }
void gtk_widget_set_realized(GtkWidget *widget, gboolean realized) { (void)widget; (void)realized; }
void gtk_widget_set_parent_window(GtkWidget *widget, gpointer parent_window) { (void)widget; (void)parent_window; }
void gtk_widget_set_double_buffered(GtkWidget *widget, gboolean double_buffered) { (void)widget; (void)double_buffered; }
void gtk_widget_override_background_color(GtkWidget *widget, guint state, const GdkRGBA *color) { (void)widget; (void)state; (void)color; }
void gtk_widget_override_color(GtkWidget *widget, guint state, const GdkRGBA *color) { (void)widget; (void)state; (void)color; }
void gtk_widget_override_font(GtkWidget *widget, const PangoFontDescription *font_desc) { (void)widget; (void)font_desc; }
void gtk_widget_hide_on_delete(GtkWidget *widget) { (void)widget; }
void gtk_widget_set_direction(GtkWidget *widget, gint dir) { (void)widget; (void)dir; }
gint gtk_widget_get_allocated_width(GtkWidget *widget) { return widget ? widget->alloc_w : 0; }
gint gtk_widget_get_allocated_height(GtkWidget *widget) { return widget ? widget->alloc_h : 0; }
void gtk_widget_get_preferred_width(GtkWidget *widget, gint *minimal_width, gint *natural_width) {
    if (!widget) return;
    okgtk_measure(widget);
    if (minimal_width) *minimal_width = widget->natural_w;
    if (natural_width) *natural_width = widget->natural_w;
}
void gtk_widget_get_preferred_height(GtkWidget *widget, gint *minimal_height, gint *natural_height) {
    if (!widget) return;
    okgtk_measure(widget);
    if (minimal_height) *minimal_height = widget->natural_h;
    if (natural_height) *natural_height = widget->natural_h;
}
void gtk_widget_size_allocate(GtkWidget *widget, void *allocation) {
    if (!widget || !allocation) return;
    int *a = (int *)allocation;
    okgtk_layout_tree(widget, a[0], a[1], a[2], a[3]);
}

void okgtk_request_redraw(GtkWidget *w) {
    (void)w;
    g_dirty = 1;
}

/* ------------------------------------------------------------------ */
/* Containers                                                          */
/* ------------------------------------------------------------------ */
void gtk_container_add(GtkContainer *container, GtkWidget *widget) {
    GtkWidget *c = (GtkWidget *)container;
    if (!c || !widget) return;
    if (c->kind == OKGTK_KIND_DIALOG) {
        gtk_container_add((GtkContainer *)c->dialog_content, widget);
        return;
    }
    if (c->kind == OKGTK_KIND_WINDOW || c->kind == OKGTK_KIND_FRAME ||
        c->kind == OKGTK_KIND_SCROLLED_WINDOW || c->kind == OKGTK_KIND_EXPANDER ||
        c->kind == OKGTK_KIND_REVEALER) {
        if (c->child) okgtk_remove_child(c, c->child);
        c->child = widget;
        widget->parent = c;
    } else if (c->kind == OKGTK_KIND_OVERLAY) {
        okgtk_append_child(c, widget);
    } else {
        okgtk_append_child(c, widget);
    }
    GtkWidget *top = okgtk_window_of(c);
    if (top && top->shown && top->uictx) okgtk_realize_tree(widget, top->uictx);
    okgtk_request_redraw(c);
}
void gtk_container_remove(GtkContainer *container, GtkWidget *widget) {
    GtkWidget *c = (GtkWidget *)container;
    if (!c || !widget) return;
    if (c->child == widget) c->child = NULL;
    okgtk_remove_child(c, widget);
    if (widget->okw) widget->okw->visible = 0;
    g_dirty = 1;
}
void gtk_container_set_border_width(GtkContainer *container, guint border_width) {
    GtkWidget *c = (GtkWidget *)container;
    if (!c) return;
    c->margin_start = c->margin_end = c->margin_top = c->margin_bottom = (int)border_width;
    okgtk_request_redraw(c);
}
guint gtk_container_get_border_width(GtkContainer *container) {
    GtkWidget *c = (GtkWidget *)container;
    return c ? (guint)c->margin_start : 0;
}
GList *gtk_container_get_children(GtkContainer *container) {
    GtkWidget *c = (GtkWidget *)container;
    GList *list = NULL;
    if (!c) return NULL;
    for (int i = 0; i < c->n_children; i++) list = g_list_append(list, c->children[i]);
    for (int i = 0; i < c->n_grid; i++) list = g_list_append(list, c->grid[i].child);
    if (c->child) list = g_list_append(list, c->child);
    return list;
}
void gtk_container_foreach(GtkContainer *container, GCallback callback, gpointer callback_data) {
    GtkWidget *c = (GtkWidget *)container;
    if (!c || !callback) return;
    ((void (*)(GObject *, gpointer))callback)((GObject *)c, callback_data);
}
void gtk_container_check_resize(GtkContainer *container) { okgtk_request_redraw((GtkWidget *)container); }
GtkWidget *gtk_bin_get_child(GtkBin *bin) { return bin ? ((GtkWidget *)bin)->child : NULL; }

/* ------------------------------------------------------------------ */
/* Box                                                                 */
/* ------------------------------------------------------------------ */
static GtkWidget *box_alloc(GtkOrientation orientation, gint spacing) {
    GtkWidget *w = gw_alloc(OKGTK_KIND_BOX);
    w->orientation = orientation;
    w->spacing = spacing;
    return w;
}
GtkWidget *gtk_box_new(GtkOrientation orientation, gint spacing) {
    return box_alloc(orientation, spacing);
}
void gtk_box_pack_start(GtkBox *box, GtkWidget *child, gboolean expand, gboolean fill, guint padding) {
    GtkWidget *b = (GtkWidget *)box;
    (void)fill; (void)padding;
    if (!b || !child) return;
    okgtk_append_child(b, child);
    if (expand) {
        if (b->orientation == GTK_ORIENTATION_HORIZONTAL) child->hexpand = 1;
        else child->vexpand = 1;
    }
    GtkWidget *top = okgtk_window_of(b);
    if (top && top->shown && top->uictx) okgtk_realize_tree(child, top->uictx);
    okgtk_request_redraw(b);
}
void gtk_box_pack_end(GtkBox *box, GtkWidget *child, gboolean expand, gboolean fill, guint padding) {
    gtk_box_pack_start(box, child, expand, fill, padding);
}
void gtk_box_set_spacing(GtkBox *box, gint spacing) {
    GtkWidget *b = (GtkWidget *)box;
    if (b) { b->spacing = spacing; okgtk_request_redraw(b); }
}
gint gtk_box_get_spacing(GtkBox *box) {
    GtkWidget *b = (GtkWidget *)box;
    return b ? b->spacing : 0;
}

/* ------------------------------------------------------------------ */
/* Grid                                                                */
/* ------------------------------------------------------------------ */
GtkWidget *gtk_grid_new(void) { return gw_alloc(OKGTK_KIND_GRID); }
void gtk_grid_attach(GtkGrid *grid, GtkWidget *child, gint left, gint top, gint width, gint height) {
    GtkWidget *g = (GtkWidget *)grid;
    if (!g || !child) return;
    if (g->n_grid == g->cap_grid) {
        g->cap_grid = g->cap_grid ? g->cap_grid * 2 : 4;
        g->grid = g_realloc(g->grid, sizeof(OkGtkGridChild) * (size_t)g->cap_grid);
    }
    OkGtkGridChild *e = &g->grid[g->n_grid++];
    e->child = child;
    e->left = left; e->top = top;
    e->width = width > 0 ? width : 1;
    e->height = height > 0 ? height : 1;
    child->parent = g;
    GtkWidget *toplevel = okgtk_window_of(g);
    if (toplevel && toplevel->shown && toplevel->uictx) okgtk_realize_tree(child, toplevel->uictx);
    okgtk_request_redraw(g);
}
void gtk_grid_attach_next_to(GtkGrid *grid, GtkWidget *child, GtkWidget *sibling,
                             GtkPositionType side, gint width, gint height) {
    GtkWidget *g = (GtkWidget *)grid;
    if (!g || !child) return;
    int left = 0, top = 0;
    int sw = 1, sh = 1;
    if (sibling) {
        for (int i = 0; i < g->n_grid; i++) {
            if (g->grid[i].child == sibling) {
                left = g->grid[i].left; top = g->grid[i].top;
                sw = g->grid[i].width; sh = g->grid[i].height;
                break;
            }
        }
        if (side == GTK_POS_RIGHT) left += sw;
        else if (side == GTK_POS_BOTTOM) top += sh;
        else if (side == GTK_POS_LEFT) left = left >= sw ? left - sw : 0;
        else if (side == GTK_POS_TOP) top = top >= sh ? top - sh : 0;
    }
    gtk_grid_attach(grid, child, left, top, width, height);
}
void gtk_grid_set_row_spacing(GtkGrid *grid, guint spacing) {
    GtkWidget *g = (GtkWidget *)grid;
    if (g) { g->spacing = (int)spacing; okgtk_request_redraw(g); }
}
void gtk_grid_set_column_spacing(GtkGrid *grid, guint spacing) {
    GtkWidget *g = (GtkWidget *)grid;
    if (g) { g->spacing = (int)spacing; okgtk_request_redraw(g); }
}
void gtk_grid_set_row_homogeneous(GtkGrid *grid, gboolean homogeneous) { (void)grid; (void)homogeneous; }
void gtk_grid_set_column_homogeneous(GtkGrid *grid, gboolean homogeneous) { (void)grid; (void)homogeneous; }

/* ------------------------------------------------------------------ */
/* Fixed / Overlay                                                     */
/* ------------------------------------------------------------------ */
GtkWidget *gtk_fixed_new(void) { return gw_alloc(OKGTK_KIND_FIXED); }
void gtk_fixed_put(GtkFixed *fixed, GtkWidget *widget, gint x, gint y) {
    GtkWidget *f = (GtkWidget *)fixed;
    if (!f || !widget) return;
    widget->fixed_x = x; widget->fixed_y = y;
    okgtk_append_child(f, widget);
    GtkWidget *top = okgtk_window_of(f);
    if (top && top->shown && top->uictx) okgtk_realize_tree(widget, top->uictx);
    okgtk_request_redraw(f);
}
void gtk_fixed_move(GtkFixed *fixed, GtkWidget *widget, gint x, gint y) {
    (void)fixed;
    if (widget) { widget->fixed_x = x; widget->fixed_y = y; okgtk_request_redraw(widget); }
}

GtkWidget *gtk_overlay_new(void) { return gw_alloc(OKGTK_KIND_OVERLAY); }
void gtk_overlay_add_overlay(GtkOverlay *overlay, GtkWidget *widget) {
    GtkWidget *o = (GtkWidget *)overlay;
    if (!o || !widget) return;
    okgtk_append_child(o, widget);
    GtkWidget *top = okgtk_window_of(o);
    if (top && top->shown && top->uictx) okgtk_realize_tree(widget, top->uictx);
    okgtk_request_redraw(o);
}
void gtk_overlay_set_overlay_pass_through(GtkOverlay *overlay, GtkWidget *widget, gboolean pass_through) {
    (void)overlay; (void)widget; (void)pass_through;
}

/* ------------------------------------------------------------------ */
/* Scrolled window / Frame                                             */
/* ------------------------------------------------------------------ */
GtkWidget *gtk_scrolled_window_new(GtkAdjustment *hadjustment, GtkAdjustment *vadjustment) {
    (void)hadjustment; (void)vadjustment;
    GtkWidget *w = gw_alloc(OKGTK_KIND_SCROLLED_WINDOW);
    w->hexpand = 1; w->vexpand = 1;
    return w;
}
void gtk_scrolled_window_set_policy(GtkScrolledWindow *scrolled_window,
                                    GtkPolicyType hscrollbar_policy, GtkPolicyType vscrollbar_policy) {
    (void)scrolled_window; (void)hscrollbar_policy; (void)vscrollbar_policy;
}
void gtk_scrolled_window_set_shadow_type(GtkScrolledWindow *scrolled_window, GtkShadowType type) {
    (void)scrolled_window; (void)type;
}
void gtk_scrolled_window_set_min_content_height(GtkScrolledWindow *scrolled_window, gint height) {
    GtkWidget *w = (GtkWidget *)scrolled_window;
    if (w && height > 0) { w->height_req = height; okgtk_request_redraw(w); }
}
void gtk_scrolled_window_set_min_content_width(GtkScrolledWindow *scrolled_window, gint width) {
    GtkWidget *w = (GtkWidget *)scrolled_window;
    if (w && width > 0) { w->width_req = width; okgtk_request_redraw(w); }
}

GtkWidget *gtk_frame_new(const gchar *label) {
    GtkWidget *w = gw_alloc(OKGTK_KIND_FRAME);
    if (label) w->text = g_strdup(label);
    return w;
}
void gtk_frame_set_label(GtkFrame *frame, const gchar *label) {
    GtkWidget *w = (GtkWidget *)frame;
    if (!w) return;
    set_string(&w->text, label ? label : "");
    okgtk_request_redraw(w);
}
const gchar *gtk_frame_get_label(GtkFrame *frame) {
    GtkWidget *w = (GtkWidget *)frame;
    return w && w->text ? w->text : NULL;
}
void gtk_frame_set_shadow_type(GtkFrame *frame, GtkShadowType type) { (void)frame; (void)type; }
void gtk_frame_set_label_align(GtkFrame *frame, gfloat xalign, gfloat yalign) { (void)frame; (void)xalign; (void)yalign; }

/* ------------------------------------------------------------------ */
/* Label                                                               */
/* ------------------------------------------------------------------ */
GtkWidget *gtk_label_new(const gchar *str) {
    GtkWidget *w = gw_alloc(OKGTK_KIND_LABEL);
    if (str) w->text = g_strdup(str);
    return w;
}
void gtk_label_set_text(GtkLabel *label, const gchar *str) {
    GtkWidget *w = (GtkWidget *)label;
    if (!w) return;
    set_string(&w->text, str ? str : "");
    if (w->okw) ok_ui_set_text(w->okw, w->text);
    okgtk_request_redraw(w);
}
const gchar *gtk_label_get_text(GtkLabel *label) {
    GtkWidget *w = (GtkWidget *)label;
    return w && w->text ? w->text : "";
}
void gtk_label_set_markup(GtkLabel *label, const gchar *str) {
    char *plain = strip_markup(str);
    gtk_label_set_text(label, plain);
    g_free(plain);
}
void gtk_label_set_mnemonic_widget(GtkLabel *label, GtkWidget *widget) { (void)label; (void)widget; }
void gtk_label_set_xalign(GtkLabel *label, gfloat xalign) {
    GtkWidget *w = (GtkWidget *)label;
    if (w) { w->label_xalign = xalign; okgtk_request_redraw(w); }
}
void gtk_label_set_yalign(GtkLabel *label, gfloat yalign) { (void)label; (void)yalign; }
void gtk_label_set_justify(GtkLabel *label, GtkJustification jtype) { (void)label; (void)jtype; }
void gtk_label_set_line_wrap(GtkLabel *label, gboolean wrap) { (void)label; (void)wrap; }
void gtk_label_set_selectable(GtkLabel *label, gboolean setting) { (void)label; (void)setting; }
void gtk_label_set_ellipsize(GtkLabel *label, gint mode) { (void)label; (void)mode; }
void gtk_label_set_max_width_chars(GtkLabel *label, gint n_chars) { (void)label; (void)n_chars; }
void gtk_label_set_width_chars(GtkLabel *label, gint n_chars) { (void)label; (void)n_chars; }

/* ------------------------------------------------------------------ */
/* Buttons / toggles / checks / radios                                 */
/* ------------------------------------------------------------------ */
static GtkWidget *button_alloc(OkGtkKind kind, const char *label, int mnemonic) {
    GtkWidget *w = gw_alloc(kind);
    if (label) {
        char *t = mnemonic ? strip_mnemonic(label) : g_strdup(label);
        w->text = t;
    }
    return w;
}
GtkWidget *gtk_button_new(void) { return button_alloc(OKGTK_KIND_BUTTON, "", 0); }
GtkWidget *gtk_button_new_with_label(const gchar *label) { return button_alloc(OKGTK_KIND_BUTTON, label ? label : "", 0); }
GtkWidget *gtk_button_new_with_mnemonic(const gchar *label) { return button_alloc(OKGTK_KIND_BUTTON, label ? label : "", 1); }
GtkWidget *gtk_button_new_from_icon_name(const gchar *icon_name, GtkIconSize size) {
    (void)size;
    return button_alloc(OKGTK_KIND_BUTTON, icon_name ? icon_name : "", 0);
}
void gtk_button_set_label(GtkButton *button, const gchar *label) {
    GtkWidget *w = (GtkWidget *)button;
    if (!w) return;
    set_string(&w->text, label ? label : "");
    if (w->okw) ok_ui_set_text(w->okw, w->text);
    okgtk_request_redraw(w);
}
const gchar *gtk_button_get_label(GtkButton *button) {
    GtkWidget *w = (GtkWidget *)button;
    return w && w->text ? w->text : "";
}
void gtk_button_clicked(GtkButton *button) {
    GtkWidget *w = (GtkWidget *)button;
    if (w) okgtk_emit_void((GObject *)w, "clicked");
}
void gtk_button_set_relief(GtkButton *button, GtkReliefStyle relief) { (void)button; (void)relief; }
void gtk_button_set_use_underline(GtkButton *button, gboolean use_underline) { (void)button; (void)use_underline; }
void gtk_button_set_image(GtkButton *button, GtkWidget *image) { (void)button; (void)image; }
void gtk_button_set_always_show_image(GtkButton *button, gboolean always_show) { (void)button; (void)always_show; }
void gtk_button_set_focus_on_click(GtkButton *button, gboolean focus_on_click) { (void)button; (void)focus_on_click; }

GtkWidget *gtk_toggle_button_new(void) { return button_alloc(OKGTK_KIND_TOGGLE_BUTTON, "", 0); }
GtkWidget *gtk_toggle_button_new_with_label(const gchar *label) { return button_alloc(OKGTK_KIND_TOGGLE_BUTTON, label ? label : "", 0); }
GtkWidget *gtk_toggle_button_new_with_mnemonic(const gchar *label) { return button_alloc(OKGTK_KIND_TOGGLE_BUTTON, label ? label : "", 1); }
void gtk_toggle_button_set_active(GtkToggleButton *toggle_button, gboolean is_active) {
    GtkWidget *w = (GtkWidget *)toggle_button;
    if (!w) return;
    int nv = is_active ? 1 : 0;
    if (w->active_flag == nv) return;
    w->active_flag = nv;
    if (w->kind == OKGTK_KIND_RADIO_BUTTON && nv) {
        GSList *list = g_radio_groups[w->radio_group & 63];
        for (GSList *l = list; l; l = l->next) {
            GtkWidget *o = l->data;
            if (o != w) {
                o->active_flag = 0;
                if (o->okw) ok_ui_set_checked(o->okw, 0);
            }
        }
    }
    if (w->okw) ok_ui_set_checked(w->okw, nv);
    okgtk_emit_void((GObject *)w, "toggled");
    okgtk_emit_notify((GObject *)w, "active");
    okgtk_request_redraw(w);
}
gboolean gtk_toggle_button_get_active(GtkToggleButton *toggle_button) {
    GtkWidget *w = (GtkWidget *)toggle_button;
    return w && w->active_flag ? TRUE : FALSE;
}
void gtk_toggle_button_toggled(GtkToggleButton *toggle_button) {
    GtkWidget *w = (GtkWidget *)toggle_button;
    if (!w) return;
    gtk_toggle_button_set_active(toggle_button, !w->active_flag);
}
void gtk_toggle_button_set_mode(GtkToggleButton *toggle_button, gboolean draw_indicator) { (void)toggle_button; (void)draw_indicator; }

GtkWidget *gtk_check_button_new(void) { return button_alloc(OKGTK_KIND_CHECK_BUTTON, "", 0); }
GtkWidget *gtk_check_button_new_with_label(const gchar *label) { return button_alloc(OKGTK_KIND_CHECK_BUTTON, label ? label : "", 0); }
GtkWidget *gtk_check_button_new_with_mnemonic(const gchar *label) { return button_alloc(OKGTK_KIND_CHECK_BUTTON, label ? label : "", 1); }

static GtkWidget *radio_alloc(int grp, const char *label, int mnemonic) {
    GtkWidget *w = button_alloc(OKGTK_KIND_RADIO_BUTTON, label ? label : "", mnemonic);
    w->radio_group = grp;
    GSList *list = g_radio_groups[grp & 63];
    list = g_slist_append(list, w);
    g_radio_groups[grp & 63] = list;
    if (!g_radio_groups[grp & 63]) g_radio_groups[grp & 63] = g_slist_append(NULL, w);
    return w;
}
static int radio_group_from(GSList *group, GtkWidget *member) {
    if (member && member->radio_group) return member->radio_group;
    if (group && group->data) {
        GtkWidget *first = group->data;
        if (first->radio_group) return first->radio_group;
    }
    return g_radio_next_id++;
}
GtkWidget *gtk_radio_button_new(GSList *group) {
    return radio_alloc(radio_group_from(group, NULL), "", 0);
}
GtkWidget *gtk_radio_button_new_with_label(GSList *group, const gchar *label) {
    return radio_alloc(radio_group_from(group, NULL), label ? label : "", 0);
}
GtkWidget *gtk_radio_button_new_with_mnemonic(GSList *group, const gchar *label) {
    return radio_alloc(radio_group_from(group, NULL), label ? label : "", 1);
}
GtkWidget *gtk_radio_button_new_from_widget(GtkRadioButton *radio_group_member) {
    return radio_alloc(radio_group_from(NULL, (GtkWidget *)radio_group_member), "", 0);
}
GtkWidget *gtk_radio_button_new_with_label_from_widget(GtkRadioButton *radio_group_member, const gchar *label) {
    return radio_alloc(radio_group_from(NULL, (GtkWidget *)radio_group_member), label ? label : "", 0);
}
void gtk_radio_button_set_group(GtkRadioButton *radio_button, GSList *group) {
    GtkWidget *w = (GtkWidget *)radio_button;
    if (!w) return;
    int grp = radio_group_from(group, NULL);
    w->radio_group = grp;
    GSList *list = g_radio_groups[grp & 63];
    list = g_slist_append(list, w);
    g_radio_groups[grp & 63] = list;
    if (w->okw) w->okw->group = grp;
    okgtk_request_redraw(w);
}
GSList *gtk_radio_button_get_group(GtkRadioButton *radio_button) {
    GtkWidget *w = (GtkWidget *)radio_button;
    if (!w) return NULL;
    return g_radio_groups[w->radio_group & 63];
}

/* ------------------------------------------------------------------ */
/* Entry / Switch                                                      */
/* ------------------------------------------------------------------ */
GtkWidget *gtk_entry_new(void) { return gw_alloc(OKGTK_KIND_ENTRY); }
void gtk_entry_set_text(GtkEntry *entry, const gchar *text) {
    GtkWidget *w = (GtkWidget *)entry;
    if (!w) return;
    const char *t = text ? text : "";
    set_string(&w->text, t);
    if (w->okw) { ok_ui_set_text(w->okw, w->text); }
    okgtk_request_redraw(w);
}
const gchar *gtk_entry_get_text(GtkEntry *entry) {
    GtkWidget *w = (GtkWidget *)entry;
    if (!w) return "";
    if (w->okw) set_string(&w->text, w->okw->text);
    return w->text ? w->text : "";
}
void gtk_entry_set_placeholder_text(GtkEntry *entry, const gchar *text) {
    GtkWidget *w = (GtkWidget *)entry;
    if (!w) return;
    set_string(&w->subtitle, text ? text : "");
    okgtk_request_redraw(w);
}
void gtk_entry_set_width_chars(GtkEntry *entry, gint n_chars) {
    GtkWidget *w = (GtkWidget *)entry;
    if (w) { w->width_chars = n_chars > 0 ? n_chars : 0; okgtk_request_redraw(w); }
}
void gtk_entry_set_max_width_chars(GtkEntry *entry, gint n_chars) { (void)entry; (void)n_chars; }
void gtk_entry_set_max_length(GtkEntry *entry, gint max) { (void)entry; (void)max; }
gint gtk_entry_get_max_length(GtkEntry *entry) { (void)entry; return 0; }
void gtk_entry_set_visibility(GtkEntry *entry, gboolean visible) { (void)entry; (void)visible; }
void gtk_entry_set_invisible_char(GtkEntry *entry, gunichar ch) { (void)entry; (void)ch; }
void gtk_entry_set_activates_default(GtkEntry *entry, gboolean setting) { (void)entry; (void)setting; }
void gtk_entry_set_alignment(GtkEntry *entry, gfloat xalign) { (void)entry; (void)xalign; }
void gtk_entry_set_editable(GtkEntry *entry, gboolean editable) {
    gtk_widget_set_sensitive((GtkWidget *)entry, editable);
}
void gtk_editable_set_editable(GtkEditable *editable, gboolean is_editable) {
    gtk_widget_set_sensitive((GtkWidget *)editable, is_editable);
}

GtkWidget *gtk_switch_new(void) { return gw_alloc(OKGTK_KIND_SWITCH); }
void gtk_switch_set_active(GtkSwitch *sw, gboolean is_active) {
    GtkWidget *w = (GtkWidget *)sw;
    if (!w) return;
    int nv = is_active ? 1 : 0;
    if (w->active_flag == nv) return;
    if (okgtk_emit_bool((GObject *)w, "state-set", nv ? TRUE : FALSE)) return;
    w->active_flag = nv;
    if (w->okw) w->okw->checked = nv;
    okgtk_emit_notify((GObject *)w, "active");
    okgtk_request_redraw(w);
}
gboolean gtk_switch_get_active(GtkSwitch *sw) {
    GtkWidget *w = (GtkWidget *)sw;
    return w && w->active_flag ? TRUE : FALSE;
}
void gtk_switch_set_state(GtkSwitch *sw, gboolean state) {
    GtkWidget *w = (GtkWidget *)sw;
    if (w) { w->switch_state = state ? 1 : 0; gtk_switch_set_active(sw, state); }
}
gboolean gtk_switch_get_state(GtkSwitch *sw) {
    GtkWidget *w = (GtkWidget *)sw;
    return w && w->active_flag ? TRUE : FALSE;
}

/* ------------------------------------------------------------------ */
/* Progress bar / scale                                                */
/* ------------------------------------------------------------------ */
GtkWidget *gtk_progress_bar_new(void) { return gw_alloc(OKGTK_KIND_PROGRESS_BAR); }
void gtk_progress_bar_set_fraction(GtkProgressBar *pbar, gdouble fraction) {
    GtkWidget *w = (GtkWidget *)pbar;
    if (!w) return;
    if (fraction < 0) fraction = 0;
    if (fraction > 1) fraction = 1;
    w->fraction = fraction;
    if (w->okw) ok_ui_set_value(w->okw, fraction * 100.0);
    okgtk_request_redraw(w);
}
gdouble gtk_progress_bar_get_fraction(GtkProgressBar *pbar) {
    GtkWidget *w = (GtkWidget *)pbar;
    return w ? w->fraction : 0.0;
}
void gtk_progress_bar_set_text(GtkProgressBar *pbar, const gchar *text) {
    GtkWidget *w = (GtkWidget *)pbar;
    if (!w) return;
    set_string(&w->text, text ? text : "");
    okgtk_request_redraw(w);
}
void gtk_progress_bar_set_show_text(GtkProgressBar *pbar, gboolean show_text) {
    GtkWidget *w = (GtkWidget *)pbar;
    if (w) { w->show_text = show_text; okgtk_request_redraw(w); }
}
void gtk_progress_bar_set_inverted(GtkProgressBar *pbar, gboolean inverted) { (void)pbar; (void)inverted; }
void gtk_progress_bar_pulse(GtkProgressBar *pbar) { (void)pbar; }

GtkAdjustment *gtk_adjustment_new(gdouble value, gdouble lower, gdouble upper, gdouble step_increment, gdouble page_increment, gdouble page_size) {
    double *a = g_malloc0(sizeof(double) * 6);
    a[0] = value; a[1] = lower; a[2] = upper; a[3] = step_increment; a[4] = page_increment; a[5] = page_size;
    return (GtkAdjustment *)a;
}
GtkWidget *gtk_scale_new_with_range(GtkOrientation orientation, gdouble min, gdouble max, gdouble step) {
    GtkWidget *w = gw_alloc(OKGTK_KIND_SCALE);
    w->orientation = orientation;
    if (max <= min) max = min + 1;
    w->range_min = min; w->range_max = max;
    w->range_step = step > 0 ? step : 1;
    w->range_value = min;
    w->range_inited = 1;
    return w;
}
GtkWidget *gtk_scale_new(GtkOrientation orientation, GtkAdjustment *adjustment) {
    GtkWidget *w = gw_alloc(OKGTK_KIND_SCALE);
    w->orientation = orientation;
    if (adjustment) {
        double *a = (double *)adjustment;
        w->range_value = a[0]; w->range_min = a[1]; w->range_max = a[2]; w->range_step = a[3] > 0 ? a[3] : 1;
    } else {
        w->range_min = 0; w->range_max = 100; w->range_step = 1; w->range_value = 0;
    }
    if (w->range_max <= w->range_min) w->range_max = w->range_min + 1;
    w->range_inited = 1;
    return w;
}
void gtk_range_set_value(GtkRange *range, gdouble value) {
    GtkWidget *w = (GtkWidget *)range;
    if (!w) return;
    if (!w->range_inited) { w->range_min = 0; w->range_max = 100; w->range_step = 1; w->range_inited = 1; }
    if (value < w->range_min) value = w->range_min;
    if (value > w->range_max) value = w->range_max;
    w->range_value = value;
    if (w->okw) ok_ui_set_value(w->okw, value);
    okgtk_request_redraw(w);
}
gdouble gtk_range_get_value(GtkRange *range) {
    GtkWidget *w = (GtkWidget *)range;
    return w ? w->range_value : 0.0;
}
void gtk_range_set_range(GtkRange *range, gdouble min, gdouble max) {
    GtkWidget *w = (GtkWidget *)range;
    if (!w) return;
    w->range_min = min; w->range_max = max > min ? max : min + 1;
    if (w->range_value < min) w->range_value = min;
    if (w->range_value > w->range_max) w->range_value = w->range_max;
    okgtk_request_redraw(w);
}
void gtk_range_set_increments(GtkRange *range, gdouble step, gdouble page) {
    GtkWidget *w = (GtkWidget *)range;
    (void)page;
    if (w) { w->range_step = step > 0 ? step : 1; }
}
void gtk_scale_set_digits(GtkScale *scale, gint digits) { (void)scale; (void)digits; }
void gtk_scale_set_draw_value(GtkScale *scale, gboolean draw_value) { (void)scale; (void)draw_value; }
void gtk_scale_set_value_pos(GtkScale *scale, GtkPositionType pos) { (void)scale; (void)pos; }

/* ------------------------------------------------------------------ */
/* Separator                                                           */
/* ------------------------------------------------------------------ */
GtkWidget *gtk_separator_new(GtkOrientation orientation) {
    GtkWidget *w = gw_alloc(OKGTK_KIND_SEPARATOR);
    w->orientation = orientation;
    if (orientation == GTK_ORIENTATION_HORIZONTAL) w->hexpand = 1; else w->vexpand = 1;
    return w;
}

/* ------------------------------------------------------------------ */
/* Notebook                                                            */
/* ------------------------------------------------------------------ */
GtkWidget *gtk_notebook_new(void) { return gw_alloc(OKGTK_KIND_NOTEBOOK); }
static gint notebook_add_page(GtkNotebook *notebook, GtkWidget *child, GtkWidget *tab_label, const char *id, gboolean prepend) {
    GtkWidget *nb = (GtkWidget *)notebook;
    if (!nb || !child) return -1;
    if (nb->n_pages >= 16) return -1;
    int idx = prepend ? 0 : nb->n_pages;
    if (prepend) {
        memmove(&nb->pages[1], &nb->pages[0], sizeof(OkGtkPage) * (size_t)nb->n_pages);
    }
    nb->n_pages++;
    OkGtkPage *p = &nb->pages[idx];
    p->child = child;
    const char *title = NULL;
    if (tab_label && tab_label->text) title = tab_label->text;
    char tmp[32];
    if (!title || !title[0]) { snprintf(tmp, sizeof(tmp), "页 %d", idx + 1); title = tmp; }
    p->title = g_strdup(title);
    p->id = id ? g_strdup(id) : NULL;
    child->parent = nb;
    if (prepend && nb->nb_current >= 0) nb->nb_current++;
    if (nb->okw) {
        const char *opts[16];
        for (int i = 0; i < nb->n_pages; i++) opts[i] = nb->pages[i].title;
        ok_ui_set_options(nb->okw, opts, nb->n_pages);
        ok_ui_set_active(nb->okw, nb->nb_current);
    }
    GtkWidget *top = okgtk_window_of(nb);
    if (top && top->shown && top->uictx) {
        okgtk_realize_tree(child, top->uictx);
        if (child->okw) child->okw->visible = (idx == nb->nb_current);
    }
    okgtk_request_redraw(nb);
    return idx;
}
gint gtk_notebook_append_page(GtkNotebook *notebook, GtkWidget *child, GtkWidget *tab_label) {
    return notebook_add_page(notebook, child, tab_label, NULL, FALSE);
}
gint gtk_notebook_append_page_with_id(GtkNotebook *notebook, GtkWidget *child, GtkWidget *tab_label, const gchar *id) {
    return notebook_add_page(notebook, child, tab_label, id, FALSE);
}
gint gtk_notebook_prepend_page(GtkNotebook *notebook, GtkWidget *child, GtkWidget *tab_label) {
    return notebook_add_page(notebook, child, tab_label, NULL, TRUE);
}
void gtk_notebook_remove_page(GtkNotebook *notebook, gint page_num) {
    GtkWidget *nb = (GtkWidget *)notebook;
    if (!nb || page_num < 0 || page_num >= nb->n_pages) return;
    GtkWidget *child = nb->pages[page_num].child;
    if (child) { child->parent = NULL; hide_subtree_okws(child); }
    g_free(nb->pages[page_num].title);
    g_free(nb->pages[page_num].id);
    memmove(&nb->pages[page_num], &nb->pages[page_num + 1],
            sizeof(OkGtkPage) * (size_t)(nb->n_pages - page_num - 1));
    nb->n_pages--;
    if (nb->nb_current >= nb->n_pages) nb->nb_current = nb->n_pages > 0 ? nb->n_pages - 1 : 0;
    if (nb->okw) {
        const char *opts[16];
        for (int i = 0; i < nb->n_pages; i++) opts[i] = nb->pages[i].title;
        ok_ui_set_options(nb->okw, opts, nb->n_pages);
        ok_ui_set_active(nb->okw, nb->nb_current);
    }
    okgtk_request_redraw(nb);
}
void gtk_notebook_set_current_page(GtkNotebook *notebook, gint page_num) {
    GtkWidget *nb = (GtkWidget *)notebook;
    if (!nb || page_num < 0 || page_num >= nb->n_pages) return;
    if (nb->nb_current == page_num && nb->okw && nb->okw->active == page_num) return;
    nb->nb_current = page_num;
    if (nb->okw) {
        ok_ui_set_active(nb->okw, page_num);
        okgtk_emit_switch_page(nb, nb->pages[page_num].child, (guint)page_num);
    }
    okgtk_request_redraw(nb);
}
gint gtk_notebook_get_current_page(GtkNotebook *notebook) {
    GtkWidget *nb = (GtkWidget *)notebook;
    if (!nb) return -1;
    if (nb->okw) return nb->okw->active;
    return nb->nb_current;
}
gint gtk_notebook_get_n_pages(GtkNotebook *notebook) {
    GtkWidget *nb = (GtkWidget *)notebook;
    return nb ? nb->n_pages : 0;
}
GtkWidget *gtk_notebook_get_nth_page(GtkNotebook *notebook, gint page_num) {
    GtkWidget *nb = (GtkWidget *)notebook;
    if (!nb || page_num < 0 || page_num >= nb->n_pages) return NULL;
    return nb->pages[page_num].child;
}
gint gtk_notebook_page_num(GtkNotebook *notebook, GtkWidget *child) {
    GtkWidget *nb = (GtkWidget *)notebook;
    if (!nb) return -1;
    for (int i = 0; i < nb->n_pages; i++)
        if (nb->pages[i].child == child) return i;
    return -1;
}
void gtk_notebook_set_show_tabs(GtkNotebook *notebook, gboolean show_tabs) { (void)notebook; (void)show_tabs; }
void gtk_notebook_set_tab_pos(GtkNotebook *notebook, GtkPositionType pos) { (void)notebook; (void)pos; }
void gtk_notebook_set_scrollable(GtkNotebook *notebook, gboolean scrollable) { (void)notebook; (void)scrollable; }
void gtk_notebook_set_show_border(GtkNotebook *notebook, gboolean show_border) { (void)notebook; (void)show_border; }
void gtk_notebook_set_tab_label_text(GtkNotebook *notebook, GtkWidget *child, const gchar *tab_text) {
    GtkWidget *nb = (GtkWidget *)notebook;
    if (!nb || !child) return;
    for (int i = 0; i < nb->n_pages; i++) {
        if (nb->pages[i].child == child) {
            set_string(&nb->pages[i].title, tab_text ? tab_text : "");
            if (nb->okw) {
                const char *opts[16];
                for (int k = 0; k < nb->n_pages; k++) opts[k] = nb->pages[k].title;
                ok_ui_set_options(nb->okw, opts, nb->n_pages);
            }
            okgtk_request_redraw(nb);
            return;
        }
    }
}
void gtk_notebook_next_page(GtkNotebook *notebook) {
    GtkWidget *nb = (GtkWidget *)notebook;
    if (nb && nb->n_pages > 0) gtk_notebook_set_current_page(notebook, (gtk_notebook_get_current_page(notebook) + 1) % nb->n_pages);
}
void gtk_notebook_prev_page(GtkNotebook *notebook) {
    GtkWidget *nb = (GtkWidget *)notebook;
    if (nb && nb->n_pages > 0) {
        int cur = gtk_notebook_get_current_page(notebook);
        gtk_notebook_set_current_page(notebook, (cur - 1 + nb->n_pages) % nb->n_pages);
    }
}

/* ------------------------------------------------------------------ */
/* ComboBoxText                                                        */
/* ------------------------------------------------------------------ */
GtkWidget *gtk_combo_box_text_new(void) { return gw_alloc(OKGTK_KIND_COMBO_BOX_TEXT); }
GtkWidget *gtk_combo_box_text_new_with_entry(void) { return gtk_combo_box_text_new(); }
static void combo_insert_impl(GtkWidget *w, int position, const char *id, const char *text) {
    if (!w || w->n_options >= 16) return;
    if (position < 0 || position > w->n_options) position = w->n_options;
    memmove(&w->options[position + 1], &w->options[position],
            sizeof(OkGtkOption) * (size_t)(w->n_options - position));
    w->options[position].id = id ? g_strdup(id) : NULL;
    w->options[position].text = g_strdup(text ? text : "");
    w->n_options++;
    if (w->active < 0) w->active = 0;
    if (w->okw) {
        const char *opts[16];
        int n = w->n_options > 16 ? 16 : w->n_options;
        for (int i = 0; i < n; i++) opts[i] = w->options[i].text;
        ok_ui_set_options(w->okw, opts, n);
        ok_ui_set_active(w->okw, w->active);
    }
    okgtk_request_redraw(w);
}
void gtk_combo_box_text_append(GtkComboBoxText *combo_box, const gchar *id, const gchar *text) {
    combo_insert_impl((GtkWidget *)combo_box, -1, id, text);
}
void gtk_combo_box_text_append_text(GtkComboBoxText *combo_box, const gchar *text) {
    combo_insert_impl((GtkWidget *)combo_box, -1, NULL, text);
}
void gtk_combo_box_text_prepend(GtkComboBoxText *combo_box, const gchar *id, const gchar *text) {
    combo_insert_impl((GtkWidget *)combo_box, 0, id, text);
}
void gtk_combo_box_text_prepend_text(GtkComboBoxText *combo_box, const gchar *text) {
    combo_insert_impl((GtkWidget *)combo_box, 0, NULL, text);
}
void gtk_combo_box_text_insert(GtkComboBoxText *combo_box, gint position, const gchar *id, const gchar *text) {
    combo_insert_impl((GtkWidget *)combo_box, position, id, text);
}
void gtk_combo_box_text_insert_text(GtkComboBoxText *combo_box, gint position, const gchar *text) {
    combo_insert_impl((GtkWidget *)combo_box, position, NULL, text);
}
void gtk_combo_box_text_remove(GtkComboBoxText *combo_box, gint position) {
    GtkWidget *w = (GtkWidget *)combo_box;
    if (!w || position < 0 || position >= w->n_options) return;
    g_free(w->options[position].id);
    g_free(w->options[position].text);
    memmove(&w->options[position], &w->options[position + 1],
            sizeof(OkGtkOption) * (size_t)(w->n_options - position - 1));
    w->n_options--;
    if (w->active >= w->n_options) w->active = w->n_options > 0 ? w->n_options - 1 : -1;
    if (w->okw) {
        const char *opts[16];
        int n = w->n_options;
        for (int i = 0; i < n; i++) opts[i] = w->options[i].text;
        ok_ui_set_options(w->okw, opts, n);
    }
    okgtk_request_redraw(w);
}
void gtk_combo_box_text_remove_all(GtkComboBoxText *combo_box) {
    GtkWidget *w = (GtkWidget *)combo_box;
    if (!w) return;
    for (int i = 0; i < w->n_options; i++) { g_free(w->options[i].id); g_free(w->options[i].text); }
    w->n_options = 0;
    w->active = -1;
    if (w->okw) ok_ui_set_options(w->okw, NULL, 0);
    okgtk_request_redraw(w);
}
gchar *gtk_combo_box_text_get_active_text(GtkComboBoxText *combo_box) {
    GtkWidget *w = (GtkWidget *)combo_box;
    if (!w) return NULL;
    int idx = w->okw ? w->okw->active : w->active;
    if (idx < 0 || idx >= w->n_options) return NULL;
    return g_strdup(w->options[idx].text ? w->options[idx].text : "");
}
gchar *gtk_combo_box_get_active_id(GtkComboBox *combo_box) {
    GtkWidget *w = (GtkWidget *)combo_box;
    if (!w) return NULL;
    int idx = w->okw ? w->okw->active : w->active;
    if (idx < 0 || idx >= w->n_options) return NULL;
    return w->options[idx].id ? g_strdup(w->options[idx].id) : NULL;
}
gboolean gtk_combo_box_set_active_id(GtkComboBox *combo_box, const gchar *active_id) {
    GtkWidget *w = (GtkWidget *)combo_box;
    if (!w || !active_id) return FALSE;
    for (int i = 0; i < w->n_options; i++) {
        if (w->options[i].id && strcmp(w->options[i].id, active_id) == 0) {
            gtk_combo_box_set_active(combo_box, i);
            return TRUE;
        }
    }
    return FALSE;
}
gint gtk_combo_box_get_active(GtkComboBox *combo_box) {
    GtkWidget *w = (GtkWidget *)combo_box;
    return w ? (w->okw ? w->okw->active : w->active) : -1;
}
void gtk_combo_box_set_active(GtkComboBox *combo_box, gint index_) {
    GtkWidget *w = (GtkWidget *)combo_box;
    if (!w) return;
    if (index_ < -1) index_ = -1;
    if (index_ >= w->n_options) index_ = w->n_options - 1;
    int old = w->okw ? w->okw->active : w->active;
    w->active = index_;
    if (w->okw) ok_ui_set_active(w->okw, index_ < 0 ? 0 : index_);
    if (old != index_) {
        okgtk_emit_void((GObject *)w, "changed");
        okgtk_emit_notify((GObject *)w, "active");
    }
    okgtk_request_redraw(w);
}
void gtk_combo_box_set_entry_text_column(GtkComboBox *combo_box, gint text_column) { (void)combo_box; (void)text_column; }

/* ------------------------------------------------------------------ */
/* Image                                                               */
/* ------------------------------------------------------------------ */
static GtkWidget *image_alloc(const char *icon, const char *file) {
    GtkWidget *w = gw_alloc(OKGTK_KIND_IMAGE);
    if (icon) w->icon_name = g_strdup(icon);
    if (file) {
        const char *base = strrchr(file, '/');
        base = base ? base + 1 : file;
        w->text = g_strdup(base);
    }
    return w;
}
GtkWidget *gtk_image_new(void) { return image_alloc(NULL, NULL); }
GtkWidget *gtk_image_new_from_icon_name(const gchar *icon_name, GtkIconSize size) {
    (void)size;
    return image_alloc(icon_name, NULL);
}
GtkWidget *gtk_image_new_from_file(const gchar *filename) { return image_alloc(NULL, filename); }
GtkWidget *gtk_image_new_from_stock(const gchar *stock_id, GtkIconSize size) {
    (void)size;
    return image_alloc(stock_id, NULL);
}
void gtk_image_set_from_icon_name(GtkImage *image, const gchar *icon_name, GtkIconSize size) {
    GtkWidget *w = (GtkWidget *)image;
    (void)size;
    if (w) { set_string(&w->icon_name, icon_name); okgtk_request_redraw(w); }
}
void gtk_image_set_from_file(GtkImage *image, const gchar *filename) {
    GtkWidget *w = (GtkWidget *)image;
    if (!w) return;
    const char *base = filename ? strrchr(filename, '/') : NULL;
    base = base ? base + 1 : filename;
    set_string(&w->text, base);
    okgtk_request_redraw(w);
}
void gtk_image_clear(GtkImage *image) {
    GtkWidget *w = (GtkWidget *)image;
    if (w) { set_string(&w->icon_name, NULL); set_string(&w->text, NULL); okgtk_request_redraw(w); }
}
void gtk_image_set_pixel_size(GtkImage *image, gint pixel_size) {
    GtkWidget *w = (GtkWidget *)image;
    if (w) { w->pixel_size = pixel_size > 0 ? pixel_size : 24; okgtk_request_redraw(w); }
}

/* ------------------------------------------------------------------ */
/* Dialog / MessageDialog                                              */
/* ------------------------------------------------------------------ */
static GtkWidget *dialog_alloc(const char *title) {
    GtkWidget *dlg = gw_alloc(OKGTK_KIND_DIALOG);
    register_top(dlg);
    dlg->default_w = 380;
    dlg->default_h = 200;
    if (title) dlg->text = g_strdup(title);
    dlg->dialog_content = box_alloc(GTK_ORIENTATION_VERTICAL, 8);
    dlg->dialog_content->parent = dlg;
    dlg->dialog_content->margin_start = 12;
    dlg->dialog_content->margin_end = 12;
    dlg->dialog_content->margin_top = 12;
    dlg->dialog_content->margin_bottom = 4;
    dlg->dialog_action = box_alloc(GTK_ORIENTATION_HORIZONTAL, 8);
    dlg->dialog_action->parent = dlg;
    dlg->dialog_action->margin_start = 12;
    dlg->dialog_action->margin_end = 12;
    dlg->dialog_action->margin_top = 4;
    dlg->dialog_action->margin_bottom = 12;
    dlg->dialog_default_response = 0;
    return dlg;
}
static void dialog_button_clicked(GtkButton *button, gpointer user_data) {
    GtkWidget *btn = (GtkWidget *)button;
    GtkWidget *dlg = (GtkWidget *)user_data;
    if (btn && dlg) gtk_dialog_response((GtkDialog *)dlg, btn->response_id);
}
static void dialog_add_action_button(GtkWidget *dlg, const char *label, int response_id) {
    GtkWidget *btn = gtk_button_new_with_label(label ? label : "");
    btn->response_id = response_id;
    g_signal_connect(btn, "clicked", G_CALLBACK(dialog_button_clicked), dlg);
    gtk_box_pack_start((GtkBox *)dlg->dialog_action, btn, FALSE, FALSE, 0);
}
GtkWidget *gtk_dialog_new(void) {
    GtkWidget *dlg = dialog_alloc("");
    dlg->default_w = 360;
    dlg->default_h = 180;
    return dlg;
}
GtkWidget *gtk_dialog_new_with_buttons(const gchar *title, GtkWindow *parent, GtkDialogFlags flags,
                                       const gchar *first_button_text, ...) {
    (void)flags;
    GtkWidget *dlg = dialog_alloc(title ? title : "");
    if (parent) dlg->transient = (GtkWidget *)parent;
    va_list ap;
    va_start(ap, first_button_text);
    const gchar *text = first_button_text;
    while (text) {
        int response_id = va_arg(ap, int);
        dialog_add_action_button(dlg, text, response_id);
        text = va_arg(ap, const gchar *);
    }
    va_end(ap);
    return dlg;
}
void gtk_dialog_add_button(GtkDialog *dialog, const gchar *button_text, gint response_id) {
    GtkWidget *dlg = (GtkWidget *)dialog;
    if (!dlg || dlg->kind != OKGTK_KIND_DIALOG) return;
    dialog_add_action_button(dlg, button_text, response_id);
    okgtk_request_redraw(dlg);
}
void gtk_dialog_add_action_widget(GtkDialog *dialog, GtkWidget *child, gint response_id) {
    GtkWidget *dlg = (GtkWidget *)dialog;
    if (!dlg || !child) return;
    child->response_id = response_id;
    if (child->kind == OKGTK_KIND_BUTTON || child->kind == OKGTK_KIND_TOGGLE_BUTTON)
        g_signal_connect(child, "clicked", G_CALLBACK(dialog_button_clicked), dlg);
    gtk_box_pack_start((GtkBox *)dlg->dialog_action, child, FALSE, FALSE, 0);
    okgtk_request_redraw(dlg);
}
GtkWidget *gtk_dialog_get_content_area(GtkDialog *dialog) {
    GtkWidget *dlg = (GtkWidget *)dialog;
    return dlg ? dlg->dialog_content : NULL;
}
GtkWidget *gtk_dialog_get_action_area(GtkDialog *dialog) {
    GtkWidget *dlg = (GtkWidget *)dialog;
    return dlg ? dlg->dialog_action : NULL;
}
void gtk_dialog_response(GtkDialog *dialog, gint response_id) {
    GtkWidget *dlg = (GtkWidget *)dialog;
    if (!dlg) return;
    dlg->response_id = response_id;
    dlg->response_received = 1;
    okgtk_emit_response(dlg, response_id);
    if (dlg->modal_running) dlg->modal_done = 1;
    g_dirty = 1;
}
void gtk_dialog_set_default_response(GtkDialog *dialog, gint response_id) {
    GtkWidget *dlg = (GtkWidget *)dialog;
    if (dlg) dlg->dialog_default_response = response_id;
}
void gtk_dialog_set_alternative_button_order_from_array(GtkDialog *dialog, gint n_params, gint *new_order) {
    (void)dialog; (void)n_params; (void)new_order;
}
gint gtk_dialog_run(GtkDialog *dialog) {
    GtkWidget *dlg = (GtkWidget *)dialog;
    if (!dlg || dlg->kind != OKGTK_KIND_DIALOG) return GTK_RESPONSE_NONE;
    dlg->response_received = 0;
    dlg->modal_done = 0;
    dlg->modal_running = 1;
    gtk_widget_show_all(dlg);
    while (!dlg->modal_done && !dlg->closed) {
        gtk_main_iteration_do(TRUE);
        if (g_quit_flag) break;
    }
    dlg->modal_running = 0;
    if (!dlg->closed) {
        dlg->shown = 0;
        if (dlg->uictx) dlg->uictx->running = 0;
        if (dlg->okwin) ok_window_hide(dlg->okwin);
        g_dirty = 1;
    }
    int resp = dlg->response_received ? dlg->response_id : GTK_RESPONSE_DELETE_EVENT;
    return resp;
}

static GtkWidget *create_message_dialog(GtkWindow *parent, GtkMessageType type, GtkButtonsType buttons, const char *message) {
    const char *title = "信息";
    const char *icon = "dialog-information";
    if (type == GTK_MESSAGE_WARNING) { title = "警告"; icon = "dialog-warning"; }
    else if (type == GTK_MESSAGE_QUESTION) { title = "确认"; icon = "dialog-question"; }
    else if (type == GTK_MESSAGE_ERROR) { title = "错误"; icon = "dialog-error"; }
    GtkWidget *dlg = dialog_alloc(title);
    if (parent) dlg->transient = (GtkWidget *)parent;
    GtkWidget *row = box_alloc(GTK_ORIENTATION_HORIZONTAL, 12);
    GtkWidget *img = gtk_image_new_from_icon_name(icon, GTK_ICON_SIZE_DIALOG);
    img->pixel_size = 36;
    img->valign = GTK_ALIGN_START;
    GtkWidget *label = gtk_label_new(message ? message : "");
    label->hexpand = 1;
    label->valign = GTK_ALIGN_START;
    gtk_box_pack_start((GtkBox *)row, img, FALSE, FALSE, 0);
    gtk_box_pack_start((GtkBox *)row, label, TRUE, TRUE, 0);
    gtk_box_pack_start((GtkBox *)dlg->dialog_content, row, FALSE, FALSE, 0);
    if (buttons == GTK_BUTTONS_OK) dialog_add_action_button(dlg, "确定", GTK_RESPONSE_OK);
    else if (buttons == GTK_BUTTONS_CLOSE) dialog_add_action_button(dlg, "关闭", GTK_RESPONSE_CLOSE);
    else if (buttons == GTK_BUTTONS_CANCEL) dialog_add_action_button(dlg, "取消", GTK_RESPONSE_CANCEL);
    else if (buttons == GTK_BUTTONS_YES_NO) {
        dialog_add_action_button(dlg, "是", GTK_RESPONSE_YES);
        dialog_add_action_button(dlg, "否", GTK_RESPONSE_NO);
    } else if (buttons == GTK_BUTTONS_OK_CANCEL) {
        dialog_add_action_button(dlg, "确定", GTK_RESPONSE_OK);
        dialog_add_action_button(dlg, "取消", GTK_RESPONSE_CANCEL);
    }
    int tw = text_width(message ? message : "");
    int ww = tw + 110;
    if (ww < 340) ww = 340;
    if (ww > 620) ww = 620;
    dlg->default_w = ww;
    int lines = 1;
    if (message) for (const char *p = message; *p; p++) if (*p == '\n') lines++;
    int hh = 116 + (lines - 1) * (font_px() + 6);
    if (hh < 150) hh = 150;
    dlg->default_h = hh;
    return dlg;
}
GtkWidget *okgtk_dialog_message(GtkWidget *parent, GtkDialogFlags flags, GtkMessageType type, GtkButtonsType buttons, const char *message) {
    (void)flags;
    return create_message_dialog((GtkWindow *)parent, type, buttons, message);
}
GtkWidget *gtk_message_dialog_new(GtkWindow *parent, GtkDialogFlags flags,
                                  GtkMessageType type, GtkButtonsType buttons,
                                  const gchar *message_format, ...) {
    (void)flags;
    char *msg = NULL;
    if (message_format) {
        va_list ap;
        va_start(ap, message_format);
        msg = g_strdup_vprintf(message_format, ap);
        va_end(ap);
    }
    GtkWidget *dlg = create_message_dialog(parent, type, buttons, msg ? msg : "");
    g_free(msg);
    return dlg;
}
GtkWidget *gtk_message_dialog_new_with_markup(GtkWindow *parent, GtkDialogFlags flags,
                                              GtkMessageType type, GtkButtonsType buttons,
                                              const gchar *message_format, ...) {
    (void)flags;
    char *msg = NULL;
    if (message_format) {
        va_list ap;
        va_start(ap, message_format);
        msg = g_strdup_vprintf(message_format, ap);
        va_end(ap);
    }
    char *plain = strip_markup(msg ? msg : "");
    GtkWidget *dlg = create_message_dialog(parent, type, buttons, plain);
    g_free(plain);
    g_free(msg);
    return dlg;
}
void gtk_message_dialog_set_markup(GtkMessageDialog *message_dialog, const gchar *str) { (void)message_dialog; (void)str; }
void gtk_message_dialog_format_secondary_text(GtkMessageDialog *message_dialog, const gchar *message_format, ...) {
    (void)message_dialog;
    (void)message_format;
}

/* ------------------------------------------------------------------ */
/* Misc compatibility no-ops                                           */
/* ------------------------------------------------------------------ */
GtkAccelGroup *gtk_accel_group_new(void) { return g_malloc0(16); }
void gtk_widget_add_accelerator(GtkWidget *widget, const gchar *accel_signal,
                                GtkAccelGroup *accel_group, guint accel_key,
                                guint accel_mods, guint accel_flags) {
    (void)widget; (void)accel_signal; (void)accel_group; (void)accel_key; (void)accel_mods; (void)accel_flags;
}

/* ------------------------------------------------------------------ */
/* Object properties (g_object_new/set/get)                            */
/* ------------------------------------------------------------------ */
static GtkWidget *new_by_type(GType t) {
    switch (t) {
        case GTK_TYPE_WINDOW: return gtk_window_new(GTK_WINDOW_TOPLEVEL);
        case GTK_TYPE_BUTTON: return gtk_button_new();
        case GTK_TYPE_TOGGLE_BUTTON: return gtk_toggle_button_new();
        case GTK_TYPE_CHECK_BUTTON: return gtk_check_button_new();
        case GTK_TYPE_RADIO_BUTTON: return gtk_radio_button_new(NULL);
        case GTK_TYPE_LABEL: return gtk_label_new("");
        case GTK_TYPE_ENTRY: return gtk_entry_new();
        case GTK_TYPE_BOX: return gtk_box_new(GTK_ORIENTATION_VERTICAL, 0);
        case GTK_TYPE_GRID: return gtk_grid_new();
        case GTK_TYPE_FIXED: return gtk_fixed_new();
        case GTK_TYPE_FRAME: return gtk_frame_new(NULL);
        case GTK_TYPE_SEPARATOR: return gtk_separator_new(GTK_ORIENTATION_HORIZONTAL);
        case GTK_TYPE_SWITCH: return gtk_switch_new();
        case GTK_TYPE_PROGRESS_BAR: return gtk_progress_bar_new();
        case GTK_TYPE_SCALE: return gtk_scale_new_with_range(GTK_ORIENTATION_HORIZONTAL, 0, 100, 1);
        case GTK_TYPE_NOTEBOOK: return gtk_notebook_new();
        case GTK_TYPE_COMBO_BOX_TEXT: return gtk_combo_box_text_new();
        case GTK_TYPE_SCROLLED_WINDOW: return gtk_scrolled_window_new(NULL, NULL);
        case GTK_TYPE_IMAGE: return gtk_image_new();
        case GTK_TYPE_DIALOG: return gtk_dialog_new();
        case GTK_TYPE_MESSAGE_DIALOG: return dialog_alloc("");
        default: return NULL;
    }
}

static void set_prop_va(GObject *obj, const char *name, va_list *ap) {
    if (!obj || !name) return;
    GObject *o = obj;
    GtkWidget *w = (GtkWidget *)obj;
    if (strcmp(name, "title") == 0) {
        const char *s = va_arg(*ap, const char *);
        if (w->kind == OKGTK_KIND_WINDOW || w->kind == OKGTK_KIND_DIALOG) gtk_window_set_title((GtkWindow *)w, s);
    } else if (strcmp(name, "label") == 0) {
        const char *s = va_arg(*ap, const char *);
        if (w->kind == OKGTK_KIND_LABEL) gtk_label_set_text((GtkLabel *)w, s);
        else if (w->kind == OKGTK_KIND_BUTTON || w->kind == OKGTK_KIND_TOGGLE_BUTTON) gtk_button_set_label((GtkButton *)w, s);
        else if (w->kind == OKGTK_KIND_FRAME) gtk_frame_set_label((GtkFrame *)w, s);
        else if (w->kind == OKGTK_KIND_CHECK_BUTTON || w->kind == OKGTK_KIND_RADIO_BUTTON) { set_string(&w->text, s ? s : ""); okgtk_request_redraw(w); }
    } else if (strcmp(name, "text") == 0) {
        const char *s = va_arg(*ap, const char *);
        if (w->kind == OKGTK_KIND_ENTRY) gtk_entry_set_text((GtkEntry *)w, s);
        else if (w->kind == OKGTK_KIND_LABEL) gtk_label_set_text((GtkLabel *)w, s);
        else if (w->kind == OKGTK_KIND_PROGRESS_BAR) gtk_progress_bar_set_text((GtkProgressBar *)w, s);
        else if (w->kind == OKGTK_KIND_BUTTON || w->kind == OKGTK_KIND_TOGGLE_BUTTON) gtk_button_set_label((GtkButton *)w, s);
    } else if (strcmp(name, "icon-name") == 0) {
        const char *s = va_arg(*ap, const char *);
        if (w->kind == OKGTK_KIND_IMAGE) gtk_image_set_from_icon_name((GtkImage *)w, s, GTK_ICON_SIZE_BUTTON);
        else set_string(&w->icon_name, s);
    } else if (strcmp(name, "placeholder-text") == 0) {
        const char *s = va_arg(*ap, const char *);
        if (w->kind == OKGTK_KIND_ENTRY) gtk_entry_set_placeholder_text((GtkEntry *)w, s);
    } else if (strcmp(name, "default-width") == 0) {
        int v = va_arg(*ap, int);
        if (w->kind == OKGTK_KIND_WINDOW || w->kind == OKGTK_KIND_DIALOG) w->default_w = v;
    } else if (strcmp(name, "default-height") == 0) {
        int v = va_arg(*ap, int);
        if (w->kind == OKGTK_KIND_WINDOW || w->kind == OKGTK_KIND_DIALOG) w->default_h = v;
    } else if (strcmp(name, "width-request") == 0) {
        int v = va_arg(*ap, int); gtk_widget_set_size_request(w, v, w->height_req);
    } else if (strcmp(name, "height-request") == 0) {
        int v = va_arg(*ap, int); gtk_widget_set_size_request(w, w->width_req, v);
    } else if (strcmp(name, "margin-start") == 0) { int v = va_arg(*ap, int); gtk_widget_set_margin_start(w, v); }
    else if (strcmp(name, "margin-end") == 0) { int v = va_arg(*ap, int); gtk_widget_set_margin_end(w, v); }
    else if (strcmp(name, "margin-top") == 0) { int v = va_arg(*ap, int); gtk_widget_set_margin_top(w, v); }
    else if (strcmp(name, "margin-bottom") == 0) { int v = va_arg(*ap, int); gtk_widget_set_margin_bottom(w, v); }
    else if (strcmp(name, "spacing") == 0) {
        int v = va_arg(*ap, int);
        if (w->kind == OKGTK_KIND_BOX) gtk_box_set_spacing((GtkBox *)w, v);
        else if (w->kind == OKGTK_KIND_GRID) gtk_grid_set_row_spacing((GtkGrid *)w, (guint)v);
    } else if (strcmp(name, "orientation") == 0) {
        int v = va_arg(*ap, int); w->orientation = (GtkOrientation)v;
        if (w->kind == OKGTK_KIND_SEPARATOR) w->okw = w->okw;
        okgtk_request_redraw(w);
    } else if (strcmp(name, "active") == 0) {
        int v = va_arg(*ap, int);
        if (w->kind == OKGTK_KIND_TOGGLE_BUTTON || w->kind == OKGTK_KIND_CHECK_BUTTON || w->kind == OKGTK_KIND_RADIO_BUTTON)
            gtk_toggle_button_set_active((GtkToggleButton *)w, v);
        else if (w->kind == OKGTK_KIND_SWITCH) gtk_switch_set_active((GtkSwitch *)w, v);
        else w->active_flag = v ? 1 : 0;
    } else if (strcmp(name, "visible") == 0) { int v = va_arg(*ap, int); gtk_widget_set_visible(w, v); }
    else if (strcmp(name, "sensitive") == 0) { int v = va_arg(*ap, int); gtk_widget_set_sensitive(w, v); }
    else if (strcmp(name, "can-focus") == 0) { int v = va_arg(*ap, int); gtk_widget_set_can_focus(w, v); }
    else if (strcmp(name, "hexpand") == 0) { int v = va_arg(*ap, int); w->hexpand = v ? 1 : 0; }
    else if (strcmp(name, "vexpand") == 0) { int v = va_arg(*ap, int); w->vexpand = v ? 1 : 0; }
    else if (strcmp(name, "halign") == 0) { int v = va_arg(*ap, int); w->halign = (GtkAlign)v; }
    else if (strcmp(name, "valign") == 0) { int v = va_arg(*ap, int); w->valign = (GtkAlign)v; }
    else if (strcmp(name, "resizable") == 0) { int v = va_arg(*ap, int); w->resizable = v ? 1 : 0; }
    else if (strcmp(name, "decorated") == 0) { int v = va_arg(*ap, int); w->decorated = v ? 1 : 0; }
    else if (strcmp(name, "width-chars") == 0) {
        int v = va_arg(*ap, int);
        if (w->kind == OKGTK_KIND_ENTRY) gtk_entry_set_width_chars((GtkEntry *)w, v);
    } else if (strcmp(name, "pixel-size") == 0) {
        int v = va_arg(*ap, int);
        if (w->kind == OKGTK_KIND_IMAGE) gtk_image_set_pixel_size((GtkImage *)w, v);
    } else if (strcmp(name, "value") == 0) {
        double v = va_arg(*ap, double);
        if (w->kind == OKGTK_KIND_SCALE) gtk_range_set_value((GtkRange *)w, v);
    } else if (strcmp(name, "fraction") == 0) {
        double v = va_arg(*ap, double);
        if (w->kind == OKGTK_KIND_PROGRESS_BAR) gtk_progress_bar_set_fraction((GtkProgressBar *)w, v);
    } else if (strcmp(name, "xalign") == 0) {
        double v = va_arg(*ap, double);
        if (w->kind == OKGTK_KIND_LABEL) w->label_xalign = (float)v;
    } else if (strcmp(name, "yalign") == 0) {
        (void)va_arg(*ap, double);
    } else if (strcmp(name, "show-text") == 0) {
        int v = va_arg(*ap, int);
        if (w->kind == OKGTK_KIND_PROGRESS_BAR) w->show_text = v;
    } else if (strcmp(name, "use-underline") == 0) {
        (void)va_arg(*ap, int);
    } else if (strcmp(name, "application") == 0) {
        GtkApplication *app = va_arg(*ap, GtkApplication *);
        if (w->kind == OKGTK_KIND_WINDOW) w->app = app;
    } else if (strcmp(name, "name") == 0) {
        (void)va_arg(*ap, const char *);
    } else {
        g_warning("g_object_set: unsupported property '%s' (ignored, remaining properties skipped)", name);
        /* cannot know the vararg type; stop safely by returning from caller loop */
        g_object_set_data(o, "__okgtk_prop_stop__", (gpointer)1);
    }
}

gpointer okgtk_object_new(GType type, const char *first_name, va_list ap) {
    if (type == GTK_TYPE_APPLICATION) {
        GtkApplication *app = gtk_application_new(NULL, 0);
        /* typically no properties for application */
        (void)first_name;
        return app;
    }
    GtkWidget *w = new_by_type(type);
    if (!w) {
        g_warning("g_object_new: unsupported type %lu", (unsigned long)type);
        return NULL;
    }
    va_list copy;
    va_copy(copy, ap);
    const char *name = first_name;
    while (name) {
        set_prop_va((GObject *)w, name, &copy);
        if (g_object_get_data((GObject *)w, "__okgtk_prop_stop__")) break;
        name = va_arg(copy, const char *);
    }
    va_end(copy);
    return w;
}

void okgtk_object_set(GObject *obj, const char *first_name, va_list ap) {
    if (!obj || !first_name) return;
    va_list copy;
    va_copy(copy, ap);
    const char *name = first_name;
    while (name) {
        set_prop_va(obj, name, &copy);
        if (g_object_get_data(obj, "__okgtk_prop_stop__")) break;
        name = va_arg(copy, const char *);
    }
    va_end(copy);
}

void okgtk_object_get(GObject *obj, const char *first_name, va_list ap) {
    if (!obj || !first_name) return;
    GtkWidget *w = (GtkWidget *)obj;
    const char *name = first_name;
    while (name) {
        gpointer out = va_arg(ap, gpointer);
        if (!out) { name = va_arg(ap, const char *); continue; }
        if (strcmp(name, "title") == 0) {
            gchar **dst = out;
            *dst = g_strdup(w->text ? w->text : "");
        } else if (strcmp(name, "label") == 0) {
            gchar **dst = out;
            *dst = g_strdup(w->text ? w->text : "");
        } else if (strcmp(name, "text") == 0) {
            gchar **dst = out;
            const char *src = "";
            if (w->kind == OKGTK_KIND_ENTRY && w->okw) src = w->okw->text;
            else if (w->text) src = w->text;
            *dst = g_strdup(src);
        } else if (strcmp(name, "active") == 0) {
            *(gint *)out = w->active_flag;
        } else if (strcmp(name, "visible") == 0) {
            *(gint *)out = w->visible;
        } else if (strcmp(name, "sensitive") == 0) {
            *(gint *)out = w->sensitive;
        } else if (strcmp(name, "can-focus") == 0) {
            *(gint *)out = w->can_focus;
        } else if (strcmp(name, "hexpand") == 0) {
            *(gint *)out = w->hexpand;
        } else if (strcmp(name, "vexpand") == 0) {
            *(gint *)out = w->vexpand;
        } else if (strcmp(name, "width-request") == 0) {
            *(gint *)out = w->width_req;
        } else if (strcmp(name, "height-request") == 0) {
            *(gint *)out = w->height_req;
        } else if (strcmp(name, "default-width") == 0) {
            *(gint *)out = w->default_w;
        } else if (strcmp(name, "default-height") == 0) {
            *(gint *)out = w->default_h;
        } else if (strcmp(name, "margin-start") == 0) {
            *(gint *)out = w->margin_start;
        } else if (strcmp(name, "margin-end") == 0) {
            *(gint *)out = w->margin_end;
        } else if (strcmp(name, "margin-top") == 0) {
            *(gint *)out = w->margin_top;
        } else if (strcmp(name, "margin-bottom") == 0) {
            *(gint *)out = w->margin_bottom;
        } else if (strcmp(name, "spacing") == 0) {
            *(gint *)out = w->spacing;
        } else if (strcmp(name, "orientation") == 0) {
            *(gint *)out = w->orientation;
        } else if (strcmp(name, "halign") == 0) {
            *(gint *)out = w->halign;
        } else if (strcmp(name, "valign") == 0) {
            *(gint *)out = w->valign;
        } else if (strcmp(name, "resizable") == 0) {
            *(gint *)out = w->resizable;
        } else if (strcmp(name, "decorated") == 0) {
            *(gint *)out = w->decorated;
        } else if (strcmp(name, "value") == 0) {
            *(gdouble *)out = w->range_value;
        } else if (strcmp(name, "fraction") == 0) {
            *(gdouble *)out = w->fraction;
        } else {
            g_warning("g_object_get: unsupported property '%s'", name);
        }
        name = va_arg(ap, const char *);
    }
}


/* ------------------------------------------------------------------ */
/* Expander, Revealer, Stack, HeaderBar, SpinButton                    */
/* ------------------------------------------------------------------ */
/* GtkExpander */
GtkWidget *gtk_expander_new(const gchar *label) {
    GtkWidget *w = gw_alloc(OKGTK_KIND_EXPANDER);
    w->text = g_strdup(label ? label : "");
    return w;
}
GtkWidget *gtk_expander_new_with_mnemonic(const gchar *label) {
    return gtk_expander_new(label);
}
void gtk_expander_set_expanded(GtkExpander *expander, gboolean expanded) {
    GtkWidget *w = (GtkWidget *)expander;
    if (!w) return;
    if (w->expanded != (expanded ? 1 : 0)) {
        w->expanded = expanded ? 1 : 0;
        okgtk_emit_notify((GObject *)w, "expanded");
    }
    okgtk_request_redraw(w);
}
gboolean gtk_expander_get_expanded(GtkExpander *expander) {
    GtkWidget *w = (GtkWidget *)expander;
    return (w && w->expanded) ? TRUE : FALSE;
}
void gtk_expander_set_label(GtkExpander *expander, const gchar *label) {
    GtkWidget *w = (GtkWidget *)expander;
    if (!w) return;
    set_string(&w->text, label);
    okgtk_request_redraw(w);
}
const gchar *gtk_expander_get_label(GtkExpander *expander) {
    GtkWidget *w = (GtkWidget *)expander;
    return w && w->text ? w->text : "";
}

/* GtkRevealer */
GtkWidget *gtk_revealer_new(void) {
    return gw_alloc(OKGTK_KIND_REVEALER);
}
void gtk_revealer_set_reveal_child(GtkRevealer *revealer, gboolean reveal_child) {
    GtkWidget *w = (GtkWidget *)revealer;
    if (!w) return;
    int v = reveal_child ? 1 : 0;
    if (w->reveal_child != v) {
        w->reveal_child = v;
        okgtk_emit_notify((GObject *)w, "reveal-child");
    }
    okgtk_request_redraw(w);
}
gboolean gtk_revealer_get_reveal_child(GtkRevealer *revealer) {
    GtkWidget *w = (GtkWidget *)revealer;
    return (w && w->reveal_child) ? TRUE : FALSE;
}
void gtk_revealer_set_transition_type(GtkRevealer *revealer, gint transition) { (void)revealer; (void)transition; }
void gtk_revealer_set_transition_duration(GtkRevealer *revealer, guint duration) { (void)revealer; (void)duration; }

/* GtkStack */
GtkWidget *gtk_stack_new(void) {
    GtkWidget *w = gw_alloc(OKGTK_KIND_STACK);
    w->nb_current = 0;
    return w;
}
static int stack_add_page(GtkWidget *w, GtkWidget *child, const gchar *name, const gchar *title) {
    if (!w || !child || w->n_pages >= 16) return -1;
    OkGtkPage *p = &w->pages[w->n_pages];
    p->child = child;
    p->id = g_strdup(name ? name : "");
    p->title = g_strdup(title ? title : (name ? name : ""));
    int idx = w->n_pages++;
    child->parent = w;
    if (w->n_pages == 1) w->nb_current = idx;
    GtkWidget *top = okgtk_window_of(w);
    if (top && top->shown && top->uictx) okgtk_realize_tree(child, top->uictx);
    okgtk_request_redraw(w);
    return idx;
}
void gtk_stack_add_named(GtkStack *stack, GtkWidget *child, const gchar *name) {
    stack_add_page((GtkWidget *)stack, child, name, NULL);
}
void gtk_stack_add_titled(GtkStack *stack, GtkWidget *child, const gchar *name, const gchar *title) {
    stack_add_page((GtkWidget *)stack, child, name, title);
}
static int stack_page_by_name(GtkWidget *w, const char *name) {
    if (!w || !name) return -1;
    for (int i = 0; i < w->n_pages; i++)
        if (w->pages[i].id && strcmp(w->pages[i].id, name) == 0) return i;
    return -1;
}
void gtk_stack_set_visible_child_name(GtkStack *stack, const gchar *name) {
    GtkWidget *w = (GtkWidget *)stack;
    if (!w) return;
    int idx = stack_page_by_name(w, name);
    if (idx < 0 || idx == w->nb_current) return;
    w->nb_current = idx;
    okgtk_emit_notify((GObject *)w, "visible-child");
    okgtk_emit_notify((GObject *)w, "visible-child-name");
    okgtk_request_redraw(w);
}
const gchar *gtk_stack_get_visible_child_name(GtkStack *stack) {
    GtkWidget *w = (GtkWidget *)stack;
    if (!w || w->n_pages == 0) return NULL;
    int cur = w->nb_current;
    if (cur < 0 || cur >= w->n_pages) cur = 0;
    return w->pages[cur].id;
}
void gtk_stack_set_visible_child(GtkStack *stack, GtkWidget *child) {
    GtkWidget *w = (GtkWidget *)stack;
    if (!w || !child) return;
    for (int i = 0; i < w->n_pages; i++) {
        if (w->pages[i].child == child) {
            if (w->nb_current != i) {
                w->nb_current = i;
                okgtk_emit_notify((GObject *)w, "visible-child");
                okgtk_emit_notify((GObject *)w, "visible-child-name");
                okgtk_request_redraw(w);
            }
            return;
        }
    }
}
GtkWidget *gtk_stack_get_visible_child(GtkStack *stack) {
    GtkWidget *w = (GtkWidget *)stack;
    if (!w || w->n_pages == 0) return NULL;
    int cur = w->nb_current;
    if (cur < 0 || cur >= w->n_pages) cur = 0;
    return w->pages[cur].child;
}
void gtk_stack_set_transition_type(GtkStack *stack, gint transition) { (void)stack; (void)transition; }
void gtk_stack_set_transition_duration(GtkStack *stack, guint duration) { (void)stack; (void)duration; }

GtkWidget *gtk_stack_switcher_new(void) {
    return gw_alloc(OKGTK_KIND_STACK_SWITCHER);
}
void gtk_stack_switcher_set_stack(GtkStackSwitcher *switcher, GtkStack *stack) {
    GtkWidget *sw = (GtkWidget *)switcher;
    if (!sw) return;
    sw->target = (GtkWidget *)stack;
    stack_switcher_rebuild(sw, 1);
    okgtk_request_redraw(sw);
}
GtkStack *gtk_stack_switcher_get_stack(GtkStackSwitcher *switcher) {
    GtkWidget *sw = (GtkWidget *)switcher;
    return sw ? (GtkStack *)sw->target : NULL;
}

/* GtkHeaderBar */
GtkWidget *gtk_header_bar_new(void) {
    return gw_alloc(OKGTK_KIND_HEADERBAR);
}
void gtk_header_bar_set_title(GtkHeaderBar *bar, const gchar *title) {
    GtkWidget *w = (GtkWidget *)bar;
    if (!w) return;
    set_string(&w->text, title);
    okgtk_request_redraw(w);
}
const gchar *gtk_header_bar_get_title(GtkHeaderBar *bar) {
    GtkWidget *w = (GtkWidget *)bar;
    return w && w->text ? w->text : NULL;
}
void gtk_header_bar_set_subtitle(GtkHeaderBar *bar, const gchar *subtitle) {
    GtkWidget *w = (GtkWidget *)bar;
    if (!w) return;
    set_string(&w->subtitle, subtitle);
    okgtk_request_redraw(w);
}
const gchar *gtk_header_bar_get_subtitle(GtkHeaderBar *bar) {
    GtkWidget *w = (GtkWidget *)bar;
    return w && w->subtitle ? w->subtitle : NULL;
}
void gtk_header_bar_set_show_close_button(GtkHeaderBar *bar, gboolean setting) {
    (void)bar; (void)setting;
}
static void header_bar_pack(GtkWidget *w, GtkWidget *child, int at_end) {
    if (!w || !child) return;
    okgtk_append_child(w, child);
    child->header_end = at_end;
    GtkWidget *top = okgtk_window_of(w);
    if (top && top->shown && top->uictx) okgtk_realize_tree(child, top->uictx);
    okgtk_request_redraw(w);
}
void gtk_header_bar_pack_start(GtkHeaderBar *bar, GtkWidget *child) {
    header_bar_pack((GtkWidget *)bar, child, 0);
}
void gtk_header_bar_pack_end(GtkHeaderBar *bar, GtkWidget *child) {
    header_bar_pack((GtkWidget *)bar, child, 1);
}
void gtk_header_bar_set_decoration_layout(GtkHeaderBar *bar, const gchar *layout) { (void)bar; (void)layout; }
void gtk_header_bar_set_custom_title(GtkHeaderBar *bar, GtkWidget *title_widget) {
    GtkWidget *w = (GtkWidget *)bar;
    if (!w) return;
    if (title_widget && title_widget->kind == OKGTK_KIND_LABEL && title_widget->text)
        set_string(&w->text, title_widget->text);
    okgtk_request_redraw(w);
}

/* GtkSpinButton */
static GtkWidget *spin_button_alloc(void) {
    GtkWidget *w = gw_alloc(OKGTK_KIND_SPIN_BUTTON);
    w->range_min = 0;
    w->range_max = 100;
    w->range_step = 1;
    w->range_value = 0;
    w->range_inited = 1;
    w->digits = 0;
    w->width_chars = 8;
    GtkWidget *entry = gtk_entry_new();
    entry->width_chars = 8;
    okgtk_append_child(w, entry);
    GtkWidget *up = gtk_button_new_with_label("▲");
    GtkWidget *down = gtk_button_new_with_label("▼");
    okgtk_append_child(w, up);
    okgtk_append_child(w, down);
    g_signal_connect(up, "clicked", G_CALLBACK(on_spin_up_clicked), w);
    g_signal_connect(down, "clicked", G_CALLBACK(on_spin_down_clicked), w);
    g_signal_connect(entry, "activate", G_CALLBACK(on_spin_entry_activate), w);
    spin_sync_text(w);
    return w;
}
GtkWidget *gtk_spin_button_new(GtkAdjustment *adjustment, gdouble climb_rate, guint digits) {
    (void)climb_rate;
    GtkWidget *w = spin_button_alloc();
    if (digits > 6) digits = 6;
    w->digits = (int)digits;
    if (adjustment) {
        double *a = (double *)adjustment;
        w->range_value = a[0]; w->range_min = a[1]; w->range_max = a[2];
        w->range_step = a[3] > 0 ? a[3] : 1;
    }
    if (w->range_max <= w->range_min) w->range_max = w->range_min + 1;
    spin_normalize(w);
    spin_sync_text(w);
    return w;
}
GtkWidget *gtk_spin_button_new_with_range(gdouble min, gdouble max, gdouble step) {
    if (max <= min) max = min + 1;
    GtkWidget *w = spin_button_alloc();
    w->range_min = min;
    w->range_max = max;
    w->range_step = step > 0 ? step : 1;
    if (step >= 1) w->digits = 0;
    else if (step >= 0.1) w->digits = 1;
    else w->digits = 2;
    w->range_value = min;
    spin_normalize(w);
    spin_sync_text(w);
    return w;
}
void gtk_spin_button_set_range(GtkSpinButton *spin_button, gdouble min, gdouble max) {
    GtkWidget *w = (GtkWidget *)spin_button;
    if (!w) return;
    if (max <= min) max = min + 1;
    w->range_min = min;
    w->range_max = max;
    spin_normalize(w);
    spin_sync_text(w);
    okgtk_request_redraw(w);
}
void gtk_spin_button_set_increments(GtkSpinButton *spin_button, gdouble step, gdouble page) {
    GtkWidget *w = (GtkWidget *)spin_button;
    (void)page;
    if (w && step > 0) w->range_step = step;
}
void gtk_spin_button_set_value(GtkSpinButton *spin_button, gdouble value) {
    GtkWidget *w = (GtkWidget *)spin_button;
    if (!w) return;
    double old = w->range_value;
    w->range_value = value;
    spin_normalize(w);
    spin_sync_text(w);
    if (w->range_value != old) okgtk_emit_void((GObject *)w, "value-changed");
    okgtk_request_redraw(w);
}
gdouble gtk_spin_button_get_value(GtkSpinButton *spin_button) {
    GtkWidget *w = (GtkWidget *)spin_button;
    return w ? w->range_value : 0.0;
}
gint gtk_spin_button_get_value_as_int(GtkSpinButton *spin_button) {
    GtkWidget *w = (GtkWidget *)spin_button;
    return w ? (gint)floor(w->range_value + 0.5) : 0;
}
void gtk_spin_button_set_digits(GtkSpinButton *spin_button, guint digits) {
    GtkWidget *w = (GtkWidget *)spin_button;
    if (!w) return;
    if (digits > 6) digits = 6;
    w->digits = (int)digits;
    spin_sync_text(w);
    okgtk_request_redraw(w);
}
guint gtk_spin_button_get_digits(GtkSpinButton *spin_button) {
    GtkWidget *w = (GtkWidget *)spin_button;
    return w ? (guint)w->digits : 0;
}
void gtk_spin_button_set_numeric(GtkSpinButton *spin_button, gboolean numeric) { (void)spin_button; (void)numeric; }
void gtk_spin_button_spin(GtkSpinButton *spin_button, gint direction, gdouble increment) {
    GtkWidget *w = (GtkWidget *)spin_button;
    if (!w) return;
    double old = w->range_value;
    switch (direction) {
        case GTK_SPIN_STEP_FORWARD: w->range_value += increment > 0 ? increment : w->range_step; break;
        case GTK_SPIN_STEP_BACKWARD: w->range_value -= increment > 0 ? increment : w->range_step; break;
        case GTK_SPIN_PAGE_FORWARD: w->range_value += w->range_step * 10; break;
        case GTK_SPIN_PAGE_BACKWARD: w->range_value -= w->range_step * 10; break;
        case GTK_SPIN_HOME: w->range_value = w->range_min; break;
        case GTK_SPIN_END: w->range_value = w->range_max; break;
        default: w->range_value += increment; break;
    }
    spin_normalize(w);
    spin_sync_text(w);
    if (w->range_value != old) okgtk_emit_void((GObject *)w, "value-changed");
    okgtk_request_redraw(w);
}
void gtk_spin_button_update(GtkSpinButton *spin_button) {
    GtkWidget *w = (GtkWidget *)spin_button;
    if (!w || w->n_children < 1) return;
    on_spin_entry_activate(GTK_ENTRY(w->children[0]), w);
}
void gtk_spin_button_set_width_chars(GtkSpinButton *spin_button, gint n_chars) {
    GtkWidget *w = (GtkWidget *)spin_button;
    if (!w || n_chars < 1) return;
    w->width_chars = n_chars;
    if (w->n_children > 0 && w->children[0]) w->children[0]->width_chars = n_chars;
    okgtk_request_redraw(w);
}
void gtk_spin_button_set_alignment(GtkSpinButton *spin_button, gfloat xalign, gfloat yalign) {
    (void)spin_button; (void)xalign; (void)yalign;
}
