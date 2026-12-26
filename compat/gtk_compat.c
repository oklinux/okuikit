/* gtk_compat.c — GTK3 source-level compatibility layer on top of okuikit */
#include "gtk_internal.h"
#include <math.h>
#include <unistd.h>
#include <dirent.h>
#include <sys/stat.h>
#include <limits.h>
#include <time.h>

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
static void okgtk_apply_size_groups(void);
static int g_radio_next_id = 100;

static int gtk_on_close_request(OkUiContext *ctx);

/* tree view / text view helpers (implemented at the end of this file) */
static void draw_treeview_custom(OkWidget *ow, OkUiContext *ctx, OkSurface *s);
static void draw_textview_custom(OkWidget *ow, OkUiContext *ctx, OkSurface *s);
static void draw_paned_custom(OkWidget *ow, OkUiContext *ctx, OkSurface *s);
static void draw_list_box_custom(OkWidget *ow, OkUiContext *ctx, OkSurface *s);
static void draw_list_row_custom(OkWidget *ow, OkUiContext *ctx, OkSurface *s);
static void draw_flow_box_custom(OkWidget *ow, OkUiContext *ctx, OkSurface *s);
static void draw_flow_child_custom(OkWidget *ow, OkUiContext *ctx, OkSurface *s);
static void draw_action_bar_custom(OkWidget *ow, OkUiContext *ctx, OkSurface *s);
static void draw_info_bar_custom(OkWidget *ow, OkUiContext *ctx, OkSurface *s);
static void draw_search_bar_custom(OkWidget *ow, OkUiContext *ctx, OkSurface *s);
static void draw_spinner_custom(OkWidget *ow, OkUiContext *ctx, OkSurface *s);
static void draw_level_bar_custom(OkWidget *ow, OkUiContext *ctx, OkSurface *s);
static void draw_statusbar_custom(OkWidget *ow, OkUiContext *ctx, OkSurface *s);
static void on_paned_down_cb(OkWidget *ow, int x, int y);
static void on_paned_move_cb(OkWidget *ow, int x, int y);
static void on_paned_up_cb(OkWidget *ow, int x, int y);
static void on_list_row_down_cb(OkWidget *ow, int x, int y);
static void on_flow_child_down_cb(OkWidget *ow, int x, int y);
static void on_info_button_clicked_cb(OkWidget *ow);
static void on_info_close_clicked_cb(OkWidget *ow);
static void listbox_select_row_internal(GtkWidget *box, GtkWidget *row, gboolean emit);
static void flowbox_select_child_internal(GtkWidget *box, GtkWidget *child, gboolean emit);
static void on_treeview_select_cb(OkWidget *ow);
static void on_treeview_key_cb(OkWidget *ow, int key, uint32_t cp);
static void on_textview_key_cb(OkWidget *ow, int key, uint32_t cp);
static void on_textview_mouse_down_cb(OkWidget *ow, int x, int y);
static int on_textview_wheel_cb(OkWidget *ow, int x, int y, int delta);
static int treeview_natural_width(GtkWidget *w);
static void treeview_emit_row_activated(GtkWidget *view);
static void treeview_emit_selection_changed(GtkWidget *view);
static void treeview_ensure_visible(GtkWidget *view);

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
    if (w->kind == OKGTK_KIND_TREE_VIEW) {
        if (w->tree_model) g_object_unref(w->tree_model);
        for (int i = 0; i < w->n_tree_columns; i++)
            if (w->tree_columns[i]) g_object_unref(w->tree_columns[i]);
        g_free(w->tree_columns);
        if (w->tree_selection) g_object_unref(w->tree_selection);
    } else if (w->kind == OKGTK_KIND_TEXT_VIEW) {
        if (w->text_buffer) g_object_unref(w->text_buffer);
    }
    if (w->spinner_timer) g_source_remove(w->spinner_timer);
    for (int i = 0; i < w->n_status_contexts; i++) g_free(w->status_contexts[i]);
    for (int i = 0; i < w->n_status_messages; i++) g_free(w->status_messages[i]);
    for (int i = 0; i < w->n_level_offsets; i++) g_free(w->level_offset_names[i]);
    set_string(&w->text, NULL);
    set_string(&w->subtitle, NULL);
    set_string(&w->icon_name, NULL);
    g_free(w->widget_name);
    g_free(w->tooltip_text);
    g_free(w->tooltip_markup);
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
    w->entry_visibility = 1;
    w->entry_has_frame = 1;
    w->entry_pulse_step = 0.1;
    w->entry_invisible_char = '*';
    w->label_yalign = 0.5f;
    w->label_wrap_mode = 2;
    w->combo_focus_on_click = 1;
    w->combo_button_sensitivity = 1;
    w->combo_popup_fixed_width = 1;
    w->combo_row_span = 1;
    w->combo_col_span = 1;
    w->win_opacity = 1.0;
    w->win_deletable = 1;
    w->win_accept_focus = 1;
    w->win_focus_on_map = 1;
    w->win_gravity = 5;
    w->win_type_hint = 0;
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
    w->editable = 1;
    w->cursor_visible = 1;
    w->headers_visible = 1;
    w->sel_row = -1;
    w->tv_show_expanders = 1;
    w->tv_single_click = 1;
    w->tv_search_enabled = 1;
    w->last_click_row = -1;
    w->paned_pos = -1;
    w->selectable = 1;
    w->activatable = 1;
    w->activate_on_single_click = 1;
    w->list_selection_mode = GTK_SELECTION_SINGLE;
    w->flow_homogeneous = 1;
    w->flow_col_spacing = 8;
    w->flow_row_spacing = 8;
    w->flow_min_children = 1;
    w->flow_max_children = 64;
    w->level_min = 0.0;
    w->level_max = 1.0;
    w->level_value = 0.0;
    w->level_mode = GTK_LEVEL_BAR_MODE_CONTINUOUS;
    w->info_message_type = GTK_MESSAGE_INFO;
    w->info_revealed = 1;
    w->search_mode = 1;
    w->next_status_id = 1;
    w->opacity = 1.0;
    w->child_visible = 1;
    w->double_buffered = 1;
    w->device_enabled = 1;
    w->direction = 0;
    w->hexpand_set = 0;
    w->vexpand_set = 0;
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
        int has_p = gw && gw->entry_icon_primary && gw->entry_icon_primary[0];
        int has_s = gw && gw->entry_icon_secondary && gw->entry_icon_secondary[0];
        int tx = r.x + (has_p ? 20 : 7);
        int clip_x = r.x + (has_p ? 18 : 3);
        int clip_w = r.w - (has_p ? 18 : 3) - (has_s ? 20 : 3);
        if (clip_w < 4) clip_w = 4;
        int baseline = r.y + r.h / 2 + (ok_font_px(f) * 2) / 5;
        if (ow->text[0]) {
            ok__font_draw_clipped(s, f, tx, baseline, ow->text, t->panel_text,
                                  clip_x, r.y + 3, clip_w, r.h - 6);
        } else if (gw && gw->subtitle && gw->subtitle[0]) {
            ok__font_draw_clipped(s, f, tx, baseline, gw->subtitle, t->text_muted,
                                  clip_x, r.y + 3, clip_w, r.h - 6);
        }
        if (ow->focused) {
            int tw = ow->text[0] ? ok_font_text_width(f, ow->text) : 0;
            int xx = tx + tw + 1;
            if (xx < clip_x + clip_w)
                ok_surface_vline(s, xx, r.y + 6, r.h - 12, t->panel_text);
        }
        if (gw && gw->entry_icon_primary && gw->entry_icon_primary[0]) {
            int ix = r.x + 5, iy = r.y + r.h / 2 - 5;
            ok_surface_fill_round(s, ix, iy, 10, 10, 2, t->accent_dark);
            ok_surface_frame(s, ix, iy, 10, 10, t->entry_border);
        }
        if (gw && gw->entry_icon_secondary && gw->entry_icon_secondary[0]) {
            int ix = r.x + r.w - 16, iy = r.y + r.h / 2 - 5;
            ok_surface_fill_round(s, ix, iy, 10, 10, 2, t->accent_dark);
            ok_surface_frame(s, ix, iy, 10, 10, t->entry_border);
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
    if (title[0] && subtitle[0]) {
        draw_text_in(s, ctx, (OkRect){ r.x, r.y + 4, r.w, 20 }, title,
                     t->panel_text, OK_ALIGN_CENTER, 0);
        draw_text_in(s, ctx, (OkRect){ r.x, r.y + 23, r.w, 19 }, subtitle,
                     t->text_muted, OK_ALIGN_CENTER, 0);
    } else if (title[0]) {
        draw_text_in(s, ctx, (OkRect){ r.x, r.y, r.w, r.h }, title,
                     t->panel_text, OK_ALIGN_CENTER, 0);
    }
}


/* ------------------------------------------------------------------ */
/* Round-1 widgets: paned, list box, flow box, bars, search, spinner   */
/* ------------------------------------------------------------------ */
static void emit_signal_object(GObject *obj, const char *name, GObject *arg) {
    if (!obj || !name) return;
    int n = 0;
    OkGtkHandler *hs = okgo_handlers_begin(obj, &n);
    for (int i = 0; i < n; i++) {
        OkGtkHandler *h = &hs[i];
        if (strcmp(h->name, name) != 0) continue;
        if (h->swapped)
            ((void (*)(gpointer, GObject *, GObject *))h->cb)(h->data, obj, arg);
        else
            ((void (*)(GObject *, GObject *, gpointer))h->cb)(obj, arg, h->data);
    }
}

static int paned_handle_size(GtkWidget *w) {
    return (w && w->paned_wide) ? 10 : 6;
}

static int paned_effective_pos(GtkWidget *w) {
    if (!w) return 0;
    int total = (w->orientation == GTK_ORIENTATION_HORIZONTAL) ? w->alloc_w : w->alloc_h;
    int hs = paned_handle_size(w);
    int pos = w->paned_pos;
    if (pos < 0) pos = (total - hs) / 2;
    int maxp = total - hs - 24;
    if (maxp < 24) maxp = 24;
    if (pos < 24) pos = 24;
    if (pos > maxp) pos = maxp;
    return pos;
}

static int listbox_index_of(GtkWidget *box, GtkWidget *row) {
    if (!box || !row) return -1;
    for (int i = 0; i < box->n_children; i++) if (box->children[i] == row) return i;
    return -1;
}

static GtkWidget *listbox_row_at(GtkWidget *box, int y) {
    if (!box) return NULL;
    for (int i = 0; i < box->n_children; i++) {
        GtkWidget *r = box->children[i];
        if (!r || !r->visible || r->closed) continue;
        if (y >= r->alloc_y && y < r->alloc_y + r->alloc_h) return r;
    }
    return NULL;
}

static void listbox_select_row_internal(GtkWidget *box, GtkWidget *row, gboolean emit) {
    if (!box || box->kind != OKGTK_KIND_LIST_BOX) return;
    GtkSelectionMode mode = box->list_selection_mode;
    if (row && mode == GTK_SELECTION_NONE) return;
    if (mode != GTK_SELECTION_MULTIPLE) {
        for (int i = 0; i < box->n_children; i++) {
            GtkWidget *r = box->children[i];
            if (r) r->selected_flag = 0;
        }
    }
    if (row) row->selected_flag = 1;
    box->sel_row = row ? listbox_index_of(box, row) : -1;
    if (emit && row) emit_signal_object((GObject *)box, "row-selected", (GObject *)row);
    if (box->okw) okgtk_request_redraw(box);
    for (int i = 0; i < box->n_children; i++)
        if (box->children[i] && box->children[i]->okw) okgtk_request_redraw(box->children[i]);
}

static int flowbox_child_index(GtkWidget *box, GtkWidget *child) {
    if (!box || !child) return -1;
    for (int i = 0; i < box->n_children; i++) if (box->children[i] == child) return i;
    return -1;
}

static void flowbox_select_child_internal(GtkWidget *box, GtkWidget *child, gboolean emit) {
    if (!box || box->kind != OKGTK_KIND_FLOW_BOX) return;
    GtkSelectionMode mode = box->list_selection_mode;
    if (child && mode == GTK_SELECTION_NONE) return;
    if (mode != GTK_SELECTION_MULTIPLE) {
        for (int i = 0; i < box->n_children; i++)
            if (box->children[i]) box->children[i]->selected_flag = 0;
    }
    if (child) child->selected_flag = 1;
    if (emit && child) emit_signal_object((GObject *)box, "child-activated", (GObject *)child);
    if (box->okw) okgtk_request_redraw(box);
    for (int i = 0; i < box->n_children; i++)
        if (box->children[i] && box->children[i]->okw) okgtk_request_redraw(box->children[i]);
}

static void draw_paned_custom(OkWidget *ow, OkUiContext *ctx, OkSurface *s) {
    const OkTheme *t = ctx->theme ? ctx->theme : ok_theme_default();
    GtkWidget *gw = ow->user_data;
    OkRect r = ow->rect;
    if (!gw || r.w <= 0 || r.h <= 0) return;
    ok_surface_fill(s, r.x, r.y, r.w, r.h, t->panel_bg);
    int pos = paned_effective_pos(gw);
    int hs = paned_handle_size(gw);
    OkColor hc = ow->hovered || gw->drag_active ? t->accent : t->panel_border;
    if (gw->orientation == GTK_ORIENTATION_HORIZONTAL) {
        int x = r.x + pos;
        if (x < r.x) x = r.x;
        if (x + hs > r.x + r.w) x = r.x + r.w - hs;
        ok_surface_fill(s, x, r.y, hs, r.h, hc);
        if (hs >= 8) {
            int cx = x + hs / 2, cy = r.y + r.h / 2;
            for (int k = -2; k <= 2; k++)
                ok_surface_fill(s, cx - 1, cy + k * 4 - 1, 2, 2, t->window_bg);
        }
    } else {
        int y = r.y + pos;
        if (y < r.y) y = r.y;
        if (y + hs > r.y + r.h) y = r.y + r.h - hs;
        ok_surface_fill(s, r.x, y, r.w, hs, hc);
        if (hs >= 8) {
            int cx = r.x + r.w / 2, cy = y + hs / 2;
            for (int k = -2; k <= 2; k++)
                ok_surface_fill(s, cx + k * 4 - 1, cy - 1, 2, 2, t->window_bg);
        }
    }
}

static void on_paned_down_cb(OkWidget *ow, int x, int y) {
    GtkWidget *gw = ow ? ow->user_data : NULL;
    if (!gw || !ow->ctx) return;
    int pos = paned_effective_pos(gw);
    int hs = paned_handle_size(gw);
    int coord = (gw->orientation == GTK_ORIENTATION_HORIZONTAL) ? x - ow->rect.x : y - ow->rect.y;
    if (coord < pos - 4 || coord > pos + hs + 4) return;
    gw->drag_offset = pos - coord;
    gw->drag_active = 1;
    ow->ctx->capture = ow;
    okgtk_request_redraw(gw);
}

static void on_paned_move_cb(OkWidget *ow, int x, int y) {
    GtkWidget *gw = ow ? ow->user_data : NULL;
    if (!gw || !gw->drag_active) return;
    int hs = paned_handle_size(gw);
    int total = (gw->orientation == GTK_ORIENTATION_HORIZONTAL) ? ow->rect.w : ow->rect.h;
    int coord = (gw->orientation == GTK_ORIENTATION_HORIZONTAL) ? x - ow->rect.x : y - ow->rect.y;
    int pos = coord + gw->drag_offset;
    int maxp = total - hs - 24;
    if (maxp < 24) maxp = 24;
    if (pos < 24) pos = 24;
    if (pos > maxp) pos = maxp;
    gw->paned_pos = pos;
    GtkWidget *top = okgtk_window_of(gw);
    if (top) okgtk_layout_and_sync(top);
    okgtk_request_redraw(gw);
}

static void on_paned_up_cb(OkWidget *ow, int x, int y) {
    (void)x; (void)y;
    GtkWidget *gw = ow ? ow->user_data : NULL;
    if (gw) {
        gw->drag_active = 0;
        GtkWidget *top = okgtk_window_of(gw);
        if (top) okgtk_layout_and_sync(top);
        okgtk_request_redraw(gw);
    }
}

static void draw_list_box_custom(OkWidget *ow, OkUiContext *ctx, OkSurface *s) {
    const OkTheme *t = ctx->theme ? ctx->theme : ok_theme_default();
    OkRect r = ow->rect;
    ok_surface_fill(s, r.x, r.y, r.w, r.h, t->panel_bg);
    ok_surface_frame(s, r.x, r.y, r.w, r.h, t->panel_border);
}

static void draw_list_row_custom(OkWidget *ow, OkUiContext *ctx, OkSurface *s) {
    const OkTheme *t = ctx->theme ? ctx->theme : ok_theme_default();
    GtkWidget *gw = ow->user_data;
    OkRect r = ow->rect;
    OkColor bg = t->panel_bg;
    if (gw && gw->selected_flag) bg = t->selection_bg;
    else if (ow->hovered) bg = t->hover_bg;
    ok_surface_fill(s, r.x, r.y, r.w, r.h, bg);
    ok_surface_hline(s, r.x, r.y + r.h - 1, r.w, t->panel_border);
}

static void on_list_row_down_cb(OkWidget *ow, int x, int y) {
    (void)x; (void)y;
    GtkWidget *row = ow ? ow->user_data : NULL;
    if (!row || !row->parent || row->parent->kind != OKGTK_KIND_LIST_BOX) return;
    GtkWidget *box = row->parent;
    if (!row->selectable) return;
    int was_selected = row->selected_flag;
    if (box->list_selection_mode == GTK_SELECTION_MULTIPLE && was_selected) {
        row->selected_flag = 0;
        box->sel_row = -1;
        if (row->okw) okgtk_request_redraw(row);
    } else {
        listbox_select_row_internal(box, row, TRUE);
    }
    if (!row->activatable) return;
    if (box->activate_on_single_click) {
        emit_signal_object((GObject *)box, "row-activated", (GObject *)row);
    } else {
        struct timespec ts;
        clock_gettime(CLOCK_MONOTONIC, &ts);
        double now = (double)ts.tv_sec + (double)ts.tv_nsec / 1e9;
        if (box->last_click_row == box->sel_row && now - box->last_click_time < 0.4)
            emit_signal_object((GObject *)box, "row-activated", (GObject *)row);
        box->last_click_row = box->sel_row;
        box->last_click_time = now;
    }
}

static void draw_flow_box_custom(OkWidget *ow, OkUiContext *ctx, OkSurface *s) {
    const OkTheme *t = ctx->theme ? ctx->theme : ok_theme_default();
    OkRect r = ow->rect;
    ok_surface_fill(s, r.x, r.y, r.w, r.h, t->panel_bg);
}

static void draw_flow_child_custom(OkWidget *ow, OkUiContext *ctx, OkSurface *s) {
    const OkTheme *t = ctx->theme ? ctx->theme : ok_theme_default();
    GtkWidget *gw = ow->user_data;
    OkRect r = ow->rect;
    OkColor bg = t->input_bg;
    if (gw && gw->selected_flag) bg = t->selection_bg;
    else if (ow->hovered) bg = t->hover_bg;
    ok_surface_fill_round(s, r.x, r.y, r.w, r.h, 4, bg);
    ok_surface_frame(s, r.x, r.y, r.w, r.h, gw && gw->selected_flag ? t->accent : t->panel_border);
}

static void on_flow_child_down_cb(OkWidget *ow, int x, int y) {
    (void)x; (void)y;
    GtkWidget *child = ow ? ow->user_data : NULL;
    if (!child || !child->parent || child->parent->kind != OKGTK_KIND_FLOW_BOX) return;
    GtkWidget *box = child->parent;
    if (!child->selectable) return;
    if (box->list_selection_mode == GTK_SELECTION_MULTIPLE && child->selected_flag) {
        child->selected_flag = 0;
        if (child->okw) okgtk_request_redraw(child);
    } else {
        flowbox_select_child_internal(box, child, FALSE);
    }
    if (child->activatable) emit_signal_object((GObject *)box, "child-activated", (GObject *)child);
}

static void draw_action_bar_custom(OkWidget *ow, OkUiContext *ctx, OkSurface *s) {
    const OkTheme *t = ctx->theme ? ctx->theme : ok_theme_default();
    OkRect r = ow->rect;
    ok_surface_fill(s, r.x, r.y, r.w, r.h, t->panel_bg);
    ok_surface_hline(s, r.x, r.y, r.w, t->panel_border);
    ok_surface_hline(s, r.x, r.y + r.h - 1, r.w, t->panel_border);
}

static void draw_info_bar_custom(OkWidget *ow, OkUiContext *ctx, OkSurface *s) {
    const OkTheme *t = ctx->theme ? ctx->theme : ok_theme_default();
    GtkWidget *gw = ow->user_data;
    OkRect r = ow->rect;
    OkColor base = t->panel_bg, stripe = t->accent;
    if (gw) {
        if (gw->info_message_type == GTK_MESSAGE_WARNING) stripe = OK_RGB(214, 150, 40);
        else if (gw->info_message_type == GTK_MESSAGE_ERROR) stripe = OK_RGB(196, 64, 64);
        else if (gw->info_message_type == GTK_MESSAGE_QUESTION) stripe = OK_RGB(120, 90, 190);
    }
    ok_surface_fill(s, r.x, r.y, r.w, r.h, base);
    ok_surface_fill(s, r.x, r.y, 5, r.h, stripe);
    ok_surface_hline(s, r.x, r.y + r.h - 1, r.w, t->panel_border);
}

static void draw_search_bar_custom(OkWidget *ow, OkUiContext *ctx, OkSurface *s) {
    const OkTheme *t = ctx->theme ? ctx->theme : ok_theme_default();
    OkRect r = ow->rect;
    ok_surface_fill_round(s, r.x, r.y, r.w, r.h, 6, t->input_bg);
    ok_surface_frame(s, r.x, r.y, r.w, r.h, t->entry_border);
}

static void draw_spinner_custom(OkWidget *ow, OkUiContext *ctx, OkSurface *s) {
    const OkTheme *t = ctx->theme ? ctx->theme : ok_theme_default();
    GtkWidget *gw = ow->user_data;
    OkRect r = ow->rect;
    int n = 10;
    int cx = r.x + r.w / 2, cy = r.y + r.h / 2;
    int rad = (r.w < r.h ? r.w : r.h) / 2 - 3;
    if (rad < 4) rad = 4;
    int frame = gw ? gw->spinner_frame : 0;
    for (int i = 0; i < n; i++) {
        double a = (double)i * 6.28318530718 / (double)n;
        int px = cx + (int)(rad * 0.72 * cos(a));
        int py = cy + (int)(rad * 0.72 * sin(a));
        int active = (i == frame % n);
        OkColor c = active ? t->accent : t->text_muted;
        ok_surface_fill_circle(s, px, py, active ? 2 : 1, c);
    }
}

static void draw_level_bar_custom(OkWidget *ow, OkUiContext *ctx, OkSurface *s) {
    const OkTheme *t = ctx->theme ? ctx->theme : ok_theme_default();
    GtkWidget *gw = ow->user_data;
    OkRect r = ow->rect;
    ok_surface_fill_round(s, r.x, r.y, r.w, r.h, 3, t->input_bg);
    ok_surface_frame(s, r.x, r.y, r.w, r.h, t->panel_border);
    if (!gw) return;
    double span = gw->level_max - gw->level_min;
    double frac = span > 0 ? (gw->level_value - gw->level_min) / span : 0.0;
    if (frac < 0) frac = 0;
    if (frac > 1) frac = 1;
    if (gw->level_mode == GTK_LEVEL_BAR_MODE_DISCRETE) {
        int blocks = 10;
        int gap = 2;
        int bw = (r.w - 4 - gap * (blocks - 1)) / blocks;
        if (bw < 2) bw = 2;
        int lit = (int)(frac * blocks + 0.0001);
        for (int i = 0; i < blocks; i++) {
            int x = r.x + 2 + i * (bw + gap);
            ok_surface_fill_round(s, x, r.y + 2, bw, r.h - 4, 1,
                                  i < lit ? t->accent : t->window_bg);
        }
    } else {
        int fw = (int)((r.w - 4) * frac);
        if (fw > 0) ok_surface_fill_round(s, r.x + 2, r.y + 2, fw, r.h - 4, 2, t->accent);
    }
    for (int i = 0; i < gw->n_level_offsets; i++) {
        double v = gw->level_offset_values[i];
        if (span <= 0) continue;
        double f = (v - gw->level_min) / span;
        if (f < 0 || f > 1) continue;
        int x = r.x + 2 + (int)((r.w - 4) * f);
        ok_surface_vline(s, x, r.y + 1, r.h - 2, t->panel_text);
    }
}

static void draw_statusbar_custom(OkWidget *ow, OkUiContext *ctx, OkSurface *s) {
    const OkTheme *t = ctx->theme ? ctx->theme : ok_theme_default();
    GtkWidget *gw = ow->user_data;
    OkRect r = ow->rect;
    ok_surface_fill(s, r.x, r.y, r.w, r.h, t->status_bg);
    ok_surface_hline(s, r.x, r.y, r.w, t->status_border);
    if (!gw) return;
    if (gw->text && gw->text[0]) {
        int fh = font_px();
        draw_text_in(s, ctx, (OkRect){ r.x + 8, r.y, r.w - 32, r.h }, gw->text,
                     t->panel_text, OK_ALIGN_LEFT, 0);
        (void)fh;
    }
    for (int k = 0; k < 3; k++) {
        int x = r.x + r.w - 8 - k * 4;
        int y = r.y + r.h - 4 - k * 4;
        for (int j = 0; j < k + 1; j++)
            ok_surface_fill(s, x - j * 4, y, 2, 2, t->panel_border);
    }
}



/* ------------------------------------------------------------------ */
/* Round-3 widgets: GtkDrawingArea, cairo draw signal, Gdk events      */
/* ------------------------------------------------------------------ */
static void emit_signal_draw(GtkWidget *w, cairo_t *cr) {
    if (!w || !cr) return;
    int n = 0;
    OkGtkHandler *hs = okgo_handlers_begin((GObject *)w, &n);
    for (int i = 0; i < n; i++) {
        OkGtkHandler *h = &hs[i];
        if (strcmp(h->name, "draw") != 0 || !h->cb) continue;
        if (h->swapped)
            ((void (*)(gpointer, GtkWidget *, cairo_t *))h->cb)(h->data, w, cr);
        else
            ((void (*)(GtkWidget *, cairo_t *, gpointer))h->cb)(w, cr, h->data);
    }
}

static gboolean emit_signal_event(GtkWidget *w, const char *name, GdkEvent *ev) {
    gboolean ret = FALSE;
    if (!w || !name || !ev) return FALSE;
    int n = 0;
    OkGtkHandler *hs = okgo_handlers_begin((GObject *)w, &n);
    for (int i = 0; i < n; i++) {
        OkGtkHandler *h = &hs[i];
        if (strcmp(h->name, name) != 0 || !h->cb) continue;
        gboolean r;
        if (h->swapped)
            r = ((gboolean (*)(gpointer, GtkWidget *, GdkEvent *))h->cb)(h->data, w, ev);
        else
            r = ((gboolean (*)(GtkWidget *, GdkEvent *, gpointer))h->cb)(w, ev, h->data);
        if (r) ret = TRUE;
    }
    return ret;
}

static unsigned int da_key_to_keysym(int key, uint32_t cp) {
    if (cp > 0) return (unsigned int)cp;
    switch (key) {
        case OK_KEY_BACKSPACE: return GDK_KEY_BackSpace;
        case OK_KEY_DELETE: return GDK_KEY_Delete;
        case OK_KEY_RETURN: return GDK_KEY_Return;
        case OK_KEY_LEFT: return GDK_KEY_Left;
        case OK_KEY_RIGHT: return GDK_KEY_Right;
        case OK_KEY_UP: return GDK_KEY_Up;
        case OK_KEY_DOWN: return GDK_KEY_Down;
        case OK_KEY_HOME: return GDK_KEY_Home;
        case OK_KEY_END: return GDK_KEY_End;
        default: return 0;
    }
}

static void draw_drawing_area_custom(OkWidget *ow, OkUiContext *ctx, OkSurface *s) {
    (void)ctx;
    GtkWidget *gw = ow ? ow->user_data : NULL;
    if (!gw || !ow) return;
    OkRect r = ow->rect;
    if (!gw->da_configured || gw->da_last_w != r.w || gw->da_last_h != r.h) {
        gw->da_configured = 1;
        gw->da_last_w = r.w;
        gw->da_last_h = r.h;
        GdkEvent ev;
        memset(&ev, 0, sizeof(ev));
        ev.type = GDK_CONFIGURE;
        ev.configure.type = GDK_CONFIGURE;
        ev.configure.x = r.x; ev.configure.y = r.y;
        ev.configure.width = r.w; ev.configure.height = r.h;
        emit_signal_event(gw, "configure-event", &ev);
    }
    cairo_t *cr = okcairo_create_for_surface(s, r.x, r.y);
    if (!cr) return;
    emit_signal_draw(gw, cr);
    cairo_destroy(cr);
}

static void on_da_down_cb(OkWidget *ow, int x, int y) {
    GtkWidget *gw = ow ? ow->user_data : NULL;
    if (!gw) return;
    GdkEvent ev;
    memset(&ev, 0, sizeof(ev));
    ev.type = GDK_BUTTON_PRESS;
    ev.button.type = GDK_BUTTON_PRESS;
    ev.button.x = x - ow->rect.x; ev.button.y = y - ow->rect.y;
    ev.button.button = 1; ev.button.state = 0; ev.button.time = 0; ev.button.send_event = 1;
    emit_signal_event(gw, "button-press-event", &ev);
    if (ow->ctx) ow->ctx->capture = ow;
}

static void on_da_move_cb(OkWidget *ow, int x, int y) {
    GtkWidget *gw = ow ? ow->user_data : NULL;
    if (!gw) return;
    GdkEvent ev;
    memset(&ev, 0, sizeof(ev));
    ev.type = GDK_MOTION_NOTIFY;
    ev.motion.type = GDK_MOTION_NOTIFY;
    ev.motion.x = x - ow->rect.x; ev.motion.y = y - ow->rect.y;
    ev.motion.state = GDK_BUTTON1_MASK; ev.motion.send_event = 1;
    emit_signal_event(gw, "motion-notify-event", &ev);
}

static void on_da_hover_cb(OkWidget *ow, int x, int y) {
    GtkWidget *gw = ow ? ow->user_data : NULL;
    if (!gw) return;
    GdkEvent ev;
    memset(&ev, 0, sizeof(ev));
    ev.type = GDK_MOTION_NOTIFY;
    ev.motion.type = GDK_MOTION_NOTIFY;
    ev.motion.x = x - ow->rect.x; ev.motion.y = y - ow->rect.y;
    ev.motion.state = 0; ev.motion.send_event = 1;
    emit_signal_event(gw, "motion-notify-event", &ev);
}

static void on_da_up_cb(OkWidget *ow, int x, int y) {
    GtkWidget *gw = ow ? ow->user_data : NULL;
    if (!gw) return;
    GdkEvent ev;
    memset(&ev, 0, sizeof(ev));
    ev.type = GDK_BUTTON_RELEASE;
    ev.button.type = GDK_BUTTON_RELEASE;
    ev.button.x = x - ow->rect.x; ev.button.y = y - ow->rect.y;
    ev.button.button = 1; ev.button.state = 0; ev.button.send_event = 1;
    emit_signal_event(gw, "button-release-event", &ev);
}

static void on_da_key_cb(OkWidget *ow, int key, uint32_t cp) {
    GtkWidget *gw = ow ? ow->user_data : NULL;
    if (!gw) return;
    GdkEvent ev;
    memset(&ev, 0, sizeof(ev));
    ev.type = GDK_KEY_PRESS;
    ev.key.type = GDK_KEY_PRESS;
    ev.key.keyval = da_key_to_keysym(key, cp);
    ev.key.state = 0;
    ev.key.length = 1;
    char buf[8] = {0};
    if (cp > 0 && cp < 128) { buf[0] = (char)cp; ev.key.string = buf; }
    emit_signal_event(gw, "key-press-event", &ev);
}

static int on_da_wheel_cb(OkWidget *ow, int x, int y, int delta) {
    GtkWidget *gw = ow ? ow->user_data : NULL;
    if (!gw) return 0;
    GdkEvent ev;
    memset(&ev, 0, sizeof(ev));
    ev.type = GDK_SCROLL;
    ev.scroll.type = GDK_SCROLL;
    ev.scroll.x = x - ow->rect.x; ev.scroll.y = y - ow->rect.y;
    ev.scroll.direction = delta < 0 ? GDK_SCROLL_UP : GDK_SCROLL_DOWN;
    ev.scroll.send_event = 1;
    emit_signal_event(gw, "scroll-event", &ev);
    return 1;
}

/* ------------------------------------------------------------------ */
/* Round-2 widgets: menus, menu bar, menu button, toolbar              */
/* ------------------------------------------------------------------ */
static void reset_realize_rec(GtkWidget *w) {
    if (!w) return;
    w->okw = NULL;
    w->uictx = NULL;
    for (int i = 0; i < w->n_children; i++) reset_realize_rec(w->children[i]);
    if (w->child) reset_realize_rec(w->child);
}

static void close_all_menu_popups(void) {
    for (int i = 0; i < g_n_tops; i++) {
        GtkWidget *t = g_tops[i];
        if (t && t->win_type == GTK_WINDOW_POPUP && t->shown && t->kind == OKGTK_KIND_WINDOW)
            gtk_widget_hide(t);
    }
}

static void draw_menu_bar_custom(OkWidget *ow, OkUiContext *ctx, OkSurface *s) {
    const OkTheme *t = ctx->theme ? ctx->theme : ok_theme_default();
    OkRect r = ow->rect;
    ok_surface_fill(s, r.x, r.y, r.w, r.h, t->panel_bg);
    ok_surface_hline(s, r.x, r.y + r.h - 1, r.w, t->panel_border);
}

static void draw_menu_custom(OkWidget *ow, OkUiContext *ctx, OkSurface *s) {
    const OkTheme *t = ctx->theme ? ctx->theme : ok_theme_default();
    OkRect r = ow->rect;
    ok_surface_fill(s, r.x, r.y, r.w, r.h, t->window_bg);
    ok_surface_frame(s, r.x, r.y, r.w, r.h, t->window_border);
}

static void draw_menu_item_custom(OkWidget *ow, OkUiContext *ctx, OkSurface *s) {
    const OkTheme *t = ctx->theme ? ctx->theme : ok_theme_default();
    GtkWidget *gw = ow ? ow->user_data : NULL;
    if (!gw) return;
    OkRect r = ow->rect;
    if (gw->is_separator_item) {
        ok_surface_hline(s, r.x + 8, r.y + r.h / 2, r.w > 16 ? r.w - 16 : r.w, t->panel_border);
        return;
    }
    int in_bar = gw->parent && gw->parent->kind == OKGTK_KIND_MENU_BAR;
    const char *txt = gw->text ? gw->text : "";
    if (in_bar) {
        ok_surface_fill(s, r.x, r.y, r.w, r.h, t->panel_bg);
        if (gw->submenu) ok_surface_hline(s, r.x, r.y + r.h - 1, r.w, t->panel_border);
        draw_text_in(s, ctx, (OkRect){ r.x, r.y, r.w, r.h }, txt,
                     gw->sensitive ? t->panel_text : t->text_muted, OK_ALIGN_LEFT, 10);
        return;
    }
    int has_ind = (gw->kind == OKGTK_KIND_CHECK_MENU_ITEM ||
                   gw->kind == OKGTK_KIND_RADIO_MENU_ITEM || gw->draw_as_radio);
    int cx = r.x + 14, cy = r.y + r.h / 2;
    if (has_ind) {
        if (gw->kind == OKGTK_KIND_RADIO_MENU_ITEM || gw->draw_as_radio) {
            ok_surface_fill_circle(s, cx, cy, 5, t->window_bg);
            for (int k = 0; k < 12; k++) {
                double a = k * 6.2831853 / 12.0;
                ok_surface_fill(s, cx + (int)(5.0 * cos(a)), cy + (int)(5.0 * sin(a)), 1, 1, t->panel_border);
            }
            if (gw->active_flag) ok_surface_fill_circle(s, cx, cy, 2, t->accent_dark);
        } else {
            ok_surface_frame(s, cx - 5, cy - 5, 11, 11, t->panel_border);
            if (gw->active_flag) {
                ok_surface_fill(s, cx - 3, cy - 3, 7, 7, t->accent);
            }
        }
    }
    int tx = r.x + (has_ind ? 28 : 12);
    int right = r.w - (has_ind ? 28 : 12) - (gw->submenu ? 16 : 0);
    draw_text_in(s, ctx, (OkRect){ tx, r.y, right, r.h }, txt,
                 gw->sensitive ? t->panel_text : t->text_muted, OK_ALIGN_LEFT, 0);
    if (gw->submenu) {
        int ax = r.x + r.w - 14, ay = r.y + r.h / 2;
        ok_surface_vline(s, ax, ay - 4, 5, t->panel_text);
        ok_surface_vline(s, ax + 1, ay - 3, 3, t->panel_text);
        ok_surface_fill(s, ax + 2, ay, 2, 1, t->panel_text);
    }
}

static void draw_menu_button_custom(OkWidget *ow, OkUiContext *ctx, OkSurface *s) {
    const OkTheme *t = ctx->theme ? ctx->theme : ok_theme_default();
    GtkWidget *gw = ow ? ow->user_data : NULL;
    OkRect r = ow->rect;
    ok_surface_fill_round(s, r.x, r.y, r.w, r.h, 4, t->input_bg);
    ok_surface_frame(s, r.x, r.y, r.w, r.h, t->entry_border);
    const char *txt = (gw && gw->text) ? gw->text : "";
    draw_text_in(s, ctx, (OkRect){ r.x + 6, r.y, r.w - 24, r.h }, txt,
                 t->panel_text, OK_ALIGN_LEFT, 0);
    int ax = r.x + r.w - 12, ay = r.y + r.h / 2;
    ok_surface_fill(s, ax, ay - 1, 7, 1, t->panel_text);
    ok_surface_fill(s, ax + 1, ay, 5, 1, t->panel_text);
    ok_surface_fill(s, ax + 2, ay + 1, 3, 1, t->panel_text);
    ok_surface_fill(s, ax + 3, ay + 2, 1, 1, t->panel_text);
}

static void draw_toolbar_custom(OkWidget *ow, OkUiContext *ctx, OkSurface *s) {
    const OkTheme *t = ctx->theme ? ctx->theme : ok_theme_default();
    OkRect r = ow->rect;
    ok_surface_fill(s, r.x, r.y, r.w, r.h, t->panel_bg);
    ok_surface_hline(s, r.x, r.y, r.w, t->panel_border);
    ok_surface_hline(s, r.x, r.y + r.h - 1, r.w, t->panel_border);
}

static void draw_tool_button_custom(OkWidget *ow, OkUiContext *ctx, OkSurface *s) {
    const OkTheme *t = ctx->theme ? ctx->theme : ok_theme_default();
    GtkWidget *gw = ow ? ow->user_data : NULL;
    OkRect r = ow->rect;
    if (gw && gw->kind == OKGTK_KIND_SEPARATOR_TOOL_ITEM) {
        if (gw->separator_draw)
            ok_surface_vline(s, r.x + r.w / 2, r.y + 4, r.h > 8 ? r.h - 8 : r.h, t->panel_border);
        return;
    }
    int active = gw && gw->active_flag;
    OkColor bg = active ? t->selection_bg : t->btn_top;
    OkColor bc = active ? t->accent : t->btn_border;
    ok_surface_fill_round(s, r.x, r.y, r.w, r.h, 4, bg);
    ok_surface_frame(s, r.x, r.y, r.w, r.h, bc);
    const char *txt = (gw && gw->text) ? gw->text : "";
    if (txt[0]) {
        int right_pad = (gw && (gw->kind == OKGTK_KIND_MENU_TOOL_BUTTON || gw->menu_popup)) ? 14 : 0;
        draw_text_in(s, ctx, (OkRect){ r.x, r.y, r.w - right_pad, r.h }, txt,
                     gw && gw->sensitive ? t->btn_text : t->btn_disabled_text, OK_ALIGN_CENTER, 4);
        if (right_pad) {
            int ax = r.x + r.w - 12, ay = r.y + r.h / 2 + 1;
            ok_surface_fill(s, ax, ay, 6, 1, t->btn_text);
            ok_surface_fill(s, ax + 1, ay + 1, 4, 1, t->btn_text);
            ok_surface_fill(s, ax + 2, ay + 2, 2, 1, t->btn_text);
        }
    } else {
        ok_surface_fill_circle(s, r.x + r.w / 2, r.y + r.h / 2, 4, t->panel_border);
    }
}

static void menu_item_emit_activate(GtkWidget *it) {
    if (!it) return;
    if (it->kind == OKGTK_KIND_CHECK_MENU_ITEM || it->kind == OKGTK_KIND_RADIO_MENU_ITEM ||
        it->draw_as_radio) {
        int is_radio = (it->kind == OKGTK_KIND_RADIO_MENU_ITEM || it->draw_as_radio);
        if (is_radio) {
            if (!it->active_flag) {
                it->active_flag = 1;
                GSList *list = g_radio_groups[it->radio_group & 63];
                for (GSList *l = list; l; l = l->next) {
                    GtkWidget *peer = l->data;
                    if (peer && peer != it && peer->active_flag) {
                        peer->active_flag = 0;
                        okgtk_request_redraw(peer);
                        okgtk_emit_void((GObject *)peer, "toggled");
                    }
                }
                okgtk_request_redraw(it);
                okgtk_emit_void((GObject *)it, "toggled");
            }
        } else {
            it->active_flag = !it->active_flag;
            okgtk_request_redraw(it);
            okgtk_emit_void((GObject *)it, "toggled");
        }
    }
    okgtk_emit_void((GObject *)it, "activate");
}

static void menu_popup_run(GtkWidget *menu, int sx, int sy);

static void on_menu_item_down_cb(OkWidget *ow, int x, int y) {
    (void)x; (void)y;
    GtkWidget *it = ow ? ow->user_data : NULL;
    if (!it || it->is_separator_item) return;
    GtkWidget *p = it->parent;
    if (!p) return;
    if (p->kind == OKGTK_KIND_MENU_BAR) {
        if (it->submenu) {
            GtkWidget *top = okgtk_window_of(it);
            int rx = 0, ry = 0;
            if (top && top->okwin) ok_window_get_root_xy(top->okwin, &rx, &ry);
            menu_popup_run(it->submenu, rx + it->alloc_x, ry + it->alloc_y + it->alloc_h);
        }
        return;
    }
    if (p->kind == OKGTK_KIND_MENU) {
        if (it->submenu) {
            GtkWidget *popup = okgtk_window_of(it);
            int rx = 0, ry = 0;
            if (popup && popup->okwin) ok_window_get_root_xy(popup->okwin, &rx, &ry);
            menu_popup_run(it->submenu, rx + it->alloc_x + it->alloc_w, ry + it->alloc_y);
            return;
        }
        menu_item_emit_activate(it);
        close_all_menu_popups();
    }
}

static void on_menu_button_down_cb(OkWidget *ow, int x, int y) {
    (void)x; (void)y;
    GtkWidget *mb = ow ? ow->user_data : NULL;
    if (!mb) return;
    if (mb->button_popover) {
        gtk_popover_popup(GTK_POPOVER(mb->button_popover));
        return;
    }
    if (!mb->menu_popup) return;
    GtkWidget *menu = mb->menu_popup;
    if (menu->kind == OKGTK_KIND_MENU) {
        GtkWidget *top = okgtk_window_of(mb);
        int rx = 0, ry = 0;
        if (top && top->okwin) ok_window_get_root_xy(top->okwin, &rx, &ry);
        menu_popup_run(menu, rx + mb->alloc_x, ry + mb->alloc_y + mb->alloc_h + 2);
    }
}

static void on_tool_button_down_cb(OkWidget *ow, int x, int y) {
    (void)x; (void)y;
    GtkWidget *tb = ow ? ow->user_data : NULL;
    if (!tb || !tb->sensitive) return;
    if (tb->kind == OKGTK_KIND_TOGGLE_TOOL_BUTTON && tb->is_radio_tool) {
        GSList *l = g_radio_groups[tb->radio_group & 63];
        for (; l; l = l->next) {
            GtkWidget *m = l->data;
            if (m && m->is_radio_tool) {
                m->active_flag = (m == tb) ? 1 : 0;
                okgtk_request_redraw(m);
            }
        }
        tb->active_flag = 1;
        okgtk_request_redraw(tb);
        okgtk_emit_void((GObject *)tb, "toggled");
        return;
    }
    if (tb->kind == OKGTK_KIND_TOGGLE_TOOL_BUTTON) {
        tb->active_flag = !tb->active_flag;
        okgtk_request_redraw(tb);
        okgtk_emit_void((GObject *)tb, "toggled");
    }
    if (tb->kind == OKGTK_KIND_MENU_TOOL_BUTTON && tb->menu_popup) {
        GtkWidget *top = okgtk_window_of(tb);
        int rx = 0, ry = 0;
        if (top && top->okwin) ok_window_get_root_xy(top->okwin, &rx, &ry);
        menu_popup_run(tb->menu_popup, rx + tb->alloc_x, ry + tb->alloc_y + tb->alloc_h + 2);
        return;
    }
    okgtk_emit_void((GObject *)tb, "clicked");
}

static void menu_popup_run(GtkWidget *menu, int sx, int sy) {
    if (!menu || menu->kind != OKGTK_KIND_MENU) return;
    reset_realize_rec(menu);
    GtkWidget *popup = gw_alloc(OKGTK_KIND_WINDOW);
    register_top(popup);
    popup->win_type = GTK_WINDOW_POPUP;
    popup->decorated = 0;
    popup->resizable = 1;
    popup->visible = 0;
    gtk_window_set_title((GtkWindow *)popup, "");
    popup->child = menu;
    menu->parent = popup;
    okgtk_measure(menu);
    int ww = menu->natural_w;
    if (ww < 140) ww = 140;
    int wh = menu->natural_h;
    if (wh < 20) wh = 20;
    popup->default_w = ww;
    popup->default_h = wh;
    gtk_widget_show_all(popup);
    if (popup->okwin) ok_window_move(popup->okwin, sx, sy);
    g_dirty = 1;
    while (popup->shown && !popup->closed && !g_quit_flag) gtk_main_iteration_do(TRUE);
    if (popup->shown) gtk_widget_hide(popup);
    if (popup->child == menu) popup->child = NULL;
    if (menu->parent == popup) menu->parent = NULL;
    popup->closed = 1;
    popup->shown = 0;
    popup->visible = 0;
    if (popup->okwin) ok_window_hide(popup->okwin);
    if (popup->uictx) popup->uictx->running = 0;
    reset_realize_rec(menu);
    g_dirty = 1;
}

static void insert_child_at(GtkWidget *parent, GtkWidget *child, int pos) {
    if (!parent || !child) return;
    if (pos < 0 || pos > parent->n_children) pos = parent->n_children;
    if (parent->n_children == parent->cap_children) {
        parent->cap_children = parent->cap_children ? parent->cap_children * 2 : 4;
        parent->children = g_realloc(parent->children, sizeof(GtkWidget *) * (size_t)parent->cap_children);
    }
    for (int i = parent->n_children; i > pos; i--) parent->children[i] = parent->children[i - 1];
    parent->children[pos] = child;
    parent->n_children++;
    child->parent = parent;
}

static GtkWidget *menu_item_alloc(OkGtkKind kind, const char *label) {
    GtkWidget *w = gw_alloc(kind);
    w->text = g_strdup(label ? label : "");
    return w;
}


/* ------------------------------------------------------------------ */
/* Round-4 widgets: popover, calendar, color/font/link buttons          */
/* ------------------------------------------------------------------ */
static int cal_month_days(int year, int month0) {
    static const int dm[12] = {31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31};
    if (month0 < 0) month0 = 0;
    if (month0 > 11) month0 = 11;
    int d = dm[month0];
    if (month0 == 1 && ((year % 4 == 0 && year % 100 != 0) || year % 400 == 0)) d = 29;
    return d;
}
static int cal_first_weekday(int year, int month0) {
    struct tm t;
    memset(&t, 0, sizeof(t));
    t.tm_year = year - 1900;
    t.tm_mon = month0;
    t.tm_mday = 1;
    t.tm_hour = 12;
    mktime(&t);
    return (t.tm_wday + 6) % 7;
}
static double cal_now_seconds(void) {
    struct timespec ts;
    clock_gettime(CLOCK_MONOTONIC, &ts);
    return (double)ts.tv_sec + (double)ts.tv_nsec / 1e9;
}

static void draw_popover_custom(OkWidget *ow, OkUiContext *ctx, OkSurface *s) {
    const OkTheme *t = ctx->theme ? ctx->theme : ok_theme_default();
    OkRect r = ow->rect;
    ok_surface_fill_round(s, r.x, r.y, r.w, r.h, 6, t->window_bg);
    ok_surface_frame(s, r.x, r.y, r.w, r.h, t->window_border);
    ok_surface_hline(s, r.x + 1, r.y + 1, r.w - 2, t->window_bg);
}

static void draw_calendar_custom(OkWidget *ow, OkUiContext *ctx, OkSurface *s) {
    const OkTheme *t = ctx->theme ? ctx->theme : ok_theme_default();
    GtkWidget *gw = ow ? ow->user_data : NULL;
    if (!gw) return;
    OkRect r = ow->rect;
    ok_surface_fill(s, r.x, r.y, r.w, r.h, t->window_bg);
    ok_surface_frame(s, r.x, r.y, r.w, r.h, t->window_border);
    /* header */
    int hh = 30;
    char title[64];
    g_snprintf(title, sizeof(title), "%d年%d月", gw->cal_year, gw->cal_month + 1);
    draw_text_in(s, ctx, (OkRect){ r.x + 26, r.y + 2, r.w - 52, hh }, title,
                 t->panel_text, OK_ALIGN_CENTER, 0);
    int ax = r.x + 12, ay = r.y + hh / 2;
    ok_surface_fill(s, ax - 1, ay, 7, 2, t->accent_dark);
    ok_surface_fill(s, ax, ay - 3, 2, 2, t->accent_dark);
    ok_surface_fill(s, ax + 1, ay + 1, 2, 2, t->accent_dark);
    int bx = r.x + r.w - 18, by = ay;
    ok_surface_fill(s, bx - 1, by, 7, 2, t->accent_dark);
    ok_surface_fill(s, bx + 3, by - 3, 2, 2, t->accent_dark);
    ok_surface_fill(s, bx + 2, by + 1, 2, 2, t->accent_dark);
    ok_surface_hline(s, r.x + 1, r.y + hh, r.w - 2, t->panel_border);
    /* weekdays */
    static const char *wd[7] = {"一", "二", "三", "四", "五", "六", "日"};
    int wy = r.y + hh + 2;
    int wh = 20;
    int cw = (r.w - 8) / 7;
    if (cw < 20) cw = 20;
    for (int c = 0; c < 7; c++) {
        int x = r.x + 4 + c * cw;
        draw_text_in(s, ctx, (OkRect){ x, wy, cw, wh }, wd[c], t->text_muted, OK_ALIGN_CENTER, 0);
    }
    /* days grid */
    int grid_y = wy + wh + 2;
    int rows = 6;
    int rh = (r.y + r.h - 4 - grid_y) / rows;
    if (rh < 18) rh = 18;
    int first = cal_first_weekday(gw->cal_year, gw->cal_month);
    int ndays = cal_month_days(gw->cal_year, gw->cal_month);
    for (int idx = 0; idx < 42; idx++) {
        int day = idx - first + 1;
        if (day < 1 || day > ndays) continue;
        int row = idx / 7, col = idx % 7;
        int x = r.x + 4 + col * cw;
        int y = grid_y + row * rh;
        int sel = (day == gw->cal_sel_day);
        if (sel) {
            ok_surface_fill_round(s, x + 2, y + 1, cw - 4, rh - 2, 4, t->accent);
        }
        char dbuf[8];
        g_snprintf(dbuf, sizeof(dbuf), "%d", day);
        OkColor dc = sel ? t->header_text : t->panel_text;
        draw_text_in(s, ctx, (OkRect){ x, y, cw, rh }, dbuf, dc, OK_ALIGN_CENTER, 0);
        if (day >= 1 && day <= 31 && (gw->cal_marks_mask & (1u << (day - 1)))) {
            int dx = x + cw / 2;
            ok_surface_fill(s, dx - 1, y + rh - 5, 3, 3, sel ? t->header_text : t->accent_dark);
        }
    }
}

static const unsigned char color_palette[30][3] = {
    {0,0,0}, {68,68,68}, {136,136,136}, {204,204,204}, {238,238,238}, {255,255,255},
    {198,40,40}, {229,57,53}, {244,143,177}, {255,112,67}, {255,167,38}, {255,235,59},
    {156,204,101}, {102,187,106}, {67,160,71}, {38,166,154}, {0,172,193}, {3,169,244},
    {30,136,229}, {33,150,243}, {66,165,245}, {94,53,177}, {123,31,162}, {142,36,170},
    {121,85,72}, {141,110,99}, {161,136,127}, {109,76,65}, {93,64,55}, {78,52,46}
};

static void draw_color_button_custom(OkWidget *ow, OkUiContext *ctx, OkSurface *s) {
    const OkTheme *t = ctx->theme ? ctx->theme : ok_theme_default();
    GtkWidget *gw = ow ? ow->user_data : NULL;
    OkRect r = ow->rect;
    ok_surface_fill_round(s, r.x, r.y, r.w, r.h, 4, t->btn_top);
    ok_surface_frame(s, r.x, r.y, r.w, r.h, t->btn_border);
    int sx = r.x + 8, sy = r.y + 6, sw = r.w - 16, sh = r.h - 12;
    if (sw > 4 && sh > 4 && gw) {
        GdkRGBA c = gw->color_rgba;
        ok_surface_fill(s, sx, sy, sw, sh, OK_COLOR((int)(c.red * 255.0 + 0.5),
                                                    (int)(c.green * 255.0 + 0.5),
                                                    (int)(c.blue * 255.0 + 0.5), 255));
        ok_surface_frame(s, sx, sy, sw, sh, t->entry_border);
    }
}

static gboolean color_palette_draw(GtkWidget *w, cairo_t *cr, gpointer data) {
    (void)data;
    int ww = gtk_widget_get_allocated_width(w);
    int wh = gtk_widget_get_allocated_height(w);
    cairo_set_source_rgb(cr, 0.98, 0.98, 0.97);
    cairo_rectangle(cr, 0, 0, ww, wh);
    cairo_fill(cr);
    for (int i = 0; i < 30; i++) {
        int col = i % 6, row = i / 6;
        int x = 12 + col * 28, y = 10 + row * 22;
        cairo_set_source_rgb(cr, color_palette[i][0] / 255.0,
                             color_palette[i][1] / 255.0, color_palette[i][2] / 255.0);
        cairo_rectangle(cr, x, y, 24, 18);
        cairo_fill(cr);
        cairo_set_source_rgb(cr, 0.45, 0.45, 0.45);
        cairo_set_line_width(cr, 1);
        cairo_rectangle(cr, x, y, 24, 18);
        cairo_stroke(cr);
    }
    return TRUE;
}

static void gtk_popover_popdown_internal(GtkWidget *pop);

static gboolean color_palette_press(GtkWidget *w, GdkEvent *event, gpointer data) {
    (void)w;
    GtkWidget *btn = data;
    if (!btn) return FALSE;
    int col = ((int)event->button.x - 12) / 28;
    int row = ((int)event->button.y - 10) / 22;
    if (col < 0 || col >= 6 || row < 0 || row >= 5) return FALSE;
    int idx = row * 6 + col;
    btn->color_rgba.red = color_palette[idx][0] / 255.0;
    btn->color_rgba.green = color_palette[idx][1] / 255.0;
    btn->color_rgba.blue = color_palette[idx][2] / 255.0;
    if (!btn->color_use_alpha) btn->color_rgba.alpha = 1.0;
    okgtk_emit_void((GObject *)btn, "color-set");
    okgtk_request_redraw(btn);
    if (btn->menu_popup) gtk_popover_popdown_internal(btn->menu_popup);
    return TRUE;
}

static void color_button_show_palette(GtkWidget *btn) {
    if (!btn) return;
    GtkWidget *pop = btn->menu_popup;
    if (!pop) {
        pop = gtk_popover_new(btn);
        GtkWidget *area = gtk_drawing_area_new();
        gtk_widget_set_size_request(area, 192, 128);
        g_signal_connect(area, "draw", G_CALLBACK(color_palette_draw), NULL);
        g_signal_connect(area, "button-press-event", G_CALLBACK(color_palette_press), btn);
        gtk_container_add(GTK_CONTAINER(pop), area);
        btn->menu_popup = pop;
    }
    gtk_popover_popup(GTK_POPOVER(pop));
}

static void draw_font_button_custom(OkWidget *ow, OkUiContext *ctx, OkSurface *s) {
    const OkTheme *t = ctx->theme ? ctx->theme : ok_theme_default();
    GtkWidget *gw = ow ? ow->user_data : NULL;
    OkRect r = ow->rect;
    ok_surface_fill_round(s, r.x, r.y, r.w, r.h, 4, t->btn_top);
    ok_surface_frame(s, r.x, r.y, r.w, r.h, t->btn_border);
    const char *fn = (gw && gw->font_name) ? gw->font_name : "Sans 12";
    char buf[96];
    g_snprintf(buf, sizeof(buf), "字体：%s", fn);
    draw_text_in(s, ctx, (OkRect){ r.x + 6, r.y, r.w - 22, r.h }, buf, t->btn_text, OK_ALIGN_LEFT, 0);
    int ax = r.x + r.w - 12, ay = r.y + r.h / 2;
    ok_surface_fill(s, ax, ay - 1, 6, 1, t->btn_text);
    ok_surface_fill(s, ax + 1, ay, 4, 1, t->btn_text);
    ok_surface_fill(s, ax + 2, ay + 1, 2, 1, t->btn_text);
}

static void on_font_choice_clicked(GtkButton *button, gpointer data) {
    (void)data;
    GtkWidget *b = (GtkWidget *)button;
    GtkWidget *target = g_object_get_data((GObject *)b, "font-target");
    const char *name = g_object_get_data((GObject *)b, "font-name");
    if (!target || !name) return;
    set_string(&target->font_name, name);
    okgtk_request_redraw(target);
    okgtk_emit_void((GObject *)target, "font-set");
    if (target->menu_popup) gtk_popover_popdown_internal(target->menu_popup);
}

static void font_button_show_choices(GtkWidget *btn) {
    if (!btn) return;
    GtkWidget *pop = btn->menu_popup;
    if (!pop) {
        pop = gtk_popover_new(btn);
        GtkWidget *box = gtk_box_new(GTK_ORIENTATION_VERTICAL, 4);
        gtk_widget_set_margin_start(box, 8); gtk_widget_set_margin_end(box, 8);
        gtk_widget_set_margin_top(box, 8); gtk_widget_set_margin_bottom(box, 8);
        static const char *fonts[] = {
            "Sans 10", "Sans 12", "Sans 14", "Sans 16",
            "Serif 14", "Serif 18", "Monospace 11", "Monospace 14"
        };
        for (int i = 0; i < 8; i++) {
            GtkWidget *b = gtk_button_new_with_label(fonts[i]);
            g_object_set_data((GObject *)b, "font-target", btn);
            g_object_set_data((GObject *)b, "font-name", (gpointer)fonts[i]);
            g_signal_connect(b, "clicked", G_CALLBACK(on_font_choice_clicked), NULL);
            gtk_box_pack_start(GTK_BOX(box), b, FALSE, FALSE, 0);
        }
        gtk_container_add(GTK_CONTAINER(pop), box);
        btn->menu_popup = pop;
    }
    gtk_popover_popup(GTK_POPOVER(pop));
}

static void draw_link_button_custom(OkWidget *ow, OkUiContext *ctx, OkSurface *s) {
    const OkTheme *t = ctx->theme ? ctx->theme : ok_theme_default();
    GtkWidget *gw = ow ? ow->user_data : NULL;
    OkRect r = ow->rect;
    const char *txt = (gw && gw->text) ? gw->text : "";
    OkColor c = (gw && gw->link_visited) ? OK_RGB(120, 70, 160) : OK_RGB(28, 95, 191);
    int tw = txt[0] ? text_width(txt) : 0;
    draw_text_in(s, ctx, (OkRect){ r.x + 4, r.y, r.w - 8, r.h }, txt, c, OK_ALIGN_LEFT, 0);
    if (tw > 0) ok_surface_hline(s, r.x + 4, r.y + r.h / 2 + font_px() / 2, tw, c);
    (void)t;
}

static gboolean emit_signal_string_ret(GObject *obj, const char *name, const char *str) {
    gboolean ret = FALSE;
    if (!obj || !name) return FALSE;
    int n = 0;
    OkGtkHandler *hs = okgo_handlers_begin(obj, &n);
    for (int i = 0; i < n; i++) {
        OkGtkHandler *h = &hs[i];
        if (strcmp(h->name, name) != 0 || !h->cb) continue;
        gboolean r;
        if (h->swapped)
            r = ((gboolean (*)(gpointer, GtkWidget *, const char *))h->cb)(h->data, (GtkWidget *)obj, str);
        else
            r = ((gboolean (*)(GtkWidget *, const char *, gpointer))h->cb)((GtkWidget *)obj, str, h->data);
        if (r) ret = TRUE;
    }
    return ret;
}

static void on_calendar_down_cb(OkWidget *ow, int x, int y) {
    GtkWidget *gw = ow ? ow->user_data : NULL;
    if (!gw || gw->kind != OKGTK_KIND_CALENDAR) return;
    OkRect r = ow->rect;
    int lx = x - r.x, ly = y - r.y;
    if (ly < 30) {
        if (gw->cal_display_options & GTK_CALENDAR_NO_MONTH_CHANGE) return;
        if (lx < 30) {
            gw->cal_month--;
            if (gw->cal_month < 0) { gw->cal_month = 11; gw->cal_year--; }
            okgtk_emit_void((GObject *)gw, "month-changed");
            okgtk_request_redraw(gw);
        } else if (lx > r.w - 30) {
            gw->cal_month++;
            if (gw->cal_month > 11) { gw->cal_month = 0; gw->cal_year++; }
            okgtk_emit_void((GObject *)gw, "month-changed");
            okgtk_request_redraw(gw);
        }
        return;
    }
    int cw = (r.w - 8) / 7;
    if (cw < 20) cw = 20;
    int grid_y = 30 + 2 + 20 + 2;
    int rh = (r.h - 4 - grid_y) / 6;
    if (rh < 18) rh = 18;
    if (ly < grid_y) return;
    int col = (lx - 4) / cw;
    int row = (ly - grid_y) / rh;
    if (col < 0 || col >= 7 || row < 0 || row >= 6) return;
    int first = cal_first_weekday(gw->cal_year, gw->cal_month);
    int day = row * 7 + col - first + 1;
    int ndays = cal_month_days(gw->cal_year, gw->cal_month);
    if (day < 1 || day > ndays) return;
    gw->cal_sel_day = day;
    double now = cal_now_seconds();
    int was_double = (gw->cal_last_click_day == day && now - gw->cal_last_click_time < 0.4);
    gw->cal_last_click_day = day;
    gw->cal_last_click_time = now;
    okgtk_request_redraw(gw);
    okgtk_emit_void((GObject *)gw, "day-selected");
    if (was_double) okgtk_emit_void((GObject *)gw, "day-selected-double-click");
}

static void on_color_button_down_cb(OkWidget *ow, int x, int y) {
    (void)x; (void)y;
    GtkWidget *gw = ow ? ow->user_data : NULL;
    if (gw) color_button_show_palette(gw);
}
static void on_font_button_down_cb(OkWidget *ow, int x, int y) {
    (void)x; (void)y;
    GtkWidget *gw = ow ? ow->user_data : NULL;
    if (gw) font_button_show_choices(gw);
}
static void on_link_button_down_cb(OkWidget *ow, int x, int y) {
    (void)x; (void)y;
    GtkWidget *gw = ow ? ow->user_data : NULL;
    if (!gw) return;
    gboolean handled = emit_signal_string_ret((GObject *)gw, "activate-link", gw->uri ? gw->uri : "");
    if (!handled) okgtk_emit_void((GObject *)gw, "clicked");
    gw->link_visited = 1;
    okgtk_request_redraw(gw);
}

static void gtk_popover_popdown_internal(GtkWidget *pop) {
    if (!pop || pop->kind != OKGTK_KIND_POPOVER) return;
    GtkWidget *pw = pop->popup_window;
    if (pw) {
        if (pw->shown) gtk_widget_hide(pw);
        pw->closed = 1;
        pw->shown = 0;
        pw->visible = 0;
        if (pw->okwin) ok_window_hide(pw->okwin);
        if (pw->uictx) pw->uictx->running = 0;
        if (pw->child == pop) pw->child = NULL;
        if (pop->parent == pw) pop->parent = NULL;
        pop->popup_window = NULL;
    }
    reset_realize_rec(pop);
    g_dirty = 1;
}


/* ------------------------------------------------------------------ */
/* Round-5 widgets: event box, viewport, arrow, size group,             */
/* scale/volume/radio tool buttons, popover menu, entry completion      */
/* ------------------------------------------------------------------ */
static GList *g_size_groups = NULL;

static void okgtk_apply_size_groups(void) {
    for (GList *g = g_size_groups; g; g = g->next) {
        GtkSizeGroup *sg = g->data;
        if (!sg || !sg->widgets || sg->mode == GTK_SIZE_GROUP_NONE) continue;
        int maxw = 0, maxh = 0;
        for (GList *l = sg->widgets; l; l = l->next) {
            GtkWidget *w = l->data;
            if (!w || w->closed || !w->visible) continue;
            if (w->natural_w > maxw) maxw = w->natural_w;
            if (w->natural_h > maxh) maxh = w->natural_h;
        }
        for (GList *l = sg->widgets; l; l = l->next) {
            GtkWidget *w = l->data;
            if (!w || w->closed) continue;
            if (sg->mode == GTK_SIZE_GROUP_HORIZONTAL || sg->mode == GTK_SIZE_GROUP_BOTH)
                if (w->natural_w < maxw) w->natural_w = maxw;
            if (sg->mode == GTK_SIZE_GROUP_VERTICAL || sg->mode == GTK_SIZE_GROUP_BOTH)
                if (w->natural_h < maxh) w->natural_h = maxh;
        }
    }
}

static void draw_event_box_custom(OkWidget *ow, OkUiContext *ctx, OkSurface *s) {
    const OkTheme *t = ctx->theme ? ctx->theme : ok_theme_default();
    GtkWidget *gw = ow ? ow->user_data : NULL;
    if (!gw || !gw->eb_visible_window) return;
    OkRect r = ow->rect;
    ok_surface_fill(s, r.x, r.y, r.w, r.h, t->window_bg);
    ok_surface_frame(s, r.x, r.y, r.w, r.h, t->window_border);
}

static void draw_viewport_custom(OkWidget *ow, OkUiContext *ctx, OkSurface *s) {
    const OkTheme *t = ctx->theme ? ctx->theme : ok_theme_default();
    GtkWidget *gw = ow ? ow->user_data : NULL;
    OkRect r = ow->rect;
    if (gw && gw->vp_shadow != GTK_SHADOW_NONE) {
        ok_surface_fill(s, r.x, r.y, r.w, r.h, t->panel_bg);
        ok_surface_frame(s, r.x, r.y, r.w, r.h, t->entry_border);
    }
}

static void draw_arrow_custom(OkWidget *ow, OkUiContext *ctx, OkSurface *s) {
    const OkTheme *t = ctx->theme ? ctx->theme : ok_theme_default();
    GtkWidget *gw = ow ? ow->user_data : NULL;
    OkRect r = ow->rect;
    int type = gw ? gw->arrow_type : GTK_ARROW_DOWN;
    if (type == GTK_ARROW_NONE) return;
    int size = r.w < r.h ? r.w : r.h;
    if (size > 14) size = 14;
    if (size < 6) size = 6;
    int cx = r.x + r.w / 2, cy = r.y + r.h / 2;
    for (int i = 0; i <= size / 2; i++) {
        int half = (size / 2 - i);
        if (type == GTK_ARROW_DOWN)
            ok_surface_fill(s, cx - half, cy - size / 2 + i, half * 2 + 1, 1, t->panel_text);
        else if (type == GTK_ARROW_UP)
            ok_surface_fill(s, cx - half, cy + size / 2 - i, half * 2 + 1, 1, t->panel_text);
        else if (type == GTK_ARROW_LEFT)
            ok_surface_fill(s, cx + size / 2 - i, cy - half, 1, half * 2 + 1, t->panel_text);
        else
            ok_surface_fill(s, cx - size / 2 + i, cy - half, 1, half * 2 + 1, t->panel_text);
    }
}

static void draw_scale_button_custom(OkWidget *ow, OkUiContext *ctx, OkSurface *s) {
    const OkTheme *t = ctx->theme ? ctx->theme : ok_theme_default();
    GtkWidget *gw = ow ? ow->user_data : NULL;
    OkRect r = ow->rect;
    ok_surface_fill_round(s, r.x, r.y, r.w, r.h, 4, t->btn_top);
    ok_surface_frame(s, r.x, r.y, r.w, r.h, t->btn_border);
    if (!gw) return;
    double span = gw->sb_max - gw->sb_min;
    double frac = span > 0 ? (gw->sb_value - gw->sb_min) / span : 0;
    if (frac < 0) frac = 0;
    if (frac > 1) frac = 1;
    char val[64];
    if (gw->sb_is_volume)
        g_snprintf(val, sizeof(val), "音量 %.0f", gw->sb_value);
    else
        g_snprintf(val, sizeof(val), "%.0f", gw->sb_value);
    draw_text_in(s, ctx, (OkRect){ r.x + 24, r.y + 2, r.w - 48, 16 }, val, t->btn_text, OK_ALIGN_CENTER, 0);
    draw_text_in(s, ctx, (OkRect){ r.x + 2, r.y, 20, r.h }, "−", t->btn_text, OK_ALIGN_CENTER, 0);
    draw_text_in(s, ctx, (OkRect){ r.x + r.w - 22, r.y, 20, r.h }, "+", t->btn_text, OK_ALIGN_CENTER, 0);
    int bx = r.x + 28, by = r.y + r.h - 10, bw = r.w - 56;
    if (bw > 8) {
        ok_surface_fill(s, bx, by, bw, 4, t->input_bg);
        ok_surface_frame(s, bx, by, bw, 4, t->entry_border);
        int fillw = (int)(bw * frac + 0.5);
        if (fillw > 0) ok_surface_fill(s, bx, by, fillw, 4, t->accent);
    }
}
static void on_scale_button_down_cb(OkWidget *ow, int x, int y) {
    (void)y;
    GtkWidget *gw = ow ? ow->user_data : NULL;
    if (!gw) return;
    OkRect r = ow->rect;
    double v = gw->sb_value;
    if (x - r.x < 22) v -= gw->sb_step;
    else if (r.x + r.w - x < 22) v += gw->sb_step;
    else {
        int bx = r.x + 28, bw = r.w - 56;
        if (bw > 8) {
            double frac = (double)(x - bx) / (double)bw;
            if (frac < 0) frac = 0;
            if (frac > 1) frac = 1;
            v = gw->sb_min + frac * (gw->sb_max - gw->sb_min);
            if (gw->sb_step > 0) v = gw->sb_min + ((int)((v - gw->sb_min) / gw->sb_step + 0.5)) * gw->sb_step;
        }
    }
    if (v < gw->sb_min) v = gw->sb_min;
    if (v > gw->sb_max) v = gw->sb_max;
    if (v != gw->sb_value) {
        gw->sb_value = v;
        okgtk_request_redraw(gw);
        okgtk_emit_void((GObject *)gw, "value-changed");
    }
}


/* ------------------------------------------------------------------ */
/* Round-6 widgets: GtkFileChooserDialog, GtkFileChooserButton         */
/* ------------------------------------------------------------------ */
static void fc_set_entry_text(GtkWidget *w, const char *path) {
    if (w && w->chooser_entry && path)
        gtk_entry_set_text(GTK_ENTRY(w->chooser_entry), path);
}
static void fc_populate(GtkWidget *w);
static void fc_on_row_activated(GtkListBox *box, GtkListBoxRow *row, gpointer data) {
    (void)box;
    GtkWidget *w = data;
    if (!w || !row) return;
    const char *path = g_object_get_data((GObject *)row, "fc-path");
    if (!path) return;
    struct stat st;
    if (stat(path, &st) == 0 && S_ISDIR(st.st_mode)) {
        set_string(&w->chooser_folder, path);
        fc_set_entry_text(w, path);
        fc_populate(w);
        return;
    }
    set_string(&w->chooser_name, path);
    fc_set_entry_text(w, path);
}
static void fc_on_response(GtkDialog *dlg, gint response_id, gpointer data) {
    (void)data;
    GtkWidget *w = (GtkWidget *)dlg;
    if (!w || !w->chooser_entry) return;
    if (response_id != GTK_RESPONSE_ACCEPT && response_id != GTK_RESPONSE_OK) return;
    const char *txt = gtk_entry_get_text(GTK_ENTRY(w->chooser_entry));
    if (!txt) return;
    char buf[1024];
    if (txt[0] == '/') g_snprintf(buf, sizeof(buf), "%s", txt);
    else g_snprintf(buf, sizeof(buf), "%s/%s",
                    w->chooser_folder && w->chooser_folder[0] ? w->chooser_folder : ".",
                    txt);
    set_string(&w->chooser_name, buf);
}
static void fc_add_row(GtkWidget *w, const char *label, const char *fullpath) {
    GtkWidget *row = gtk_list_box_row_new();
    GtkWidget *lab = gtk_label_new(label);
    gtk_widget_set_halign(lab, GTK_ALIGN_START);
    gtk_widget_set_margin_start(row, 8);
    gtk_list_box_row_set_child(GTK_LIST_BOX_ROW(row), lab);
    g_object_set_data((GObject *)row, "fc-path", g_strdup(fullpath));
    gtk_container_add(GTK_CONTAINER(w->chooser_list), row);
}
static void fc_populate(GtkWidget *w) {
    if (!w || !w->chooser_list || !w->chooser_folder) return;
    GtkWidget *list = w->chooser_list;
    while (list->n_children > 0)
        gtk_container_remove(GTK_CONTAINER(list), list->children[0]);
    GtkWidget *top = okgtk_window_of(w);
    if (top && top->shown && top->uictx) {
        /* list stays realized; new rows are realized on add */
    }
    fc_add_row(w, "..", w->chooser_folder);
    DIR *d = opendir(w->chooser_folder);
    if (!d) return;
    struct dirent *de;
    char names[128][128];
    int nd = 0;
    char files[256][128];
    int nf = 0;
    while ((de = readdir(d)) != NULL) {
        if (strcmp(de->d_name, ".") == 0 || strcmp(de->d_name, "..") == 0) continue;
        char full[1024];
        g_snprintf(full, sizeof(full), "%s/%s", w->chooser_folder, de->d_name);
        struct stat st;
        int isdir = (stat(full, &st) == 0 && S_ISDIR(st.st_mode));
        if (isdir) { if (nd < 128) g_snprintf(names[nd++], 128, "%s", de->d_name); }
        else { if (nf < 256) g_snprintf(files[nf++], 128, "%s", de->d_name); }
    }
    closedir(d);
    for (int i = 0; i < nd; i++) {
        char full[1024], lab[160];
        g_snprintf(full, sizeof(full), "%s/%s", w->chooser_folder, names[i]);
        g_snprintf(lab, sizeof(lab), "%s/", names[i]);
        fc_add_row(w, lab, full);
    }
    for (int i = 0; i < nf; i++) {
        char full[1024];
        g_snprintf(full, sizeof(full), "%s/%s", w->chooser_folder, files[i]);
        fc_add_row(w, files[i], full);
    }
    if (list->shown) gtk_widget_show_all(list);
    okgtk_request_redraw(w);
    GtkWidget *top2 = okgtk_window_of(w);
    if (top2) okgtk_layout_and_sync(top2);
}

static void draw_file_chooser_button_custom(OkWidget *ow, OkUiContext *ctx, OkSurface *s) {
    const OkTheme *t = ctx->theme ? ctx->theme : ok_theme_default();
    GtkWidget *gw = ow ? ow->user_data : NULL;
    OkRect r = ow->rect;
    ok_surface_fill_round(s, r.x, r.y, r.w, r.h, 4, t->btn_top);
    ok_surface_frame(s, r.x, r.y, r.w, r.h, t->btn_border);
    const char *show = (gw && gw->chooser_name && gw->chooser_name[0]) ? gw->chooser_name :
                       (gw && gw->chooser_folder) ? gw->chooser_folder : "";
    draw_text_in(s, ctx, (OkRect){ r.x + 8, r.y, r.w - 30, r.h }, show, t->btn_text, OK_ALIGN_LEFT, 0);
    int ax = r.x + r.w - 14, ay = r.y + r.h / 2;
    ok_surface_fill(s, ax, ay - 1, 6, 1, t->btn_text);
    ok_surface_fill(s, ax + 1, ay, 4, 1, t->btn_text);
    ok_surface_fill(s, ax + 2, ay + 1, 2, 1, t->btn_text);
}
static void on_fc_button_down_cb(OkWidget *ow, int x, int y) {
    (void)x; (void)y;
    GtkWidget *w = ow ? ow->user_data : NULL;
    if (!w) return;
    const char *title = w->text ? w->text : "选择文件";
    const char *ok_label = (w->chooser_action == GTK_FILE_CHOOSER_ACTION_SAVE) ? "保存" : "打开";
    GtkWidget *dlg = gtk_file_chooser_dialog_new(title, NULL,
        (GtkFileChooserAction)w->chooser_action, "取消", GTK_RESPONSE_CANCEL, ok_label, GTK_RESPONSE_ACCEPT, NULL);
    if (w->chooser_folder) gtk_file_chooser_set_current_folder((GtkFileChooser *)dlg, w->chooser_folder);
    if (w->chooser_name && w->chooser_name[0]) gtk_file_chooser_set_filename((GtkFileChooser *)dlg, w->chooser_name);
    int resp = gtk_dialog_run(GTK_DIALOG(dlg));
    if (resp == GTK_RESPONSE_ACCEPT || resp == GTK_RESPONSE_OK) {
        char *fn = gtk_file_chooser_get_filename((GtkFileChooser *)dlg);
        if (fn && fn[0]) {
            set_string(&w->chooser_name, fn);
            char *fld = gtk_file_chooser_get_current_folder((GtkFileChooser *)dlg);
            if (fld) set_string(&w->chooser_folder, fld);
            g_free(fld);
        }
        g_free(fn);
        okgtk_emit_void((GObject *)w, "file-set");
    }
    gtk_widget_destroy(dlg);
    okgtk_request_redraw(w);
    okgtk_layout_and_sync(okgtk_window_of(w));
}

static gboolean spinner_tick(gpointer data) {
    GtkWidget *w = data;
    if (!w || w->closed || !w->spinner_spinning) {
        if (w) w->spinner_timer = 0;
        return FALSE;
    }
    w->spinner_frame = (w->spinner_frame + 1) % 10;
    okgtk_request_redraw(w);
    return TRUE;
}

static void on_info_button_clicked_cb(OkWidget *ow) {
    GtkWidget *gw = ow ? ow->user_data : NULL;
    if (!gw) return;
    gpointer p = g_object_get_data((GObject *)gw, "ok-response-id");
    int response = (int)(intptr_t)p;
    GtkWidget *bar = gw->parent;
    while (bar && bar->kind != OKGTK_KIND_INFO_BAR) bar = bar->parent;
    if (bar) okgtk_emit_response(bar, response);
}

static void on_info_close_clicked_cb(OkWidget *ow) {
    GtkWidget *gw = ow ? ow->user_data : NULL;
    if (!gw) return;
    GtkWidget *bar = gw->parent;
    while (bar && bar->kind != OKGTK_KIND_INFO_BAR) bar = bar->parent;
    if (!bar) return;
    bar->info_revealed = 0;
    gtk_widget_set_visible(bar, FALSE);
    okgtk_emit_response(bar, GTK_RESPONSE_CLOSE);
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
        case OKGTK_KIND_TREE_VIEW: return OK_WIDGET_LIST;
        case OKGTK_KIND_TEXT_VIEW: return OK_WIDGET_PANEL;
        case OKGTK_KIND_SEARCH_ENTRY: return OK_WIDGET_ENTRY;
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
                if (g_object_get_data((GObject *)w, "ok-info-close"))
                    ow->on_click = on_info_close_clicked_cb;
                else if (g_object_get_data((GObject *)w, "ok-response-id"))
                    ow->on_click = on_info_button_clicked_cb;
                else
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
            case OKGTK_KIND_TREE_VIEW:
                ow->interactive = 1;
                ow->focusable = 1;
                ow->draw = draw_treeview_custom;
                ow->on_select = on_treeview_select_cb;
                ow->on_key = on_treeview_key_cb;
                break;
            case OKGTK_KIND_TEXT_VIEW:
                ow->interactive = 1;
                ow->focusable = 1;
                ow->draw = draw_textview_custom;
                ow->on_key = on_textview_key_cb;
                ow->on_mouse_down = on_textview_mouse_down_cb;
                ow->on_wheel = on_textview_wheel_cb;
                break;
            case OKGTK_KIND_SEARCH_ENTRY:
                ok_ui_set_text(ow, w->text ? w->text : "");
                ow->on_changed = on_entry_changed_cb;
                ow->on_activate = on_entry_activate_cb;
                ow->draw = draw_entry_custom;
                break;
            case OKGTK_KIND_PANED:
                ow->interactive = 1;
                ow->draw = draw_paned_custom;
                ow->on_mouse_down = on_paned_down_cb;
                ow->on_mouse_move = on_paned_move_cb;
                ow->on_mouse_up = on_paned_up_cb;
                break;
            case OKGTK_KIND_LIST_BOX:
                ow->interactive = 1;
                ow->draw = draw_list_box_custom;
                break;
            case OKGTK_KIND_LIST_BOX_ROW:
                ow->interactive = 1;
                ow->focusable = 1;
                ow->draw = draw_list_row_custom;
                ow->on_mouse_down = on_list_row_down_cb;
                break;
            case OKGTK_KIND_FLOW_BOX:
                ow->interactive = 1;
                ow->draw = draw_flow_box_custom;
                break;
            case OKGTK_KIND_FLOW_BOX_CHILD:
                ow->interactive = 1;
                ow->focusable = 1;
                ow->draw = draw_flow_child_custom;
                ow->on_mouse_down = on_flow_child_down_cb;
                break;
            case OKGTK_KIND_ACTION_BAR:
                ok_ui_set_text(ow, w->text ? w->text : "");
                ow->draw = draw_action_bar_custom;
                break;
            case OKGTK_KIND_INFO_BAR:
                ow->draw = draw_info_bar_custom;
                break;
            case OKGTK_KIND_SEARCH_BAR:
                ow->draw = draw_search_bar_custom;
                break;
            case OKGTK_KIND_SPINNER:
                ow->draw = draw_spinner_custom;
                break;
            case OKGTK_KIND_LEVEL_BAR:
                ow->draw = draw_level_bar_custom;
                break;
            case OKGTK_KIND_STATUSBAR:
                ow->draw = draw_statusbar_custom;
                break;
            case OKGTK_KIND_MENU_BAR:
                ow->draw = draw_menu_bar_custom;
                break;
            case OKGTK_KIND_MENU:
                ow->interactive = 1;
                ow->draw = draw_menu_custom;
                break;
            case OKGTK_KIND_MENU_ITEM:
            case OKGTK_KIND_CHECK_MENU_ITEM:
            case OKGTK_KIND_RADIO_MENU_ITEM:
                ow->interactive = 1;
                ow->draw = draw_menu_item_custom;
                ow->on_mouse_down = on_menu_item_down_cb;
                break;
            case OKGTK_KIND_SEPARATOR_MENU_ITEM:
                ow->draw = draw_menu_item_custom;
                break;
            case OKGTK_KIND_MENU_BUTTON:
                ow->interactive = 1;
                ow->draw = draw_menu_button_custom;
                ow->on_mouse_down = on_menu_button_down_cb;
                break;
            case OKGTK_KIND_TOOLBAR:
                ow->draw = draw_toolbar_custom;
                break;
            case OKGTK_KIND_TOOL_ITEM:
            case OKGTK_KIND_TOOL_BUTTON:
            case OKGTK_KIND_TOGGLE_TOOL_BUTTON:
            case OKGTK_KIND_MENU_TOOL_BUTTON:
                ow->interactive = 1;
                ow->draw = draw_tool_button_custom;
                ow->on_mouse_down = on_tool_button_down_cb;
                break;
            case OKGTK_KIND_SEPARATOR_TOOL_ITEM:
                ow->draw = draw_tool_button_custom;
                break;
            case OKGTK_KIND_DRAWING_AREA:
                ow->interactive = 1;
                ow->focusable = 1;
                ow->draw = draw_drawing_area_custom;
                ow->on_mouse_down = on_da_down_cb;
                ow->on_mouse_move = on_da_move_cb;
                ow->on_mouse_hover = on_da_hover_cb;
                ow->on_mouse_up = on_da_up_cb;
                ow->on_key = on_da_key_cb;
                ow->on_wheel = on_da_wheel_cb;
                break;
            case OKGTK_KIND_POPOVER:
                ow->draw = draw_popover_custom;
                break;
            case OKGTK_KIND_CALENDAR:
                ow->interactive = 1;
                ow->draw = draw_calendar_custom;
                ow->on_mouse_down = on_calendar_down_cb;
                break;
            case OKGTK_KIND_COLOR_BUTTON:
                ow->interactive = 1;
                ow->draw = draw_color_button_custom;
                ow->on_mouse_down = on_color_button_down_cb;
                break;
            case OKGTK_KIND_FONT_BUTTON:
                ow->interactive = 1;
                ow->draw = draw_font_button_custom;
                ow->on_mouse_down = on_font_button_down_cb;
                break;
            case OKGTK_KIND_LINK_BUTTON:
                ow->interactive = 1;
                ow->focusable = 1;
                ow->draw = draw_link_button_custom;
                ow->on_mouse_down = on_link_button_down_cb;
                break;
            case OKGTK_KIND_EVENT_BOX:
                ow->draw = draw_event_box_custom;
                break;
            case OKGTK_KIND_VIEWPORT:
                ow->draw = draw_viewport_custom;
                break;
            case OKGTK_KIND_ARROW:
                ow->draw = draw_arrow_custom;
                break;
            case OKGTK_KIND_SCALE_BUTTON:
            case OKGTK_KIND_VOLUME_BUTTON:
                ow->interactive = 1;
                ow->focusable = 1;
                ow->draw = draw_scale_button_custom;
                ow->on_mouse_down = on_scale_button_down_cb;
                break;
            case OKGTK_KIND_FILE_CHOOSER_BUTTON:
                ow->interactive = 1;
                ow->focusable = 1;
                ow->draw = draw_file_chooser_button_custom;
                ow->on_mouse_down = on_fc_button_down_cb;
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
        case OKGTK_KIND_LIST_BOX_ROW:
        case OKGTK_KIND_FLOW_BOX_CHILD:
        case OKGTK_KIND_SEARCH_BAR:
        case OKGTK_KIND_POPOVER:
        case OKGTK_KIND_EVENT_BOX:
        case OKGTK_KIND_VIEWPORT:
            if (w->child) okgtk_realize_tree(w->child, ctx);
            break;
        case OKGTK_KIND_INFO_BAR:
            if (w->dialog_content) okgtk_realize_tree(w->dialog_content, ctx);
            if (w->action_area) okgtk_realize_tree(w->action_area, ctx);
            break;
        case OKGTK_KIND_PANED:
        case OKGTK_KIND_LIST_BOX:
        case OKGTK_KIND_FLOW_BOX:
        case OKGTK_KIND_MENU_BAR:
        case OKGTK_KIND_MENU:
        case OKGTK_KIND_TOOLBAR:
            for (int i = 0; i < w->n_children; i++) okgtk_realize_tree(w->children[i], ctx);
            break;
        case OKGTK_KIND_ACTION_BAR:
            for (int i = 0; i < w->n_children; i++) okgtk_realize_tree(w->children[i], ctx);
            if (w->center_widget) okgtk_realize_tree(w->center_widget, ctx);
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
        case OKGTK_KIND_PANED: {
            int c0w = 0, c0h = 0, c1w = 0, c1h = 0;
            if (w->n_children > 0 && w->children[0]) {
                okgtk_measure(w->children[0]);
                c0w = w->children[0]->natural_w;
                c0h = w->children[0]->natural_h;
            }
            if (w->n_children > 1 && w->children[1]) {
                okgtk_measure(w->children[1]);
                c1w = w->children[1]->natural_w;
                c1h = w->children[1]->natural_h;
            }
            int hs = paned_handle_size(w);
            if (w->orientation == GTK_ORIENTATION_HORIZONTAL) {
                nw = c0w + hs + c1w; nh = c0h > c1h ? c0h : c1h;
            } else {
                nw = c0w > c1w ? c0w : c1w; nh = c0h + hs + c1h;
            }
            if (nw < 80) nw = 80;
            if (nh < 60) nh = 60;
            break;
        }
        case OKGTK_KIND_LIST_BOX: {
            int mw = 0, total_h = 0;
            for (int i = 0; i < w->n_children; i++) {
                GtkWidget *c = w->children[i];
                if (!child_visible_size_known(c)) continue;
                okgtk_measure(c);
                if (c->natural_w > mw) mw = c->natural_w;
                total_h += c->natural_h;
            }
            nw = mw > 0 ? mw : 140;
            nh = total_h > 0 ? total_h : 60;
            break;
        }
        case OKGTK_KIND_LIST_BOX_ROW: {
            int cw = 0, ch = 0;
            if (w->child) { okgtk_measure(w->child); cw = w->child->natural_w; ch = w->child->natural_h; }
            nw = cw + 16;
            if (nw < 120) nw = 120;
            nh = ch + 12;
            if (nh < 32) nh = 32;
            break;
        }
        case OKGTK_KIND_FLOW_BOX: {
            int mw = 0, mh = 0, total = 0, nvis = 0;
            for (int i = 0; i < w->n_children; i++) {
                GtkWidget *c = w->children[i];
                if (!child_visible_size_known(c)) continue;
                okgtk_measure(c);
                if (c->natural_w > mw) mw = c->natural_w;
                if (c->natural_h > mh) mh = c->natural_h;
                total += c->natural_w;
                nvis++;
            }
            int maxc = w->flow_max_children > 0 ? w->flow_max_children : 8;
            nw = total + (nvis > 1 ? w->flow_col_spacing * (nvis - 1) : 0);
            if (nw < 140) nw = 140;
            nh = mh > 0 ? mh : 48;
            if (nvis > maxc) nh = mh;
            w->hexpand = 1;
            break;
        }
        case OKGTK_KIND_FLOW_BOX_CHILD: {
            int cw = 0, ch = 0;
            if (w->child) { okgtk_measure(w->child); cw = w->child->natural_w; ch = w->child->natural_h; }
            nw = cw + 16;
            if (nw < 72) nw = 72;
            nh = ch + 12;
            if (nh < 48) nh = 48;
            break;
        }
        case OKGTK_KIND_ACTION_BAR: {
            int cw = 0, mh = 0;
            for (int i = 0; i < w->n_children; i++) {
                GtkWidget *c = w->children[i];
                if (!child_visible_size_known(c)) continue;
                okgtk_measure(c);
                cw += c->natural_w + 6;
                if (c->natural_h > mh) mh = c->natural_h;
            }
            if (w->center_widget) {
                okgtk_measure(w->center_widget);
                cw += w->center_widget->natural_w + 12;
                if (w->center_widget->natural_h > mh) mh = w->center_widget->natural_h;
            }
            nw = cw + 24;
            if (nw < 180) nw = 180;
            nh = 44;
            if (mh + 14 > nh) nh = mh + 14;
            w->hexpand = 1;
            break;
        }
        case OKGTK_KIND_INFO_BAR: {
            int cw = 0, ch = 0, aw = 0, ah = 0;
            if (w->dialog_content) { okgtk_measure(w->dialog_content); cw = w->dialog_content->natural_w; ch = w->dialog_content->natural_h; }
            if (w->action_area) { okgtk_measure(w->action_area); aw = w->action_area->natural_w; ah = w->action_area->natural_h; }
            nw = cw + aw + 28;
            if (nw < 200) nw = 200;
            nh = (ch > ah ? ch : ah) + 16;
            if (nh < 40) nh = 40;
            w->hexpand = 1;
            break;
        }
        case OKGTK_KIND_SEARCH_BAR: {
            int cw = 0, ch = 0;
            if (w->child) { okgtk_measure(w->child); cw = w->child->natural_w; ch = w->child->natural_h; }
            nw = cw + 24;
            if (nw < 200) nw = 200;
            nh = ch > 28 ? ch + 8 : 36;
            w->hexpand = 1;
            break;
        }
        case OKGTK_KIND_SEARCH_ENTRY:
            nw = w->width_chars > 0 ? w->width_chars * 8 + 20 : 180;
            nh = 28;
            break;
        case OKGTK_KIND_SPINNER:
            nw = nh = 24;
            break;
        case OKGTK_KIND_LEVEL_BAR:
            nw = 160; nh = 18;
            w->hexpand = 1;
            break;
        case OKGTK_KIND_STATUSBAR: {
            int aw = 0;
            if (w->child) { okgtk_measure(w->child); aw = w->child->natural_w; }
            nw = (aw > 120 ? aw : 120) + 120;
            nh = 26;
            w->hexpand = 1;
            break;
        }
        case OKGTK_KIND_MENU_BAR: {
            int total = 0;
            for (int i = 0; i < w->n_children; i++) {
                GtkWidget *c = w->children[i];
                if (!c || !c->visible || c->closed) continue;
                okgtk_measure(c);
                total += c->natural_w;
            }
            nw = total + 8;
            nh = 28;
            w->hexpand = 1;
            break;
        }
        case OKGTK_KIND_MENU: {
            int maxw = 0, total = 0;
            for (int i = 0; i < w->n_children; i++) {
                GtkWidget *c = w->children[i];
                if (!c || !c->visible || c->closed) continue;
                okgtk_measure(c);
                if (c->natural_w > maxw) maxw = c->natural_w;
                total += c->natural_h;
            }
            nw = maxw + 8;
            if (nw < 140) nw = 140;
            nh = total + 8;
            if (nh < 20) nh = 20;
            break;
        }
        case OKGTK_KIND_MENU_ITEM:
        case OKGTK_KIND_CHECK_MENU_ITEM:
        case OKGTK_KIND_RADIO_MENU_ITEM: {
            int tw = w->text ? text_width(w->text) : 0;
            if (w->parent && w->parent->kind == OKGTK_KIND_MENU_BAR) {
                nw = tw + 20;
                nh = 26;
            } else {
                int ind = (w->kind != OKGTK_KIND_MENU_ITEM || w->draw_as_radio) ? 1 : 0;
                nw = tw + (ind ? 48 : 26) + (w->submenu ? 18 : 0);
                if (nw < 140) nw = 140;
                nh = 26;
            }
            break;
        }
        case OKGTK_KIND_SEPARATOR_MENU_ITEM:
            nw = 120; nh = 9;
            break;
        case OKGTK_KIND_MENU_BUTTON: {
            int tw = w->text ? text_width(w->text) : 0;
            nw = tw + 36;
            if (nw < 44) nw = 44;
            nh = 28;
            break;
        }
        case OKGTK_KIND_TOOLBAR: {
            int total = 0;
            for (int i = 0; i < w->n_children; i++) {
                GtkWidget *c = w->children[i];
                if (!c || !c->visible || c->closed) continue;
                okgtk_measure(c);
                total += c->natural_w + 2;
            }
            nw = total + 12;
            if (nw < 80) nw = 80;
            nh = 36;
            w->hexpand = 1;
            break;
        }
        case OKGTK_KIND_TOOL_ITEM:
        case OKGTK_KIND_TOOL_BUTTON:
        case OKGTK_KIND_TOGGLE_TOOL_BUTTON:
        case OKGTK_KIND_MENU_TOOL_BUTTON: {
            int tw = w->text ? text_width(w->text) : 0;
            nw = tw + 26 + (w->kind == OKGTK_KIND_MENU_TOOL_BUTTON ? 12 : 0);
            if (nw < 36) nw = 36;
            nh = 28;
            break;
        }
        case OKGTK_KIND_SEPARATOR_TOOL_ITEM:
            nw = 10; nh = 24;
            break;
        case OKGTK_KIND_DRAWING_AREA:
            nw = w->width_req > 0 ? w->width_req : 200;
            nh = w->height_req > 0 ? w->height_req : 150;
            break;
        case OKGTK_KIND_POPOVER: {
            int cw = 0, ch = 0;
            if (w->child) { okgtk_measure(w->child); cw = w->child->natural_w; ch = w->child->natural_h; }
            nw = cw + 24;
            nh = ch + 20;
            if (nw < 80) nw = 80;
            if (nh < 40) nh = 40;
            break;
        }
        case OKGTK_KIND_CALENDAR:
            nw = 252; nh = 214;
            break;
        case OKGTK_KIND_COLOR_BUTTON:
            nw = 48; nh = 30;
            break;
        case OKGTK_KIND_FONT_BUTTON: {
            const char *fn = w->font_name ? w->font_name : "Sans 12";
            int tw = text_width(fn) + text_width("字体：") + 30;
            nw = tw < 120 ? 120 : tw;
            nh = 30;
            break;
        }
        case OKGTK_KIND_LINK_BUTTON: {
            int tw = w->text ? text_width(w->text) : 0;
            nw = tw + 12;
            if (nw < 40) nw = 40;
            nh = 24;
            break;
        }
        case OKGTK_KIND_EVENT_BOX:
        case OKGTK_KIND_VIEWPORT:
            if (w->child) { okgtk_measure(w->child); nw = w->child->natural_w; nh = w->child->natural_h; }
            else { nw = 80; nh = 60; }
            break;
        case OKGTK_KIND_ARROW:
            nw = 16; nh = 16;
            break;
        case OKGTK_KIND_SCALE_BUTTON:
        case OKGTK_KIND_VOLUME_BUTTON:
            nw = 180; nh = 30;
            break;
        case OKGTK_KIND_FILE_CHOOSER_BUTTON:
            nw = 240; nh = 30;
            break;
        case OKGTK_KIND_TREE_VIEW:
            nw = treeview_natural_width(w);
            nh = 140;
            break;
        case OKGTK_KIND_TEXT_VIEW:
            nw = 320;
            nh = 200;
            w->hexpand = 1;
            w->vexpand = 1;
            break;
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
        case OKGTK_KIND_PANED: {
            int hs = paned_handle_size(w);
            int pos = paned_effective_pos(w);
            GtkWidget *c1 = w->n_children > 0 ? w->children[0] : NULL;
            GtkWidget *c2 = w->n_children > 1 ? w->children[1] : NULL;
            if (w->orientation == GTK_ORIENTATION_HORIZONTAL) {
                int pw = pos;
                if (pw > iw - hs) pw = iw - hs;
                if (pw < 0) pw = 0;
                if (c1) okgtk_layout_tree(c1, ix, iy, pw, ih);
                if (c2) okgtk_layout_tree(c2, ix + pw + hs, iy, iw - pw - hs, ih);
            } else {
                int ph = pos;
                if (ph > ih - hs) ph = ih - hs;
                if (ph < 0) ph = 0;
                if (c1) okgtk_layout_tree(c1, ix, iy, iw, ph);
                if (c2) okgtk_layout_tree(c2, ix, iy + ph + hs, iw, ih - ph - hs);
            }
            break;
        }
        case OKGTK_KIND_LIST_BOX: {
            int y = iy;
            int any = 0;
            for (int i = 0; i < w->n_children; i++) {
                GtkWidget *c = w->children[i];
                if (!child_visible_size_known(c)) continue;
                any = 1;
                int ch = c->natural_h;
                if (y + ch > iy + ih) ch = iy + ih - y;
                if (ch < 0) ch = 0;
                okgtk_layout_tree(c, ix, y, iw, ch);
                y += ch;
            }
            if (!any && w->placeholder && child_visible_size_known(w->placeholder)) {
                int cw = w->placeholder->natural_w, ch = w->placeholder->natural_h;
                int px = ix + (iw - cw) / 2;
                int py = iy + (ih - ch) / 2;
                okgtk_layout_tree(w->placeholder, px, py, cw, ch);
            }
            break;
        }
        case OKGTK_KIND_LIST_BOX_ROW:
            if (w->child) okgtk_layout_tree(w->child, ix + 8, iy + 4, iw - 16, ih - 8);
            break;
        case OKGTK_KIND_FLOW_BOX: {
            int maxw = 0, maxh = 0;
            for (int i = 0; i < w->n_children; i++) {
                GtkWidget *c = w->children[i];
                if (!child_visible_size_known(c)) continue;
                if (c->natural_w > maxw) maxw = c->natural_w;
                if (c->natural_h > maxh) maxh = c->natural_h;
            }
            if (maxw < 1) maxw = 1;
            int colgap = w->flow_col_spacing, rowgap = w->flow_row_spacing;
            int cols = (iw + colgap) / (maxw + colgap);
            if (cols < 1) cols = 1;
            if (w->flow_max_children > 0 && cols > w->flow_max_children) cols = w->flow_max_children;
            int k = 0, x = ix, y = iy;
            for (int i = 0; i < w->n_children; i++) {
                GtkWidget *c = w->children[i];
                if (!child_visible_size_known(c)) continue;
                int cw = w->flow_homogeneous ? maxw : c->natural_w;
                int ch = w->flow_homogeneous ? maxh : c->natural_h;
                if (k == cols) { k = 0; x = ix; y += maxh + rowgap; }
                okgtk_layout_tree(c, x, y, cw, ch);
                x += cw + colgap;
                k++;
            }
            break;
        }
        case OKGTK_KIND_FLOW_BOX_CHILD:
            if (w->child) okgtk_layout_tree(w->child, ix + 8, iy + 6, iw - 16, ih - 12);
            break;
        case OKGTK_KIND_ACTION_BAR: {
            int ch_h = ih > 36 ? 30 : (ih > 8 ? ih - 8 : 0);
            int y = iy + (ih - ch_h) / 2;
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
                okgtk_layout_tree(c, right - cw, y, cw, ch_h);
                right -= cw + 6;
            }
            if (w->center_widget && child_visible_size_known(w->center_widget)) {
                okgtk_measure(w->center_widget);
                int cw = w->center_widget->natural_w, ch2 = ch_h;
                okgtk_layout_tree(w->center_widget, ix + (iw - cw) / 2, y, cw, ch2);
            }
            break;
        }
        case OKGTK_KIND_INFO_BAR: {
            int aw = 0;
            if (w->action_area) {
                okgtk_measure(w->action_area);
                aw = w->action_area->natural_w;
                if (aw > iw - 20) aw = iw - 20;
                if (aw < 0) aw = 0;
                int ah = w->action_area->natural_h;
                if (ah < 28) ah = 28;
                if (ah > ih - 8) ah = ih - 8;
                okgtk_layout_tree(w->action_area, ix + iw - 8 - aw, iy + (ih - ah) / 2, aw, ah);
            }
            if (w->dialog_content)
                okgtk_layout_tree(w->dialog_content, ix + 14, iy + 4, iw - 22 - aw, ih - 8);
            break;
        }
        case OKGTK_KIND_SEARCH_BAR:
            if (w->child) okgtk_layout_tree(w->child, ix + 8, iy + 4, iw - 16, ih - 8);
            break;
        case OKGTK_KIND_STATUSBAR:
            if (w->child) {
                int aw = w->child->natural_w;
                if (aw > iw / 2) aw = iw / 2;
                okgtk_layout_tree(w->child, ix + iw - aw - 12, iy + 2, aw, ih - 4);
            }
            break;
        case OKGTK_KIND_MENU_BAR: {
            int x = ix + 4;
            for (int i = 0; i < w->n_children; i++) {
                GtkWidget *c = w->children[i];
                if (!c || !c->visible || c->closed) continue;
                int cw = c->natural_w;
                if (x + cw > ix + iw) cw = ix + iw - x;
                if (cw < 0) cw = 0;
                okgtk_layout_tree(c, x, iy, cw, ih);
                x += cw;
            }
            break;
        }
        case OKGTK_KIND_MENU: {
            int y = iy + 4;
            for (int i = 0; i < w->n_children; i++) {
                GtkWidget *c = w->children[i];
                if (!c || !c->visible || c->closed) continue;
                int ch = c->natural_h;
                okgtk_layout_tree(c, ix + 4, y, iw - 8, ch);
                y += ch;
            }
            break;
        }
        case OKGTK_KIND_TOOLBAR: {
            int x = ix + 6;
            int ch = ih - 8;
            if (ch > 30) ch = 30;
            if (ch < 0) ch = 0;
            int y = iy + (ih - ch) / 2;
            for (int i = 0; i < w->n_children; i++) {
                GtkWidget *c = w->children[i];
                if (!c || !c->visible || c->closed) continue;
                int cw = c->natural_w;
                if (x + cw > ix + iw - 4) cw = ix + iw - 4 - x;
                if (cw < 0) cw = 0;
                okgtk_layout_tree(c, x, y, cw, ch);
                x += cw + 2;
            }
            break;
        }
        case OKGTK_KIND_POPOVER:
            if (w->child) okgtk_layout_tree(w->child, ix + 12, iy + 10,
                                            iw - 24 > 0 ? iw - 24 : 0,
                                            ih - 20 > 0 ? ih - 20 : 0);
            break;
        case OKGTK_KIND_EVENT_BOX:
        case OKGTK_KIND_VIEWPORT:
            if (w->child) okgtk_layout_tree(w->child, ix, iy, iw, ih);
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
            case OKGTK_KIND_TREE_VIEW: {
                GtkListStore *store = (GtkListStore *)w->tree_model;
                int rows = store ? store->n_rows : 0;
                ow->interactive = 1;
                ow->focusable = sens ? 1 : 0;
                ow->option_count = rows > 0 ? rows : 0;
                int want_header = w->headers_visible && w->n_tree_columns > 0;
                if (want_header && ow->text[0] == 0) ok_ui_set_text(ow, " ");
                else if (!want_header && ow->text[0] != 0) { ow->text[0] = 0; ow->text_len = 0; }
                if (w->tree_selection &&
                    ((GtkTreeSelection *)w->tree_selection)->mode == GTK_SELECTION_NONE)
                    w->sel_row = -1;
                if (w->sel_row >= rows) w->sel_row = rows > 0 ? rows - 1 : -1;
                if (w->sel_row < -1) w->sel_row = -1;
                if (ow->selected != w->sel_row) ow->selected = w->sel_row;
                int hh = want_header ? 22 : 0;
                int vis = (ow->rect.h - hh) / 22;
                if (vis < 1) vis = 1;
                int maxs = rows - vis;
                if (maxs < 0) maxs = 0;
                if (ow->scroll < 0) ow->scroll = 0;
                if (ow->scroll > maxs) ow->scroll = maxs;
                break;
            }
            case OKGTK_KIND_TEXT_VIEW:
                ow->interactive = 1;
                ow->focusable = sens ? 1 : 0;
                break;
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
    okgtk_apply_size_groups();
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
        int borderless = (w->win_type == GTK_WINDOW_POPUP) || !w->decorated;
        w->okwin = ok_window_open_ex(ctx, ww, wh, (w->text && w->text[0]) ? w->text : "okuikit", borderless);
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
    w->app = application; w->appwin_show_menubar = 1;
    if (application) gtk_application_add_window(application, (GtkWindow *)w);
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
void gtk_window_move(GtkWindow *window, gint x, gint y) {
    GtkWidget *w = (GtkWidget *)window;
    if (w) { w->win_pos_x = x; w->win_pos_y = y; }
    if (w && w->okwin) ok_window_move(w->okwin, x, y);
}
void gtk_window_resize(GtkWindow *window, gint width, gint height) {
    gtk_window_set_default_size(window, width, height);
}
void gtk_window_add_accel_group(GtkWindow *window, GtkAccelGroup *accel_group) { (void)window; (void)accel_group; }
void gtk_window_set_modal(GtkWindow *window, gboolean modal) {
    GtkWidget *w = (GtkWidget *)window;
    if (w) w->window_modal = modal ? 1 : 0;
}
void gtk_window_set_icon_name(GtkWindow *window, const gchar *name) {
    GtkWidget *w = (GtkWidget *)window;
    if (w) set_string(&w->icon_name, name ? name : "");
}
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
    if (!widget || widget->no_show_all) return;
    widget->visible = 1;
    for (int i = 0; i < widget->n_children; i++)
        if (widget->children[i]->child_visible && !widget->children[i]->no_show_all) gtk_widget_show_all(widget->children[i]);
    for (int i = 0; i < widget->n_grid; i++)
        if (widget->grid[i].child->child_visible && !widget->grid[i].child->no_show_all) gtk_widget_show_all(widget->grid[i].child);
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
    if (widget->sensitive) widget->state_flags &= ~GTK_STATE_FLAG_INSENSITIVE;
    else widget->state_flags |= GTK_STATE_FLAG_INSENSITIVE;
    okgtk_request_redraw(widget);
}
gboolean gtk_widget_get_sensitive(GtkWidget *widget) { return widget && widget->sensitive ? TRUE : FALSE; }
void gtk_widget_set_can_focus(GtkWidget *widget, gboolean can_focus) { if (widget) widget->can_focus = can_focus ? 1 : 0; }
gboolean gtk_widget_get_can_focus(GtkWidget *widget) { return widget && widget->can_focus ? TRUE : FALSE; }
gboolean gtk_widget_grab_focus(GtkWidget *widget) {
    if (!widget) return FALSE;
    GtkWidget *top = okgtk_window_of(widget);
    OkUiContext *ctx = top ? top->uictx : NULL;
    if (!ctx || !widget->okw || !widget->okw->visible || !widget->okw->enabled ||
        !widget->okw->focusable)
        return FALSE;
    for (OkWidget *w = ctx->widgets; w; w = w->next) w->focused = (w == widget->okw);
    ctx->focused = widget->okw;
    okgtk_request_redraw(widget);
    return TRUE;
}
void gtk_widget_grab_default(GtkWidget *widget) {
    if (!widget) return;
    widget->can_default = 1;
    GtkWidget *top = okgtk_window_of(widget);
    if (top) top->default_widget = widget;
}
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

void gtk_widget_set_name(GtkWidget *widget, const gchar *name) {
    if (!widget) return;
    set_string(&widget->widget_name, name);
    okgtk_request_redraw(widget);
}
GtkWidget *gtk_widget_get_toplevel(GtkWidget *widget) { return okgtk_window_of(widget); }
GtkWidget *gtk_widget_get_parent(GtkWidget *widget) { return widget ? widget->parent : NULL; }
void gtk_widget_queue_draw(GtkWidget *widget) { okgtk_request_redraw(widget); }
void gtk_widget_queue_resize(GtkWidget *widget) { okgtk_request_redraw(widget); }
void gtk_widget_set_can_default(GtkWidget *widget, gboolean can_default) { if (widget) widget->can_default = can_default ? 1 : 0; }
void gtk_widget_set_focus_on_click(GtkWidget *widget, gboolean focus_on_click) { if (widget) widget->focus_on_click = focus_on_click ? 1 : 0; }
void gtk_widget_set_tooltip_text(GtkWidget *widget, const gchar *text) {
    if (!widget) return;
    set_string(&widget->tooltip_text, text);
    g_free(widget->tooltip_markup); widget->tooltip_markup = NULL;
    widget->has_tooltip = text && text[0] ? 1 : 0;
}
GtkWidget *gtk_widget_get_ancestor(GtkWidget *widget, GType widget_type) { (void)widget_type; return widget ? widget->parent : NULL; }
gboolean gtk_widget_is_visible(GtkWidget *widget) { return widget && widget->visible ? TRUE : FALSE; }
void gtk_widget_add_events(GtkWidget *widget, gint events) { if (widget) widget->events |= (guint)events; }
void gtk_widget_set_events(GtkWidget *widget, gint events) { if (widget) widget->events = (guint)events; }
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
void gtk_widget_set_opacity(GtkWidget *widget, gdouble opacity) {
    if (!widget) return;
    if (opacity < 0.0) opacity = 0.0;
    if (opacity > 1.0) opacity = 1.0;
    widget->opacity = opacity;
    okgtk_request_redraw(widget);
}
void gtk_widget_get_allocation(GtkWidget *widget, void *allocation) {
    if (!allocation) return;
    int *a = (int *)allocation;
    if (widget) { a[0] = widget->alloc_x; a[1] = widget->alloc_y; a[2] = widget->alloc_w; a[3] = widget->alloc_h; }
}
void gtk_widget_set_app_paintable(GtkWidget *widget, gboolean app_paintable) { if (widget) widget->app_paintable = app_paintable ? 1 : 0; }
void gtk_widget_set_no_show_all(GtkWidget *widget, gboolean no_show_all) { if (widget) widget->no_show_all = no_show_all ? 1 : 0; }
void gtk_widget_set_has_window(GtkWidget *widget, gboolean has_window) { if (widget) widget->has_window = has_window ? 1 : 0; }
void gtk_widget_set_realized(GtkWidget *widget, gboolean realized) { if (widget) widget->realized = realized ? 1 : 0; }
void gtk_widget_set_parent_window(GtkWidget *widget, gpointer parent_window) { (void)widget; (void)parent_window; }
void gtk_widget_set_double_buffered(GtkWidget *widget, gboolean double_buffered) { if (widget) widget->double_buffered = double_buffered ? 1 : 0; }
void gtk_widget_override_background_color(GtkWidget *widget, guint state, const GdkRGBA *color) { (void)widget; (void)state; (void)color; }
void gtk_widget_override_color(GtkWidget *widget, guint state, const GdkRGBA *color) { (void)widget; (void)state; (void)color; }
void gtk_widget_override_font(GtkWidget *widget, const PangoFontDescription *font_desc) { (void)widget; (void)font_desc; }
void gtk_widget_hide_on_delete(GtkWidget *widget) { (void)widget; }
void gtk_widget_set_direction(GtkWidget *widget, gint dir) { if (widget) widget->direction = dir; }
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
        c->kind == OKGTK_KIND_REVEALER || c->kind == OKGTK_KIND_POPOVER ||
        c->kind == OKGTK_KIND_EVENT_BOX || c->kind == OKGTK_KIND_VIEWPORT) {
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
    GtkWidget *o = (GtkWidget *)overlay; if (!o) return; o->r53_pass_list = g_list_remove(o->r53_pass_list, widget); if (pass_through) o->r53_pass_list = g_list_append(o->r53_pass_list, widget);
}

/* ------------------------------------------------------------------ */
/* Scrolled window / Frame                                             */
/* ------------------------------------------------------------------ */
GtkWidget *gtk_scrolled_window_new(GtkAdjustment *hadjustment, GtkAdjustment *vadjustment) {
    GtkWidget *w = gw_alloc(OKGTK_KIND_SCROLLED_WINDOW);
    if (w) { w->sw_hadj = hadjustment; w->sw_vadj = vadjustment; w->sw_hpol = GTK_POLICY_AUTOMATIC; w->sw_vpol = GTK_POLICY_AUTOMATIC; w->sw_overlay = 1; }
    w->hexpand = 1; w->vexpand = 1;
    return w;
}
void gtk_scrolled_window_set_policy(GtkScrolledWindow *scrolled_window,
                                    GtkPolicyType hscrollbar_policy, GtkPolicyType vscrollbar_policy) {
    GtkWidget *w = (GtkWidget *)scrolled_window; if (w) { w->sw_hpol = hscrollbar_policy; w->sw_vpol = vscrollbar_policy; }
}
void gtk_scrolled_window_set_shadow_type(GtkScrolledWindow *scrolled_window, GtkShadowType type) {
    GtkWidget *w = (GtkWidget *)scrolled_window; if (w) w->sw_shadow = (int)type;
}
void gtk_scrolled_window_set_min_content_height(GtkScrolledWindow *scrolled_window, gint height) {
    GtkWidget *w = (GtkWidget *)scrolled_window;
    if (w) { w->sw_minh = height; if (height > 0) w->height_req = height; okgtk_request_redraw(w); }
}
void gtk_scrolled_window_set_min_content_width(GtkScrolledWindow *scrolled_window, gint width) {
    GtkWidget *w = (GtkWidget *)scrolled_window;
    if (w) { w->sw_minw = width; if (width > 0) w->width_req = width; okgtk_request_redraw(w); }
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
    GtkWidget *w = (GtkWidget *)label;
    char *plain = strip_markup(str);
    gtk_label_set_text(label, plain);
    if (w) w->label_use_markup = 1;
    g_free(plain);
}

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
void gtk_toggle_button_set_mode(GtkToggleButton *toggle_button, gboolean draw_indicator) { GtkWidget *w = (GtkWidget *)toggle_button; if (w) w->r51_toggle_mode = draw_indicator ? 0 : 1; }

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
GtkWidget *gtk_entry_new(void) {
    GtkWidget *w = gw_alloc(OKGTK_KIND_ENTRY);
    w->entry_icon_pos = 1;
    return w;
}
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
GtkWidget *gtk_notebook_new(void) { GtkWidget *n = gw_alloc(OKGTK_KIND_NOTEBOOK); if (n) { n->show_tabs = 1; n->show_border = 1; } return n; }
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
void gtk_notebook_set_show_tabs(GtkNotebook *notebook, gboolean show_tabs) { GtkWidget *n = (GtkWidget *)notebook; if (n) n->show_tabs = show_tabs ? 1 : 0; }
void gtk_notebook_set_tab_pos(GtkNotebook *notebook, GtkPositionType pos) { GtkWidget *n = (GtkWidget *)notebook; if (n) n->tab_pos = pos; }
void gtk_notebook_set_scrollable(GtkNotebook *notebook, gboolean scrollable) { GtkWidget *n = (GtkWidget *)notebook; if (n) n->scrollable = scrollable ? 1 : 0; }
void gtk_notebook_set_show_border(GtkNotebook *notebook, gboolean show_border) { GtkWidget *n = (GtkWidget *)notebook; if (n) n->show_border = show_border ? 1 : 0; }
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
GtkWidget *gtk_image_new(void) { GtkWidget *w = image_alloc(NULL, NULL); w->img_storage = 0; return w; }
GtkWidget *gtk_image_new_from_icon_name(const gchar *icon_name, GtkIconSize size) {
    (void)size;
    GtkWidget *w = image_alloc(icon_name, NULL); w->img_storage = 3; return w;
}
GtkWidget *gtk_image_new_from_file(const gchar *filename) { GtkWidget *w = image_alloc(NULL, filename); w->img_storage = 1; w->img_pixbuf = NULL; return w; }
GtkWidget *gtk_image_new_from_stock(const gchar *stock_id, GtkIconSize size) {
    (void)size;
    GtkWidget *w = image_alloc(stock_id, NULL); w->img_storage = 2; w->img_icon_set = NULL; return w;
}
void gtk_image_set_from_icon_name(GtkImage *image, const gchar *icon_name, GtkIconSize size) {
    GtkWidget *w = (GtkWidget *)image;
    (void)size;
    if (w) { set_string(&w->icon_name, icon_name); w->img_storage = 3; w->img_pixbuf = NULL; w->img_gicon = NULL; okgtk_request_redraw(w); }
}
void gtk_image_set_from_file(GtkImage *image, const gchar *filename) {
    GtkWidget *w = (GtkWidget *)image;
    if (!w) return;
    const char *base = filename ? strrchr(filename, '/') : NULL;
    base = base ? base + 1 : filename;
    set_string(&w->text, base); w->img_storage = 1; w->img_pixbuf = NULL;
    okgtk_request_redraw(w);
}
void gtk_image_clear(GtkImage *image) {
    GtkWidget *w = (GtkWidget *)image;
    if (w) { set_string(&w->icon_name, NULL); set_string(&w->text, NULL); w->img_storage = 0; w->img_pixbuf = NULL; w->img_gicon = NULL; w->img_anim = NULL; w->img_surface = NULL; w->img_icon_set = NULL; okgtk_request_redraw(w); }
}
void gtk_image_set_pixel_size(GtkImage *image, gint pixel_size) {
    GtkWidget *w = (GtkWidget *)image;
    if (w) { w->pixel_size = pixel_size > 0 ? pixel_size : 24; w->img_pixel_size2 = w->pixel_size; okgtk_request_redraw(w); }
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
void gtk_dialog_set_alternative_button_order_from_array(GtkDialog *dialog, gint n_params, gint *new_order) { GtkWidget *w = (GtkWidget *)dialog; if (!w) return; g_free(w->r55_alt_order); w->r55_alt_order = NULL; w->r55_dialog_alt_n = 0; if (!new_order || n_params <= 0) return; w->r55_alt_order = g_new0(gint, n_params); for (int i = 0; i < n_params; i++) w->r55_alt_order[i] = new_order[i]; w->r55_dialog_alt_n = n_params; }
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
        case GTK_TYPE_TREE_VIEW: return gtk_tree_view_new();
        case GTK_TYPE_TEXT_VIEW: return gtk_text_view_new();
        case GTK_TYPE_TEXT_BUFFER: return (GtkWidget *)gtk_text_buffer_new(NULL);
        case GTK_TYPE_MENU_BAR: return gtk_menu_bar_new();
        case GTK_TYPE_MENU: return gtk_menu_new();
        case GTK_TYPE_MENU_ITEM: return gtk_menu_item_new();
        case GTK_TYPE_CHECK_MENU_ITEM: return gtk_check_menu_item_new();
        case GTK_TYPE_RADIO_MENU_ITEM: return gtk_radio_menu_item_new(NULL);
        case GTK_TYPE_SEPARATOR_MENU_ITEM: return gtk_separator_menu_item_new();
        case GTK_TYPE_MENU_BUTTON: return gtk_menu_button_new();
        case GTK_TYPE_TOOLBAR: return gtk_toolbar_new();
        case GTK_TYPE_TOOL_BUTTON: return gtk_tool_button_new(NULL, NULL);
        case GTK_TYPE_TOGGLE_TOOL_BUTTON: return gtk_toggle_tool_button_new();
        case GTK_TYPE_MENU_TOOL_BUTTON: return gtk_menu_tool_button_new(NULL, NULL);
        case GTK_TYPE_SEPARATOR_TOOL_ITEM: return gtk_separator_tool_item_new();
        case GTK_TYPE_DRAWING_AREA: return gtk_drawing_area_new();
        case GTK_TYPE_POPOVER: return gtk_popover_new(NULL);
        case GTK_TYPE_CALENDAR: return gtk_calendar_new();
        case GTK_TYPE_COLOR_BUTTON: return gtk_color_button_new();
        case GTK_TYPE_FONT_BUTTON: return gtk_font_button_new();
        case GTK_TYPE_LINK_BUTTON: return gtk_link_button_new("");
        case GTK_TYPE_EVENT_BOX: return gtk_event_box_new();
        case GTK_TYPE_VIEWPORT: return gtk_viewport_new(NULL, NULL);
        case GTK_TYPE_ARROW: return gtk_arrow_new(GTK_ARROW_RIGHT, GTK_SHADOW_NONE);
        case GTK_TYPE_SCALE_BUTTON: return gtk_scale_button_new(GTK_ICON_SIZE_BUTTON, 0.0, 100.0, 1.0, NULL);
        case GTK_TYPE_VOLUME_BUTTON: return gtk_volume_button_new();
        case GTK_TYPE_RADIO_TOOL_BUTTON: return gtk_radio_tool_button_new(NULL);
        case GTK_TYPE_POPOVER_MENU: return gtk_popover_menu_new();
        case GTK_TYPE_ABOUT_DIALOG: return gtk_about_dialog_new();
        case GTK_TYPE_LAYOUT: return gtk_layout_new(NULL, NULL);
        case GTK_TYPE_FILE_CHOOSER_DIALOG: return gtk_file_chooser_dialog_new("选择文件", NULL, GTK_FILE_CHOOSER_ACTION_OPEN, NULL);
        case GTK_TYPE_FILE_CHOOSER_BUTTON: return gtk_file_chooser_button_new("选择文件", GTK_FILE_CHOOSER_ACTION_OPEN);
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
    GtkWidget *w = (GtkWidget *)bar; if (w) w->r51_hdr_show_close = setting ? 1 : 0;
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
void gtk_header_bar_set_decoration_layout(GtkHeaderBar *bar, const gchar *layout) { GtkWidget *w = (GtkWidget *)bar; if (w) { g_free(w->r51_hdr_decoration); w->r51_hdr_decoration = g_strdup(layout); } }
void gtk_header_bar_set_custom_title(GtkHeaderBar *bar, GtkWidget *title_widget) {
    GtkWidget *w = (GtkWidget *)bar;
    if (!w) return;
    if (title_widget && title_widget->kind == OKGTK_KIND_LABEL && title_widget->text)
        set_string(&w->text, title_widget->text);
    w->r51_hdr_custom = title_widget;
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

/* ================================================================== */
/* GtkListStore / GtkTreeModel                                         */
/* ================================================================== */
static int utf8_char_bytes(unsigned char c) {
    if (c < 0x80) return 1;
    if ((c & 0xE0) == 0xC0) return 2;
    if ((c & 0xF0) == 0xE0) return 3;
    if ((c & 0xF8) == 0xF0) return 4;
    return 1;
}

static void list_store_finalize(GObject *obj) {
    GtkListStore *store = (GtkListStore *)obj;
    if (!store) return;
    for (int r = 0; r < store->n_rows; r++) {
        OkTreeCell *cells = store->rows[r];
        if (!cells) continue;
        for (int c = 0; c < store->n_columns; c++) g_free(cells[c].str);
        g_free(cells);
    }
    g_free(store->rows);
    g_free(store->types);
    g_free(store);
}

GtkListStore *gtk_list_store_newv(gint n_columns, GType *types) {
    if (n_columns < 0) n_columns = 0;
    GtkListStore *store = g_malloc0(sizeof(GtkListStore));
    okgo_object_init(&store->parent_instance, 0, list_store_finalize);
    store->n_columns = n_columns;
    store->stamp = 1;
    if (n_columns > 0) {
        store->types = g_malloc0(sizeof(GType) * (size_t)n_columns);
        if (types) memcpy(store->types, types, sizeof(GType) * (size_t)n_columns);
    }
    return store;
}

GtkListStore *gtk_list_store_new(gint n_columns, ...) {
    if (n_columns < 0) n_columns = 0;
    GType *types = n_columns > 0 ? g_malloc0(sizeof(GType) * (size_t)n_columns) : NULL;
    va_list ap;
    va_start(ap, n_columns);
    for (int i = 0; i < n_columns; i++) types[i] = (GType)va_arg(ap, int);
    va_end(ap);
    GtkListStore *store = gtk_list_store_newv(n_columns, types);
    g_free(types);
    return store;
}

static int list_store_valid_iter(GtkListStore *store, GtkTreeIter *iter) {
    return store && iter && iter->stamp == store->stamp &&
           iter->row >= 0 && iter->row < store->n_rows;
}

static OkTreeCell *list_store_cell(GtkListStore *store, int row, int col) {
    if (!store || row < 0 || row >= store->n_rows || col < 0 || col >= store->n_columns) return NULL;
    return &store->rows[row][col];
}

static void list_store_insert_row(GtkListStore *store, GtkTreeIter *iter, int pos) {
    if (!store) return;
    if (pos < 0 || pos > store->n_rows) pos = store->n_rows;
    if (store->n_rows == store->cap_rows) {
        store->cap_rows = store->cap_rows ? store->cap_rows * 2 : 8;
        store->rows = g_realloc(store->rows, sizeof(OkTreeCell *) * (size_t)store->cap_rows);
    }
    memmove(&store->rows[pos + 1], &store->rows[pos],
            sizeof(OkTreeCell *) * (size_t)(store->n_rows - pos));
    store->rows[pos] = store->n_columns > 0
        ? g_malloc0(sizeof(OkTreeCell) * (size_t)store->n_columns) : NULL;
    if (store->rows[pos]) {
        for (int c = 0; c < store->n_columns; c++) store->rows[pos][c].type = store->types[c];
    }
    store->n_rows++;
    if (iter) { iter->stamp = store->stamp; iter->row = pos; }
    okgtk_request_redraw(NULL);
}

void gtk_list_store_append(GtkListStore *list_store, GtkTreeIter *iter) {
    list_store_insert_row(list_store, iter, list_store ? list_store->n_rows : 0);
}
void gtk_list_store_prepend(GtkListStore *list_store, GtkTreeIter *iter) {
    list_store_insert_row(list_store, iter, 0);
}
void gtk_list_store_insert(GtkListStore *list_store, GtkTreeIter *iter, gint position) {
    list_store_insert_row(list_store, iter, position);
}

static gint64 gvalue_to_i64(const GValue *v) {
    if (!v) return 0;
    switch (v->g_type) {
        case G_TYPE_BOOLEAN: return v->data.v_bool ? 1 : 0;
        case G_TYPE_INT: return v->data.v_int;
        case G_TYPE_UINT: return (gint64)v->data.v_uint;
        case G_TYPE_LONG: return (gint64)v->data.v_long;
        case G_TYPE_ULONG: return (gint64)v->data.v_ulong;
        case G_TYPE_INT64: return v->data.v_int64;
        case G_TYPE_UINT64: return (gint64)v->data.v_uint64;
        case G_TYPE_FLOAT: return (gint64)v->data.v_float;
        case G_TYPE_DOUBLE: return (gint64)v->data.v_double;
        case G_TYPE_STRING: return v->data.v_pointer ? atoll((const char *)v->data.v_pointer) : 0;
        default: return 0;
    }
}
static guint64 gvalue_to_u64(const GValue *v) {
    if (!v) return 0;
    switch (v->g_type) {
        case G_TYPE_UINT: return v->data.v_uint;
        case G_TYPE_ULONG: return (guint64)v->data.v_ulong;
        case G_TYPE_UINT64: return v->data.v_uint64;
        case G_TYPE_STRING: return v->data.v_pointer ? strtoull((const char *)v->data.v_pointer, NULL, 10) : 0;
        default: return (guint64)gvalue_to_i64(v);
    }
}
static double gvalue_to_double(const GValue *v) {
    if (!v) return 0;
    switch (v->g_type) {
        case G_TYPE_FLOAT: return v->data.v_float;
        case G_TYPE_DOUBLE: return v->data.v_double;
        default: return (double)gvalue_to_i64(v);
    }
}

static void list_store_set_cell(GtkListStore *store, int row, int col, const GValue *value) {
    OkTreeCell *c = list_store_cell(store, row, col);
    if (!c || !value) return;
    c->type = store->types[col];
    switch (store->types[col]) {
        case G_TYPE_STRING: {
            const char *s = g_value_get_string(value);
            g_free(c->str);
            c->str = s ? g_strdup(s) : NULL;
            break;
        }
        case G_TYPE_BOOLEAN: c->i64 = gvalue_to_i64(value) ? 1 : 0; break;
        case G_TYPE_INT:
        case G_TYPE_LONG:
        case G_TYPE_INT64: c->i64 = gvalue_to_i64(value); break;
        case G_TYPE_UINT:
        case G_TYPE_ULONG:
        case G_TYPE_UINT64: c->u64 = gvalue_to_u64(value); break;
        case G_TYPE_FLOAT:
        case G_TYPE_DOUBLE: c->dbl = gvalue_to_double(value); break;
        case G_TYPE_POINTER:
        case G_TYPE_OBJECT: c->ptr = g_value_get_pointer(value); break;
        default: break;
    }
}

static void list_store_set_valist(GtkListStore *store, GtkTreeIter *iter, va_list ap) {
    if (!list_store_valid_iter(store, iter)) return;
    for (;;) {
        int col = va_arg(ap, int);
        if (col < 0) break;
        if (col >= store->n_columns) break;
        OkTreeCell *c = &store->rows[iter->row][col];
        GType t = store->types[col];
        switch (t) {
            case G_TYPE_STRING: {
                const char *s = va_arg(ap, const char *);
                g_free(c->str);
                c->str = s ? g_strdup(s) : NULL;
                break;
            }
            case G_TYPE_BOOLEAN: c->i64 = va_arg(ap, int) ? 1 : 0; break;
            case G_TYPE_INT: c->i64 = va_arg(ap, int); break;
            case G_TYPE_UINT: c->u64 = va_arg(ap, unsigned int); break;
            case G_TYPE_LONG: c->i64 = va_arg(ap, long); break;
            case G_TYPE_ULONG: c->u64 = va_arg(ap, unsigned long); break;
            case G_TYPE_INT64: c->i64 = va_arg(ap, gint64); break;
            case G_TYPE_UINT64: c->u64 = va_arg(ap, guint64); break;
            case G_TYPE_FLOAT:
            case G_TYPE_DOUBLE: c->dbl = va_arg(ap, double); break;
            case G_TYPE_POINTER:
            case G_TYPE_OBJECT: c->ptr = va_arg(ap, gpointer); break;
            default: break;
        }
    }
    okgtk_request_redraw(NULL);
}

void gtk_list_store_set(GtkListStore *list_store, GtkTreeIter *iter, ...) {
    va_list ap;
    va_start(ap, iter);
    list_store_set_valist(list_store, iter, ap);
    va_end(ap);
}

void gtk_list_store_insert_with_values(GtkListStore *list_store, GtkTreeIter *iter, gint position, ...) {
    list_store_insert_row(list_store, iter, position);
    va_list ap;
    va_start(ap, position);
    list_store_set_valist(list_store, iter, ap);
    va_end(ap);
}

void gtk_list_store_set_value(GtkListStore *list_store, GtkTreeIter *iter, gint column, GValue *value) {
    if (!list_store_valid_iter(list_store, iter)) return;
    list_store_set_cell(list_store, iter->row, column, value);
    okgtk_request_redraw(NULL);
}

gboolean gtk_list_store_remove(GtkListStore *list_store, GtkTreeIter *iter) {
    if (!list_store_valid_iter(list_store, iter)) return FALSE;
    int row = iter->row;
    OkTreeCell *cells = list_store->rows[row];
    if (cells) {
        for (int c = 0; c < list_store->n_columns; c++) g_free(cells[c].str);
        g_free(cells);
    }
    memmove(&list_store->rows[row], &list_store->rows[row + 1],
            sizeof(OkTreeCell *) * (size_t)(list_store->n_rows - row - 1));
    list_store->n_rows--;
    list_store->stamp++;
    iter->stamp = 0;
    iter->row = -1;
    okgtk_request_redraw(NULL);
    return FALSE;
}

void gtk_list_store_clear(GtkListStore *list_store) {
    if (!list_store) return;
    for (int r = 0; r < list_store->n_rows; r++) {
        OkTreeCell *cells = list_store->rows[r];
        if (!cells) continue;
        for (int c = 0; c < list_store->n_columns; c++) g_free(cells[c].str);
        g_free(cells);
    }
    list_store->n_rows = 0;
    list_store->stamp++;
    okgtk_request_redraw(NULL);
}

static GtkListStore *tree_model_store(GtkTreeModel *model) {
    return (GtkListStore *)model;
}

static void list_store_fill_value(GtkListStore *store, OkTreeCell *c, GValue *value) {
    (void)store;
    if (!value || !c) return;
    switch (c->type) {
        case G_TYPE_STRING: g_value_init(value, G_TYPE_STRING); g_value_set_string(value, c->str ? c->str : ""); break;
        case G_TYPE_BOOLEAN: g_value_init(value, G_TYPE_BOOLEAN); g_value_set_boolean(value, c->i64 != 0); break;
        case G_TYPE_INT: g_value_init(value, G_TYPE_INT); g_value_set_int(value, (gint)c->i64); break;
        case G_TYPE_UINT: g_value_init(value, G_TYPE_UINT); g_value_set_uint(value, (guint)c->u64); break;
        case G_TYPE_LONG: g_value_init(value, G_TYPE_LONG); g_value_set_long(value, (glong)c->i64); break;
        case G_TYPE_ULONG: g_value_init(value, G_TYPE_ULONG); g_value_set_ulong(value, (gulong)c->u64); break;
        case G_TYPE_INT64: g_value_init(value, G_TYPE_INT64); g_value_set_int64(value, c->i64); break;
        case G_TYPE_UINT64: g_value_init(value, G_TYPE_UINT64); g_value_set_uint64(value, c->u64); break;
        case G_TYPE_FLOAT: g_value_init(value, G_TYPE_FLOAT); g_value_set_float(value, (gfloat)c->dbl); break;
        case G_TYPE_DOUBLE: g_value_init(value, G_TYPE_DOUBLE); g_value_set_double(value, c->dbl); break;
        default: g_value_init(value, G_TYPE_POINTER); g_value_set_pointer(value, c->ptr); break;
    }
}

GType gtk_tree_model_get_column_type(GtkTreeModel *tree_model, gint index_) {
    GtkListStore *store = tree_model_store(tree_model);
    if (!store || index_ < 0 || index_ >= store->n_columns) return G_TYPE_INVALID;
    return store->types[index_];
}
gint gtk_tree_model_get_n_columns(GtkTreeModel *tree_model) {
    GtkListStore *store = tree_model_store(tree_model);
    return store ? store->n_columns : 0;
}
gboolean gtk_tree_model_get_iter_first(GtkTreeModel *tree_model, GtkTreeIter *iter) {
    if (ok_tree_store_is(tree_model)) return ok_ts_get_first(tree_model, iter);
    GtkListStore *store = tree_model_store(tree_model);
    if (!store || !iter || store->n_rows == 0) return FALSE;
    iter->stamp = store->stamp;
    iter->row = 0;
    return TRUE;
}
gboolean gtk_tree_model_iter_next(GtkTreeModel *tree_model, GtkTreeIter *iter) {
    if (ok_tree_store_is(tree_model)) return ok_ts_iter_next(tree_model, iter);
    GtkListStore *store = tree_model_store(tree_model);
    if (!list_store_valid_iter(store, iter) || iter->row + 1 >= store->n_rows) return FALSE;
    iter->row++;
    return TRUE;
}
gboolean gtk_tree_model_iter_previous(GtkTreeModel *tree_model, GtkTreeIter *iter) {
    GtkListStore *store = tree_model_store(tree_model);
    if (!list_store_valid_iter(store, iter) || iter->row <= 0) return FALSE;
    iter->row--;
    return TRUE;
}
gboolean gtk_tree_model_iter_nth_child(GtkTreeModel *tree_model, GtkTreeIter *iter, GtkTreeIter *parent, gint n) {
    if (ok_tree_store_is(tree_model)) return ok_ts_iter_nth(tree_model, iter, parent, n);
    GtkListStore *store = tree_model_store(tree_model);
    (void)parent;
    if (!store || !iter || n < 0 || n >= store->n_rows) return FALSE;
    iter->stamp = store->stamp;
    iter->row = n;
    return TRUE;
}
gboolean gtk_tree_model_iter_children(GtkTreeModel *tree_model, GtkTreeIter *iter, GtkTreeIter *parent) {
    return gtk_tree_model_iter_nth_child(tree_model, iter, parent, 0);
}
gint gtk_tree_model_iter_n_children(GtkTreeModel *tree_model, GtkTreeIter *iter) {
    if (ok_tree_store_is(tree_model)) return ok_ts_n_children(tree_model, iter);
    GtkListStore *store = tree_model_store(tree_model);
    if (!store) return 0;
    if (!iter) return store->n_rows;
    return 0;
}
gboolean gtk_tree_model_iter_has_child(GtkTreeModel *tree_model, GtkTreeIter *iter) {
    if (ok_tree_store_is(tree_model)) return ok_ts_has_child(tree_model, iter);
    return FALSE;
}
void gtk_tree_model_get_value(GtkTreeModel *tree_model, GtkTreeIter *iter, gint column, GValue *value) {
    if (ok_tree_store_is(tree_model)) { ok_ts_get_value(tree_model, iter, column, value); return; }
    GtkListStore *store = tree_model_store(tree_model);
    if (!value) return;
    if (!list_store_valid_iter(store, iter) || column < 0 || column >= store->n_columns) return;
    list_store_fill_value(store, &store->rows[iter->row][column], value);
}
gboolean gtk_list_store_get_value(GtkListStore *list_store, GtkTreeIter *iter, gint column, GValue *value) {
    gtk_tree_model_get_value((GtkTreeModel *)list_store, iter, column, value);
    return value && value->g_type != G_TYPE_INVALID && value->g_type != G_TYPE_NONE;
}
void gtk_tree_model_get(GtkTreeModel *tree_model, GtkTreeIter *iter, ...) {
    GtkListStore *store = tree_model_store(tree_model);
    va_list ap;
    va_start(ap, iter);
    for (;;) {
        int col = va_arg(ap, int);
        if (col < 0) break;
        gpointer out = va_arg(ap, gpointer);
        if (!out || !list_store_valid_iter(store, iter) || col >= store->n_columns) continue;
        OkTreeCell *c = &store->rows[iter->row][col];
        switch (store->types[col]) {
            case G_TYPE_STRING: *(gchar **)out = g_strdup(c->str ? c->str : ""); break;
            case G_TYPE_BOOLEAN: *(gboolean *)out = c->i64 != 0; break;
            case G_TYPE_INT: *(gint *)out = (gint)c->i64; break;
            case G_TYPE_UINT: *(guint *)out = (guint)c->u64; break;
            case G_TYPE_LONG: *(glong *)out = (glong)c->i64; break;
            case G_TYPE_ULONG: *(gulong *)out = (gulong)c->u64; break;
            case G_TYPE_INT64: *(gint64 *)out = c->i64; break;
            case G_TYPE_UINT64: *(guint64 *)out = c->u64; break;
            case G_TYPE_FLOAT: *(gfloat *)out = (gfloat)c->dbl; break;
            case G_TYPE_DOUBLE: *(gdouble *)out = c->dbl; break;
            default: *(gpointer *)out = c->ptr; break;
        }
    }
    va_end(ap);
}

gboolean gtk_tree_model_get_iter(GtkTreeModel *tree_model, GtkTreeIter *iter, GtkTreePath *path) {
    if (ok_tree_store_is(tree_model)) return ok_ts_get_iter(tree_model, iter, path);
    GtkListStore *store = tree_model_store(tree_model);
    if (!store || !iter || !path || path->row < 0 || path->row >= store->n_rows) return FALSE;
    iter->stamp = store->stamp;
    iter->row = path->row;
    return TRUE;
}
gboolean gtk_list_store_get_iter(GtkListStore *list_store, GtkTreeIter *iter, GtkTreePath *path) {
    return gtk_tree_model_get_iter((GtkTreeModel *)list_store, iter, path);
}
gboolean gtk_list_store_iter_is_valid(GtkListStore *list_store, GtkTreeIter *iter) {
    return list_store_valid_iter(list_store, iter) ? TRUE : FALSE;
}
GtkTreePath *gtk_tree_model_get_path(GtkTreeModel *tree_model, GtkTreeIter *iter) {
    if (ok_tree_store_is(tree_model)) return ok_ts_get_path(tree_model, iter);
    GtkListStore *store = tree_model_store(tree_model);
    if (!list_store_valid_iter(store, iter)) return NULL;
    GtkTreePath *path = g_malloc0(sizeof(GtkTreePath));
    path->row = iter->row; path->depth = 1; path->indices[0] = iter->row;
    return path;
}
GtkTreePath *gtk_list_store_get_path(GtkListStore *list_store, GtkTreeIter *iter) {
    return gtk_tree_model_get_path((GtkTreeModel *)list_store, iter);
}
gchar *gtk_tree_model_get_string_from_iter(GtkTreeModel *tree_model, GtkTreeIter *iter) {
    if (ok_tree_store_is(tree_model)) { GtkTreePath *p_ = ok_ts_get_path(tree_model, iter); if (!p_) return NULL; gchar *s_ = gtk_tree_path_to_string(p_); gtk_tree_path_free(p_); return s_; }
    GtkListStore *store = tree_model_store(tree_model);
    if (!list_store_valid_iter(store, iter)) return NULL;
    return g_strdup_printf("%d", iter->row);
}

/* ------------------------------------------------------------------ */
/* GtkTreePath                                                         */
/* ------------------------------------------------------------------ */
GtkTreePath *gtk_tree_path_new(void) {
    GtkTreePath *path = g_malloc0(sizeof(GtkTreePath));
    path->row = -1; path->depth = 0;
    return path;
}
static void tree_path_sync(GtkTreePath *p) { if (!p) return; if (p->depth <= 0) { p->row = -1; p->indices[0] = -1; } else { if (p->depth == 1 && p->row >= 0) p->indices[0] = p->row; else p->row = p->indices[0]; } }
GtkTreePath *gtk_tree_path_new_from_string(const gchar *path) {
    GtkTreePath *p = gtk_tree_path_new();
    if (!path || !*path) return p;
    const char *q = path; p->depth = 0;
    while (*q && p->depth < 32) { p->indices[p->depth++] = atoi(q); q = strchr(q, ':'); if (!q) break; q++; }
    p->row = p->depth ? p->indices[0] : -1;
    return p;
}
GtkTreePath *gtk_tree_path_new_from_indices(gint first, ...) {
    GtkTreePath *p = gtk_tree_path_new(); if (first < 0) return p;
    va_list ap; va_start(ap, first); p->indices[p->depth++] = first; gint v;
    while (p->depth < 32 && (v = va_arg(ap, gint)) >= 0) p->indices[p->depth++] = v; va_end(ap);
    p->row = p->indices[0]; return p;
}
GtkTreePath *gtk_tree_path_new_from_indicesv(gint *indices, gsize length) {
    GtkTreePath *p = gtk_tree_path_new(); if (!indices) return p;
    if (length > 32) length = 32; for (gsize i = 0; i < length; i++) p->indices[i] = indices[i]; p->depth = (int)length; p->row = length ? p->indices[0] : -1; return p;
}
GtkTreePath *gtk_tree_path_new_first(void) { return gtk_tree_path_new_from_indices(0, -1); }
GtkTreePath *gtk_tree_path_copy(const GtkTreePath *path) {
    GtkTreePath *p = gtk_tree_path_new(); if (!path) return p;
    p->row = path->row; p->depth = path->depth; memcpy(p->indices, path->indices, sizeof p->indices); return p;
}
void gtk_tree_path_free(GtkTreePath *path) { g_free(path); }
gint gtk_tree_path_get_depth(GtkTreePath *path) { return path ? path->depth : 0; }
gint *gtk_tree_path_get_indices(GtkTreePath *path) { if (!path) return NULL; tree_path_sync(path); return path->depth ? path->indices : NULL; }
gint *gtk_tree_path_get_indices_with_depth(GtkTreePath *path, gint *depth) {
    if (depth) *depth = path ? path->depth : 0; if (!path) return NULL; tree_path_sync(path); return path->depth ? path->indices : NULL;
}
gchar *gtk_tree_path_to_string(GtkTreePath *path) {
    if (!path || !path->depth) return g_strdup(""); tree_path_sync(path);
    char buf[256]; size_t off = 0;
    for (int i = 0; i < path->depth && off < sizeof buf - 12; i++) off += (size_t)snprintf(buf + off, sizeof buf - off, "%s%d", i ? ":" : "", path->indices[i]);
    return g_strdup(buf);
}
gboolean gtk_tree_path_compare(const GtkTreePath *a, const GtkTreePath *b) {
    GtkTreePath *pa = (GtkTreePath *)a, *pb = (GtkTreePath *)b; if (pa) tree_path_sync(pa); if (pb) tree_path_sync(pb);
    int da = pa ? pa->depth : 0, db = pb ? pb->depth : 0, n = da < db ? da : db;
    for (int i = 0; i < n; i++) { int x = pa->indices[i], y = pb->indices[i]; if (x != y) return x < y ? -1 : 1; }
    return da == db ? 0 : (da < db ? -1 : 1);
}
void gtk_tree_path_next(GtkTreePath *path) { if (!path) return; tree_path_sync(path); if (!path->depth) { path->indices[0] = 0; path->depth = 1; } else path->indices[path->depth - 1]++; path->row = path->indices[0]; }
gboolean gtk_tree_path_prev(GtkTreePath *path) { if (!path) return FALSE; tree_path_sync(path); if (!path->depth || path->indices[path->depth - 1] <= 0) return FALSE; path->indices[path->depth - 1]--; path->row = path->indices[0]; return TRUE; }
gboolean gtk_tree_path_up(GtkTreePath *path) { if (!path) return FALSE; if (path->depth <= 0) return FALSE; path->depth--; tree_path_sync(path); return TRUE; }
void gtk_tree_path_down(GtkTreePath *path) { if (!path) return; tree_path_sync(path); if (path->depth < 32) { path->indices[path->depth++] = 0; path->row = path->indices[0]; } }
void gtk_tree_path_append_index(GtkTreePath *path, gint index) { if (!path) return; tree_path_sync(path); if (path->depth < 32) { path->indices[path->depth++] = index; if (path->depth == 1) path->row = index; } }
void gtk_tree_path_prepend_index(GtkTreePath *path, gint index) { if (!path) return; if (path->depth >= 32) return; tree_path_sync(path); memmove(&path->indices[1], &path->indices[0], sizeof(int) * (size_t)(path->depth ? path->depth : 1)); path->indices[0] = index; if (path->depth < 32) path->depth++; path->row = index; }
gboolean gtk_tree_path_is_ancestor(GtkTreePath *a, GtkTreePath *b) {
    if (!a || !b) return FALSE; tree_path_sync(a); tree_path_sync(b); if (a->depth == 0 || a->depth >= b->depth) return FALSE;
    for (int i = 0; i < a->depth; i++) if (a->indices[i] != b->indices[i]) return FALSE; return TRUE;
}
gboolean gtk_tree_path_is_descendant(GtkTreePath *a, GtkTreePath *b) { return gtk_tree_path_is_ancestor(b, a); }
GType gtk_tree_path_get_type(void) { return 0x2201; }

/* ------------------------------------------------------------------ */
/* GtkCellRenderer / GtkTreeViewColumn                                 */
/* ------------------------------------------------------------------ */
static void tree_view_column_finalize(GObject *obj) {
    GtkTreeViewColumn *col = (GtkTreeViewColumn *)obj;
    if (!col) return;
    g_free(col->title);
    if (col->renderer) g_object_unref(col->renderer);
    g_free(col);
}

GtkCellRenderer *gtk_cell_renderer_text_new(void) {
    GtkCellRenderer *cell = g_malloc0(sizeof(GtkCellRenderer));
    okgo_object_init(&cell->parent_instance, 0, NULL);
    cell->visible = 1;
    cell->sensitive = 1;
    cell->toggle_activatable = 1;
    return cell;
}
void gtk_cell_renderer_set_alignment(GtkCellRenderer *cell, gfloat xalign, gfloat yalign) {
    if (cell) { cell->xalign = xalign; cell->yalign = yalign; }
}
void gtk_cell_renderer_set_padding(GtkCellRenderer *cell, gint xpad, gint ypad) {
    if (cell) { cell->xpad = xpad; cell->ypad = ypad; }
}
void gtk_cell_renderer_set_visible(GtkCellRenderer *cell, gboolean visible) {
    if (cell) cell->visible = visible ? 1 : 0;
}

static GtkTreeViewColumn *tree_column_alloc(void) {
    GtkTreeViewColumn *col = g_malloc0(sizeof(GtkTreeViewColumn));
    okgo_object_init(&col->parent_instance, 0, tree_view_column_finalize);
    col->text_column = -1;
    col->sort_column_id = -1;
    col->visible = 1;
    col->resizable = 1;
    return col;
}

GtkTreeViewColumn *gtk_tree_view_column_new(void) { return tree_column_alloc(); }

static void tree_column_attach_renderer(GtkTreeViewColumn *col, GtkCellRenderer *cell) {
    if (!col || !cell || col->renderer == cell) return;
    g_object_ref(cell);
    if (col->renderer) g_object_unref(col->renderer);
    col->renderer = cell;
}

static void tree_column_parse_attributes(GtkTreeViewColumn *col, GtkCellRenderer *cell, va_list ap) {
    tree_column_attach_renderer(col, cell);
    for (;;) {
        const char *attr = va_arg(ap, const char *);
        if (!attr) break;
        int column = va_arg(ap, int);
        if (strcmp(attr, "text") == 0) col->text_column = column;
    }
}

GtkTreeViewColumn *gtk_tree_view_column_new_with_attributes(const gchar *title, GtkCellRenderer *cell, ...) {
    GtkTreeViewColumn *col = tree_column_alloc();
    col->title = title ? g_strdup(title) : NULL;
    va_list ap;
    va_start(ap, cell);
    tree_column_parse_attributes(col, cell, ap);
    va_end(ap);
    return col;
}

static void tree_column_changed(GtkTreeViewColumn *col) {
    if (col && col->view) okgtk_request_redraw(col->view);
}
void gtk_tree_view_column_set_title(GtkTreeViewColumn *col, const gchar *title) {
    if (!col) return;
    set_string(&col->title, title);
    tree_column_changed(col);
}
const gchar *gtk_tree_view_column_get_title(GtkTreeViewColumn *col) { return col && col->title ? col->title : ""; }
void gtk_tree_view_column_pack_start(GtkTreeViewColumn *col, GtkCellRenderer *cell, gboolean expand) {
    (void)expand;
    tree_column_attach_renderer(col, cell);
    tree_column_changed(col);
}
void gtk_tree_view_column_pack_end(GtkTreeViewColumn *col, GtkCellRenderer *cell, gboolean expand) {
    gtk_tree_view_column_pack_start(col, cell, expand);
}
void gtk_tree_view_column_add_attribute(GtkTreeViewColumn *col, GtkCellRenderer *cell, const gchar *attribute, gint column) {
    if (!col || !attribute) return;
    tree_column_attach_renderer(col, cell);
    if (strcmp(attribute, "text") == 0) col->text_column = column;
    tree_column_changed(col);
}
void gtk_tree_view_column_set_attributes(GtkTreeViewColumn *col, GtkCellRenderer *cell, ...) {
    if (!col) return;
    va_list ap;
    va_start(ap, cell);
    tree_column_parse_attributes(col, cell, ap);
    va_end(ap);
    tree_column_changed(col);
}
void gtk_tree_view_column_clear_attributes(GtkTreeViewColumn *col, GtkCellRenderer *cell) {
    (void)cell;
    if (col) { col->text_column = -1; tree_column_changed(col); }
}
void gtk_tree_view_column_set_expand(GtkTreeViewColumn *col, gboolean expand) { if (col) { col->expand = expand ? 1 : 0; tree_column_changed(col); } }
gboolean gtk_tree_view_column_get_expand(GtkTreeViewColumn *col) { return col && col->expand ? TRUE : FALSE; }
void gtk_tree_view_column_set_resizable(GtkTreeViewColumn *col, gboolean resizable) { if (col) col->resizable = resizable ? 1 : 0; }
void gtk_tree_view_column_set_clickable(GtkTreeViewColumn *col, gboolean clickable) { if (col) col->clickable = clickable ? 1 : 0; }
void gtk_tree_view_column_set_visible(GtkTreeViewColumn *col, gboolean visible) { if (col) { col->visible = visible ? 1 : 0; tree_column_changed(col); } }
void gtk_tree_view_column_set_min_width(GtkTreeViewColumn *col, gint min_width) { if (col) { col->min_width = min_width; tree_column_changed(col); } }
void gtk_tree_view_column_set_max_width(GtkTreeViewColumn *col, gint max_width) { if (col) { col->max_width = max_width; tree_column_changed(col); } }
void gtk_tree_view_column_set_fixed_width(GtkTreeViewColumn *col, gint fixed_width) { if (col) { col->fixed_width = fixed_width; tree_column_changed(col); } }
void gtk_tree_view_column_set_sizing(GtkTreeViewColumn *col, GtkTreeViewColumnSizing type) { (void)col; (void)type; }
void gtk_tree_view_column_set_sort_column_id(GtkTreeViewColumn *col, gint sort_column_id) { if (col) col->sort_column_id = sort_column_id; }
gint gtk_tree_view_column_get_sort_column_id(GtkTreeViewColumn *col) { return col ? col->sort_column_id : -1; }
void gtk_tree_view_column_set_spacing(GtkTreeViewColumn *col, gint spacing) { if (col) { col->spacing = spacing; tree_column_changed(col); } }
void gtk_tree_view_column_set_alignment(GtkTreeViewColumn *col, gfloat xalign) { (void)col; (void)xalign; }

/* ------------------------------------------------------------------ */
/* GtkTreeSelection                                                    */
/* ------------------------------------------------------------------ */
static void tree_selection_emit_changed(GtkWidget *view) {
    if (view && view->tree_selection) okgtk_emit_void((GObject *)view->tree_selection, "changed");
}

GtkTreeSelection *gtk_tree_selection_new(GtkTreeView *tree_view) {
    GtkTreeSelection *sel = g_malloc0(sizeof(GtkTreeSelection));
    okgo_object_init(&sel->parent_instance, 0, NULL);
    sel->view = (GtkWidget *)tree_view;
    sel->mode = GTK_SELECTION_SINGLE;
    return sel;
}
void gtk_tree_selection_set_mode(GtkTreeSelection *sel, GtkSelectionMode type) {
    if (!sel) return;
    sel->mode = type;
    if (type == GTK_SELECTION_NONE && sel->view) {
        sel->view->sel_row = -1;
        if (sel->view->okw) sel->view->okw->selected = -1;
        okgtk_request_redraw(sel->view);
    }
}
GtkSelectionMode gtk_tree_selection_get_mode(GtkTreeSelection *sel) {
    return sel ? sel->mode : GTK_SELECTION_SINGLE;
}
static void treeview_select_row_internal(GtkWidget *view, int row) {
    if (!view) return;
    GtkListStore *store = (GtkListStore *)view->tree_model;
    int rows = store ? store->n_rows : 0;
    if (row < 0 || row >= rows) row = -1;
    if (view->tree_selection && ((GtkTreeSelection *)view->tree_selection)->mode == GTK_SELECTION_NONE)
        row = -1;
    int old = view->sel_row;
    view->sel_row = row;
    if (view->okw && view->okw->selected != row) view->okw->selected = row;
    if (old != row) {
        tree_selection_emit_changed(view);
        if (view->tree_selection) okgtk_emit_notify((GObject *)view->tree_selection, "selected-rows-changed");
    }
    treeview_ensure_visible(view);
    okgtk_request_redraw(view);
}
gboolean gtk_tree_selection_get_selected(GtkTreeSelection *sel, GtkTreeModel **model, GtkTreeIter *iter) {
    if (!sel || !sel->view || sel->view->sel_row < 0) {
        if (model) *model = sel && sel->view ? sel->view->tree_model : NULL;
        return FALSE;
    }
    GtkListStore *store = (GtkListStore *)sel->view->tree_model;
    if (!store || sel->view->sel_row >= store->n_rows) return FALSE;
    if (model) *model = sel->view->tree_model;
    if (iter) { iter->stamp = store->stamp; iter->row = sel->view->sel_row; }
    return TRUE;
}
void gtk_tree_selection_select_iter(GtkTreeSelection *sel, GtkTreeIter *iter) {
    if (!sel || !sel->view || !list_store_valid_iter((GtkListStore *)sel->view->tree_model, iter)) return;
    treeview_select_row_internal(sel->view, iter->row);
}
void gtk_tree_selection_unselect_iter(GtkTreeSelection *sel, GtkTreeIter *iter) {
    if (!sel || !sel->view || !iter) return;
    if (sel->view->sel_row == iter->row) treeview_select_row_internal(sel->view, -1);
}
void gtk_tree_selection_select_path(GtkTreeSelection *sel, GtkTreePath *path) {
    if (sel && sel->view && path) treeview_select_row_internal(sel->view, path->row);
}
void gtk_tree_selection_unselect_path(GtkTreeSelection *sel, GtkTreePath *path) {
    if (sel && sel->view && path && sel->view->sel_row == path->row) treeview_select_row_internal(sel->view, -1);
}
gboolean gtk_tree_selection_path_is_selected(GtkTreeSelection *sel, GtkTreePath *path) {
    return sel && sel->view && path && sel->view->sel_row == path->row;
}
void gtk_tree_selection_select_all(GtkTreeSelection *sel) {
    if (sel && sel->view) {
        GtkListStore *store = (GtkListStore *)sel->view->tree_model;
        if (store && store->n_rows > 0) treeview_select_row_internal(sel->view, 0);
    }
}
void gtk_tree_selection_unselect_all(GtkTreeSelection *sel) {
    if (sel && sel->view) treeview_select_row_internal(sel->view, -1);
}
gint gtk_tree_selection_count_selected_rows(GtkTreeSelection *sel) {
    return (sel && sel->view && sel->view->sel_row >= 0) ? 1 : 0;
}
GList *gtk_tree_selection_get_selected_rows(GtkTreeSelection *sel, GtkTreeModel **model) {
    GList *list = NULL;
    if (sel && sel->view && sel->view->sel_row >= 0) {
        GtkTreePath *p = gtk_tree_path_new();
        p->row = sel->view->sel_row;
        list = g_list_append(list, p);
    }
    if (model) *model = (sel && sel->view) ? sel->view->tree_model : NULL;
    return list;
}

/* ------------------------------------------------------------------ */
/* GtkTreeView                                                         */
/* ------------------------------------------------------------------ */
static int treeview_header_height(GtkWidget *view) {
    int has_header = view && view->headers_visible && view->n_tree_columns > 0;
    if (view && view->okw && view->okw->text[0] == 0) has_header = 0;
    return has_header ? 22 : 0;
}
static int treeview_visible_rows(GtkWidget *view) {
    if (!view || !view->okw) return 0;
    int hh = treeview_header_height(view);
    int n = (view->okw->rect.h - hh) / 22;
    return n > 0 ? n : 0;
}
static void treeview_cell_format(OkTreeCell *c, char *buf, size_t bufsz) {
    if (!buf || bufsz == 0) return;
    buf[0] = 0;
    if (!c) return;
    switch (c->type) {
        case G_TYPE_STRING: snprintf(buf, bufsz, "%s", c->str ? c->str : ""); break;
        case G_TYPE_BOOLEAN: snprintf(buf, bufsz, "%s", c->i64 ? "true" : "false"); break;
        case G_TYPE_INT:
        case G_TYPE_LONG:
        case G_TYPE_INT64: snprintf(buf, bufsz, "%lld", (long long)c->i64); break;
        case G_TYPE_UINT:
        case G_TYPE_ULONG:
        case G_TYPE_UINT64: snprintf(buf, bufsz, "%llu", (unsigned long long)c->u64); break;
        case G_TYPE_FLOAT:
        case G_TYPE_DOUBLE: snprintf(buf, bufsz, "%.2f", c->dbl); break;
        case G_TYPE_POINTER:
        case G_TYPE_OBJECT: snprintf(buf, bufsz, "%p", c->ptr); break;
        default: break;
    }
}
static int treeview_column_natural_width(GtkWidget *view, GtkTreeViewColumn *col) {
    if (!col || !col->visible) return 0;
    if (col->fixed_width > 0) return col->fixed_width;
    int w = text_width(col->title ? col->title : "");
    GtkListStore *store = (GtkListStore *)view->tree_model;
    if (store && col->text_column >= 0) {
        for (int r = 0; r < store->n_rows; r++) {
            char buf[128];
            treeview_cell_format(&store->rows[r][col->text_column], buf, sizeof(buf));
            int cw = text_width(buf);
            if (cw > w) w = cw;
        }
    }
    w += 18 + col->spacing;
    if (w < col->min_width) w = col->min_width;
    if (col->max_width > 0 && w > col->max_width) w = col->max_width;
    return w < 24 ? 24 : w;
}
static int treeview_natural_width(GtkWidget *w) {
    int total = 0;
    for (int i = 0; i < w->n_tree_columns; i++)
        total += treeview_column_natural_width(w, w->tree_columns[i]);
    if (total <= 0) total = 160;
    return total;
}
static void treeview_compute_widths(GtkWidget *view, int total_w, int *widths) {
    int used = 0, n_expand = 0, last_visible = -1;
    for (int i = 0; i < view->n_tree_columns; i++) {
        GtkTreeViewColumn *col = view->tree_columns[i];
        widths[i] = treeview_column_natural_width(view, col);
        if (col && col->visible) {
            used += widths[i];
            last_visible = i;
            if (col->expand) n_expand++;
        }
    }
    int extra = total_w - used;
    if (extra > 0) {
        if (n_expand > 0) {
            int each = extra / n_expand, rem = extra % n_expand;
            for (int i = 0; i < view->n_tree_columns; i++) {
                GtkTreeViewColumn *col = view->tree_columns[i];
                if (col && col->visible && col->expand) {
                    widths[i] += each;
                    if (rem > 0) { widths[i] += 1; rem--; }
                }
            }
        } else if (last_visible >= 0) {
            widths[last_visible] += extra;
        }
    }
}

static void draw_treeview_custom(OkWidget *ow, OkUiContext *ctx, OkSurface *s) {
    GtkWidget *view = ow ? ow->user_data : NULL;
    if (!ow || !view || !ctx) return;
    const OkTheme *t = ctx->theme ? ctx->theme : ok_theme_default();
    OkRect r = ow->rect;
    ok_surface_fill(s, r.x, r.y, r.w, r.h, t->input_bg);
    ok_surface_frame(s, r.x, r.y, r.w, r.h, ow->focused ? t->rf_mid : t->entry_border);
    int hh = treeview_header_height(view);
    int ncols = view->n_tree_columns;
    int *widths = g_malloc0(sizeof(int) * (size_t)(ncols > 0 ? ncols : 1));
    treeview_compute_widths(view, r.w - 2, widths);
    int clip_w = r.w - 2;
    if (hh > 0) {
        ok_surface_gradient_v(s, r.x + 1, r.y + 1, clip_w, hh - 1, t->panel_bg, t->panel_bg2);
        ok_surface_hline(s, r.x + 1, r.y + hh, clip_w, t->panel_border);
        int x = r.x + 1;
        for (int i = 0; i < ncols && x < r.x + r.w - 1; i++) {
            GtkTreeViewColumn *col = view->tree_columns[i];
            if (!col || !col->visible) continue;
            int cw = widths[i];
            if (x + cw > r.x + r.w - 1) cw = r.x + r.w - 1 - x;
            OkRect hr = { x, r.y + 1, cw, hh - 1 };
            draw_text_in(s, ctx, hr, col->title ? col->title : "", t->header_text, OK_ALIGN_LEFT, 8);
            ok_surface_vline(s, x + cw - 1, r.y + 2, hh - 3,
                             ok_color_mix(t->panel_bg, t->panel_border, 0.35f));
            x += cw;
        }
    }
    GtkListStore *store = (GtkListStore *)view->tree_model;
    int rows = store ? store->n_rows : 0;
    int vis = treeview_visible_rows(view);
    int top = r.y + hh;
    for (int j = 0; j < vis; j++) {
        int idx = ow->scroll + j;
        if (idx >= rows) break;
        int ry = top + j * 22;
        if (idx == view->sel_row) ok_surface_fill(s, r.x + 1, ry, clip_w, 22, t->selection_bg);
        else if (idx == ow->hover_index) ok_surface_fill(s, r.x + 1, ry, clip_w, 22, t->hover_bg);
        else if (j > 0) ok_surface_hline(s, r.x + 1, ry - 1, clip_w,
                                         ok_color_mix(t->panel_bg, t->panel_border, 0.22f));
        int x = r.x + 1;
        for (int i = 0; i < ncols && x < r.x + r.w - 1; i++) {
            GtkTreeViewColumn *col = view->tree_columns[i];
            if (!col || !col->visible) continue;
            int cw = widths[i];
            if (x + cw > r.x + r.w - 1) cw = r.x + r.w - 1 - x;
            char buf[128] = "";
            if (store && col->text_column >= 0 && col->text_column < store->n_columns)
                treeview_cell_format(&store->rows[idx][col->text_column], buf, sizeof(buf));
            else if (store && idx < store->n_rows && i == 0)
                treeview_cell_format(&store->rows[idx][0], buf, sizeof(buf));
            if (col->renderer == NULL || col->renderer->visible) {
                OkRect cell = { x, ry, cw, 22 };
                draw_text_in(s, ctx, cell, buf, t->panel_text, OK_ALIGN_LEFT, 8);
            }
            x += cw;
        }
    }
    if (rows == 0) {
        OkRect er = { r.x + 1, top, clip_w, 22 };
        draw_text_in(s, ctx, er, "（空）", t->text_muted, OK_ALIGN_LEFT, 8);
    }
    g_free(widths);
}

GtkWidget *gtk_tree_view_new(void) {
    GtkWidget *w = gw_alloc(OKGTK_KIND_TREE_VIEW);
    w->tree_selection = gtk_tree_selection_new(w);
    w->headers_visible = 1;
    w->sel_row = -1;
    return w;
}
GtkWidget *gtk_tree_view_new_with_model(GtkTreeModel *model) {
    GtkWidget *w = gtk_tree_view_new();
    gtk_tree_view_set_model(w, model);
    return w;
}
GtkTreeModel *gtk_tree_view_get_model(GtkTreeView *tree_view) {
    GtkWidget *w = (GtkWidget *)tree_view;
    return w ? w->tree_model : NULL;
}
void gtk_tree_view_set_model(GtkTreeView *tree_view, GtkTreeModel *model) {
    GtkWidget *w = (GtkWidget *)tree_view;
    if (!w) return;
    if (w->tree_model == model) return;
    if (model) g_object_ref(model);
    if (w->tree_model) g_object_unref(w->tree_model);
    w->tree_model = model;
    w->sel_row = -1;
    if (w->okw) { w->okw->selected = -1; w->okw->scroll = 0; w->okw->hover_index = -1; }
    okgtk_request_redraw(w);
}
GtkTreeSelection *gtk_tree_view_get_selection(GtkTreeView *tree_view) {
    GtkWidget *w = (GtkWidget *)tree_view;
    if (!w) return NULL;
    if (!w->tree_selection) w->tree_selection = gtk_tree_selection_new(w);
    return w->tree_selection;
}
static void treeview_add_column(GtkWidget *view, GtkTreeViewColumn *col, int position) {
    if (!view || !col) return;
    if (position < 0 || position > view->n_tree_columns) position = view->n_tree_columns;
    if (view->n_tree_columns == view->cap_tree_columns) {
        view->cap_tree_columns = view->cap_tree_columns ? view->cap_tree_columns * 2 : 4;
        view->tree_columns = g_realloc(view->tree_columns,
                                       sizeof(GtkTreeViewColumn *) * (size_t)view->cap_tree_columns);
    }
    memmove(&view->tree_columns[position + 1], &view->tree_columns[position],
            sizeof(GtkTreeViewColumn *) * (size_t)(view->n_tree_columns - position));
    view->tree_columns[position] = g_object_ref(col);
    col->view = view;
    view->n_tree_columns++;
    okgtk_request_redraw(view);
}
gint gtk_tree_view_append_column(GtkTreeView *tree_view, GtkTreeViewColumn *column) {
    GtkWidget *w = (GtkWidget *)tree_view;
    if (!w || !column) return -1;
    treeview_add_column(w, column, w->n_tree_columns);
    return w->n_tree_columns - 1;
}
gint gtk_tree_view_insert_column(GtkTreeView *tree_view, GtkTreeViewColumn *column, gint position) {
    GtkWidget *w = (GtkWidget *)tree_view;
    if (!w || !column) return -1;
    treeview_add_column(w, column, position);
    return position < 0 || position >= w->n_tree_columns ? w->n_tree_columns - 1 : position;
}
gint gtk_tree_view_insert_column_with_attributes(GtkTreeView *tree_view, gint position,
                                                 const gchar *title, GtkCellRenderer *cell, ...) {
    GtkTreeViewColumn *col = tree_column_alloc();
    col->title = title ? g_strdup(title) : NULL;
    va_list ap;
    va_start(ap, cell);
    tree_column_parse_attributes(col, cell, ap);
    va_end(ap);
    GtkWidget *w = (GtkWidget *)tree_view;
    if (!w) { g_object_unref(col); return -1; }
    treeview_add_column(w, col, position);
    g_object_unref(col);
    return (position < 0 || position >= w->n_tree_columns) ? w->n_tree_columns - 1 : position;
}
gboolean gtk_tree_view_remove_column(GtkTreeView *tree_view, GtkTreeViewColumn *column) {
    GtkWidget *w = (GtkWidget *)tree_view;
    if (!w || !column) return FALSE;
    for (int i = 0; i < w->n_tree_columns; i++) {
        if (w->tree_columns[i] == column) {
            g_object_unref(column);
            memmove(&w->tree_columns[i], &w->tree_columns[i + 1],
                    sizeof(GtkTreeViewColumn *) * (size_t)(w->n_tree_columns - i - 1));
            w->n_tree_columns--;
            okgtk_request_redraw(w);
            return TRUE;
        }
    }
    return FALSE;
}
GtkTreeViewColumn *gtk_tree_view_get_column(GtkTreeView *tree_view, gint n) {
    GtkWidget *w = (GtkWidget *)tree_view;
    if (!w || n < 0 || n >= w->n_tree_columns) return NULL;
    return w->tree_columns[n];
}
GList *gtk_tree_view_get_columns(GtkTreeView *tree_view) {
    GtkWidget *w = (GtkWidget *)tree_view;
    GList *list = NULL;
    if (!w) return NULL;
    for (int i = 0; i < w->n_tree_columns; i++) list = g_list_append(list, w->tree_columns[i]);
    return list;
}
void gtk_tree_view_set_headers_visible(GtkTreeView *tree_view, gboolean headers_visible) {
    GtkWidget *w = (GtkWidget *)tree_view;
    if (!w) return;
    w->headers_visible = headers_visible ? 1 : 0;
    okgtk_request_redraw(w);
}
gboolean gtk_tree_view_get_headers_visible(GtkTreeView *tree_view) {
    GtkWidget *w = (GtkWidget *)tree_view;
    return w && w->headers_visible ? TRUE : FALSE;
}
void gtk_tree_view_set_headers_clickable(GtkTreeView *tree_view, gboolean setting) { GtkWidget *w = (GtkWidget *)tree_view; if (w) w->tv_headers_clickable = setting ? 1 : 0; }
void gtk_tree_view_set_reorderable(GtkTreeView *tree_view, gboolean reorderable) { GtkWidget *w = (GtkWidget *)tree_view; if (w) w->tv_reorderable = reorderable ? 1 : 0; }
void gtk_tree_view_set_enable_search(GtkTreeView *tree_view, gboolean enable_search) { GtkWidget *w = (GtkWidget *)tree_view; if (w) w->tv_search_enabled = enable_search ? 1 : 0; }
void gtk_tree_view_set_search_column(GtkTreeView *tree_view, gint column) { GtkWidget *w = (GtkWidget *)tree_view; if (w) { w->tv_search_column = column; if (column >= 0) w->tv_search_enabled = 1; } }
void gtk_tree_view_set_rubber_banding(GtkTreeView *tree_view, gboolean enable) { GtkWidget *w = (GtkWidget *)tree_view; if (w) w->tv_rubber = enable ? 1 : 0; }
void gtk_tree_view_set_grid_lines(GtkTreeView *tree_view, GtkTreeViewGridLines grid_lines) { GtkWidget *w = (GtkWidget *)tree_view; if (w) w->tv_grid_lines = (int)grid_lines; }
void gtk_tree_view_set_fixed_height_mode(GtkTreeView *tree_view, gboolean enable) { GtkWidget *w = (GtkWidget *)tree_view; if (w) w->tv_fixed_height = enable ? 1 : 0; }
void gtk_tree_view_set_cursor(GtkTreeView *tree_view, GtkTreePath *path, GtkTreeViewColumn *focus_column, gboolean start_editing) {
    (void)focus_column; (void)start_editing;
    if (tree_view && path) treeview_select_row_internal((GtkWidget *)tree_view, path->row);
}
gboolean gtk_tree_view_get_cursor(GtkTreeView *tree_view, GtkTreePath **path, GtkTreeViewColumn **focus_column) {
    GtkWidget *w = (GtkWidget *)tree_view;
    if (!w || w->sel_row < 0) return FALSE;
    if (path) { GtkTreePath *p = gtk_tree_path_new(); p->row = w->sel_row; *path = p; }
    if (focus_column) *focus_column = w->n_tree_columns > 0 ? w->tree_columns[0] : NULL;
    return TRUE;
}
void gtk_tree_view_scroll_to_cell(GtkTreeView *tree_view, GtkTreePath *path, GtkTreeViewColumn *column,
                                  gboolean use_align, gfloat row_align, gfloat col_align) {
    (void)column; (void)use_align; (void)row_align; (void)col_align;
    GtkWidget *w = (GtkWidget *)tree_view;
    if (!w || !path) return;
    w->sel_row = path->row;
    if (w->okw) { w->okw->selected = w->sel_row; treeview_ensure_visible(w); }
    okgtk_request_redraw(w);
}
void gtk_tree_view_columns_autosize(GtkTreeView *tree_view) { okgtk_request_redraw((GtkWidget *)tree_view); }

/* treeview callbacks / signals */
static void treeview_emit_row_activated(GtkWidget *view) {
    if (!view || view->sel_row < 0) return;
    GtkTreePath *path = gtk_tree_path_new();
    path->row = view->sel_row; path->depth = 1; path->indices[0] = view->sel_row;
    GtkTreeViewColumn *column = view->n_tree_columns > 0 ? view->tree_columns[0] : NULL;
    int n = 0;
    OkGtkHandler *hs = okgo_handlers_begin((GObject *)view, &n);
    for (int i = 0; i < n; i++) {
        OkGtkHandler *h = &hs[i];
        if (strcmp(h->name, "row-activated") != 0) continue;
        if (h->swapped)
            ((void (*)(gpointer, GObject *, GtkTreePath *, GtkTreeViewColumn *))h->cb)(h->data, (GObject *)view, path, column);
        else
            ((void (*)(GObject *, GtkTreePath *, GtkTreeViewColumn *, gpointer))h->cb)((GObject *)view, path, column, h->data);
    }
    gtk_tree_path_free(path);
}
static void treeview_emit_selection_changed(GtkWidget *view) {
    if (view && view->tree_selection) okgtk_emit_void((GObject *)view->tree_selection, "changed");
}
static void treeview_ensure_visible(GtkWidget *view) {
    if (!view || !view->okw || view->sel_row < 0) return;
    int vis = treeview_visible_rows(view);
    if (vis < 1) vis = 1;
    int maxs = 0;
    GtkListStore *store = (GtkListStore *)view->tree_model;
    if (store) { maxs = store->n_rows - vis; if (maxs < 0) maxs = 0; }
    if (view->sel_row < view->okw->scroll) view->okw->scroll = view->sel_row;
    if (view->sel_row >= view->okw->scroll + vis) view->okw->scroll = view->sel_row - vis + 1;
    if (view->okw->scroll < 0) view->okw->scroll = 0;
    if (view->okw->scroll > maxs) view->okw->scroll = maxs;
}
static void on_treeview_select_cb(OkWidget *ow) {
    if (!ow) return;
    GtkWidget *view = ow->user_data;
    if (!view) return;
    int row = ow->selected;
    GtkTreeSelection *sel = (GtkTreeSelection *)view->tree_selection;
    if (sel && sel->mode == GTK_SELECTION_NONE) row = -1;
    int old = view->sel_row;
    view->sel_row = row;
    if (old != row) {
        treeview_emit_selection_changed(view);
        okgtk_emit_notify((GObject *)view, "cursor-changed");
    }
    if (row >= 0) {
        struct timespec ts;
        clock_gettime(CLOCK_MONOTONIC, &ts);
        double now = (double)ts.tv_sec + (double)ts.tv_nsec / 1e9;
        if (view->last_click_row == row && now - view->last_click_time < 0.4) {
            view->last_click_time = 0;
            treeview_emit_row_activated(view);
        } else {
            view->last_click_row = row;
            view->last_click_time = now;
        }
    }
    okgtk_request_redraw(view);
}
static void on_treeview_key_cb(OkWidget *ow, int key, uint32_t cp) {
    (void)cp;
    if (!ow) return;
    GtkWidget *view = ow->user_data;
    GtkListStore *store = (GtkListStore *)view->tree_model;
    int rows = store ? store->n_rows : 0;
    if (rows <= 0) return;
    int row = view->sel_row;
    switch (key) {
        case OK_KEY_UP: row = row < 0 ? 0 : row - 1; break;
        case OK_KEY_DOWN: row = row < 0 ? 0 : row + 1; break;
        case OK_KEY_HOME: row = 0; break;
        case OK_KEY_END: row = rows - 1; break;
        case OK_KEY_RETURN:
            if (row >= 0) treeview_emit_row_activated(view);
            return;
        default: return;
    }
    if (row < 0) row = 0;
    if (row >= rows) row = rows - 1;
    int old = view->sel_row;
    view->sel_row = row;
    ow->selected = row;
    if (old != row) {
        treeview_emit_selection_changed(view);
        okgtk_emit_notify((GObject *)view, "cursor-changed");
    }
    treeview_ensure_visible(view);
    okgtk_request_redraw(view);
}

/* ================================================================== */
/* GtkTextBuffer / GtkTextIter / GtkTextMark                           */
/* ================================================================== */
static void text_mark_finalize(GObject *obj) {
    GtkTextMark *m = (GtkTextMark *)obj;
    g_free(m->name);
    g_free(m);
}
static void text_buffer_finalize(GObject *obj) {
    GtkTextBuffer *b = (GtkTextBuffer *)obj;
    if (!b) return;
    g_free(b->text);
    for (int i = 0; i < b->n_marks; i++)
        if (b->marks[i]) g_object_unref(b->marks[i]);
    g_free(b->marks);
    g_free(b);
}
static void text_buffer_ensure_cap(GtkTextBuffer *b, size_t need) {
    if (need <= b->cap) return;
    size_t cap = b->cap ? b->cap : 64;
    while (cap < need) cap *= 2;
    b->text = g_realloc(b->text, cap);
    b->cap = cap;
}
static GtkTextMark *text_buffer_add_mark(GtkTextBuffer *b, const char *name, int offset, int left_gravity, int is_insert) {
    GtkTextMark *m = g_malloc0(sizeof(GtkTextMark));
    okgo_object_init(&m->parent_instance, 0, text_mark_finalize);
    m->name = name ? g_strdup(name) : NULL;
    m->buffer = b;
    m->offset = offset;
    m->left_gravity = left_gravity;
    m->is_insert = is_insert;
    m->visible = 1;
    if (b->n_marks == b->cap_marks) {
        b->cap_marks = b->cap_marks ? b->cap_marks * 2 : 4;
        b->marks = g_realloc(b->marks, sizeof(GtkTextMark *) * (size_t)b->cap_marks);
    }
    b->marks[b->n_marks++] = m;
    return m;
}
static void text_buffer_adjust_marks(GtkTextBuffer *b, int off, int del_len, int ins_len, int skip_insert) {
    for (int i = 0; i < b->n_marks; i++) {
        GtkTextMark *m = b->marks[i];
        if (!m) continue;
        int o = m->offset;
        if (o > off) {
            if (o <= off + del_len) o = off;
            else o -= del_len;
        }
        if (o > off || (o == off && ins_len > 0 && !m->left_gravity)) o += ins_len;
        if (o < 0) o = 0;
        m->offset = o;
    }
    if (skip_insert && b->insert_mark) b->insert_mark->offset = off;
}
static void text_buffer_replace(GtkTextBuffer *b, int off, int del_len, const char *ins, int ins_len) {
    if (!b) return;
    int len = (int)b->len;
    if (off < 0) off = 0;
    if (off > len) off = len;
    if (del_len < 0) del_len = 0;
    if (off + del_len > len) del_len = len - off;
    if (ins_len < 0) ins_len = ins ? (int)strlen(ins) : 0;
    text_buffer_adjust_marks(b, off, del_len, ins_len, 0);
    size_t new_len = (size_t)(len - del_len + ins_len);
    text_buffer_ensure_cap(b, new_len + 1);
    memmove(b->text + off + ins_len, b->text + off + del_len, (size_t)(len - off - del_len));
    if (ins_len > 0 && ins) memcpy(b->text + off, ins, (size_t)ins_len);
    b->len = new_len;
    b->text[b->len] = 0;
    for (int i = 0; i < b->n_marks; i++) {
        GtkTextMark *m = b->marks[i];
        if (m) {
            if (m->offset < 0) m->offset = 0;
            if (m->offset > (int)b->len) m->offset = (int)b->len;
        }
    }
    b->modified = 1;
}
static void text_buffer_emit_changed(GtkTextBuffer *b) {
    if (!b) return;
    okgtk_emit_void((GObject *)b, "changed");
    okgtk_request_redraw(NULL);
}

GtkTextTagTable *gtk_text_tag_table_new(void) {
    GtkTextTagTable *t = g_malloc0(sizeof(GtkTextTagTable));
    okgo_object_init(&t->parent_instance, 0, NULL);
    return t;
}
GtkTextBuffer *gtk_text_buffer_new(GtkTextTagTable *table) {
    (void)table;
    GtkTextBuffer *b = g_malloc0(sizeof(GtkTextBuffer));
    okgo_object_init(&b->parent_instance, 0, text_buffer_finalize);
    text_buffer_ensure_cap(b, 16);
    b->text[0] = 0;
    b->len = 0;
    b->deser_can_tags = 1;
    b->insert_mark = text_buffer_add_mark(b, "insert", 0, 0, 1);
    b->selection_mark = text_buffer_add_mark(b, "selection_bound", 0, 0, 0);
    return b;
}
static int text_buffer_len_bytes(GtkTextBuffer *b) { return b ? (int)b->len : 0; }
static void text_iter_set(GtkTextBuffer *b, GtkTextIter *it, int offset) {
    if (!it) return;
    it->buffer = b;
    int len = text_buffer_len_bytes(b);
    if (offset < 0) offset = 0;
    if (offset > len) offset = len;
    it->offset = offset;
}
void gtk_text_buffer_get_iter_at_offset(GtkTextBuffer *b, GtkTextIter *it, gint char_offset) {
    text_iter_set(b, it, char_offset);
}
void gtk_text_buffer_get_start_iter(GtkTextBuffer *b, GtkTextIter *it) { text_iter_set(b, it, 0); }
void gtk_text_buffer_get_end_iter(GtkTextBuffer *b, GtkTextIter *it) { text_iter_set(b, it, text_buffer_len_bytes(b)); }
void gtk_text_buffer_get_bounds(GtkTextBuffer *b, GtkTextIter *start, GtkTextIter *end) {
    gtk_text_buffer_get_start_iter(b, start);
    gtk_text_buffer_get_end_iter(b, end);
}

static int text_line_start_offset(GtkTextBuffer *b, int line) {
    if (!b) return 0;
    int cur = 0;
    for (int i = 0; i < line; i++) {
        const char *nl = strchr(b->text + cur, '\n');
        if (!nl) return (int)b->len;
        cur = (int)(nl - b->text) + 1;
    }
    if (cur > (int)b->len) cur = (int)b->len;
    return cur;
}
static int text_line_count_buf(GtkTextBuffer *b) {
    if (!b) return 1;
    int n = 1;
    for (size_t i = 0; i < b->len; i++) if (b->text[i] == '\n') n++;
    return n;
}
void gtk_text_buffer_get_iter_at_line(GtkTextBuffer *b, GtkTextIter *it, gint line_number) {
    if (line_number < 0) line_number = 0;
    text_iter_set(b, it, text_line_start_offset(b, line_number));
}
void gtk_text_buffer_get_iter_at_line_offset(GtkTextBuffer *b, GtkTextIter *it, gint line_number, gint char_offset) {
    int start = text_line_start_offset(b, line_number);
    int len = text_buffer_len_bytes(b);
    int end = start;
    while (end < len && b->text[end] != '\n') end++;
    int off = start + (char_offset > 0 ? char_offset : 0);
    if (off > end) off = end;
    text_iter_set(b, it, off);
}
void gtk_text_buffer_get_iter_at_line_index(GtkTextBuffer *b, GtkTextIter *it, gint line_number, gint byte_index) {
    gtk_text_buffer_get_iter_at_line_offset(b, it, line_number, byte_index);
}
void gtk_text_buffer_set_text(GtkTextBuffer *buffer, const gchar *text, gint len) {
    if (!buffer) return;
    const char *s = text ? text : "";
    int n = len < 0 ? (int)strlen(s) : len;
    text_buffer_replace(buffer, 0, (int)buffer->len, s, n);
    if (buffer->insert_mark) buffer->insert_mark->offset = 0;
    if (buffer->selection_mark) buffer->selection_mark->offset = 0;
    text_buffer_emit_changed(buffer);
}
void gtk_text_buffer_insert(GtkTextBuffer *buffer, GtkTextIter *iter, const gchar *text, gint len) {
    if (!buffer || !text) return;
    int off = iter ? iter->offset : (buffer->insert_mark ? buffer->insert_mark->offset : 0);
    int n = len < 0 ? (int)strlen(text) : len;
    text_buffer_replace(buffer, off, 0, text, n);
    if (buffer->insert_mark) buffer->insert_mark->offset = off + n;
    if (iter) text_iter_set(buffer, iter, off + n);
    text_buffer_emit_changed(buffer);
}
void gtk_text_buffer_insert_at_cursor(GtkTextBuffer *buffer, const gchar *text, gint len) {
    if (!buffer) return;
    GtkTextIter it;
    gtk_text_buffer_get_iter_at_mark(buffer, &it, buffer->insert_mark);
    gtk_text_buffer_insert(buffer, &it, text, len);
}
void gtk_text_buffer_insert_markup(GtkTextBuffer *buffer, GtkTextIter *iter, const gchar *markup, gint len) {
    char *plain = strip_markup(markup ? markup : "");
    int n = len < 0 ? (int)strlen(plain) : len;
    gtk_text_buffer_insert(buffer, iter, plain, n);
    g_free(plain);
}
void gtk_text_buffer_delete(GtkTextBuffer *buffer, GtkTextIter *start, GtkTextIter *end) {
    if (!buffer || !start || !end) return;
    int a = start->offset, z = end->offset;
    if (a > z) { int tmp = a; a = z; z = tmp; }
    if (z <= a) return;
    text_buffer_replace(buffer, a, z - a, NULL, 0);
    if (buffer->insert_mark) {
        if (buffer->insert_mark->offset > a && buffer->insert_mark->offset <= z)
            buffer->insert_mark->offset = a;
    }
    text_iter_set(buffer, start, a);
    text_iter_set(buffer, end, a);
    text_buffer_emit_changed(buffer);
}
gboolean gtk_text_buffer_delete_selection(GtkTextBuffer *buffer, gboolean interactive, gboolean default_editable) {
    (void)interactive; (void)default_editable;
    GtkTextIter s, e;
    if (!gtk_text_buffer_get_selection_bounds(buffer, &s, &e)) return FALSE;
    gtk_text_buffer_delete(buffer, &s, &e);
    return TRUE;
}
gboolean gtk_text_buffer_backspace(GtkTextBuffer *buffer, GtkTextIter *iter, gboolean interactive, gboolean default_editable) {
    (void)interactive; (void)default_editable;
    if (!buffer) return FALSE;
    int off = iter ? iter->offset : (buffer->insert_mark ? buffer->insert_mark->offset : 0);
    if (off <= 0) return FALSE;
    int prev = off - 1;
    while (prev > 0 && ((unsigned char)buffer->text[prev] & 0xC0) == 0x80) prev--;
    text_buffer_replace(buffer, prev, off - prev, NULL, 0);
    if (buffer->insert_mark) buffer->insert_mark->offset = prev;
    if (iter) text_iter_set(buffer, iter, prev);
    text_buffer_emit_changed(buffer);
    return TRUE;
}
gchar *gtk_text_buffer_get_text(GtkTextBuffer *buffer, const GtkTextIter *start, const GtkTextIter *end, gboolean include_hidden_chars) {
    (void)include_hidden_chars;
    if (!buffer) return g_strdup("");
    int len = text_buffer_len_bytes(buffer);
    int a = start ? start->offset : 0;
    int z = end ? end->offset : len;
    if (a < 0) a = 0;
    if (z > len) z = len;
    if (a > z) a = z;
    return g_strndup(buffer->text + a, (gsize)(z - a));
}
gint gtk_text_buffer_get_char_count(GtkTextBuffer *buffer) {
    if (!buffer) return 0;
    return g_utf8_strlen(buffer->text, (gssize)buffer->len);
}
gint gtk_text_buffer_get_line_count(GtkTextBuffer *buffer) { return text_line_count_buf(buffer); }

GtkTextMark *gtk_text_buffer_get_insert(GtkTextBuffer *buffer) { return buffer ? buffer->insert_mark : NULL; }
GtkTextMark *gtk_text_buffer_get_selection_bound(GtkTextBuffer *buffer) { return buffer ? buffer->selection_mark : NULL; }
GtkTextMark *gtk_text_buffer_create_mark(GtkTextBuffer *buffer, const gchar *mark_name, const GtkTextIter *where, gboolean left_gravity) {
    if (!buffer) return NULL;
    if (mark_name) {
        GtkTextMark *existing = gtk_text_buffer_get_mark(buffer, mark_name);
        if (existing) {
            if (where) existing->offset = where->offset;
            return existing;
        }
    }
    int off = where ? where->offset : (buffer->insert_mark ? buffer->insert_mark->offset : 0);
    return text_buffer_add_mark(buffer, mark_name, off, left_gravity ? 1 : 0, 0);
}
GtkTextMark *gtk_text_buffer_get_mark(GtkTextBuffer *buffer, const gchar *name) {
    if (!buffer || !name) return NULL;
    for (int i = 0; i < buffer->n_marks; i++)
        if (buffer->marks[i] && buffer->marks[i]->name && strcmp(buffer->marks[i]->name, name) == 0)
            return buffer->marks[i];
    return NULL;
}
void gtk_text_buffer_move_mark(GtkTextBuffer *buffer, GtkTextMark *mark, const GtkTextIter *where) {
    if (!buffer || !mark || !where) return;
    int len = text_buffer_len_bytes(buffer);
    int off = where->offset;
    if (off < 0) off = 0;
    if (off > len) off = len;
    mark->offset = off;
    okgtk_emit_void((GObject *)buffer, "mark-set");
    okgtk_request_redraw(NULL);
}
void gtk_text_buffer_place_cursor(GtkTextBuffer *buffer, const GtkTextIter *where) {
    if (!buffer || !where) return;
    if (buffer->insert_mark) buffer->insert_mark->offset = where->offset;
    if (buffer->selection_mark) buffer->selection_mark->offset = where->offset;
    okgtk_emit_void((GObject *)buffer, "mark-set");
    okgtk_request_redraw(NULL);
}
void gtk_text_buffer_get_iter_at_mark(GtkTextBuffer *buffer, GtkTextIter *iter, GtkTextMark *mark) {
    int off = mark ? mark->offset : (buffer && buffer->insert_mark ? buffer->insert_mark->offset : 0);
    text_iter_set(buffer, iter, off);
}
gboolean gtk_text_buffer_get_selection_bounds(GtkTextBuffer *buffer, GtkTextIter *start, GtkTextIter *end) {
    if (!buffer || !buffer->insert_mark || !buffer->selection_mark) return FALSE;
    int a = buffer->insert_mark->offset, z = buffer->selection_mark->offset;
    if (a == z) {
        if (start) text_iter_set(buffer, start, a);
        if (end) text_iter_set(buffer, end, a);
        return FALSE;
    }
    if (a > z) { int t = a; a = z; z = t; }
    if (start) text_iter_set(buffer, start, a);
    if (end) text_iter_set(buffer, end, z);
    return TRUE;
}
gboolean gtk_text_mark_get_deleted(GtkTextMark *mark) { return mark && mark->buffer == NULL; }
void gtk_text_mark_set_visible(GtkTextMark *mark, gboolean setting) { if (mark) mark->visible = setting ? 1 : 0; }
gboolean gtk_text_mark_get_visible(GtkTextMark *mark) { return mark && mark->visible ? TRUE : FALSE; }

/* text iter helpers */
gint gtk_text_iter_get_offset(const GtkTextIter *iter) { return iter ? iter->offset : 0; }
gint gtk_text_iter_get_line(const GtkTextIter *iter) {
    if (!iter) return 0;
    GtkTextBuffer *b = iter->buffer;
    if (!b) return 0;
    int line = 0, off = iter->offset;
    if (off < 0) off = 0;
    if (off > (int)b->len) off = (int)b->len;
    for (int i = 0; i < off; i++) if (b->text[i] == '\n') line++;
    return line;
}
gint gtk_text_iter_get_line_offset(const GtkTextIter *iter) {
    if (!iter) return 0;
    GtkTextBuffer *b = iter->buffer;
    if (!b) return iter->offset;
    int line_start = text_line_start_offset(b, gtk_text_iter_get_line(iter));
    return iter->offset - line_start;
}
gint gtk_text_iter_get_line_index(const GtkTextIter *iter) { return gtk_text_iter_get_line_offset(iter); }
static gunichar utf8_decode_at(const char *s, int len, int off) {
    if (!s || off < 0 || off >= len) return 0;
    const unsigned char *p = (const unsigned char *)s + off;
    int n = utf8_char_bytes(p[0]);
    if (off + n > len) n = 1;
    if (n == 1) return p[0];
    if (n == 2) return ((gunichar)(p[0] & 0x1F) << 6) | (p[1] & 0x3F);
    if (n == 3) return ((gunichar)(p[0] & 0x0F) << 12) | ((gunichar)(p[1] & 0x3F) << 6) | (p[2] & 0x3F);
    return ((gunichar)(p[0] & 0x07) << 18) | ((gunichar)(p[1] & 0x3F) << 12) |
           ((gunichar)(p[2] & 0x3F) << 6) | (p[3] & 0x3F);
}
gunichar gtk_text_iter_get_char(const GtkTextIter *iter) {
    if (!iter || !iter->buffer) return 0;
    return utf8_decode_at(iter->buffer->text, (int)iter->buffer->len, iter->offset);
}
void gtk_text_iter_set_offset(GtkTextIter *iter, gint offset) {
    if (iter) text_iter_set(iter->buffer, iter, offset);
}
void gtk_text_iter_set_line(GtkTextIter *iter, gint line_number) {
    if (iter && iter->buffer) text_iter_set(iter->buffer, iter, text_line_start_offset(iter->buffer, line_number));
}
void gtk_text_iter_set_line_offset(GtkTextIter *iter, gint char_on_line) {
    if (!iter || !iter->buffer) return;
    int line = gtk_text_iter_get_line(iter);
    int start = text_line_start_offset(iter->buffer, line);
    int len = text_buffer_len_bytes(iter->buffer);
    int end = start;
    while (end < len && iter->buffer->text[end] != '\n') end++;
    int off = start + (char_on_line > 0 ? char_on_line : 0);
    if (off > end) off = end;
    text_iter_set(iter->buffer, iter, off);
}
gboolean gtk_text_iter_forward_char(GtkTextIter *iter) {
    if (!iter || !iter->buffer) return FALSE;
    int len = (int)iter->buffer->len;
    if (iter->offset >= len) return FALSE;
    int n = utf8_char_bytes((unsigned char)iter->buffer->text[iter->offset]);
    if (iter->offset + n > len) n = 1;
    iter->offset += n;
    return TRUE;
}
gboolean gtk_text_iter_backward_char(GtkTextIter *iter) {
    if (!iter || !iter->buffer || iter->offset <= 0) return FALSE;
    int off = iter->offset - 1;
    while (off > 0 && ((unsigned char)iter->buffer->text[off] & 0xC0) == 0x80) off--;
    iter->offset = off;
    return TRUE;
}
gboolean gtk_text_iter_forward_line(GtkTextIter *iter) {
    if (!iter || !iter->buffer) return FALSE;
    int line = gtk_text_iter_get_line(iter);
    int total = text_line_count_buf(iter->buffer);
    if (line + 1 >= total) { gtk_text_buffer_get_end_iter(iter->buffer, iter); return FALSE; }
    gtk_text_buffer_get_iter_at_line(iter->buffer, iter, line + 1);
    return TRUE;
}
gboolean gtk_text_iter_backward_line(GtkTextIter *iter) {
    if (!iter || !iter->buffer) return FALSE;
    int line = gtk_text_iter_get_line(iter);
    if (line <= 0) return FALSE;
    gtk_text_buffer_get_iter_at_line(iter->buffer, iter, line - 1);
    return TRUE;
}
gboolean gtk_text_iter_forward_to_end(GtkTextIter *iter) {
    if (!iter || !iter->buffer) return FALSE;
    iter->offset = (int)iter->buffer->len;
    return TRUE;
}
gboolean gtk_text_iter_equal(const GtkTextIter *lhs, const GtkTextIter *rhs) {
    return lhs && rhs && lhs->offset == rhs->offset;
}
gint gtk_text_iter_compare(const GtkTextIter *lhs, const GtkTextIter *rhs) {
    int a = lhs ? lhs->offset : 0, b = rhs ? rhs->offset : 0;
    return a < b ? -1 : (a > b ? 1 : 0);
}

/* ================================================================== */
/* GtkTextView                                                         */
/* ================================================================== */
static int textview_line_height(GtkWidget *tv) {
    int h = font_px() + 4;
    if (tv) h += tv->pixels_above_lines + tv->pixels_below_lines;
    return h < 8 ? 8 : h;
}
static void textview_inner_geometry(GtkWidget *tv, int *x, int *y, int *w, int *h) {
    if (!tv || !tv->okw) { if (x) *x = 0; if (y) *y = 0; if (w) *w = 0; if (h) *h = 0; return; }
    OkRect r = tv->okw->rect;
    int pad_l = 6 + tv->left_margin, pad_r = 6 + tv->right_margin;
    int pad_t = 6 + tv->top_margin, pad_b = 6 + tv->bottom_margin;
    int ix = r.x + pad_l, iy = r.y + pad_t;
    int iw = r.w - pad_l - pad_r, ih = r.h - pad_t - pad_b;
    if (iw < 12) iw = 12;
    if (ih < 8) ih = 8;
    if (x) *x = ix;
    if (y) *y = iy;
    if (w) *w = iw;
    if (h) *h = ih;
}
static int textview_visible_lines(GtkWidget *tv) {
    int ih = 0;
    textview_inner_geometry(tv, NULL, NULL, NULL, &ih);
    int n = ih / textview_line_height(tv);
    return n > 0 ? n : 1;
}
static void textview_line_bounds(GtkTextBuffer *b, int line, int *start, int *end) {
    int len = text_buffer_len_bytes(b);
    int s = text_line_start_offset(b, line);
    int e = s;
    while (e < len && b->text[e] != '\n') e++;
    if (start) *start = s;
    if (end) *end = e;
}
static int textview_line_of_offset(GtkTextBuffer *b, int off) {
    if (!b) return 0;
    int line = 0;
    if (off < 0) off = 0;
    if (off > (int)b->len) off = (int)b->len;
    for (int i = 0; i < off; i++) if (b->text[i] == '\n') line++;
    return line;
}
static int textview_clamp_scroll(GtkWidget *tv) {
    GtkTextBuffer *b = tv ? tv->text_buffer : NULL;
    int total = text_line_count_buf(b);
    int vis = textview_visible_lines(tv);
    int maxs = total - vis;
    if (maxs < 0) maxs = 0;
    if (tv->text_scroll_line < 0) tv->text_scroll_line = 0;
    if (tv->text_scroll_line > maxs) tv->text_scroll_line = maxs;
    return maxs;
}
static void textview_ensure_cursor_visible(GtkWidget *tv) {
    if (!tv || !tv->text_buffer) return;
    int cur = tv->text_buffer->insert_mark ? tv->text_buffer->insert_mark->offset : 0;
    int line = textview_line_of_offset(tv->text_buffer, cur);
    int vis = textview_visible_lines(tv);
    if (line < tv->text_scroll_line) tv->text_scroll_line = line;
    if (line >= tv->text_scroll_line + vis) tv->text_scroll_line = line - vis + 1;
    textview_clamp_scroll(tv);
}
static void textview_set_cursor_offset(GtkWidget *tv, int off) {
    if (!tv || !tv->text_buffer) return;
    GtkTextBuffer *b = tv->text_buffer;
    if (off < 0) off = 0;
    if (off > (int)b->len) off = (int)b->len;
    if (b->insert_mark) b->insert_mark->offset = off;
    if (b->selection_mark) b->selection_mark->offset = off;
    textview_ensure_cursor_visible(tv);
    okgtk_request_redraw(tv);
}
static void textview_set_cursor_from_xy(GtkWidget *tv, int x, int y) {
    if (!tv || !tv->text_buffer) return;
    GtkTextBuffer *b = tv->text_buffer;
    int ix, iy, iw, ih;
    textview_inner_geometry(tv, &ix, &iy, &iw, &ih);
    (void)iw; (void)ih;
    int lh = textview_line_height(tv);
    int total = text_line_count_buf(b);
    int line = tv->text_scroll_line + (y - iy) / lh;
    if (line < 0) line = 0;
    if (line >= total) line = total - 1;
    int start = 0, end = 0;
    textview_line_bounds(b, line, &start, &end);
    int rel = x - ix;
    int best = start;
    if (rel > 0) {
        int pos = start;
        int prev_w = 0;
        int prev_pos = start;
        while (pos < end) {
            int n = utf8_char_bytes((unsigned char)b->text[pos]);
            if (pos + n > end) n = 1;
            pos += n;
            int w = text_width_len(b->text + start, (size_t)(pos - start));
            if (w >= rel) {
                if (rel - prev_w <= w - rel) best = prev_pos;
                else best = pos;
                prev_pos = -1;
                break;
            }
            prev_w = w;
            prev_pos = pos;
        }
        if (prev_pos >= 0) best = prev_pos;
    }
    textview_set_cursor_offset(tv, best);
}
static void draw_textview_custom(OkWidget *ow, OkUiContext *ctx, OkSurface *s) {
    GtkWidget *tv = ow ? ow->user_data : NULL;
    if (!ow || !tv || !ctx) return;
    const OkTheme *t = ctx->theme ? ctx->theme : ok_theme_default();
    OkRect r = ow->rect;
    ok_surface_fill(s, r.x, r.y, r.w, r.h, t->input_bg);
    ok_surface_frame(s, r.x, r.y, r.w, r.h, ow->focused ? t->rf_mid : t->entry_border);
    GtkTextBuffer *b = tv->text_buffer;
    if (!b) return;
    int ix, iy, iw, ih;
    textview_inner_geometry(tv, &ix, &iy, &iw, &ih);
    int lh = textview_line_height(tv);
    int vis = ih / lh;
    if (vis < 1) vis = 1;
    textview_clamp_scroll(tv);
    int total = text_line_count_buf(b);
    int len = text_buffer_len_bytes(b);
    for (int i = 0; i < vis; i++) {
        int line = tv->text_scroll_line + i;
        if (line >= total) break;
        int start = 0, end = 0;
        textview_line_bounds(b, line, &start, &end);
        if (end < start) end = start;
        char *line_txt = g_strndup(b->text + start, (gsize)(end - start));
        int baseline = iy + i * lh + tv->pixels_above_lines + (font_px() * 4) / 5;
        ok__font_draw_clipped(s, ctx->font, ix, baseline, line_txt, t->panel_text,
                              r.x + 2, r.y + 2, r.w - 4, r.h - 4);
        g_free(line_txt);
        (void)len;
    }
    if (ow->focused && tv->cursor_visible && b->insert_mark) {
        int off = b->insert_mark->offset;
        int line = textview_line_of_offset(b, off);
        int start = 0, end = 0;
        textview_line_bounds(b, line, &start, &end);
        if (off < start) off = start;
        if (off > end) off = end;
        int cw = text_width_len(b->text + start, (size_t)(off - start));
        int cx = ix + cw;
        int cy = iy + (line - tv->text_scroll_line) * lh + tv->pixels_above_lines;
        if (line >= tv->text_scroll_line && line < tv->text_scroll_line + vis &&
            cx >= ix && cx <= ix + iw) {
            {
                int caret_x = cx - 2;
                if (caret_x < ix - 2) caret_x = ix - 2;
                ok_surface_vline(s, caret_x, cy + 1, lh - 4, t->panel_text);
            }
        }
    }
}
static void on_textview_key_cb(OkWidget *ow, int key, uint32_t cp) {
    if (!ow) return;
    GtkWidget *tv = ow->user_data;
    if (!tv || !tv->text_buffer) return;
    GtkTextBuffer *b = tv->text_buffer;
    int cur = b->insert_mark ? b->insert_mark->offset : 0;
    int len = text_buffer_len_bytes(b);
    if (cur < 0) cur = 0;
    if (cur > len) cur = len;
    int changed = 0;
    if (key == OK_KEY_CHAR) {
        if (!tv->editable || cp == 0) return;
        char enc[5];
        int n = 0;
        if (cp < 0x80) enc[n++] = (char)cp;
        else if (cp < 0x800) { enc[n++] = (char)(0xC0 | (cp >> 6)); enc[n++] = (char)(0x80 | (cp & 0x3F)); }
        else if (cp < 0x10000) {
            enc[n++] = (char)(0xE0 | (cp >> 12));
            enc[n++] = (char)(0x80 | ((cp >> 6) & 0x3F));
            enc[n++] = (char)(0x80 | (cp & 0x3F));
        } else {
            enc[n++] = (char)(0xF0 | (cp >> 18));
            enc[n++] = (char)(0x80 | ((cp >> 12) & 0x3F));
            enc[n++] = (char)(0x80 | ((cp >> 6) & 0x3F));
            enc[n++] = (char)(0x80 | (cp & 0x3F));
        }
        text_buffer_replace(b, cur, 0, enc, n);
        if (b->insert_mark) b->insert_mark->offset = cur + n;
        if (b->selection_mark) b->selection_mark->offset = cur + n;
        changed = 1;
    } else if (key == OK_KEY_RETURN) {
        if (!tv->editable) return;
        text_buffer_replace(b, cur, 0, "\n", 1);
        if (b->insert_mark) b->insert_mark->offset = cur + 1;
        if (b->selection_mark) b->selection_mark->offset = cur + 1;
        changed = 1;
    } else if (key == OK_KEY_BACKSPACE) {
        if (!tv->editable || cur <= 0) return;
        int prev = cur - 1;
        while (prev > 0 && ((unsigned char)b->text[prev] & 0xC0) == 0x80) prev--;
        text_buffer_replace(b, prev, cur - prev, NULL, 0);
        if (b->insert_mark) b->insert_mark->offset = prev;
        if (b->selection_mark) b->selection_mark->offset = prev;
        changed = 1;
    } else if (key == OK_KEY_DELETE) {
        if (!tv->editable || cur >= len) return;
        int n = utf8_char_bytes((unsigned char)b->text[cur]);
        if (cur + n > len) n = 1;
        text_buffer_replace(b, cur, n, NULL, 0);
        changed = 1;
    } else if (key == OK_KEY_LEFT) {
        if (cur > 0) {
            int prev = cur - 1;
            while (prev > 0 && ((unsigned char)b->text[prev] & 0xC0) == 0x80) prev--;
            textview_set_cursor_offset(tv, prev);
        }
        return;
    } else if (key == OK_KEY_RIGHT) {
        if (cur < len) {
            int n = utf8_char_bytes((unsigned char)b->text[cur]);
            if (cur + n > len) n = 1;
            textview_set_cursor_offset(tv, cur + n);
        }
        return;
    } else if (key == OK_KEY_HOME) {
        int line = textview_line_of_offset(b, cur);
        int start = 0, end = 0;
        textview_line_bounds(b, line, &start, &end);
        textview_set_cursor_offset(tv, start);
        return;
    } else if (key == OK_KEY_END) {
        int line = textview_line_of_offset(b, cur);
        int start = 0, end = 0;
        textview_line_bounds(b, line, &start, &end);
        textview_set_cursor_offset(tv, end);
        return;
    } else if (key == OK_KEY_UP || key == OK_KEY_DOWN) {
        int line = textview_line_of_offset(b, cur);
        int total = text_line_count_buf(b);
        int target = line + (key == OK_KEY_UP ? -1 : 1);
        if (target < 0) target = 0;
        if (target >= total) target = total - 1;
        int s0 = 0, e0 = 0, s1 = 0, e1 = 0;
        textview_line_bounds(b, line, &s0, &e0);
        textview_line_bounds(b, target, &s1, &e1);
        int col = cur - s0;
        int off = s1 + col;
        if (off > e1) off = e1;
        textview_set_cursor_offset(tv, off);
        return;
    } else {
        return;
    }
    if (changed) {
        textview_ensure_cursor_visible(tv);
        text_buffer_emit_changed(b);
        okgtk_request_redraw(tv);
    }
}
static void on_textview_mouse_down_cb(OkWidget *ow, int x, int y) {
    if (!ow) return;
    GtkWidget *tv = ow->user_data;
    textview_set_cursor_from_xy(tv, x, y);
}
static int on_textview_wheel_cb(OkWidget *ow, int x, int y, int delta) {
    (void)x; (void)y;
    if (!ow) return 0;
    GtkWidget *tv = ow->user_data;
    if (!tv) return 0;
    tv->text_scroll_line += delta;
    textview_clamp_scroll(tv);
    okgtk_request_redraw(tv);
    return 1;
}

GtkWidget *gtk_text_view_new_with_buffer(GtkTextBuffer *buffer) {
    GtkWidget *w = gw_alloc(OKGTK_KIND_TEXT_VIEW);
    w->editable = 1;
    w->cursor_visible = 1;
    if (buffer) {
        w->text_buffer = buffer;
        g_object_ref(buffer);
    } else {
        w->text_buffer = gtk_text_buffer_new(NULL);
    }
    return w;
}
GtkWidget *gtk_text_view_new(void) { return gtk_text_view_new_with_buffer(NULL); }
GtkTextBuffer *gtk_text_view_get_buffer(GtkTextView *text_view) {
    GtkWidget *w = (GtkWidget *)text_view;
    return w ? w->text_buffer : NULL;
}
void gtk_text_view_set_buffer(GtkTextView *text_view, GtkTextBuffer *buffer) {
    GtkWidget *w = (GtkWidget *)text_view;
    if (!w) return;
    if (buffer) g_object_ref(buffer);
    if (w->text_buffer) g_object_unref(w->text_buffer);
    w->text_buffer = buffer;
    w->text_scroll_line = 0;
    okgtk_request_redraw(w);
}
void gtk_text_view_set_editable(GtkTextView *text_view, gboolean setting) {
    GtkWidget *w = (GtkWidget *)text_view;
    if (w) { w->editable = setting ? 1 : 0; okgtk_request_redraw(w); }
}
gboolean gtk_text_view_get_editable(GtkTextView *text_view) {
    GtkWidget *w = (GtkWidget *)text_view;
    return w && w->editable ? TRUE : FALSE;
}
void gtk_text_view_set_cursor_visible(GtkTextView *text_view, gboolean setting) {
    GtkWidget *w = (GtkWidget *)text_view;
    if (w) { w->cursor_visible = setting ? 1 : 0; okgtk_request_redraw(w); }
}
gboolean gtk_text_view_get_cursor_visible(GtkTextView *text_view) {
    GtkWidget *w = (GtkWidget *)text_view;
    return w && w->cursor_visible ? TRUE : FALSE;
}
void gtk_text_view_set_wrap_mode(GtkTextView *text_view, GtkWrapMode wrap_mode) {
    GtkWidget *w = (GtkWidget *)text_view;
    if (w) { w->wrap_mode = wrap_mode; okgtk_request_redraw(w); }
}
GtkWrapMode gtk_text_view_get_wrap_mode(GtkTextView *text_view) {
    GtkWidget *w = (GtkWidget *)text_view;
    return w ? w->wrap_mode : GTK_WRAP_NONE;
}
void gtk_text_view_set_left_margin(GtkTextView *text_view, gint left_margin) {
    GtkWidget *w = (GtkWidget *)text_view;
    if (w) { w->left_margin = left_margin; okgtk_request_redraw(w); }
}
gint gtk_text_view_get_left_margin(GtkTextView *text_view) { GtkWidget *w = (GtkWidget *)text_view; return w ? w->left_margin : 0; }
void gtk_text_view_set_right_margin(GtkTextView *text_view, gint right_margin) {
    GtkWidget *w = (GtkWidget *)text_view;
    if (w) { w->right_margin = right_margin; okgtk_request_redraw(w); }
}
gint gtk_text_view_get_right_margin(GtkTextView *text_view) { GtkWidget *w = (GtkWidget *)text_view; return w ? w->right_margin : 0; }
void gtk_text_view_set_top_margin(GtkTextView *text_view, gint top_margin) {
    GtkWidget *w = (GtkWidget *)text_view;
    if (w) { w->top_margin = top_margin; okgtk_request_redraw(w); }
}
gint gtk_text_view_get_top_margin(GtkTextView *text_view) { GtkWidget *w = (GtkWidget *)text_view; return w ? w->top_margin : 0; }
void gtk_text_view_set_bottom_margin(GtkTextView *text_view, gint bottom_margin) {
    GtkWidget *w = (GtkWidget *)text_view;
    if (w) { w->bottom_margin = bottom_margin; okgtk_request_redraw(w); }
}
gint gtk_text_view_get_bottom_margin(GtkTextView *text_view) { GtkWidget *w = (GtkWidget *)text_view; return w ? w->bottom_margin : 0; }
void gtk_text_view_set_indent(GtkTextView *text_view, gint indent) {
    GtkWidget *w = (GtkWidget *)text_view;
    if (w) { w->left_margin = indent; okgtk_request_redraw(w); }
}
void gtk_text_view_set_monospace(GtkTextView *text_view, gboolean monospace) {
    GtkWidget *w = (GtkWidget *)text_view;
    if (w) { w->monospace = monospace ? 1 : 0; okgtk_request_redraw(w); }
}
gboolean gtk_text_view_get_monospace(GtkTextView *text_view) { GtkWidget *w = (GtkWidget *)text_view; return w && w->monospace ? TRUE : FALSE; }
void gtk_text_view_set_accepts_tab(GtkTextView *text_view, gboolean accepts_tab) {
    GtkWidget *w = (GtkWidget *)text_view;
    if (w) { w->accepts_tab = accepts_tab ? 1 : 0; }
}
gboolean gtk_text_view_get_accepts_tab(GtkTextView *text_view) { GtkWidget *w = (GtkWidget *)text_view; return w && w->accepts_tab ? TRUE : FALSE; }
void gtk_text_view_set_pixels_above_lines(GtkTextView *text_view, gint pixels_above_lines) {
    GtkWidget *w = (GtkWidget *)text_view;
    if (w) { w->pixels_above_lines = pixels_above_lines; okgtk_request_redraw(w); }
}
void gtk_text_view_set_pixels_below_lines(GtkTextView *text_view, gint pixels_below_lines) {
    GtkWidget *w = (GtkWidget *)text_view;
    if (w) { w->pixels_below_lines = pixels_below_lines; okgtk_request_redraw(w); }
}
void gtk_text_view_scroll_to_mark(GtkTextView *text_view, GtkTextMark *mark, gdouble within_margin,
                                  gboolean use_align, gdouble xalign, gdouble yalign) {
    (void)within_margin; (void)use_align; (void)xalign; (void)yalign;
    GtkWidget *w = (GtkWidget *)text_view;
    if (!w || !mark || !w->text_buffer) return;
    int line = textview_line_of_offset(w->text_buffer, mark->offset);
    int vis = textview_visible_lines(w);
    w->text_scroll_line = line > vis / 2 ? line - vis / 2 : 0;
    textview_clamp_scroll(w);
    okgtk_request_redraw(w);
}
void gtk_text_view_scroll_to_iter(GtkTextView *text_view, GtkTextIter *iter, gdouble within_margin,
                                  gboolean use_align, gdouble xalign, gdouble yalign) {
    (void)within_margin; (void)use_align; (void)xalign; (void)yalign;
    GtkWidget *w = (GtkWidget *)text_view;
    if (!w || !iter || !w->text_buffer) return;
    int line = textview_line_of_offset(w->text_buffer, iter->offset);
    int vis = textview_visible_lines(w);
    w->text_scroll_line = line > vis / 2 ? line - vis / 2 : 0;
    textview_clamp_scroll(w);
    okgtk_request_redraw(w);
}
void gtk_text_view_scroll_mark_onscreen(GtkTextView *text_view, GtkTextMark *mark) {
    gtk_text_view_scroll_to_mark(text_view, mark, 0.0, FALSE, 0.0, 0.0);
}
void gtk_text_view_scroll_to_point(GtkTextView *text_view, gint x, gint y) {
    (void)x; (void)y; (void)text_view;
}
void gtk_text_view_get_iter_location(GtkTextView *text_view, const GtkTextIter *iter, GdkRectangle *location) {
    GtkWidget *w = (GtkWidget *)text_view;
    if (!location) return;
    location->x = location->y = 0;
    location->width = location->height = 0;
    if (!w || !iter || !w->text_buffer) return;
    int ix, iy, iw, ih;
    textview_inner_geometry(w, &ix, &iy, &iw, &ih);
    (void)ix; (void)iw; (void)ih;
    int line = textview_line_of_offset(w->text_buffer, iter->offset);
    int start = 0, end = 0;
    textview_line_bounds(w->text_buffer, line, &start, &end);
    int off = iter->offset;
    if (off < start) off = start;
    if (off > end) off = end;
    int lh = textview_line_height(w);
    location->x = 6 + w->left_margin + text_width_len(w->text_buffer->text + start, (size_t)(off - start));
    location->y = 6 + w->top_margin + (line - w->text_scroll_line) * lh;
    location->width = 8;
    location->height = lh;
}
void gtk_text_view_get_line_yrange(GtkTextView *text_view, const GtkTextIter *iter, gint *y, gint *height) {
    GtkWidget *w = (GtkWidget *)text_view;
    if (!w || !iter || !w->text_buffer) return;
    int line = textview_line_of_offset(w->text_buffer, iter->offset);
    int lh = textview_line_height(w);
    if (y) *y = 6 + w->top_margin + (line - w->text_scroll_line) * lh;
    if (height) *height = lh;
}
void gtk_text_view_get_line_at_y(GtkTextView *text_view, GtkTextIter *target_iter, gint y, gint *line_top) {
    GtkWidget *w = (GtkWidget *)text_view;
    if (!w || !target_iter || !w->text_buffer) return;
    int lh = textview_line_height(w);
    int total = text_line_count_buf(w->text_buffer);
    int line = w->text_scroll_line + (y - (6 + w->top_margin)) / lh;
    if (line < 0) line = 0;
    if (line >= total) line = total - 1;
    gtk_text_buffer_get_iter_at_line(w->text_buffer, target_iter, line);
    if (line_top) *line_top = 6 + w->top_margin + (line - w->text_scroll_line) * lh;
}

/* ------------------------------------------------------------------ */
/* Round-1 widgets API                                                 */
/* ------------------------------------------------------------------ */
GtkWidget *gtk_paned_new(GtkOrientation orientation) {
    GtkWidget *w = gw_alloc(OKGTK_KIND_PANED);
    w->orientation = orientation;
    w->default_w = 320;
    w->default_h = 240;
    return w;
}

static void paned_attach_child(GtkWidget *paned, GtkWidget *child, int index) {
    if (!paned || !child) return;
    if (child->parent && child->parent != paned) okgtk_remove_child(child->parent, child);
    while (paned->n_children <= index) {
        if (paned->n_children == paned->cap_children) {
            paned->cap_children = paned->cap_children ? paned->cap_children * 2 : 4;
            paned->children = g_realloc(paned->children,
                                        sizeof(GtkWidget *) * (size_t)paned->cap_children);
        }
        paned->children[paned->n_children++] = NULL;
    }
    if (index < paned->n_children && paned->children[index] && paned->children[index] != child) {
        GtkWidget *old = paned->children[index];
        old->parent = NULL;
        if (old->okw) old->okw->visible = 0;
    }
    paned->children[index] = child;
    child->parent = paned;
    GtkWidget *top = okgtk_window_of(paned);
    if (top && top->shown && top->uictx) okgtk_realize_tree(child, top->uictx);
    if (paned->okw) okgtk_request_redraw(paned);
}

void gtk_paned_add1(GtkPaned *paned, GtkWidget *child) { paned_attach_child((GtkWidget *)paned, child, 0); }
void gtk_paned_add2(GtkPaned *paned, GtkWidget *child) { paned_attach_child((GtkWidget *)paned, child, 1); }
void gtk_paned_pack1(GtkPaned *paned, GtkWidget *child, gboolean resize, gboolean shrink) {
    (void)resize; (void)shrink; paned_attach_child((GtkWidget *)paned, child, 0);
}
void gtk_paned_pack2(GtkPaned *paned, GtkWidget *child, gboolean resize, gboolean shrink) {
    (void)resize; (void)shrink; paned_attach_child((GtkWidget *)paned, child, 1);
}
void gtk_paned_set_position(GtkPaned *paned, gint position) {
    GtkWidget *w = (GtkWidget *)paned;
    if (!w) return;
    w->paned_pos = position;
    GtkWidget *top = okgtk_window_of(w);
    if (top && top->shown) okgtk_layout_and_sync(top);
    okgtk_request_redraw(w);
}
gint gtk_paned_get_position(GtkPaned *paned) {
    GtkWidget *w = (GtkWidget *)paned;
    if (!w) return 0;
    if (w->paned_pos >= 0) return w->paned_pos;
    return paned_effective_pos(w);
}
void gtk_paned_set_wide_handle(GtkPaned *paned, gboolean wide) {
    GtkWidget *w = (GtkWidget *)paned;
    if (w) { w->paned_wide = wide ? 1 : 0; okgtk_layout_and_sync(okgtk_window_of(w)); okgtk_request_redraw(w); }
}
gboolean gtk_paned_get_wide_handle(GtkPaned *paned) {
    GtkWidget *w = (GtkWidget *)paned;
    return w && w->paned_wide ? TRUE : FALSE;
}
GtkWidget *gtk_paned_get_child1(GtkPaned *paned) {
    GtkWidget *w = (GtkWidget *)paned;
    return w && w->n_children > 0 ? w->children[0] : NULL;
}
GtkWidget *gtk_paned_get_child2(GtkPaned *paned) {
    GtkWidget *w = (GtkWidget *)paned;
    return w && w->n_children > 1 ? w->children[1] : NULL;
}

GtkWidget *gtk_list_box_new(void) { return gw_alloc(OKGTK_KIND_LIST_BOX); }
GtkWidget *gtk_list_box_row_new(void) { return gw_alloc(OKGTK_KIND_LIST_BOX_ROW); }

void gtk_list_box_row_set_child(GtkListBoxRow *row, GtkWidget *child) {
    GtkWidget *r = (GtkWidget *)row;
    if (!r) return;
    if (r->child && r->child != child) {
        GtkWidget *old = r->child;
        old->parent = NULL;
        if (old->okw) old->okw->visible = 0;
    }
    r->child = child;
    if (child) {
        child->parent = r;
        GtkWidget *top = okgtk_window_of(r);
        if (top && top->shown && top->uictx) okgtk_realize_tree(child, top->uictx);
    }
    if (r->parent && r->parent->okw) okgtk_request_redraw(r);
    if (r->okw) okgtk_request_redraw(r);
}
GtkWidget *gtk_list_box_row_get_child(GtkListBoxRow *row) {
    GtkWidget *r = (GtkWidget *)row;
    return r ? r->child : NULL;
}
gint gtk_list_box_row_get_index(GtkListBoxRow *row) {
    GtkWidget *r = (GtkWidget *)row;
    if (!r || !r->parent || r->parent->kind != OKGTK_KIND_LIST_BOX) return -1;
    return listbox_index_of(r->parent, r);
}
void gtk_list_box_row_set_activatable(GtkListBoxRow *row, gboolean setting) {
    GtkWidget *r = (GtkWidget *)row; if (r) r->activatable = setting ? 1 : 0;
}
gboolean gtk_list_box_row_get_activatable(GtkListBoxRow *row) {
    GtkWidget *r = (GtkWidget *)row; return r && r->activatable ? TRUE : FALSE;
}
void gtk_list_box_row_set_selectable(GtkListBoxRow *row, gboolean setting) {
    GtkWidget *r = (GtkWidget *)row; if (r) r->selectable = setting ? 1 : 0;
}
gboolean gtk_list_box_row_get_selectable(GtkListBoxRow *row) {
    GtkWidget *r = (GtkWidget *)row; return r && r->selectable ? TRUE : FALSE;
}
void gtk_list_box_row_changed(GtkListBoxRow *row) {
    GtkWidget *r = (GtkWidget *)row;
    if (r) { GtkWidget *top = okgtk_window_of(r); if (top && top->shown) okgtk_layout_and_sync(top); okgtk_request_redraw(r); }
}
void gtk_list_box_row_set_header(GtkListBoxRow *row, GtkWidget *header) {
    GtkWidget *r = (GtkWidget *)row; if (r) r->row_header = header;
}
GtkWidget *gtk_list_box_row_get_header(GtkListBoxRow *row) {
    GtkWidget *r = (GtkWidget *)row; return r ? r->row_header : NULL;
}

static void listbox_add_child(GtkWidget *box, GtkWidget *child, int pos) {
    if (!box || !child) return;
    if (child->kind != OKGTK_KIND_LIST_BOX_ROW) {
        GtkWidget *row = gtk_list_box_row_new();
        gtk_list_box_row_set_child((GtkListBoxRow *)row, child);
        child = row;
    } else if (child->parent) {
        okgtk_remove_child(child->parent, child);
    }
    okgtk_append_child(box, child);
    if (pos >= 0 && pos < box->n_children - 1) {
        int last = box->n_children - 1;
        GtkWidget *moved = box->children[last];
        for (int i = last; i > pos; i--) box->children[i] = box->children[i - 1];
        box->children[pos] = moved;
    }
    child->parent = box;
    GtkWidget *top = okgtk_window_of(box);
    if (top && top->shown && top->uictx) okgtk_realize_tree(child, top->uictx);
    if (box->okw) okgtk_request_redraw(box);
}
void gtk_list_box_append(GtkListBox *box, GtkWidget *child) { listbox_add_child((GtkWidget *)box, child, -1); }
void gtk_list_box_prepend(GtkListBox *box, GtkWidget *child) { listbox_add_child((GtkWidget *)box, child, 0); }
void gtk_list_box_insert(GtkListBox *box, GtkWidget *child, gint position) {
    listbox_add_child((GtkWidget *)box, child, position < 0 ? -1 : position);
}
void gtk_list_box_remove(GtkListBox *box, GtkWidget *child) {
    GtkWidget *b = (GtkWidget *)box;
    if (!b || !child) return;
    for (int i = 0; i < b->n_children; i++) {
        if (b->children[i] == child) {
            if (child->kind == OKGTK_KIND_LIST_BOX_ROW && child->child == NULL) { /* ok */ }
            okgtk_remove_child(b, child);
            child->parent = NULL;
            if (child->okw) child->okw->visible = 0;
            if (child->child && child->child->okw) child->child->okw->visible = 0;
            break;
        }
    }
    if (b->okw) okgtk_request_redraw(b);
    GtkWidget *top = okgtk_window_of(b);
    if (top && top->shown) okgtk_layout_and_sync(top);
}
GtkListBoxRow *gtk_list_box_get_row_at_index(GtkListBox *box, gint index_) {
    GtkWidget *b = (GtkWidget *)box;
    if (!b || index_ < 0 || index_ >= b->n_children) return NULL;
    return (GtkListBoxRow *)b->children[index_];
}
GtkListBoxRow *gtk_list_box_get_row_at_y(GtkListBox *box, gint y) {
    return (GtkListBoxRow *)listbox_row_at((GtkWidget *)box, y);
}
GtkListBoxRow *gtk_list_box_get_selected_row(GtkListBox *box) {
    GtkWidget *b = (GtkWidget *)box;
    if (!b) return NULL;
    for (int i = 0; i < b->n_children; i++)
        if (b->children[i] && b->children[i]->selected_flag) return (GtkListBoxRow *)b->children[i];
    return NULL;
}
GtkListBoxRow *gtk_list_box_get_active_row(GtkListBox *box) { return gtk_list_box_get_selected_row(box); }
void gtk_list_box_select_row(GtkListBox *box, GtkListBoxRow *row) {
    listbox_select_row_internal((GtkWidget *)box, (GtkWidget *)row, TRUE);
}
void gtk_list_box_select_all(GtkListBox *box) {
    GtkWidget *b = (GtkWidget *)box;
    if (!b || b->list_selection_mode != GTK_SELECTION_MULTIPLE) return;
    for (int i = 0; i < b->n_children; i++)
        if (b->children[i] && b->children[i]->selectable) b->children[i]->selected_flag = 1;
    if (b->okw) okgtk_request_redraw(b);
}
void gtk_list_box_unselect_all(GtkListBox *box) {
    GtkWidget *b = (GtkWidget *)box;
    if (!b) return;
    for (int i = 0; i < b->n_children; i++)
        if (b->children[i]) b->children[i]->selected_flag = 0;
    b->sel_row = -1;
    if (b->okw) okgtk_request_redraw(b);
}
void gtk_list_box_unselect_row(GtkListBox *box, GtkListBoxRow *row) {
    GtkWidget *r = (GtkWidget *)row;
    if (r) { r->selected_flag = 0; if (r->okw) okgtk_request_redraw(r); }
    GtkWidget *b = (GtkWidget *)box;
    if (b && b->sel_row == listbox_index_of(b, r)) b->sel_row = -1;
}
void gtk_list_box_set_selection_mode(GtkListBox *box, GtkSelectionMode mode) {
    GtkWidget *b = (GtkWidget *)box;
    if (!b) return;
    b->list_selection_mode = mode;
    if (mode == GTK_SELECTION_NONE || mode == GTK_SELECTION_SINGLE || mode == GTK_SELECTION_BROWSE) {
        GtkWidget *keep = gtk_list_box_get_selected_row(box);
        for (int i = 0; i < b->n_children; i++)
            if (b->children[i] && b->children[i] != keep) b->children[i]->selected_flag = 0;
        if (mode == GTK_SELECTION_NONE && keep) keep->selected_flag = 0;
    }
    if (b->okw) okgtk_request_redraw(b);
}
GtkSelectionMode gtk_list_box_get_selection_mode(GtkListBox *box) {
    GtkWidget *b = (GtkWidget *)box;
    return b ? b->list_selection_mode : GTK_SELECTION_SINGLE;
}
void gtk_list_box_set_activate_on_single_click(GtkListBox *box, gboolean single) {
    GtkWidget *b = (GtkWidget *)box; if (b) b->activate_on_single_click = single ? 1 : 0;
}
gboolean gtk_list_box_get_activate_on_single_click(GtkListBox *box) {
    GtkWidget *b = (GtkWidget *)box; return b && b->activate_on_single_click ? TRUE : FALSE;
}
void gtk_list_box_set_placeholder(GtkListBox *box, GtkWidget *placeholder) {
    GtkWidget *b = (GtkWidget *)box;
    if (!b) return;
    b->placeholder = placeholder;
    if (placeholder) {
        GtkWidget *top = okgtk_window_of(b);
        if (top && top->shown && top->uictx) okgtk_realize_tree(placeholder, top->uictx);
    }
    if (b->okw) okgtk_request_redraw(b);
}
GList *gtk_list_box_get_selected_rows(GtkListBox *box) {
    GtkWidget *b = (GtkWidget *)box;
    GList *list = NULL;
    if (!b) return NULL;
    for (int i = 0; i < b->n_children; i++)
        if (b->children[i] && b->children[i]->selected_flag) list = g_list_append(list, b->children[i]);
    return list;
}
void gtk_list_box_invalidate_filter(GtkListBox *box) { (void)box; }
void gtk_list_box_invalidate_sort(GtkListBox *box) { (void)box; }

GtkWidget *gtk_flow_box_new(void) { return gw_alloc(OKGTK_KIND_FLOW_BOX); }
GtkWidget *gtk_flow_box_child_new(void) { return gw_alloc(OKGTK_KIND_FLOW_BOX_CHILD); }
void gtk_flow_box_child_set_child(GtkFlowBoxChild *child, GtkWidget *widget) {
    GtkWidget *c = (GtkWidget *)child;
    if (!c) return;
    if (c->child && c->child != widget) {
        c->child->parent = NULL;
        if (c->child->okw) c->child->okw->visible = 0;
    }
    c->child = widget;
    if (widget) {
        widget->parent = c;
        GtkWidget *top = okgtk_window_of(c);
        if (top && top->shown && top->uictx) okgtk_realize_tree(widget, top->uictx);
    }
    if (c->okw) okgtk_request_redraw(c);
}
GtkWidget *gtk_flow_box_child_get_child(GtkFlowBoxChild *child) {
    GtkWidget *c = (GtkWidget *)child; return c ? c->child : NULL;
}
gint gtk_flow_box_child_get_index(GtkFlowBoxChild *child) {
    GtkWidget *c = (GtkWidget *)child;
    if (!c || !c->parent || c->parent->kind != OKGTK_KIND_FLOW_BOX) return -1;
    return flowbox_child_index(c->parent, c);
}
static void flowbox_add_child(GtkWidget *box, GtkWidget *child, int pos) {
    if (!box || !child) return;
    if (child->kind != OKGTK_KIND_FLOW_BOX_CHILD) {
        GtkWidget *wrap = gtk_flow_box_child_new();
        gtk_flow_box_child_set_child((GtkFlowBoxChild *)wrap, child);
        child = wrap;
    } else if (child->parent) {
        okgtk_remove_child(child->parent, child);
    }
    okgtk_append_child(box, child);
    if (pos >= 0 && pos < box->n_children - 1) {
        int last = box->n_children - 1;
        GtkWidget *moved = box->children[last];
        for (int i = last; i > pos; i--) box->children[i] = box->children[i - 1];
        box->children[pos] = moved;
    }
    child->parent = box;
    GtkWidget *top = okgtk_window_of(box);
    if (top && top->shown && top->uictx) okgtk_realize_tree(child, top->uictx);
    if (box->okw) okgtk_request_redraw(box);
}
void gtk_flow_box_append(GtkFlowBox *box, GtkWidget *child) { flowbox_add_child((GtkWidget *)box, child, -1); }
void gtk_flow_box_prepend(GtkFlowBox *box, GtkWidget *child) { flowbox_add_child((GtkWidget *)box, child, 0); }
void gtk_flow_box_insert(GtkFlowBox *box, GtkWidget *child, gint position) {
    flowbox_add_child((GtkWidget *)box, child, position < 0 ? -1 : position);
}
void gtk_flow_box_remove(GtkFlowBox *box, GtkWidget *child) {
    GtkWidget *b = (GtkWidget *)box;
    if (!b || !child) return;
    for (int i = 0; i < b->n_children; i++)
        if (b->children[i] == child) {
            okgtk_remove_child(b, child);
            child->parent = NULL;
            if (child->okw) child->okw->visible = 0;
            if (child->child && child->child->okw) child->child->okw->visible = 0;
            break;
        }
    GtkWidget *top = okgtk_window_of(b);
    if (top && top->shown) okgtk_layout_and_sync(top);
    if (b->okw) okgtk_request_redraw(b);
}
void gtk_flow_box_set_selection_mode(GtkFlowBox *box, GtkSelectionMode mode) {
    GtkWidget *b = (GtkWidget *)box;
    if (!b) return;
    b->list_selection_mode = mode;
    if (mode != GTK_SELECTION_MULTIPLE) {
        GtkWidget *keep = NULL;
        for (int i = 0; i < b->n_children; i++)
            if (b->children[i] && b->children[i]->selected_flag) { keep = b->children[i]; break; }
        for (int i = 0; i < b->n_children; i++)
            if (b->children[i] && b->children[i] != keep) b->children[i]->selected_flag = 0;
        if (mode == GTK_SELECTION_NONE && keep) keep->selected_flag = 0;
    }
    if (b->okw) okgtk_request_redraw(b);
}
GtkSelectionMode gtk_flow_box_get_selection_mode(GtkFlowBox *box) {
    GtkWidget *b = (GtkWidget *)box; return b ? b->list_selection_mode : GTK_SELECTION_SINGLE;
}
void gtk_flow_box_set_homogeneous(GtkFlowBox *box, gboolean homogeneous) {
    GtkWidget *b = (GtkWidget *)box; if (b) { b->flow_homogeneous = homogeneous ? 1 : 0; okgtk_layout_and_sync(okgtk_window_of(b)); okgtk_request_redraw(b); }
}
gboolean gtk_flow_box_get_homogeneous(GtkFlowBox *box) { GtkWidget *b = (GtkWidget *)box; return b && b->flow_homogeneous ? TRUE : FALSE; }
void gtk_flow_box_set_min_children_per_line(GtkFlowBox *box, guint n_children) {
    GtkWidget *b = (GtkWidget *)box; if (b) b->flow_min_children = (int)n_children;
}
void gtk_flow_box_set_max_children_per_line(GtkFlowBox *box, guint n_children) {
    GtkWidget *b = (GtkWidget *)box; if (b) { b->flow_max_children = (int)n_children; okgtk_layout_and_sync(okgtk_window_of(b)); okgtk_request_redraw(b); }
}
void gtk_flow_box_set_column_spacing(GtkFlowBox *box, guint spacing) {
    GtkWidget *b = (GtkWidget *)box; if (b) b->flow_col_spacing = (int)spacing;
}
void gtk_flow_box_set_row_spacing(GtkFlowBox *box, guint spacing) {
    GtkWidget *b = (GtkWidget *)box; if (b) b->flow_row_spacing = (int)spacing;
}
void gtk_flow_box_select_child(GtkFlowBox *box, GtkFlowBoxChild *child) {
    flowbox_select_child_internal((GtkWidget *)box, (GtkWidget *)child, FALSE);
}
void gtk_flow_box_unselect_child(GtkFlowBox *box, GtkFlowBoxChild *child) {
    GtkWidget *c = (GtkWidget *)child;
    (void)box;
    if (c) { c->selected_flag = 0; if (c->okw) okgtk_request_redraw(c); }
}
void gtk_flow_box_select_all(GtkFlowBox *box) {
    GtkWidget *b = (GtkWidget *)box;
    if (!b || b->list_selection_mode != GTK_SELECTION_MULTIPLE) return;
    for (int i = 0; i < b->n_children; i++)
        if (b->children[i]) b->children[i]->selected_flag = 1;
    if (b->okw) okgtk_request_redraw(b);
}
void gtk_flow_box_unselect_all(GtkFlowBox *box) {
    GtkWidget *b = (GtkWidget *)box;
    if (!b) return;
    for (int i = 0; i < b->n_children; i++)
        if (b->children[i]) b->children[i]->selected_flag = 0;
    if (b->okw) okgtk_request_redraw(b);
}
GtkFlowBoxChild *gtk_flow_box_get_child_at_index(GtkFlowBox *box, gint idx) {
    GtkWidget *b = (GtkWidget *)box;
    if (!b || idx < 0 || idx >= b->n_children) return NULL;
    return (GtkFlowBoxChild *)b->children[idx];
}
GtkFlowBoxChild *gtk_flow_box_get_child_at_pos(GtkFlowBox *box, gint x, gint y) {
    GtkWidget *b = (GtkWidget *)box;
    if (!b) return NULL;
    for (int i = 0; i < b->n_children; i++) {
        GtkWidget *c = b->children[i];
        if (!c || !c->visible) continue;
        if (x >= c->alloc_x && x < c->alloc_x + c->alloc_w &&
            y >= c->alloc_y && y < c->alloc_y + c->alloc_h) return (GtkFlowBoxChild *)c;
    }
    return NULL;
}
GList *gtk_flow_box_get_selected_children(GtkFlowBox *box) {
    GtkWidget *b = (GtkWidget *)box;
    GList *list = NULL;
    if (!b) return NULL;
    for (int i = 0; i < b->n_children; i++)
        if (b->children[i] && b->children[i]->selected_flag) list = g_list_append(list, b->children[i]);
    return list;
}
void gtk_flow_box_invalidate_filter(GtkFlowBox *box) { (void)box; }
void gtk_flow_box_invalidate_sort(GtkFlowBox *box) { (void)box; }

/* ActionBar */
GtkWidget *gtk_action_bar_new(void) { return gw_alloc(OKGTK_KIND_ACTION_BAR); }
static void actionbar_pack(GtkWidget *bar, GtkWidget *child, int at_end) {
    if (!bar || !child) return;
    okgtk_append_child(bar, child);
    child->header_end = at_end;
    child->parent = bar;
    GtkWidget *top = okgtk_window_of(bar);
    if (top && top->shown && top->uictx) okgtk_realize_tree(child, top->uictx);
    if (bar->okw) okgtk_request_redraw(bar);
}
void gtk_action_bar_pack_start(GtkActionBar *bar, GtkWidget *child) { actionbar_pack((GtkWidget *)bar, child, 0); }
void gtk_action_bar_pack_end(GtkActionBar *bar, GtkWidget *child) { actionbar_pack((GtkWidget *)bar, child, 1); }
void gtk_action_bar_set_center_widget(GtkActionBar *bar, GtkWidget *center_widget) {
    GtkWidget *b = (GtkWidget *)bar;
    if (!b) return;
    b->center_widget = center_widget;
    if (center_widget) {
        GtkWidget *top = okgtk_window_of(b);
        if (top && top->shown && top->uictx) okgtk_realize_tree(center_widget, top->uictx);
    }
    okgtk_request_redraw(b);
}
GtkWidget *gtk_action_bar_get_center_widget(GtkActionBar *bar) {
    GtkWidget *b = (GtkWidget *)bar; return b ? b->center_widget : NULL;
}

/* InfoBar */
static void info_add_button_internal(GtkWidget *bar, const char *label, int response) {
    if (!bar || !bar->action_area) return;
    GtkWidget *btn = gtk_button_new_with_label(label ? label : "");
    g_object_set_data((GObject *)btn, "ok-response-id", (gpointer)(intptr_t)response);
    okgtk_append_child(bar->action_area, btn);
    btn->parent = bar->action_area;
    btn->okw = NULL;
    /* realize via action box pack helper after it gets okw callback */
    GtkWidget *top = okgtk_window_of(bar);
    if (top && top->shown && top->uictx) okgtk_realize_tree(btn, top->uictx);
    if (btn->okw) btn->okw->on_click = on_info_button_clicked_cb;
    okgtk_request_redraw(bar);
}
GtkWidget *gtk_info_bar_new(void) {
    GtkWidget *w = gw_alloc(OKGTK_KIND_INFO_BAR);
    w->dialog_content = gtk_box_new(GTK_ORIENTATION_VERTICAL, 4);
    w->action_area = gtk_box_new(GTK_ORIENTATION_HORIZONTAL, 6);
    okgtk_append_child(w, w->dialog_content);
    okgtk_append_child(w, w->action_area);
    w->dialog_content->parent = w;
    w->action_area->parent = w;
    w->row_header = gtk_button_new_with_label("×");
    GtkWidget *close = w->row_header;
    g_object_set_data((GObject *)close, "ok-info-close", (gpointer)1);
    gtk_widget_set_size_request(close, 28, 28);
    okgtk_append_child(w->action_area, close);
    close->parent = w->action_area;
    close->visible = 0;
    return w;
}
GtkWidget *gtk_info_bar_new_with_buttons(const gchar *first_button_text, ...) {
    GtkWidget *bar = gtk_info_bar_new();
    va_list ap;
    va_start(ap, first_button_text);
    const char *text = first_button_text;
    while (text) {
        int response = va_arg(ap, int);
        gtk_info_bar_add_button((GtkInfoBar *)bar, text, response);
        text = va_arg(ap, const char *);
    }
    va_end(ap);
    return bar;
}
GtkWidget *gtk_info_bar_get_content_area(GtkInfoBar *info_bar) {
    GtkWidget *w = (GtkWidget *)info_bar; return w ? w->dialog_content : NULL;
}
GtkWidget *gtk_info_bar_get_action_area(GtkInfoBar *info_bar) {
    GtkWidget *w = (GtkWidget *)info_bar; return w ? w->action_area : NULL;
}
void gtk_info_bar_add_button(GtkInfoBar *info_bar, const gchar *button_text, gint response_id) {
    GtkWidget *bar = (GtkWidget *)info_bar;
    if (!bar) return;
    info_add_button_internal(bar, button_text, response_id);
}
void gtk_info_bar_add_action_widget(GtkInfoBar *info_bar, GtkWidget *child, gint response_id) {
    GtkWidget *bar = (GtkWidget *)info_bar;
    if (!bar || !child) return;
    g_object_set_data((GObject *)child, "ok-response-id", (gpointer)(intptr_t)response_id);
    okgtk_append_child(bar->action_area, child);
    child->parent = bar->action_area;
    GtkWidget *top = okgtk_window_of(bar);
    if (top && top->shown && top->uictx) okgtk_realize_tree(child, top->uictx);
    if (child->okw) child->okw->on_click = on_info_button_clicked_cb;
    okgtk_request_redraw(bar);
}
void gtk_info_bar_set_response_sensitive(GtkInfoBar *info_bar, gint response_id, gboolean setting) {
    GtkWidget *bar = (GtkWidget *)info_bar;
    if (!bar || !bar->action_area) return;
    for (int i = 0; i < bar->action_area->n_children; i++) {
        GtkWidget *c = bar->action_area->children[i];
        if (c && (int)(intptr_t)g_object_get_data((GObject *)c, "ok-response-id") == response_id)
            gtk_widget_set_sensitive(c, setting);
    }
}
void gtk_info_bar_set_default_response(GtkInfoBar *info_bar, gint response_id) {
    GtkWidget *bar = (GtkWidget *)info_bar; if (bar) bar->dialog_default_response = response_id;
}
void gtk_info_bar_response(GtkInfoBar *info_bar, gint response_id) {
    GtkWidget *bar = (GtkWidget *)info_bar;
    if (bar) okgtk_emit_response(bar, response_id);
}
void gtk_info_bar_set_message_type(GtkInfoBar *info_bar, GtkMessageType message_type) {
    GtkWidget *bar = (GtkWidget *)info_bar;
    if (!bar) return;
    bar->info_message_type = message_type;
    okgtk_request_redraw(bar);
}
GtkMessageType gtk_info_bar_get_message_type(GtkInfoBar *info_bar) {
    GtkWidget *bar = (GtkWidget *)info_bar; return bar ? (GtkMessageType)bar->info_message_type : GTK_MESSAGE_INFO;
}
void gtk_info_bar_set_show_close_button(GtkInfoBar *info_bar, gboolean setting) {
    GtkWidget *bar = (GtkWidget *)info_bar;
    if (!bar || !bar->row_header) return;
    bar->info_show_close = setting ? 1 : 0;
    GtkWidget *btn = bar->row_header;
    GtkWidget *top = okgtk_window_of(bar);
    if (top && top->shown && top->uictx && !btn->okw) okgtk_realize_tree(btn, top->uictx);
    if (btn->okw) btn->okw->on_click = on_info_close_clicked_cb;
    btn->visible = setting ? 1 : 0;
    if (btn->okw) btn->okw->visible = btn->visible ? 1 : 0;
    if (top && top->shown) okgtk_layout_and_sync(top);
    okgtk_request_redraw(bar);
}
gboolean gtk_info_bar_get_show_close_button(GtkInfoBar *info_bar) {
    GtkWidget *bar = (GtkWidget *)info_bar; return bar && bar->info_show_close ? TRUE : FALSE;
}
void gtk_info_bar_set_revealed(GtkInfoBar *info_bar, gboolean revealed) {
    GtkWidget *bar = (GtkWidget *)info_bar;
    if (!bar) return;
    bar->info_revealed = revealed ? 1 : 0;
    gtk_widget_set_visible(bar, revealed);
    okgtk_emit_notify((GObject *)bar, "revealed");
}
gboolean gtk_info_bar_get_revealed(GtkInfoBar *info_bar) {
    GtkWidget *bar = (GtkWidget *)info_bar; return bar && bar->info_revealed ? TRUE : FALSE;
}

/* SearchBar / SearchEntry */
GtkWidget *gtk_search_entry_new(void) {
    GtkWidget *w = gw_alloc(OKGTK_KIND_SEARCH_ENTRY);
    set_string(&w->subtitle, "搜索");
    return w;
}
void gtk_search_entry_set_placeholder_text(GtkSearchEntry *entry, const gchar *text) {
    GtkWidget *w = (GtkWidget *)entry;
    if (!w) return;
    set_string(&w->subtitle, text ? text : "");
    if (w->okw) ok_ui_set_text(w->okw, w->text ? w->text : "");
    okgtk_request_redraw(w);
}
GtkWidget *gtk_search_bar_new(void) {
    GtkWidget *w = gw_alloc(OKGTK_KIND_SEARCH_BAR);
    GtkWidget *entry = gtk_search_entry_new();
    w->search_entry = entry;
    w->child = entry;
    entry->parent = w;
    w->search_mode = 1;
    return w;
}
void gtk_search_bar_connect_entry(GtkSearchBar *bar, GtkEntry *entry) {
    GtkWidget *w = (GtkWidget *)bar;
    GtkWidget *e = (GtkWidget *)entry;
    if (!w || !e) return;
    if (w->child == e) { w->search_entry = e; return; }
    if (w->search_entry && w->search_entry != e) {
        GtkWidget *old = w->search_entry;
        if (old->parent == w) old->parent = NULL;
        if (old->okw) old->okw->visible = 0;
    }
    w->search_entry = e;
    w->child = e;
    e->parent = w;
    e->visible = w->search_mode ? 1 : 0;
    GtkWidget *top = okgtk_window_of(w);
    if (top && top->shown && top->uictx) okgtk_realize_tree(e, top->uictx);
    if (top && top->shown) okgtk_layout_and_sync(top);
    okgtk_request_redraw(w);
}
GtkEntry *gtk_search_bar_get_entry(GtkSearchBar *bar) {
    GtkWidget *w = (GtkWidget *)bar;
    return w ? (GtkEntry *)w->search_entry : NULL;
}
void gtk_search_bar_set_search_mode(GtkSearchBar *bar, gboolean search_mode) {
    GtkWidget *w = (GtkWidget *)bar;
    if (!w) return;
    w->search_mode = search_mode ? 1 : 0;
    if (w->child) {
        w->child->visible = w->search_mode ? 1 : 0;
        if (w->child->okw) w->child->okw->visible = w->child->visible;
    }
    GtkWidget *top = okgtk_window_of(w);
    if (top && top->shown) okgtk_layout_and_sync(top);
    okgtk_request_redraw(w);
    okgtk_emit_notify((GObject *)w, "search-mode");
}
gboolean gtk_search_bar_get_search_mode(GtkSearchBar *bar) {
    GtkWidget *w = (GtkWidget *)bar; return w && w->search_mode ? TRUE : FALSE;
}
void gtk_search_bar_set_show_close_button(GtkSearchBar *bar, gboolean visible) {
    GtkWidget *w = (GtkWidget *)bar; if (w) w->search_show_close = visible ? 1 : 0;
}
gboolean gtk_search_bar_get_show_close_button(GtkSearchBar *bar) {
    GtkWidget *w = (GtkWidget *)bar; return w && w->search_show_close ? TRUE : FALSE;
}
gboolean gtk_search_bar_handle_event(GtkSearchBar *bar, GdkEvent *event) {
    (void)bar; (void)event;
    return FALSE;
}

/* Spinner */
GtkWidget *gtk_spinner_new(void) { return gw_alloc(OKGTK_KIND_SPINNER); }
void gtk_spinner_start(GtkSpinner *spinner) {
    GtkWidget *w = (GtkWidget *)spinner;
    if (!w) return;
    w->spinner_spinning = 1;
    if (!w->spinner_timer) w->spinner_timer = g_timeout_add(90, spinner_tick, w);
    okgtk_request_redraw(w);
}
void gtk_spinner_stop(GtkSpinner *spinner) {
    GtkWidget *w = (GtkWidget *)spinner;
    if (!w) return;
    w->spinner_spinning = 0;
    if (w->spinner_timer) { g_source_remove(w->spinner_timer); w->spinner_timer = 0; }
    okgtk_request_redraw(w);
}
gboolean gtk_spinner_get_spinning(GtkSpinner *spinner) {
    GtkWidget *w = (GtkWidget *)spinner; return w && w->spinner_spinning ? TRUE : FALSE;
}
void gtk_spinner_set_spinning(GtkSpinner *spinner, gboolean spinning) {
    if (spinning) gtk_spinner_start(spinner); else gtk_spinner_stop(spinner);
}

/* LevelBar */
GtkWidget *gtk_level_bar_new(void) { return gw_alloc(OKGTK_KIND_LEVEL_BAR); }
GtkWidget *gtk_level_bar_new_for_interval(gdouble min_value, gdouble max_value) {
    GtkWidget *w = gtk_level_bar_new();
    w->level_min = min_value;
    w->level_max = max_value;
    return w;
}
void gtk_level_bar_set_value(GtkLevelBar *bar, gdouble value) {
    GtkWidget *w = (GtkWidget *)bar;
    if (!w) return;
    w->level_value = value;
    okgtk_request_redraw(w);
}
gdouble gtk_level_bar_get_value(GtkLevelBar *bar) {
    GtkWidget *w = (GtkWidget *)bar; return w ? w->level_value : 0.0;
}
void gtk_level_bar_set_min_value(GtkLevelBar *bar, gdouble value) {
    GtkWidget *w = (GtkWidget *)bar; if (w) { w->level_min = value; okgtk_request_redraw(w); }
}
gdouble gtk_level_bar_get_min_value(GtkLevelBar *bar) {
    GtkWidget *w = (GtkWidget *)bar; return w ? w->level_min : 0.0;
}
void gtk_level_bar_set_max_value(GtkLevelBar *bar, gdouble value) {
    GtkWidget *w = (GtkWidget *)bar; if (w) { w->level_max = value; okgtk_request_redraw(w); }
}
gdouble gtk_level_bar_get_max_value(GtkLevelBar *bar) {
    GtkWidget *w = (GtkWidget *)bar; return w ? w->level_max : 1.0;
}
void gtk_level_bar_set_mode(GtkLevelBar *bar, GtkLevelBarMode mode) {
    GtkWidget *w = (GtkWidget *)bar; if (w) { w->level_mode = mode; okgtk_request_redraw(w); }
}
GtkLevelBarMode gtk_level_bar_get_mode(GtkLevelBar *bar) {
    GtkWidget *w = (GtkWidget *)bar; return w ? w->level_mode : GTK_LEVEL_BAR_MODE_CONTINUOUS;
}
void gtk_level_bar_add_offset_value(GtkLevelBar *bar, const gchar *name, gdouble value) {
    GtkWidget *w = (GtkWidget *)bar;
    if (!w || !name) return;
    for (int i = 0; i < w->n_level_offsets; i++) {
        if (strcmp(w->level_offset_names[i], name) == 0) { w->level_offset_values[i] = value; okgtk_request_redraw(w); return; }
    }
    if (w->n_level_offsets < 8) {
        int i = w->n_level_offsets++;
        w->level_offset_names[i] = g_strdup(name);
        w->level_offset_values[i] = value;
        okgtk_request_redraw(w);
    }
}
void gtk_level_bar_remove_offset_value(GtkLevelBar *bar, const gchar *name) {
    GtkWidget *w = (GtkWidget *)bar;
    if (!w || !name) return;
    for (int i = 0; i < w->n_level_offsets; i++) {
        if (strcmp(w->level_offset_names[i], name) == 0) {
            g_free(w->level_offset_names[i]);
            for (int j = i; j < w->n_level_offsets - 1; j++) {
                w->level_offset_names[j] = w->level_offset_names[j + 1];
                w->level_offset_values[j] = w->level_offset_values[j + 1];
            }
            w->n_level_offsets--;
            okgtk_request_redraw(w);
            return;
        }
    }
}
gboolean gtk_level_bar_get_offset_value(GtkLevelBar *bar, const gchar *name, gdouble *value) {
    GtkWidget *w = (GtkWidget *)bar;
    if (!w || !name) return FALSE;
    for (int i = 0; i < w->n_level_offsets; i++) {
        if (strcmp(w->level_offset_names[i], name) == 0) {
            if (value) *value = w->level_offset_values[i];
            return TRUE;
        }
    }
    return FALSE;
}

/* Statusbar */
GtkWidget *gtk_statusbar_new(void) {
    GtkWidget *w = gw_alloc(OKGTK_KIND_STATUSBAR);
    w->child = gtk_box_new(GTK_ORIENTATION_HORIZONTAL, 4);
    w->child->parent = w;
    w->child->visible = 0;
    return w;
}
guint gtk_statusbar_get_context_id(GtkStatusbar *statusbar, const gchar *context_description) {
    GtkWidget *w = (GtkWidget *)statusbar;
    if (!w) return 0;
    const char *desc = context_description ? context_description : "";
    for (int i = 0; i < w->n_status_contexts; i++)
        if (strcmp(w->status_contexts[i], desc) == 0) return (guint)(i + 1);
    if (w->n_status_contexts < 8) {
        int i = w->n_status_contexts++;
        w->status_contexts[i] = g_strdup(desc);
        return (guint)(i + 1);
    }
    return 1;
}
static void statusbar_refresh_text(GtkWidget *w) {
    if (!w) return;
    if (w->n_status_messages > 0) set_string(&w->text, w->status_messages[w->n_status_messages - 1]);
    else set_string(&w->text, "");
    okgtk_request_redraw(w);
}
guint gtk_statusbar_push(GtkStatusbar *statusbar, guint context_id, const gchar *text) {
    GtkWidget *w = (GtkWidget *)statusbar;
    if (!w || w->n_status_messages >= 32) return 0;
    int i = w->n_status_messages++;
    w->status_msg_context[i] = (int)context_id;
    w->status_msg_id[i] = w->next_status_id++;
    w->status_messages[i] = g_strdup(text ? text : "");
    statusbar_refresh_text(w);
    return w->status_msg_id[i];
}
static void statusbar_remove_index(GtkWidget *w, int idx) {
    g_free(w->status_messages[idx]);
    for (int j = idx; j < w->n_status_messages - 1; j++) {
        w->status_messages[j] = w->status_messages[j + 1];
        w->status_msg_context[j] = w->status_msg_context[j + 1];
        w->status_msg_id[j] = w->status_msg_id[j + 1];
    }
    w->n_status_messages--;
}
void gtk_statusbar_pop(GtkStatusbar *statusbar, guint context_id) {
    GtkWidget *w = (GtkWidget *)statusbar;
    if (!w) return;
    for (int i = w->n_status_messages - 1; i >= 0; i--) {
        if ((guint)w->status_msg_context[i] == context_id) {
            statusbar_remove_index(w, i);
            break;
        }
    }
    statusbar_refresh_text(w);
}
void gtk_statusbar_remove(GtkStatusbar *statusbar, guint context_id, guint message_id) {
    GtkWidget *w = (GtkWidget *)statusbar;
    if (!w) return;
    for (int i = 0; i < w->n_status_messages; i++) {
        if ((guint)w->status_msg_context[i] == context_id && w->status_msg_id[i] == message_id) {
            statusbar_remove_index(w, i);
            break;
        }
    }
    statusbar_refresh_text(w);
}
void gtk_statusbar_remove_all(GtkStatusbar *statusbar, guint context_id) {
    GtkWidget *w = (GtkWidget *)statusbar;
    if (!w) return;
    for (int i = w->n_status_messages - 1; i >= 0; i--)
        if ((guint)w->status_msg_context[i] == context_id) statusbar_remove_index(w, i);
    statusbar_refresh_text(w);
}
GtkWidget *gtk_statusbar_get_message_area(GtkStatusbar *statusbar) {
    GtkWidget *w = (GtkWidget *)statusbar;
    return w ? w->child : NULL;
}


/* Round-2 widgets API: menus, menu bar, menu button, toolbar */
GtkWidget *gtk_menu_bar_new(void) { return gw_alloc(OKGTK_KIND_MENU_BAR); }
GtkWidget *gtk_menu_bar_new_from_model(gpointer model) { (void)model; return gtk_menu_bar_new(); }
void gtk_menu_bar_set_pack_direction(GtkMenuBar *menubar, gint direction) { if (menubar) ((GtkWidget *)menubar)->menu_bar_dir = direction; }
void gtk_menu_bar_set_child_pack_direction(GtkMenuBar *menubar, gint direction) { (void)menubar; (void)direction; }
GtkWidget *gtk_menu_new(void) { return gw_alloc(OKGTK_KIND_MENU); }
GtkWidget *gtk_menu_new_from_model(gpointer model) { (void)model; return gtk_menu_new(); }
GtkWidget *gtk_menu_shell_get_parent_shell(GtkMenuShell *menu_shell) {
    GtkWidget *w = (GtkWidget *)menu_shell;
    return (w && w->parent && w->parent->kind == OKGTK_KIND_MENU_ITEM) ? w->parent : NULL;
}
void gtk_menu_shell_append(GtkMenuShell *menu_shell, GtkWidget *child) {
    okgtk_append_child((GtkWidget *)menu_shell, child);
}
void gtk_menu_shell_prepend(GtkMenuShell *menu_shell, GtkWidget *child) {
    insert_child_at((GtkWidget *)menu_shell, child, 0);
}
void gtk_menu_shell_insert(GtkMenuShell *menu_shell, GtkWidget *child, gint position) {
    insert_child_at((GtkWidget *)menu_shell, child, position);
}
void gtk_menu_shell_remove(GtkMenuShell *menu_shell, GtkWidget *child) {
    okgtk_remove_child((GtkWidget *)menu_shell, child);
}
void gtk_menu_shell_set_take_focus(GtkMenuShell *menu_shell, gboolean take_focus) { GtkWidget *w = (GtkWidget *)menu_shell; if (w) w->r53_take_focus = take_focus ? 1 : 0; }
void gtk_menu_shell_select_first(GtkMenuShell *menu_shell, gboolean search_sensitive) { (void)menu_shell; (void)search_sensitive; }
void gtk_menu_shell_select_item(GtkMenuShell *menu_shell, GtkWidget *menu_item) { (void)menu_shell; (void)menu_item; }
GtkWidget *gtk_menu_shell_get_selected_item(GtkMenuShell *menu_shell) { (void)menu_shell; return NULL; }
void gtk_menu_shell_cancel(GtkMenuShell *menu_shell) { (void)menu_shell; close_all_menu_popups(); }
void gtk_menu_shell_deactivate(GtkMenuShell *menu_shell) { (void)menu_shell; close_all_menu_popups(); }
void gtk_menu_shell_activate_item(GtkMenuShell *menu_shell, GtkWidget *menu_item, gboolean force_deactivate) {
    (void)menu_shell;
    if (menu_item) menu_item_emit_activate(menu_item);
    if (force_deactivate) close_all_menu_popups();
}
void gtk_menu_set_active(GtkMenu *menu, guint index) {
    GtkWidget *w = (GtkWidget *)menu;
    if (!w || (int)index < 0 || (int)index >= w->n_children) return;
    GtkWidget *it = w->children[index];
    if (!it) return;
    if (it->kind == OKGTK_KIND_RADIO_MENU_ITEM || it->draw_as_radio) {
        gtk_radio_menu_item_set_active((GtkRadioMenuItem *)it, TRUE);
    } else if (it->kind == OKGTK_KIND_CHECK_MENU_ITEM) {
        gtk_check_menu_item_set_active((GtkCheckMenuItem *)it, TRUE);
    }
}
void gtk_menu_set_accel_group(GtkMenu *menu, GtkAccelGroup *accel_group) { (void)menu; (void)accel_group; }
void gtk_menu_reorder_child(GtkMenu *menu, GtkWidget *child, gint position) {
    GtkWidget *w = (GtkWidget *)menu;
    if (!w || !child) return;
    okgtk_remove_child(w, child);
    insert_child_at(w, child, position);
}
static void menu_popup_below(GtkWidget *menu, GtkWidget *anchor) {
    int rx = 80, ry = 80;
    GtkWidget *top = anchor ? okgtk_window_of(anchor) : NULL;
    if (top && top->okwin) ok_window_get_root_xy(top->okwin, &rx, &ry);
    if (anchor) { rx += anchor->alloc_x; ry += anchor->alloc_y + anchor->alloc_h; }
    menu_popup_run(menu, rx, ry);
}
void gtk_menu_popup(GtkMenu *menu, GtkWidget *parent_menu_shell, GtkWidget *parent_menu_item,
                    GdkEventButton *trigger_event, GtkWidget *attach_widget, gpointer position_func, gpointer data) {
    (void)parent_menu_shell; (void)trigger_event; (void)position_func; (void)data;
    GtkWidget *anchor = attach_widget ? attach_widget : parent_menu_item;
    menu_popup_below((GtkWidget *)menu, anchor);
}
void gtk_menu_popup_at_widget(GtkMenu *menu, GtkWidget *widget, gint gdk_gravity, gint gdk_anchor_hints, gpointer trigger_event) {
    (void)gdk_gravity; (void)gdk_anchor_hints; (void)trigger_event;
    menu_popup_below((GtkWidget *)menu, widget);
}
void gtk_menu_popup_at_pointer(GtkMenu *menu, gpointer trigger_event) {
    (void)trigger_event;
    menu_popup_below((GtkWidget *)menu, NULL);
}
void gtk_menu_popdown(GtkMenu *menu) { (void)menu; close_all_menu_popups(); }
GtkWidget *gtk_menu_get_attach_widget(GtkMenu *menu) { return menu ? ((GtkWidget *)menu)->menu_attach_widget : NULL; }

GtkWidget *gtk_menu_item_new(void) { return menu_item_alloc(OKGTK_KIND_MENU_ITEM, ""); }
GtkWidget *gtk_menu_item_new_with_label(const gchar *label) { return menu_item_alloc(OKGTK_KIND_MENU_ITEM, label); }
GtkWidget *gtk_menu_item_new_with_mnemonic(const gchar *label) { return menu_item_alloc(OKGTK_KIND_MENU_ITEM, label); }
void gtk_menu_item_set_label(GtkMenuItem *menu_item, const gchar *label) {
    GtkWidget *w = (GtkWidget *)menu_item;
    if (!w) return;
    set_string(&w->text, label ? label : "");
    okgtk_request_redraw(w);
}
const gchar *gtk_menu_item_get_label(GtkMenuItem *menu_item) {
    GtkWidget *w = (GtkWidget *)menu_item;
    return w && w->text ? w->text : "";
}
void gtk_menu_item_set_use_underline(GtkMenuItem *menu_item, gboolean setting) { if (menu_item) ((GtkWidget *)menu_item)->menu_use_underline = setting ? 1 : 0; }
void gtk_menu_item_set_submenu(GtkMenuItem *menu_item, GtkWidget *submenu) {
    GtkWidget *w = (GtkWidget *)menu_item;
    if (!w) return;
    w->submenu = submenu;
    if (w->parent) okgtk_measure(w->parent);
    okgtk_request_redraw(w);
}
GtkWidget *gtk_menu_item_get_submenu(GtkMenuItem *menu_item) {
    GtkWidget *w = (GtkWidget *)menu_item;
    return w ? w->submenu : NULL;
}
void gtk_menu_item_set_right_justified(GtkMenuItem *menu_item, gboolean right_justified) { if (menu_item) ((GtkWidget *)menu_item)->menu_right_just = right_justified ? 1 : 0; }
void gtk_menu_item_set_accel_label(GtkMenuItem *menu_item, GtkWidget *accel_label) { (void)menu_item; (void)accel_label; }
void gtk_menu_item_set_reserve_indicator(GtkMenuItem *menu_item, gboolean reserve) { (void)menu_item; (void)reserve; }
void gtk_menu_item_activate(GtkMenuItem *menu_item) { menu_item_emit_activate((GtkWidget *)menu_item); }
void gtk_menu_item_select(GtkMenuItem *menu_item) { (void)menu_item; }
void gtk_menu_item_deselect(GtkMenuItem *menu_item) { (void)menu_item; }

GtkWidget *gtk_check_menu_item_new(void) { return menu_item_alloc(OKGTK_KIND_CHECK_MENU_ITEM, ""); }
GtkWidget *gtk_check_menu_item_new_with_label(const gchar *label) { return menu_item_alloc(OKGTK_KIND_CHECK_MENU_ITEM, label); }
GtkWidget *gtk_check_menu_item_new_with_mnemonic(const gchar *label) { return menu_item_alloc(OKGTK_KIND_CHECK_MENU_ITEM, label); }
void gtk_check_menu_item_set_active(GtkCheckMenuItem *check_menu_item, gboolean is_active) {
    GtkWidget *w = (GtkWidget *)check_menu_item;
    if (!w) return;
    int v = is_active ? 1 : 0;
    if (w->active_flag == v) return;
    w->active_flag = v;
    okgtk_request_redraw(w);
    okgtk_emit_void((GObject *)w, "toggled");
}
gboolean gtk_check_menu_item_get_active(GtkCheckMenuItem *check_menu_item) {
    GtkWidget *w = (GtkWidget *)check_menu_item;
    return w && w->active_flag ? TRUE : FALSE;
}
void gtk_check_menu_item_toggled(GtkCheckMenuItem *check_menu_item) {
    okgtk_emit_void((GObject *)check_menu_item, "toggled");
}
void gtk_check_menu_item_set_draw_as_radio(GtkCheckMenuItem *check_menu_item, gboolean draw_as_radio) {
    GtkWidget *w = (GtkWidget *)check_menu_item;
    if (w) { w->draw_as_radio = draw_as_radio ? 1 : 0; okgtk_request_redraw(w); }
}
gboolean gtk_check_menu_item_get_draw_as_radio(GtkCheckMenuItem *check_menu_item) {
    GtkWidget *w = (GtkWidget *)check_menu_item;
    return w && w->draw_as_radio ? TRUE : FALSE;
}
void gtk_check_menu_item_set_show_toggle(GtkCheckMenuItem *menu_item, gboolean always) { (void)menu_item; (void)always; }
void gtk_check_menu_item_set_inconsistent(GtkCheckMenuItem *check_menu_item, gboolean setting) { (void)check_menu_item; (void)setting; }

static GtkWidget *radio_menu_alloc(GSList *group, const gchar *label, GtkWidget *member) {
    GtkWidget *w = menu_item_alloc(OKGTK_KIND_RADIO_MENU_ITEM, label);
    w->draw_as_radio = 1;
    int grp = radio_group_from(group, member);
    w->radio_group = grp;
    GSList *list = g_radio_groups[grp & 63];
    for (GSList *l = list; l; l = l->next) if (l->data == w) return w;
    g_radio_groups[grp & 63] = g_slist_append(list, w);
    return w;
}
GtkWidget *gtk_radio_menu_item_new(GSList *group) { return radio_menu_alloc(group, "", NULL); }
GtkWidget *gtk_radio_menu_item_new_with_label(GSList *group, const gchar *label) { return radio_menu_alloc(group, label, NULL); }
GtkWidget *gtk_radio_menu_item_new_with_mnemonic(GSList *group, const gchar *label) { return radio_menu_alloc(group, label, NULL); }
GtkWidget *gtk_radio_menu_item_new_from_widget(GtkRadioMenuItem *group) {
    return radio_menu_alloc(NULL, "", (GtkWidget *)group);
}
GtkWidget *gtk_radio_menu_item_new_with_label_from_widget(GtkRadioMenuItem *group, const gchar *label) {
    return radio_menu_alloc(NULL, label, (GtkWidget *)group);
}
GtkWidget *gtk_radio_menu_item_new_with_mnemonic_from_widget(GtkRadioMenuItem *group, const gchar *label) {
    return radio_menu_alloc(NULL, label, (GtkWidget *)group);
}
GSList *gtk_radio_menu_item_get_group(GtkRadioMenuItem *radio_menu_item) {
    GtkWidget *w = (GtkWidget *)radio_menu_item;
    if (!w) return NULL;
    return g_radio_groups[w->radio_group & 63];
}
void gtk_radio_menu_item_set_group(GtkRadioMenuItem *radio_menu_item, GSList *group) {
    GtkWidget *w = (GtkWidget *)radio_menu_item;
    if (!w) return;
    GSList *old = g_radio_groups[w->radio_group & 63];
    g_radio_groups[w->radio_group & 63] = g_slist_remove(old, w);
    int grp = radio_group_from(group, NULL);
    w->radio_group = grp;
    g_radio_groups[grp & 63] = g_slist_append(g_radio_groups[grp & 63], w);
}
void gtk_radio_menu_item_set_active(GtkRadioMenuItem *radio_menu_item, gboolean is_active) {
    GtkWidget *w = (GtkWidget *)radio_menu_item;
    if (!w || !is_active || w->active_flag) return;
    w->active_flag = 1;
    GSList *list = g_radio_groups[w->radio_group & 63];
    for (GSList *l = list; l; l = l->next) {
        GtkWidget *peer = l->data;
        if (peer && peer != w && peer->active_flag) {
            peer->active_flag = 0;
            okgtk_request_redraw(peer);
            okgtk_emit_void((GObject *)peer, "toggled");
        }
    }
    okgtk_request_redraw(w);
    okgtk_emit_void((GObject *)w, "toggled");
}
gboolean gtk_radio_menu_item_get_active(GtkRadioMenuItem *radio_menu_item) {
    GtkWidget *w = (GtkWidget *)radio_menu_item;
    return w && w->active_flag ? TRUE : FALSE;
}

GtkWidget *gtk_separator_menu_item_new(void) {
    GtkWidget *w = menu_item_alloc(OKGTK_KIND_SEPARATOR_MENU_ITEM, "");
    w->is_separator_item = 1;
    return w;
}
GtkWidget *gtk_image_menu_item_new(void) { return menu_item_alloc(OKGTK_KIND_MENU_ITEM, ""); }
GtkWidget *gtk_image_menu_item_new_with_label(const gchar *label) { return menu_item_alloc(OKGTK_KIND_MENU_ITEM, label); }
GtkWidget *gtk_image_menu_item_new_with_mnemonic(const gchar *label) { return menu_item_alloc(OKGTK_KIND_MENU_ITEM, label); }
GtkWidget *gtk_image_menu_item_new_from_stock(const gchar *stock_id, GtkAccelGroup *accel_group) {
    (void)accel_group;
    return menu_item_alloc(OKGTK_KIND_MENU_ITEM, stock_id ? stock_id : "");
}
void gtk_image_menu_item_set_always_show_image(GtkImageMenuItem *image_menu_item, gboolean always_show) {
    (void)image_menu_item; (void)always_show;
}

GtkWidget *gtk_menu_button_new(void) {
    GtkWidget *w = gw_alloc(OKGTK_KIND_MENU_BUTTON);
    w->text = g_strdup("");
    return w;
}
void gtk_menu_button_set_popup(GtkMenuButton *menu_button, GtkWidget *menu) {
    GtkWidget *w = (GtkWidget *)menu_button;
    if (w) w->menu_popup = menu;
}
GtkWidget *gtk_menu_button_get_popup(GtkMenuButton *menu_button) {
    GtkWidget *w = (GtkWidget *)menu_button;
    return w ? w->menu_popup : NULL;
}
void gtk_menu_button_set_menu_model(GtkMenuButton *menu_button, gpointer menu_model) { (void)menu_button; (void)menu_model; }
void gtk_menu_button_set_label(GtkMenuButton *menu_button, const gchar *label) {
    GtkWidget *w = (GtkWidget *)menu_button;
    if (!w) return;
    set_string(&w->text, label ? label : "");
    okgtk_request_redraw(w);
}
const gchar *gtk_menu_button_get_label(GtkMenuButton *menu_button) {
    GtkWidget *w = (GtkWidget *)menu_button;
    return w && w->text ? w->text : "";
}
void gtk_menu_button_set_use_popover(GtkMenuButton *menu_button, gboolean use_popover) { if (menu_button) ((GtkWidget *)menu_button)->menu_use_popover = use_popover ? 1 : 0; }
void gtk_menu_button_set_direction(GtkMenuButton *menu_button, gint direction) { (void)menu_button; (void)direction; }
void gtk_menu_button_set_arrow_type(GtkMenuButton *menu_button, gint arrow_type) { (void)menu_button; (void)arrow_type; }
void gtk_menu_button_popup(GtkMenuButton *menu_button) {
    GtkWidget *w = (GtkWidget *)menu_button;
    if (w && w->menu_popup && w->menu_popup->kind == OKGTK_KIND_MENU)
        menu_popup_below(w->menu_popup, w);
}
void gtk_menu_button_popdown(GtkMenuButton *menu_button) { (void)menu_button; close_all_menu_popups(); }

GtkWidget *gtk_toolbar_new(void) {
    GtkWidget *w = gw_alloc(OKGTK_KIND_TOOLBAR);
    w->tool_style = GTK_TOOLBAR_ICONS;
    w->toolbar_show_arrow = 1;
    return w;
}
void gtk_toolbar_insert(GtkToolbar *toolbar, GtkToolItem *item, gint pos) {
    GtkWidget *w = (GtkWidget *)toolbar;
    if (!w || !item) return;
    if (pos < 0) pos = w->n_children;
    insert_child_at(w, (GtkWidget *)item, pos);
    okgtk_request_redraw(w);
}
GtkToolItem *gtk_toolbar_get_nth_item(GtkToolbar *toolbar, gint n) {
    GtkWidget *w = (GtkWidget *)toolbar;
    if (!w || n < 0 || n >= w->n_children) return NULL;
    return (GtkToolItem *)w->children[n];
}
gint gtk_toolbar_get_n_items(GtkToolbar *toolbar) {
    GtkWidget *w = (GtkWidget *)toolbar;
    return w ? w->n_children : 0;
}
void gtk_toolbar_set_style(GtkToolbar *toolbar, GtkToolbarStyle style) {
    GtkWidget *w = (GtkWidget *)toolbar;
    if (w) { w->tool_style = style; okgtk_request_redraw(w); }
}
GtkToolbarStyle gtk_toolbar_get_style(GtkToolbar *toolbar) {
    GtkWidget *w = (GtkWidget *)toolbar;
    return w ? (GtkToolbarStyle)w->tool_style : GTK_TOOLBAR_ICONS;
}
void gtk_toolbar_set_show_arrow(GtkToolbar *toolbar, gboolean show_arrow) {
    GtkWidget *w = (GtkWidget *)toolbar;
    if (w) w->toolbar_show_arrow = show_arrow ? 1 : 0;
}
gboolean gtk_toolbar_get_show_arrow(GtkToolbar *toolbar) {
    GtkWidget *w = (GtkWidget *)toolbar;
    return w && w->toolbar_show_arrow ? TRUE : FALSE;
}
void gtk_toolbar_set_icon_size(GtkToolbar *toolbar, gint icon_size) { GtkWidget *w = (GtkWidget *)toolbar; if (w) w->tool_icon_size = icon_size; }
void gtk_toolbar_set_orientation(GtkToolbar *toolbar, GtkOrientation orientation) {
    GtkWidget *w = (GtkWidget *)toolbar;
    if (w) w->orientation = orientation;
}
void gtk_toolbar_unset_style(GtkToolbar *toolbar) { gtk_toolbar_set_style(toolbar, GTK_TOOLBAR_ICONS); }

GtkWidget *gtk_tool_item_new(void) { GtkWidget *w = gw_alloc(OKGTK_KIND_TOOL_ITEM); if (w) { w->tool_visible_h = 1; w->tool_visible_v = 1; } return w; }
void gtk_tool_item_set_expand(GtkToolItem *tool_item, gboolean expand) {
    GtkWidget *w = (GtkWidget *)tool_item;
    if (w) { w->hexpand = expand ? 1 : 0; okgtk_request_redraw(w); }
}
gboolean gtk_tool_item_get_expand(GtkToolItem *tool_item) {
    GtkWidget *w = (GtkWidget *)tool_item;
    return w && w->hexpand ? TRUE : FALSE;
}
void gtk_tool_item_set_homogeneous(GtkToolItem *tool_item, gboolean homogeneous) {
    GtkWidget *w = (GtkWidget *)tool_item;
    if (w) w->homogeneous = homogeneous ? 1 : 0;
}
gboolean gtk_tool_item_get_homogeneous(GtkToolItem *tool_item) {
    GtkWidget *w = (GtkWidget *)tool_item;
    return w && w->homogeneous ? TRUE : FALSE;
}
void gtk_tool_item_set_is_important(GtkToolItem *tool_item, gboolean is_important) {
    GtkWidget *w = (GtkWidget *)tool_item;
    if (w) w->tool_is_important = is_important ? 1 : 0;
}
gboolean gtk_tool_item_get_is_important(GtkToolItem *tool_item) {
    GtkWidget *w = (GtkWidget *)tool_item;
    return w && w->tool_is_important ? TRUE : FALSE;
}
void gtk_tool_item_set_tooltip_text(GtkToolItem *tool_item, const gchar *text) { (void)tool_item; (void)text; }
void gtk_tool_item_set_tooltip_markup(GtkToolItem *tool_item, const gchar *markup) { (void)tool_item; (void)markup; }
void gtk_tool_item_set_visible_horizontal(GtkToolItem *tool_item, gboolean visible_horizontal) { GtkWidget *w = (GtkWidget *)tool_item; if (w) w->tool_visible_h = visible_horizontal ? 1 : 0; }
void gtk_tool_item_set_visible_vertical(GtkToolItem *tool_item, gboolean visible_vertical) { GtkWidget *w = (GtkWidget *)tool_item; if (w) w->tool_visible_v = visible_vertical ? 1 : 0; }

GtkWidget *gtk_tool_button_new(GtkWidget *icon_widget, const gchar *label) {
    (void)icon_widget;
    GtkWidget *w = gw_alloc(OKGTK_KIND_TOOL_BUTTON);
    w->text = g_strdup(label ? label : "");
    return w;
}
GtkWidget *gtk_tool_button_new_from_stock(const gchar *stock_id) {
    return gtk_tool_button_new(NULL, stock_id ? stock_id : "");
}
void gtk_tool_button_set_label(GtkToolButton *button, const gchar *label) {
    GtkWidget *w = (GtkWidget *)button;
    if (!w) return;
    set_string(&w->text, label ? label : "");
    okgtk_request_redraw(w);
}
const gchar *gtk_tool_button_get_label(GtkToolButton *button) {
    GtkWidget *w = (GtkWidget *)button;
    return w && w->text ? w->text : "";
}
void gtk_tool_button_set_icon_name(GtkToolButton *button, const gchar *icon_name) {
    GtkWidget *w = (GtkWidget *)button;
    if (!w) return;
    set_string(&w->icon_name, icon_name);
    okgtk_request_redraw(w);
}
const gchar *gtk_tool_button_get_icon_name(GtkToolButton *button) {
    GtkWidget *w = (GtkWidget *)button;
    return w && w->icon_name ? w->icon_name : "";
}
void gtk_tool_button_set_icon_widget(GtkToolButton *button, GtkWidget *icon_widget) { (void)button; (void)icon_widget; }
void gtk_tool_button_set_use_underline(GtkToolButton *button, gboolean use_underline) {
    GtkWidget *w = (GtkWidget *)button;
    if (w) w->tool_use_underline = use_underline ? 1 : 0;
}
void gtk_tool_button_set_stock_id(GtkToolButton *button, const gchar *stock_id) { gtk_tool_button_set_icon_name(button, stock_id); }
const gchar *gtk_tool_button_get_stock_id(GtkToolButton *button) { return gtk_tool_button_get_icon_name(button); }
GtkWidget *gtk_toggle_tool_button_new(void) { return gw_alloc(OKGTK_KIND_TOGGLE_TOOL_BUTTON); }
GtkWidget *gtk_toggle_tool_button_new_from_stock(const gchar *stock_id) {
    GtkWidget *w = gtk_toggle_tool_button_new();
    w->text = g_strdup(stock_id ? stock_id : "");
    return w;
}
void gtk_toggle_tool_button_set_active(GtkToggleToolButton *button, gboolean is_active) {
    GtkWidget *w = (GtkWidget *)button;
    if (!w) return;
    int v = is_active ? 1 : 0;
    if (w->active_flag == v) return;
    w->active_flag = v;
    okgtk_request_redraw(w);
    okgtk_emit_void((GObject *)w, "toggled");
}
gboolean gtk_toggle_tool_button_get_active(GtkToggleToolButton *button) {
    GtkWidget *w = (GtkWidget *)button;
    return w && w->active_flag ? TRUE : FALSE;
}
GtkWidget *gtk_menu_tool_button_new(GtkWidget *icon_widget, const gchar *label) {
    (void)icon_widget;
    GtkWidget *w = gw_alloc(OKGTK_KIND_MENU_TOOL_BUTTON);
    w->text = g_strdup(label ? label : "");
    return w;
}
GtkWidget *gtk_menu_tool_button_new_from_stock(const gchar *stock_id) {
    return gtk_menu_tool_button_new(NULL, stock_id ? stock_id : "");
}
void gtk_menu_tool_button_set_menu(GtkMenuToolButton *button, GtkWidget *menu) {
    GtkWidget *w = (GtkWidget *)button;
    if (w) w->menu_popup = menu;
}
GtkWidget *gtk_menu_tool_button_get_menu(GtkMenuToolButton *button) {
    GtkWidget *w = (GtkWidget *)button;
    return w ? w->menu_popup : NULL;
}
void gtk_menu_tool_button_set_arrow_tooltip_text(GtkMenuToolButton *button, const gchar *text) { (void)button; (void)text; }
GtkWidget *gtk_separator_tool_item_new(void) {
    GtkWidget *w = gw_alloc(OKGTK_KIND_SEPARATOR_TOOL_ITEM);
    w->separator_draw = 1;
    return w;
}
void gtk_separator_tool_item_set_draw(GtkSeparatorToolItem *item, gboolean draw) {
    GtkWidget *w = (GtkWidget *)item;
    if (w) { w->separator_draw = draw ? 1 : 0; okgtk_request_redraw(w); }
}
gboolean gtk_separator_tool_item_get_draw(GtkSeparatorToolItem *item) {
    GtkWidget *w = (GtkWidget *)item;
    return w && w->separator_draw ? TRUE : FALSE;
}


/* Round-3 widgets API: GtkDrawingArea and allocation helpers */
GtkWidget *gtk_drawing_area_new(void) { return gw_alloc(OKGTK_KIND_DRAWING_AREA); }
GdkWindow *gtk_widget_get_window(GtkWidget *widget) { (void)widget; return NULL; }

/* Round-4 widgets API */
GtkWidget *gtk_popover_new(GtkWidget *relative_to) {
    GtkWidget *w = gw_alloc(OKGTK_KIND_POPOVER);
    w->relative_to = relative_to;
    w->popover_pos = GTK_POS_BOTTOM;
    w->popover_modal = 1;
    w->popover_constrain = 1;
    return w;
}
void gtk_popover_set_relative_to(GtkPopover *popover, GtkWidget *relative_to) {
    GtkWidget *w = (GtkWidget *)popover;
    if (w) w->relative_to = relative_to;
}
GtkWidget *gtk_popover_get_relative_to(GtkPopover *popover) {
    GtkWidget *w = (GtkWidget *)popover;
    return w ? w->relative_to : NULL;
}
void gtk_popover_set_position(GtkPopover *popover, GtkPositionType position) {
    GtkWidget *w = (GtkWidget *)popover;
    if (w) w->popover_pos = position;
}
GtkPositionType gtk_popover_get_position(GtkPopover *popover) {
    GtkWidget *w = (GtkWidget *)popover;
    return w ? (GtkPositionType)w->popover_pos : GTK_POS_BOTTOM;
}
void gtk_popover_set_modal(GtkPopover *popover, gboolean modal) {
    GtkWidget *w = (GtkWidget *)popover;
    if (w) w->popover_modal = modal ? 1 : 0;
}
gboolean gtk_popover_get_modal(GtkPopover *popover) {
    GtkWidget *w = (GtkWidget *)popover;
    return w && w->popover_modal ? TRUE : FALSE;
}
void gtk_popover_set_constrain_to(GtkPopover *popover, gint constraint) {
    GtkWidget *w = (GtkWidget *)popover;
    if (w) w->popover_constrain = constraint;
}
gint gtk_popover_get_constrain_to(GtkPopover *popover) {
    GtkWidget *w = (GtkWidget *)popover;
    return w ? w->popover_constrain : 1;
}
void gtk_popover_set_pointing_to(GtkPopover *popover, const GdkRectangle *rect) {
    GtkWidget *w = (GtkWidget *)popover;
    if (!w) return;
    if (rect) { w->popover_pointing = *rect; w->has_pointing = 1; }
    else w->has_pointing = 0;
}
gboolean gtk_popover_get_pointing_to(GtkPopover *popover, GdkRectangle *rect) {
    GtkWidget *w = (GtkWidget *)popover;
    if (!w || !rect) return FALSE;
    if (w->has_pointing) *rect = w->popover_pointing;
    return w->has_pointing ? TRUE : FALSE;
}
void gtk_popover_set_transitions_enabled(GtkPopover *popover, gboolean transitions_enabled) {
    GtkWidget *w = (GtkWidget *)popover;
    if (w) { w->popover_transitions = transitions_enabled ? 1 : 0; w->r51_pop_trans = transitions_enabled ? 1 : 0; }
}
gboolean gtk_popover_get_visible(GtkPopover *popover) {
    GtkWidget *w = (GtkWidget *)popover;
    return w && w->popup_window && w->popup_window->shown ? TRUE : FALSE;
}
void gtk_popover_popup(GtkPopover *popover) {
    GtkWidget *pop = (GtkWidget *)popover;
    if (!pop || pop->kind != OKGTK_KIND_POPOVER) return;
    if (pop->popup_window && pop->popup_window->shown) return;
    reset_realize_rec(pop);
    GtkWidget *pw = gw_alloc(OKGTK_KIND_WINDOW);
    register_top(pw);
    pw->win_type = GTK_WINDOW_POPUP;
    pw->decorated = 0;
    pw->resizable = 1;
    pw->visible = 0;
    gtk_window_set_title((GtkWindow *)pw, "");
    pw->child = pop;
    pop->parent = pw;
    pop->popup_window = pw;
    okgtk_measure(pop);
    int ww = pop->natural_w, wh = pop->natural_h;
    if (ww < 80) ww = 80;
    if (wh < 40) wh = 40;
    pw->default_w = ww;
    pw->default_h = wh;
    gtk_widget_show_all(pw);
    int sx = 100, sy = 100;
    GtkWidget *anchor = pop->relative_to;
    GtkWidget *atop = anchor ? okgtk_window_of(anchor) : NULL;
    if (anchor && atop && atop->okwin && atop->shown) {
        int rx = 0, ry = 0;
        ok_window_get_root_xy(atop->okwin, &rx, &ry);
        int ax = rx + anchor->alloc_x, ay = ry + anchor->alloc_y;
        int aw = anchor->alloc_w, ah = anchor->alloc_h;
        if (pop->popover_pos == GTK_POS_TOP) {
            sx = ax + (aw - ww) / 2;
            sy = ay - wh - 4;
        } else if (pop->popover_pos == GTK_POS_LEFT) {
            sx = ax - ww - 4;
            sy = ay + (ah - wh) / 2;
        } else if (pop->popover_pos == GTK_POS_RIGHT) {
            sx = ax + aw + 4;
            sy = ay + (ah - wh) / 2;
        } else {
            sx = ax + (aw - ww) / 2;
            sy = ay + ah + 4;
        }
        if (sx < 0) sx = 0;
        if (sy < 0) sy = 0;
    }
    if (pw->okwin) ok_window_move(pw->okwin, sx, sy);
    g_dirty = 1;
}
void gtk_popover_popdown(GtkPopover *popover) {
    gtk_popover_popdown_internal((GtkWidget *)popover);
}

void gtk_calendar_select_month(GtkCalendar *calendar, guint month, guint year) {
    GtkWidget *w = (GtkWidget *)calendar;
    if (!w) return;
    int m = (int)(month % 12);
    w->cal_year = (int)year + (int)(month / 12);
    w->cal_month = m;
    okgtk_emit_void((GObject *)w, "month-changed");
    okgtk_request_redraw(w);
}
void gtk_calendar_select_day(GtkCalendar *calendar, guint day) {
    GtkWidget *w = (GtkWidget *)calendar;
    if (!w) return;
    int nd = cal_month_days(w->cal_year, w->cal_month);
    if (day > (guint)nd) day = (guint)nd;
    w->cal_sel_day = (int)day;
    okgtk_request_redraw(w);
}
void gtk_calendar_mark_day(GtkCalendar *calendar, guint day) {
    GtkWidget *w = (GtkWidget *)calendar;
    if (!w || day < 1 || day > 31) return;
    w->cal_marks_mask |= (1u << (day - 1));
    okgtk_request_redraw(w);
}
void gtk_calendar_unmark_day(GtkCalendar *calendar, guint day) {
    GtkWidget *w = (GtkWidget *)calendar;
    if (!w || day < 1 || day > 31) return;
    w->cal_marks_mask &= ~(1u << (day - 1));
    okgtk_request_redraw(w);
}
void gtk_calendar_clear_marks(GtkCalendar *calendar) {
    GtkWidget *w = (GtkWidget *)calendar;
    if (!w) return;
    w->cal_marks_mask = 0;
    okgtk_request_redraw(w);
}
gboolean gtk_calendar_get_day_is_marked(GtkCalendar *calendar, guint day) {
    GtkWidget *w = (GtkWidget *)calendar;
    if (!w || day < 1 || day > 31) return FALSE;
    return (w->cal_marks_mask & (1u << (day - 1))) ? TRUE : FALSE;
}
void gtk_calendar_get_date(GtkCalendar *calendar, guint *year, guint *month, guint *day) {
    GtkWidget *w = (GtkWidget *)calendar;
    if (!w) return;
    if (year) *year = (guint)w->cal_year;
    if (month) *month = (guint)w->cal_month;
    if (day) *day = (guint)w->cal_sel_day;
}
void gtk_calendar_set_display_options(GtkCalendar *calendar, GtkCalendarDisplayOptions flags) {
    GtkWidget *w = (GtkWidget *)calendar;
    if (!w) return;
    w->cal_display_options = (int)flags;
    okgtk_request_redraw(w);
}
GtkCalendarDisplayOptions gtk_calendar_get_display_options(GtkCalendar *calendar) {
    GtkWidget *w = (GtkWidget *)calendar;
    return w ? (GtkCalendarDisplayOptions)w->cal_display_options : (GtkCalendarDisplayOptions)0;
}
void gtk_calendar_set_detail_func(GtkCalendar *calendar, gpointer func, gpointer data, GDestroyNotify destroy) {
    (void)calendar; (void)func; (void)data; (void)destroy;
}
void gtk_calendar_freeze(GtkCalendar *calendar) { (void)calendar; }
void gtk_calendar_thaw(GtkCalendar *calendar) { (void)calendar; }
GtkWidget *gtk_calendar_new(void) {
    GtkWidget *w = gw_alloc(OKGTK_KIND_CALENDAR);
    time_t now = time(NULL);
    struct tm tmv;
    localtime_r(&now, &tmv);
    w->cal_year = tmv.tm_year + 1900;
    w->cal_month = tmv.tm_mon;
    w->cal_sel_day = tmv.tm_mday;
    w->cal_display_options = GTK_CALENDAR_SHOW_HEADING | GTK_CALENDAR_SHOW_DAY_NAMES;
    return w;
}

GtkWidget *gtk_button_box_new(GtkOrientation orientation) {
    GtkWidget *w = gtk_box_new(orientation, 6);
    w->button_box_layout = GTK_BUTTONBOX_EDGE;
    return w;
}
GtkWidget *gtk_hbutton_box_new(void) { return gtk_button_box_new(GTK_ORIENTATION_HORIZONTAL); }
GtkWidget *gtk_vbutton_box_new(void) { return gtk_button_box_new(GTK_ORIENTATION_VERTICAL); }
void gtk_button_box_set_layout(GtkButtonBox *widget, GtkButtonBoxStyle layout_style) {
    GtkWidget *w = (GtkWidget *)widget;
    if (!w) return;
    w->button_box_layout = (int)layout_style;
    okgtk_request_redraw(w);
}
GtkButtonBoxStyle gtk_button_box_get_layout(GtkButtonBox *widget) {
    GtkWidget *w = (GtkWidget *)widget;
    return w ? (GtkButtonBoxStyle)w->button_box_layout : GTK_BUTTONBOX_EDGE;
}
void gtk_button_box_set_child_secondary(GtkButtonBox *widget, GtkWidget *child, gboolean is_secondary) {
    (void)widget;
    if (child) g_object_set_data((GObject *)child, "okgtk-secondary", (gpointer)(intptr_t)(is_secondary ? 1 : 0));
}
gboolean gtk_button_box_get_child_secondary(GtkButtonBox *widget, GtkWidget *child) {
    (void)widget;
    return (child && (int)(intptr_t)g_object_get_data((GObject *)child, "okgtk-secondary")) ? TRUE : FALSE;
}
void gtk_button_box_set_child_non_homogeneous(GtkButtonBox *widget, GtkWidget *child, gboolean non_homogeneous) {
    (void)widget;
    if (child) g_object_set_data((GObject *)child, "okgtk-nonhomog", (gpointer)(intptr_t)(non_homogeneous ? 1 : 0));
}
gboolean gtk_button_box_get_child_non_homogeneous(GtkButtonBox *widget, GtkWidget *child) {
    (void)widget;
    return (child && (int)(intptr_t)g_object_get_data((GObject *)child, "okgtk-nonhomog")) ? TRUE : FALSE;
}
GtkWidget *gtk_aspect_frame_new(const gchar *label, gfloat xalign, gfloat yalign, gfloat ratio, gboolean obey_child) {
    GtkWidget *w = gtk_frame_new(label);
    w->aspect_xalign = xalign;
    w->aspect_yalign = yalign;
    w->aspect_ratio = ratio > 0.0f ? ratio : 1.0f;
    w->aspect_obey = obey_child ? 1 : 0;
    return w;
}
void gtk_aspect_frame_set(GtkAspectFrame *aspect_frame, gfloat xalign, gfloat yalign, gfloat ratio, gboolean obey_child) {
    GtkWidget *w = (GtkWidget *)aspect_frame;
    if (!w) return;
    w->aspect_xalign = xalign;
    w->aspect_yalign = yalign;
    w->aspect_ratio = ratio > 0.0f ? ratio : 1.0f;
    w->aspect_obey = obey_child ? 1 : 0;
    okgtk_request_redraw(w);
}
void gtk_box_set_homogeneous(GtkBox *box, gboolean homogeneous) {
    GtkWidget *w = (GtkWidget *)box;
    if (w) { w->homogeneous = homogeneous ? 1 : 0; okgtk_request_redraw(w); }
}
gboolean gtk_box_get_homogeneous(GtkBox *box) {
    GtkWidget *w = (GtkWidget *)box;
    return w && w->homogeneous ? TRUE : FALSE;
}
GtkWidget *gtk_hbox_new(gboolean homogeneous, gint spacing) {
    GtkWidget *w = gtk_box_new(GTK_ORIENTATION_HORIZONTAL, spacing);
    gtk_box_set_homogeneous(GTK_BOX(w), homogeneous);
    return w;
}
GtkWidget *gtk_vbox_new(gboolean homogeneous, gint spacing) {
    GtkWidget *w = gtk_box_new(GTK_ORIENTATION_VERTICAL, spacing);
    gtk_box_set_homogeneous(GTK_BOX(w), homogeneous);
    return w;
}
GtkWidget *gtk_hseparator_new(void) { return gtk_separator_new(GTK_ORIENTATION_HORIZONTAL); }
GtkWidget *gtk_vseparator_new(void) { return gtk_separator_new(GTK_ORIENTATION_VERTICAL); }

GtkWidget *gtk_color_button_new(void) {
    GtkWidget *w = gw_alloc(OKGTK_KIND_COLOR_BUTTON);
    w->color_rgba.red = 0; w->color_rgba.green = 0; w->color_rgba.blue = 0; w->color_rgba.alpha = 1.0;
    w->color_use_alpha = 0;
    w->color_title = g_strdup("选择颜色");
    return w;
}
GtkWidget *gtk_color_button_new_with_rgba(const GdkRGBA *rgba) {
    GtkWidget *w = gtk_color_button_new();
    if (rgba) w->color_rgba = *rgba;
    return w;
}
GtkWidget *gtk_color_button_new_with_color(const GdkColor *color) {
    GtkWidget *w = gtk_color_button_new();
    if (color) {
        w->color_rgba.red = color->red / 65535.0;
        w->color_rgba.green = color->green / 65535.0;
        w->color_rgba.blue = color->blue / 65535.0;
        w->color_rgba.alpha = 1.0;
    }
    return w;
}
void gtk_color_button_set_rgba(GtkColorButton *button, const GdkRGBA *color) {
    GtkWidget *w = (GtkWidget *)button;
    if (!w || !color) return;
    w->color_rgba = *color;
    okgtk_request_redraw(w);
}
void gtk_color_button_get_rgba(GtkColorButton *button, GdkRGBA *color) {
    GtkWidget *w = (GtkWidget *)button;
    if (w && color) *color = w->color_rgba;
}
void gtk_color_button_set_color(GtkColorButton *button, const GdkColor *color) {
    GtkWidget *w = (GtkWidget *)button;
    if (!w || !color) return;
    w->color_rgba.red = color->red / 65535.0;
    w->color_rgba.green = color->green / 65535.0;
    w->color_rgba.blue = color->blue / 65535.0;
    w->color_rgba.alpha = 1.0;
    okgtk_request_redraw(w);
}
void gtk_color_button_get_color(GtkColorButton *button, GdkColor *color) {
    GtkWidget *w = (GtkWidget *)button;
    if (!w || !color) return;
    color->red = (guint16)(w->color_rgba.red * 65535.0 + 0.5);
    color->green = (guint16)(w->color_rgba.green * 65535.0 + 0.5);
    color->blue = (guint16)(w->color_rgba.blue * 65535.0 + 0.5);
}
void gtk_color_button_set_alpha(GtkColorButton *button, guint16 alpha) {
    GtkWidget *w = (GtkWidget *)button;
    if (!w) return;
    w->color_rgba.alpha = alpha / 65535.0;
    okgtk_request_redraw(w);
}
guint16 gtk_color_button_get_alpha(GtkColorButton *button) {
    GtkWidget *w = (GtkWidget *)button;
    return w ? (guint16)(w->color_rgba.alpha * 65535.0 + 0.5) : 65535;
}
void gtk_color_button_set_use_alpha(GtkColorButton *button, gboolean use_alpha) {
    GtkWidget *w = (GtkWidget *)button;
    if (w) w->color_use_alpha = use_alpha ? 1 : 0;
}
gboolean gtk_color_button_get_use_alpha(GtkColorButton *button) {
    GtkWidget *w = (GtkWidget *)button;
    return w && w->color_use_alpha ? TRUE : FALSE;
}
void gtk_color_button_set_title(GtkColorButton *button, const gchar *title) {
    GtkWidget *w = (GtkWidget *)button;
    if (w) set_string(&w->color_title, title ? title : "");
}
const gchar *gtk_color_button_get_title(GtkColorButton *button) {
    GtkWidget *w = (GtkWidget *)button;
    return (w && w->color_title) ? w->color_title : "";
}

GtkWidget *gtk_font_button_new(void) {
    GtkWidget *w = gw_alloc(OKGTK_KIND_FONT_BUTTON);
    w->font_name = g_strdup("Sans 12");
    w->fc_show_preview = 1;
    return w;
}
GtkWidget *gtk_font_button_new_with_font(const gchar *fontname) {
    GtkWidget *w = gtk_font_button_new();
    set_string(&w->font_name, fontname ? fontname : "Sans 12");
    return w;
}
gboolean gtk_font_button_set_font_name(GtkFontButton *button, const gchar *fontname) {
    GtkWidget *w = (GtkWidget *)button;
    if (!w || !fontname) return FALSE;
    set_string(&w->font_name, fontname);
    okgtk_request_redraw(w);
    return TRUE;
}
const gchar *gtk_font_button_get_font_name(GtkFontButton *button) {
    GtkWidget *w = (GtkWidget *)button;
    return (w && w->font_name) ? w->font_name : "";
}
void gtk_font_button_set_use_font(GtkFontButton *button, gboolean use_font) {
    GtkWidget *w = (GtkWidget *)button;
    if (w) w->font_use_font = use_font ? 1 : 0;
}
gboolean gtk_font_button_get_use_font(GtkFontButton *button) {
    GtkWidget *w = (GtkWidget *)button;
    return w && w->font_use_font ? TRUE : FALSE;
}
void gtk_font_button_set_use_size(GtkFontButton *button, gboolean use_size) {
    GtkWidget *w = (GtkWidget *)button;
    if (w) w->font_use_size = use_size ? 1 : 0;
}
gboolean gtk_font_button_get_use_size(GtkFontButton *button) {
    GtkWidget *w = (GtkWidget *)button;
    return w && w->font_use_size ? TRUE : FALSE;
}
void gtk_font_button_set_show_style(GtkFontButton *button, gboolean show_style) {
    GtkWidget *w = (GtkWidget *)button;
    if (w) w->font_show_style = show_style ? 1 : 0;
}
gboolean gtk_font_button_get_show_style(GtkFontButton *button) {
    GtkWidget *w = (GtkWidget *)button;
    return w && w->font_show_style ? TRUE : FALSE;
}
void gtk_font_button_set_show_size(GtkFontButton *button, gboolean show_size) {
    GtkWidget *w = (GtkWidget *)button;
    if (w) w->font_show_size = show_size ? 1 : 0;
}
gboolean gtk_font_button_get_show_size(GtkFontButton *button) {
    GtkWidget *w = (GtkWidget *)button;
    return w && w->font_show_size ? TRUE : FALSE;
}
void gtk_font_button_set_title(GtkFontButton *button, const gchar *title) {
    (void)button; (void)title;
}
const gchar *gtk_font_button_get_title(GtkFontButton *button) {
    (void)button;
    return "选择字体";
}
GtkWidget *gtk_link_button_new(const gchar *uri) {
    GtkWidget *w = gw_alloc(OKGTK_KIND_LINK_BUTTON);
    set_string(&w->uri, uri ? uri : "");
    set_string(&w->text, uri ? uri : "");
    return w;
}
GtkWidget *gtk_link_button_new_with_label(const gchar *uri, const gchar *label) {
    GtkWidget *w = gtk_link_button_new(uri);
    set_string(&w->text, label ? label : (uri ? uri : ""));
    return w;
}
void gtk_link_button_set_uri(GtkLinkButton *link_button, const gchar *uri) {
    GtkWidget *w = (GtkWidget *)link_button;
    if (w) set_string(&w->uri, uri ? uri : "");
}
const gchar *gtk_link_button_get_uri(GtkLinkButton *link_button) {
    GtkWidget *w = (GtkWidget *)link_button;
    return (w && w->uri) ? w->uri : "";
}
void gtk_link_button_set_visited(GtkLinkButton *link_button, gboolean visited) {
    GtkWidget *w = (GtkWidget *)link_button;
    if (w) { w->link_visited = visited ? 1 : 0; okgtk_request_redraw(w); }
}
gboolean gtk_link_button_get_visited(GtkLinkButton *link_button) {
    GtkWidget *w = (GtkWidget *)link_button;
    return w && w->link_visited ? TRUE : FALSE;
}

/* Round-5 widgets API */
GtkWidget *gtk_event_box_new(void) {
    GtkWidget *w = gw_alloc(OKGTK_KIND_EVENT_BOX);
    w->eb_visible_window = 0;
    w->eb_above_child = 0;
    return w;
}
void gtk_event_box_set_visible_window(GtkEventBox *event_box, gboolean visible_window) {
    GtkWidget *w = (GtkWidget *)event_box;
    if (w) { w->eb_visible_window = visible_window ? 1 : 0; okgtk_request_redraw(w); }
}
gboolean gtk_event_box_get_visible_window(GtkEventBox *event_box) {
    GtkWidget *w = (GtkWidget *)event_box;
    return w && w->eb_visible_window ? TRUE : FALSE;
}
void gtk_event_box_set_above_child(GtkEventBox *event_box, gboolean above_child) {
    GtkWidget *w = (GtkWidget *)event_box;
    if (w) w->eb_above_child = above_child ? 1 : 0;
}
gboolean gtk_event_box_get_above_child(GtkEventBox *event_box) {
    GtkWidget *w = (GtkWidget *)event_box;
    return w && w->eb_above_child ? TRUE : FALSE;
}
GtkWidget *gtk_viewport_new(GtkAdjustment *hadjustment, GtkAdjustment *vadjustment) {
    (void)hadjustment; (void)vadjustment;
    GtkWidget *w = gw_alloc(OKGTK_KIND_VIEWPORT);
    w->vp_shadow = GTK_SHADOW_IN;
    return w;
}
void gtk_viewport_set_shadow_type(GtkViewport *viewport, GtkShadowType type) {
    GtkWidget *w = (GtkWidget *)viewport;
    if (w) { w->vp_shadow = (int)type; okgtk_request_redraw(w); }
}
GtkShadowType gtk_viewport_get_shadow_type(GtkViewport *viewport) {
    GtkWidget *w = (GtkWidget *)viewport;
    return w ? (GtkShadowType)w->vp_shadow : GTK_SHADOW_NONE;
}
GtkWidget *gtk_arrow_new(GtkArrowType arrow_type, GtkShadowType shadow_type) {
    GtkWidget *w = gw_alloc(OKGTK_KIND_ARROW);
    w->arrow_type = (int)arrow_type;
    w->arrow_shadow = (int)shadow_type;
    return w;
}
void gtk_arrow_set(GtkArrow *arrow, GtkArrowType arrow_type, GtkShadowType shadow_type) {
    GtkWidget *w = (GtkWidget *)arrow;
    if (!w) return;
    w->arrow_type = (int)arrow_type;
    w->arrow_shadow = (int)shadow_type;
    okgtk_request_redraw(w);
}

static void okgtk_size_group_finalize(GObject *obj) {
    GtkSizeGroup *sg = (GtkSizeGroup *)obj;
    g_size_groups = g_list_remove(g_size_groups, sg);
    g_list_free(sg->widgets);
    sg->widgets = NULL;
    g_free(sg);
}
GtkSizeGroup *gtk_size_group_new(GtkSizeGroupMode mode) {
    GtkSizeGroup *sg = g_malloc0(sizeof(GtkSizeGroup));
    sg->parent_instance.ref_count = 1;
    sg->parent_instance.finalize = okgtk_size_group_finalize;
    sg->mode = mode;
    g_size_groups = g_list_append(g_size_groups, sg);
    return sg;
}
void gtk_size_group_add_widget(GtkSizeGroup *size_group, GtkWidget *widget) {
    if (!size_group || !widget) return;
    if (!g_list_find(size_group->widgets, widget))
        size_group->widgets = g_list_append(size_group->widgets, widget);
}
void gtk_size_group_remove_widget(GtkSizeGroup *size_group, GtkWidget *widget) {
    if (!size_group || !widget) return;
    size_group->widgets = g_list_remove(size_group->widgets, widget);
}
GList *gtk_size_group_get_widgets(GtkSizeGroup *size_group) {
    return size_group ? size_group->widgets : NULL;
}
void gtk_size_group_set_mode(GtkSizeGroup *size_group, GtkSizeGroupMode mode) {
    if (size_group) size_group->mode = mode;
}
GtkSizeGroupMode gtk_size_group_get_mode(GtkSizeGroup *size_group) {
    return size_group ? size_group->mode : GTK_SIZE_GROUP_NONE;
}

GtkEntryCompletion *gtk_entry_completion_new(void) {
    GtkEntryCompletion *ec = g_malloc0(sizeof(GtkEntryCompletion));
    ec->text_column = -1;
    ec->min_key_length = 1;
    ec->popup_completion = 1;
    ec->inline_completion = 0;
    ec->popup_set_width = 1;
    ec->popup_single_match = 1;
    return ec;
}
void gtk_entry_completion_set_model(GtkEntryCompletion *completion, GtkTreeModel *model) {
    if (completion) completion->model = model;
}
GtkTreeModel *gtk_entry_completion_get_model(GtkEntryCompletion *completion) {
    return completion ? completion->model : NULL;
}
void gtk_entry_completion_set_text_column(GtkEntryCompletion *completion, gint column) {
    if (completion) completion->text_column = column;
}
gint gtk_entry_completion_get_text_column(GtkEntryCompletion *completion) {
    return completion ? completion->text_column : -1;
}
void gtk_entry_completion_set_minimum_key_length(GtkEntryCompletion *completion, gint length) {
    if (completion) completion->min_key_length = length;
}
gint gtk_entry_completion_get_minimum_key_length(GtkEntryCompletion *completion) {
    return completion ? completion->min_key_length : 1;
}
void gtk_entry_completion_set_popup_completion(GtkEntryCompletion *completion, gboolean popup_completion) {
    if (completion) completion->popup_completion = popup_completion ? 1 : 0;
}
gboolean gtk_entry_completion_get_popup_completion(GtkEntryCompletion *completion) {
    return completion && completion->popup_completion ? TRUE : FALSE;
}
void gtk_entry_completion_set_inline_completion(GtkEntryCompletion *completion, gboolean inline_completion) {
    if (completion) completion->inline_completion = inline_completion ? 1 : 0;
}
gboolean gtk_entry_completion_get_inline_completion(GtkEntryCompletion *completion) {
    return completion && completion->inline_completion ? TRUE : FALSE;
}
void gtk_entry_completion_set_popup_set_width(GtkEntryCompletion *completion, gboolean popup_set_width) {
    if (completion) completion->popup_set_width = popup_set_width ? 1 : 0;
}
gboolean gtk_entry_completion_get_popup_set_width(GtkEntryCompletion *completion) {
    return completion && completion->popup_set_width ? TRUE : FALSE;
}

GtkWidget *gtk_scale_button_new(GtkIconSize size, gdouble min, gdouble max, gdouble step, const gchar **icons) {
    (void)size; (void)icons;
    GtkWidget *w = gw_alloc(OKGTK_KIND_SCALE_BUTTON);
    w->sb_min = min;
    w->sb_max = max > min ? max : min + 1.0;
    w->sb_step = step > 0 ? step : 1.0;
    w->sb_value = min;
    w->sb_orientation = GTK_ORIENTATION_HORIZONTAL;
    w->sb_is_volume = 0;
    return w;
}
void gtk_scale_button_set_value(GtkScaleButton *button, gdouble value) {
    GtkWidget *w = (GtkWidget *)button;
    if (!w) return;
    if (value < w->sb_min) value = w->sb_min;
    if (value > w->sb_max) value = w->sb_max;
    if (value != w->sb_value) {
        w->sb_value = value;
        okgtk_request_redraw(w);
        okgtk_emit_void((GObject *)w, "value-changed");
    }
}
gdouble gtk_scale_button_get_value(GtkScaleButton *button) {
    GtkWidget *w = (GtkWidget *)button;
    return w ? w->sb_value : 0.0;
}
void gtk_scale_button_set_icons(GtkScaleButton *button, const gchar **icons) {
    (void)button; (void)icons;
}
const gchar **gtk_scale_button_get_icons(GtkScaleButton *button) {
    (void)button;
    return NULL;
}
void gtk_scale_button_set_orientation(GtkScaleButton *button, GtkOrientation orientation) {
    GtkWidget *w = (GtkWidget *)button;
    if (w) { w->sb_orientation = (int)orientation; okgtk_request_redraw(w); }
}
GtkOrientation gtk_scale_button_get_orientation(GtkScaleButton *button) {
    GtkWidget *w = (GtkWidget *)button;
    return w ? (GtkOrientation)w->sb_orientation : GTK_ORIENTATION_HORIZONTAL;
}
GtkWidget *gtk_volume_button_new(void) {
    GtkWidget *w = gtk_scale_button_new(GTK_ICON_SIZE_BUTTON, 0.0, 100.0, 5.0, NULL);
    w->kind = OKGTK_KIND_VOLUME_BUTTON;
    w->sb_is_volume = 1;
    w->sb_value = 60.0;
    return w;
}
void gtk_volume_button_set_icon_name(GtkVolumeButton *button, const gchar *icon_name) {
    (void)button; (void)icon_name;
}

static GtkWidget *radio_tool_alloc(int grp, const char *label) {
    GtkWidget *w = gw_alloc(OKGTK_KIND_TOGGLE_TOOL_BUTTON);
    w->text = g_strdup(label ? label : "");
    w->is_radio_tool = 1;
    w->radio_group = grp;
    GSList *list = g_radio_groups[grp & 63];
    list = g_slist_append(list, w);
    g_radio_groups[grp & 63] = list;
    return w;
}
GtkWidget *gtk_radio_tool_button_new(GSList *group) {
    return radio_tool_alloc(radio_group_from(group, NULL), "");
}
GtkWidget *gtk_radio_tool_button_new_with_label(GSList *group, const gchar *label) {
    return radio_tool_alloc(radio_group_from(group, NULL), label);
}
GtkWidget *gtk_radio_tool_button_new_from_widget(GtkRadioToolButton *group) {
    return radio_tool_alloc(radio_group_from(NULL, (GtkWidget *)group), "");
}
GtkWidget *gtk_radio_tool_button_new_with_label_from_widget(GtkRadioToolButton *group, const gchar *label) {
    return radio_tool_alloc(radio_group_from(NULL, (GtkWidget *)group), label);
}
void gtk_radio_tool_button_set_group(GtkRadioToolButton *button, GSList *group) {
    GtkWidget *w = (GtkWidget *)button;
    if (!w) return;
    w->radio_group = radio_group_from(group, NULL);
    GSList *list = g_radio_groups[w->radio_group & 63];
    if (!g_slist_find(list, w)) g_radio_groups[w->radio_group & 63] = g_slist_append(list, w);
}
GSList *gtk_radio_tool_button_get_group(GtkRadioToolButton *button) {
    GtkWidget *w = (GtkWidget *)button;
    return w ? g_radio_groups[w->radio_group & 63] : NULL;
}

GtkWidget *gtk_popover_menu_new(void) {
    GtkWidget *p = gtk_popover_new(NULL);
    GtkWidget *box = gtk_box_new(GTK_ORIENTATION_VERTICAL, 2);
    gtk_widget_set_margin_start(box, 6); gtk_widget_set_margin_end(box, 6);
    gtk_widget_set_margin_top(box, 6); gtk_widget_set_margin_bottom(box, 6);
    p->popover_menu_box = box;
    gtk_container_add(GTK_CONTAINER(p), box);
    return p;
}
gboolean gtk_popover_menu_add_child(GtkPopoverMenu *popover, GtkWidget *child, const gchar *id) {
    GtkWidget *p = (GtkWidget *)popover;
    if (!p || !p->popover_menu_box || !child) return FALSE;
    if (id) g_object_set_data((GObject *)child, "popover-menu-id", (gpointer)id);
    gtk_box_pack_start(GTK_BOX(p->popover_menu_box), child, FALSE, FALSE, 0);
    return TRUE;
}
gboolean gtk_popover_menu_open_submenu(GtkPopoverMenu *popover, const gchar *name) {
    (void)popover; (void)name;
    return FALSE;
}
void gtk_menu_button_set_popover(GtkMenuButton *menu_button, GtkWidget *popover) {
    GtkWidget *mb = (GtkWidget *)menu_button;
    if (!mb) return;
    mb->button_popover = popover;
    if (popover) popover->relative_to = mb;
}
GtkWidget *gtk_menu_button_get_popover(GtkMenuButton *menu_button) {
    GtkWidget *mb = (GtkWidget *)menu_button;
    return mb ? mb->button_popover : NULL;
}

static const char *about_safe(const char *s) { return s ? s : ""; }
static void about_refresh(GtkWidget *w) {
    if (!w) return;
    char buf[1024];
    g_snprintf(buf, sizeof(buf), "%s%s%s",
               about_safe(w->about_program_name),
               (w->about_version_s && w->about_version_s[0]) ? " " : "",
               about_safe(w->about_version_s));
    if (w->about_name_label) gtk_label_set_text(GTK_LABEL(w->about_name_label), buf);
    buf[0] = 0;
    if (w->about_comments_s && w->about_comments_s[0]) {
        g_snprintf(buf + strlen(buf), sizeof(buf) - strlen(buf), "%s", w->about_comments_s);
    }
    if (w->about_copyright_s && w->about_copyright_s[0]) {
        g_snprintf(buf + strlen(buf), sizeof(buf) - strlen(buf), "%s%s",
                   buf[0] ? "\n" : "", w->about_copyright_s);
    }
    if ((w->about_website_s && w->about_website_s[0]) || (w->about_website_label_s && w->about_website_label_s[0])) {
        g_snprintf(buf + strlen(buf), sizeof(buf) - strlen(buf), "%s%s: %s",
                   buf[0] ? "\n" : "", about_safe(w->about_website_label_s), about_safe(w->about_website_s));
    }
    if (w->about_license_s && w->about_license_s[0]) {
        g_snprintf(buf + strlen(buf), sizeof(buf) - strlen(buf), "%s许可证: %s",
                   buf[0] ? "\n" : "", w->about_license_s);
    }
    if (w->about_authors_s && w->about_authors_s[0]) {
        g_snprintf(buf + strlen(buf), sizeof(buf) - strlen(buf), "%s作者: %s",
                   buf[0] ? "\n" : "", w->about_authors_s);
    }
    if (w->about_text_label) gtk_label_set_text(GTK_LABEL(w->about_text_label), buf);
}
GtkWidget *gtk_about_dialog_new(void) {
    GtkWidget *dlg = dialog_alloc("关于");
    GtkWidget *box = box_alloc(GTK_ORIENTATION_VERTICAL, 8);
    gtk_widget_set_margin_start(box, 18); gtk_widget_set_margin_end(box, 18);
    gtk_widget_set_margin_top(box, 16); gtk_widget_set_margin_bottom(box, 16);
    GtkWidget *name = gtk_label_new("");
    name->hexpand = 1;
    GtkWidget *text = gtk_label_new("");
    text->hexpand = 1;
    text->valign = GTK_ALIGN_START;
    gtk_box_pack_start(GTK_BOX(box), name, FALSE, FALSE, 0);
    gtk_box_pack_start(GTK_BOX(box), text, TRUE, TRUE, 0);
    gtk_box_pack_start(GTK_BOX(dlg->dialog_content), box, TRUE, TRUE, 0);
    dialog_add_action_button(dlg, "关闭", GTK_RESPONSE_CLOSE);
    dlg->about_name_label = name;
    dlg->about_text_label = text;
    dlg->default_w = 460;
    dlg->default_h = 320;
    return dlg;
}
void gtk_about_dialog_set_program_name(GtkAboutDialog *about, const gchar *name) {
    GtkWidget *w = (GtkWidget *)about;
    if (!w) return;
    set_string(&w->about_program_name, name ? name : "");
    about_refresh(w);
}
const gchar *gtk_about_dialog_get_program_name(GtkAboutDialog *about) {
    GtkWidget *w = (GtkWidget *)about;
    return w ? about_safe(w->about_program_name) : "";
}
void gtk_about_dialog_set_version(GtkAboutDialog *about, const gchar *version) {
    GtkWidget *w = (GtkWidget *)about;
    if (!w) return;
    set_string(&w->about_version_s, version ? version : "");
    about_refresh(w);
}
const gchar *gtk_about_dialog_get_version(GtkAboutDialog *about) {
    GtkWidget *w = (GtkWidget *)about;
    return w ? about_safe(w->about_version_s) : "";
}
void gtk_about_dialog_set_comments(GtkAboutDialog *about, const gchar *comments) {
    GtkWidget *w = (GtkWidget *)about;
    if (!w) return;
    set_string(&w->about_comments_s, comments ? comments : "");
    about_refresh(w);
}
const gchar *gtk_about_dialog_get_comments(GtkAboutDialog *about) {
    GtkWidget *w = (GtkWidget *)about;
    return w ? about_safe(w->about_comments_s) : "";
}
void gtk_about_dialog_set_copyright(GtkAboutDialog *about, const gchar *copyright) {
    GtkWidget *w = (GtkWidget *)about;
    if (!w) return;
    set_string(&w->about_copyright_s, copyright ? copyright : "");
    about_refresh(w);
}
const gchar *gtk_about_dialog_get_copyright(GtkAboutDialog *about) {
    GtkWidget *w = (GtkWidget *)about;
    return w ? about_safe(w->about_copyright_s) : "";
}
void gtk_about_dialog_set_website(GtkAboutDialog *about, const gchar *website) {
    GtkWidget *w = (GtkWidget *)about;
    if (!w) return;
    set_string(&w->about_website_s, website ? website : "");
    about_refresh(w);
}
const gchar *gtk_about_dialog_get_website(GtkAboutDialog *about) {
    GtkWidget *w = (GtkWidget *)about;
    return w ? about_safe(w->about_website_s) : "";
}
void gtk_about_dialog_set_website_label(GtkAboutDialog *about, const gchar *website_label) {
    GtkWidget *w = (GtkWidget *)about;
    if (!w) return;
    set_string(&w->about_website_label_s, website_label ? website_label : "");
    about_refresh(w);
}
const gchar *gtk_about_dialog_get_website_label(GtkAboutDialog *about) {
    GtkWidget *w = (GtkWidget *)about;
    return w ? about_safe(w->about_website_label_s) : "";
}
void gtk_about_dialog_set_authors(GtkAboutDialog *about, const gchar **authors) {
    GtkWidget *w = (GtkWidget *)about;
    if (!w) return;
    char buf[512];
    buf[0] = 0;
    if (authors) {
        for (int i = 0; authors[i]; i++) {
            if (i > 0) g_snprintf(buf + strlen(buf), sizeof(buf) - strlen(buf), "、");
            g_snprintf(buf + strlen(buf), sizeof(buf) - strlen(buf), "%s", authors[i]);
        }
    }
    set_string(&w->about_authors_s, buf);
    about_refresh(w);
}
void gtk_about_dialog_set_license(GtkAboutDialog *about, const gchar *license) {
    GtkWidget *w = (GtkWidget *)about;
    if (!w) return;
    set_string(&w->about_license_s, license ? license : "");
    about_refresh(w);
}
const gchar *gtk_about_dialog_get_license(GtkAboutDialog *about) {
    GtkWidget *w = (GtkWidget *)about;
    return w ? about_safe(w->about_license_s) : "";
}
void gtk_about_dialog_set_logo_icon_name(GtkAboutDialog *about, const gchar *icon_name) {
    (void)about; (void)icon_name;
}
void gtk_about_dialog_set_wrap_license(GtkAboutDialog *about, gboolean wrap_license) {
    (void)about; (void)wrap_license;
}
gboolean gtk_about_dialog_get_wrap_license(GtkAboutDialog *about) {
    (void)about;
    return FALSE;
}

/* Round-6 API: GtkLayout */
GtkWidget *gtk_layout_new(GtkAdjustment *hadjustment, GtkAdjustment *vadjustment) {
    (void)hadjustment; (void)vadjustment;
    GtkWidget *w = gtk_fixed_new();
    w->layout_width = 0;
    w->layout_height = 0;
    return w;
}
void gtk_layout_put(GtkLayout *layout, GtkWidget *child_widget, gint x, gint y) {
    gtk_fixed_put((GtkFixed *)layout, child_widget, x, y);
}
void gtk_layout_move(GtkLayout *layout, GtkWidget *child_widget, gint x, gint y) {
    gtk_fixed_move((GtkFixed *)layout, child_widget, x, y);
}
void gtk_layout_set_size(GtkLayout *layout, guint width, guint height) {
    GtkWidget *w = (GtkWidget *)layout;
    if (!w) return;
    w->layout_width = (int)width;
    w->layout_height = (int)height;
    okgtk_request_redraw(w);
}
void gtk_layout_get_size(GtkLayout *layout, guint *width, guint *height) {
    GtkWidget *w = (GtkWidget *)layout;
    if (width) *width = w ? (guint)w->layout_width : 0;
    if (height) *height = w ? (guint)w->layout_height : 0;
}
GtkAdjustment *gtk_layout_get_hadjustment(GtkLayout *layout) { (void)layout; return NULL; }
GtkAdjustment *gtk_layout_get_vadjustment(GtkLayout *layout) { (void)layout; return NULL; }

/* Round-6 API: GtkFileChooserDialog / GtkFileChooser / GtkFileFilter */
static char *fc_cwd(void) {
    char buf[PATH_MAX];
    if (getcwd(buf, sizeof(buf))) return g_strdup(buf);
    return g_strdup("/");
}
GtkWidget *gtk_file_chooser_dialog_new(const gchar *title, GtkWindow *parent,
                                       GtkFileChooserAction action,
                                       const gchar *first_button_text, ...) {
    GtkWidget *dlg = dialog_alloc(title ? title : "选择文件");
    if (parent) dlg->transient_for = (GtkWidget *)parent;
    dlg->chooser_action = (int)action;
    dlg->chooser_select_multiple = 0;
    dlg->chooser_local_only = 1;
    dlg->chooser_folder = fc_cwd();
    dlg->chooser_name = g_strdup("");
    int added = 0;
    if (first_button_text) {
        va_list ap;
        va_start(ap, first_button_text);
        const char *label = first_button_text;
        while (label) {
            int resp = va_arg(ap, int);
            dialog_add_action_button(dlg, label, resp);
            added++;
            label = va_arg(ap, const char *);
        }
        va_end(ap);
    }
    if (added == 0) {
        dialog_add_action_button(dlg, "取消", GTK_RESPONSE_CANCEL);
        dialog_add_action_button(dlg,
            action == GTK_FILE_CHOOSER_ACTION_SAVE ? "保存" : "打开",
            GTK_RESPONSE_ACCEPT);
    }
    GtkWidget *box = box_alloc(GTK_ORIENTATION_VERTICAL, 8);
    gtk_widget_set_margin_start(box, 14); gtk_widget_set_margin_end(box, 14);
    gtk_widget_set_margin_top(box, 12); gtk_widget_set_margin_bottom(box, 12);
    GtkWidget *hint = gtk_label_new("位置（可直接输入路径，或点击列表进入目录 / 选择文件）：");
    gtk_widget_set_halign(hint, GTK_ALIGN_START);
    GtkWidget *entry = gtk_entry_new();
    gtk_entry_set_text(GTK_ENTRY(entry), dlg->chooser_folder);
    GtkWidget *list = gtk_list_box_new();
    list->hexpand = 1;
    list->vexpand = 1;
    gtk_widget_set_size_request(list, 480, 250);
    g_signal_connect(list, "row-activated", G_CALLBACK(fc_on_row_activated), dlg);
    gtk_box_pack_start(GTK_BOX(box), hint, FALSE, FALSE, 0);
    gtk_box_pack_start(GTK_BOX(box), entry, FALSE, FALSE, 0);
    gtk_box_pack_start(GTK_BOX(box), list, TRUE, TRUE, 0);
    gtk_box_pack_start(GTK_BOX(dlg->dialog_content), box, TRUE, TRUE, 0);
    dlg->chooser_entry = entry;
    dlg->chooser_list = list;
    g_signal_connect(dlg, "response", G_CALLBACK(fc_on_response), NULL);
    dlg->default_w = 560;
    dlg->default_h = 440;
    fc_populate(dlg);
    return dlg;
}
void gtk_file_chooser_set_current_folder(GtkFileChooser *chooser, const gchar *filename) {
    GtkWidget *w = (GtkWidget *)chooser;
    if (!w || !filename) return;
    set_string(&w->chooser_folder, filename);
    fc_set_entry_text(w, filename);
    fc_populate(w);
}
gchar *gtk_file_chooser_get_current_folder(GtkFileChooser *chooser) {
    GtkWidget *w = (GtkWidget *)chooser;
    return g_strdup(w && w->chooser_folder ? w->chooser_folder : "");
}
void gtk_file_chooser_set_filename(GtkFileChooser *chooser, const gchar *filename) {
    GtkWidget *w = (GtkWidget *)chooser;
    if (!w || !filename) return;
    const char *slash = strrchr(filename, '/');
    if (slash) {
        char dir[PATH_MAX];
        size_t n = (size_t)(slash - filename);
        if (n == 0) { dir[0] = '/'; dir[1] = 0; }
        else { if (n >= sizeof(dir)) n = sizeof(dir) - 1; memcpy(dir, filename, n); dir[n] = 0; }
        set_string(&w->chooser_folder, dir);
    }
    set_string(&w->chooser_name, filename);
    fc_set_entry_text(w, filename);
    fc_populate(w);
}
gchar *gtk_file_chooser_get_filename(GtkFileChooser *chooser) {
    GtkWidget *w = (GtkWidget *)chooser;
    if (!w) return NULL;
    const char *n = (w->chooser_name && w->chooser_name[0]) ? w->chooser_name : "";
    return g_strdup(n);
}
void gtk_file_chooser_set_current_name(GtkFileChooser *chooser, const gchar *name) {
    GtkWidget *w = (GtkWidget *)chooser;
    if (!w || !name) return;
    char full[PATH_MAX];
    if (name[0] == '/') g_snprintf(full, sizeof(full), "%s", name);
    else g_snprintf(full, sizeof(full), "%s/%s", w->chooser_folder ? w->chooser_folder : ".", name);
    set_string(&w->chooser_name, full);
    fc_set_entry_text(w, full);
}
gchar *gtk_file_chooser_get_current_name(GtkFileChooser *chooser) {
    GtkWidget *w = (GtkWidget *)chooser;
    if (!w || !w->chooser_name) return g_strdup("");
    const char *slash = strrchr(w->chooser_name, '/');
    return g_strdup(slash ? slash + 1 : w->chooser_name);
}
void gtk_file_chooser_set_select_multiple(GtkFileChooser *chooser, gboolean select_multiple) {
    GtkWidget *w = (GtkWidget *)chooser;
    if (w) w->chooser_select_multiple = select_multiple ? 1 : 0;
}
gboolean gtk_file_chooser_get_select_multiple(GtkFileChooser *chooser) {
    GtkWidget *w = (GtkWidget *)chooser;
    return w && w->chooser_select_multiple ? TRUE : FALSE;
}
GSList *gtk_file_chooser_get_filenames(GtkFileChooser *chooser) {
    GtkWidget *w = (GtkWidget *)chooser;
    GSList *list = NULL;
    if (w && w->chooser_name && w->chooser_name[0])
        list = g_slist_append(list, g_strdup(w->chooser_name));
    return list;
}
void gtk_file_chooser_set_local_only(GtkFileChooser *chooser, gboolean local_only) {
    GtkWidget *w = (GtkWidget *)chooser;
    if (w) w->chooser_local_only = local_only ? 1 : 0;
}
gboolean gtk_file_chooser_get_local_only(GtkFileChooser *chooser) {
    GtkWidget *w = (GtkWidget *)chooser;
    return w ? (w->chooser_local_only ? TRUE : FALSE) : FALSE;
}
void gtk_file_chooser_add_filter(GtkFileChooser *chooser, GtkFileFilter *filter) {
    GtkWidget *w = (GtkWidget *)chooser; if (w && filter) w->chooser_filters = g_list_append(w->chooser_filters, filter);
}
void gtk_file_chooser_set_filter(GtkFileChooser *chooser, GtkFileFilter *filter) {
    GtkWidget *w = (GtkWidget *)chooser; if (w) w->chooser_filter = filter;
}
GtkFileFilter *gtk_file_chooser_get_filter(GtkFileChooser *chooser) {
    GtkWidget *w = (GtkWidget *)chooser; return w ? w->chooser_filter : NULL;
}
GtkFileFilter *gtk_file_filter_new(void) { return g_malloc0(sizeof(GtkFileFilter)); }
void gtk_file_filter_set_name(GtkFileFilter *filter, const gchar *name) {
    if (filter) { g_free(filter->name); filter->name = g_strdup(name ? name : ""); }
}
const gchar *gtk_file_filter_get_name(GtkFileFilter *filter) {
    return (filter && filter->name) ? filter->name : "";
}
void gtk_file_filter_add_pattern(GtkFileFilter *filter, const gchar *pattern) {
    if (filter && pattern) filter->patterns = g_list_append(filter->patterns, g_strdup(pattern));
}
GtkWidget *gtk_file_chooser_button_new(const gchar *title, GtkFileChooserAction action) {
    GtkWidget *w = gw_alloc(OKGTK_KIND_FILE_CHOOSER_BUTTON);
    w->text = g_strdup(title ? title : "选择文件");
    w->chooser_action = (int)action;
    w->chooser_folder = fc_cwd();
    w->chooser_name = g_strdup("");
    w->layout_width = 20;
    return w;
}
GtkWidget *gtk_file_chooser_button_new_with_dialog(GtkWidget *dialog) {
    GtkFileChooserAction action = GTK_FILE_CHOOSER_ACTION_OPEN;
    const char *title = "选择文件";
    if (dialog) {
        action = (GtkFileChooserAction)dialog->chooser_action;
        if (dialog->text) title = dialog->text;
    }
    return gtk_file_chooser_button_new(title, action);
}
void gtk_file_chooser_button_set_title(GtkFileChooserButton *button, const gchar *title) {
    GtkWidget *w = (GtkWidget *)button;
    if (w) set_string(&w->text, title ? title : "");
}
const gchar *gtk_file_chooser_button_get_title(GtkFileChooserButton *button) {
    GtkWidget *w = (GtkWidget *)button;
    return (w && w->text) ? w->text : "";
}
gint gtk_file_chooser_button_get_width_chars(GtkFileChooserButton *button) {
    GtkWidget *w = (GtkWidget *)button;
    return w ? w->layout_width : 20;
}
void gtk_file_chooser_button_set_width_chars(GtkFileChooserButton *button, gint n_chars) {
    GtkWidget *w = (GtkWidget *)button;
    if (w) { w->layout_width = n_chars; okgtk_request_redraw(w); }
}

/* Round-6 API: entry completion and icons */
void gtk_entry_set_completion(GtkEntry *entry, GtkEntryCompletion *completion) {
    GtkWidget *w = (GtkWidget *)entry;
    if (w) { w->entry_completion = completion; if (completion) completion->entry = w; }
}
GtkEntryCompletion *gtk_entry_get_completion(GtkEntry *entry) {
    GtkWidget *w = (GtkWidget *)entry;
    return w ? w->entry_completion : NULL;
}
static void entry_set_icon(GtkEntry *entry, GtkEntryIconPosition pos, const gchar *name) {
    GtkWidget *w = (GtkWidget *)entry;
    if (!w) return;
    if (pos == GTK_ENTRY_ICON_PRIMARY) set_string(&w->entry_icon_primary, name ? name : "");
    else set_string(&w->entry_icon_secondary, name ? name : "");
    okgtk_request_redraw(w);
}
void gtk_entry_set_icon_from_icon_name(GtkEntry *entry, GtkEntryIconPosition icon_pos, const gchar *icon_name) {
    entry_set_icon(entry, icon_pos, icon_name);
}
void gtk_entry_set_icon_from_pixbuf(GtkEntry *entry, GtkEntryIconPosition icon_pos, gpointer pixbuf) {
    (void)pixbuf;
    entry_set_icon(entry, icon_pos, "pixbuf");
}
void gtk_entry_set_icon_tooltip_text(GtkEntry *entry, GtkEntryIconPosition icon_pos, const gchar *tooltip) {
    (void)entry; (void)icon_pos; (void)tooltip;
}
gchar *gtk_entry_get_icon_name(GtkEntry *entry, GtkEntryIconPosition icon_pos) {
    GtkWidget *w = (GtkWidget *)entry;
    if (!w) return NULL;
    const char *n = icon_pos == GTK_ENTRY_ICON_PRIMARY ? w->entry_icon_primary : w->entry_icon_secondary;
    return n ? g_strdup(n) : NULL;
}
GtkImageType gtk_entry_get_icon_storage_type(GtkEntry *entry, GtkEntryIconPosition icon_pos) {
    GtkWidget *w = (GtkWidget *)entry;
    if (!w) return GTK_IMAGE_EMPTY;
    const char *n = icon_pos == GTK_ENTRY_ICON_PRIMARY ? w->entry_icon_primary : w->entry_icon_secondary;
    return (n && n[0]) ? GTK_IMAGE_ICON_NAME : GTK_IMAGE_EMPTY;
}
gboolean gtk_entry_get_icon_activatable(GtkEntry *entry, GtkEntryIconPosition icon_pos) {
    (void)icon_pos;
    GtkWidget *w = (GtkWidget *)entry;
    return (w && w->entry_icon_pos) ? TRUE : FALSE;
}
void gtk_entry_set_icon_activatable(GtkEntry *entry, GtkEntryIconPosition icon_pos, gboolean activatable) {
    (void)icon_pos;
    GtkWidget *w = (GtkWidget *)entry;
    if (w) w->entry_icon_pos = activatable ? 1 : 0;
}

/* Round-6 API: extra window helpers */
void gtk_window_set_transient_for(GtkWindow *window, GtkWindow *parent) {
    GtkWidget *w = (GtkWidget *)window;
    if (w) w->transient_for = (GtkWidget *)parent;
}
GtkWindow *gtk_window_get_transient_for(GtkWindow *window) {
    GtkWidget *w = (GtkWidget *)window;
    return w ? (GtkWindow *)w->transient_for : NULL;
}
gboolean gtk_window_get_modal(GtkWindow *window) {
    GtkWidget *w = (GtkWidget *)window;
    return w && w->window_modal ? TRUE : FALSE;
}
gboolean gtk_window_get_decorated(GtkWindow *window) {
    GtkWidget *w = (GtkWidget *)window;
    return w && w->decorated ? TRUE : FALSE;
}
void gtk_window_get_default_size(GtkWindow *window, gint *width, gint *height) {
    GtkWidget *w = (GtkWidget *)window;
    if (width) *width = w ? w->default_w : 0;
    if (height) *height = w ? w->default_h : 0;
}
void gtk_window_set_role(GtkWindow *window, const gchar *role) {
    GtkWidget *w = (GtkWidget *)window;
    if (w) set_string(&w->window_role, role ? role : "");
}
const gchar *gtk_window_get_role(GtkWindow *window) {
    GtkWidget *w = (GtkWidget *)window;
    return (w && w->window_role) ? w->window_role : "";
}
void gtk_window_set_icon_from_file(GtkWindow *window, const gchar *filename, GError **err) {
    (void)window; (void)filename; if (err) *err = NULL;
}
void gtk_window_set_auto_startup_notification(gboolean setting) { (void)setting; }

/* ------------------------------------------------------------------ */
/* Round 9: GtkWidget state & utility APIs                             */
/* ------------------------------------------------------------------ */
static GtkTextDirection g_widget_default_direction = GTK_TEXT_DIR_LTR;
static int g_widget_composite_depth = 0;

GType gtk_widget_get_type(void) { return GTK_TYPE_WIDGET; }
GType gtk_requisition_get_type(void) { return 2201; }
GtkRequisition *gtk_requisition_new(void) { return g_malloc0(sizeof(GtkRequisition)); }
GtkRequisition *gtk_requisition_copy(const GtkRequisition *r) {
    GtkRequisition *cp = g_malloc0(sizeof(GtkRequisition));
    if (r) *cp = *r;
    return cp;
}
void gtk_requisition_free(GtkRequisition *r) { g_free(r); }
GtkWidget *gtk_widget_new(GType type, const gchar *first_property_name, ...) {
    va_list ap;
    va_start(ap, first_property_name);
    gpointer obj = okgtk_object_new(type, first_property_name, ap);
    va_end(ap);
    return (GtkWidget *)obj;
}
GtkAlign gtk_widget_get_halign(GtkWidget *w) { return w ? w->halign : GTK_ALIGN_FILL; }
GtkAlign gtk_widget_get_valign(GtkWidget *w) { return w ? w->valign : GTK_ALIGN_FILL; }
gboolean gtk_widget_get_hexpand(GtkWidget *w) { return w && w->hexpand ? TRUE : FALSE; }
gboolean gtk_widget_get_vexpand(GtkWidget *w) { return w && w->vexpand ? TRUE : FALSE; }
gboolean gtk_widget_get_hexpand_set(GtkWidget *w) { return w && w->hexpand_set ? TRUE : FALSE; }
gboolean gtk_widget_get_vexpand_set(GtkWidget *w) { return w && w->vexpand_set ? TRUE : FALSE; }
void gtk_widget_set_hexpand_set(GtkWidget *w, gboolean set) { if (w) w->hexpand_set = set ? 1 : 0; }
void gtk_widget_set_vexpand_set(GtkWidget *w, gboolean set) { if (w) w->vexpand_set = set ? 1 : 0; }
gint gtk_widget_get_margin_start(GtkWidget *w) { return w ? w->margin_start : 0; }
gint gtk_widget_get_margin_end(GtkWidget *w) { return w ? w->margin_end : 0; }
gint gtk_widget_get_margin_top(GtkWidget *w) { return w ? w->margin_top : 0; }
gint gtk_widget_get_margin_bottom(GtkWidget *w) { return w ? w->margin_bottom : 0; }
gint gtk_widget_get_margin_left(GtkWidget *w) { return w ? w->margin_start : 0; }
gint gtk_widget_get_margin_right(GtkWidget *w) { return w ? w->margin_end : 0; }
gdouble gtk_widget_get_opacity(GtkWidget *w) { return w ? w->opacity : 0.0; }
const gchar *gtk_widget_get_name(GtkWidget *w) { return (w && w->widget_name) ? w->widget_name : "GtkWidget"; }
void gtk_widget_set_tooltip_markup(GtkWidget *w, const gchar *markup) {
    if (!w) return;
    set_string(&w->tooltip_markup, markup);
    g_free(w->tooltip_text); w->tooltip_text = NULL;
    w->has_tooltip = markup && markup[0] ? 1 : 0;
}
const gchar *gtk_widget_get_tooltip_text(GtkWidget *w) { return w ? w->tooltip_text : NULL; }
const gchar *gtk_widget_get_tooltip_markup(GtkWidget *w) { return w ? w->tooltip_markup : NULL; }
gboolean gtk_widget_get_has_tooltip(GtkWidget *w) { return w && w->has_tooltip ? TRUE : FALSE; }
void gtk_widget_set_has_tooltip(GtkWidget *w, gboolean has_tooltip) { if (w) w->has_tooltip = has_tooltip ? 1 : 0; }
GtkWindow *gtk_widget_get_tooltip_window(GtkWidget *w) { return (w && w->tooltip_window) ? (GtkWindow *)w->tooltip_window : NULL; }
void gtk_widget_set_tooltip_window(GtkWidget *w, GtkWindow *custom_window) { if (w) w->tooltip_window = (GtkWidget *)custom_window; }
void gtk_widget_trigger_tooltip_query(GtkWidget *w) { (void)w; }
gboolean gtk_widget_get_child_visible(GtkWidget *w) { return w && w->child_visible ? TRUE : FALSE; }
void gtk_widget_set_child_visible(GtkWidget *w, gboolean is_visible) {
    if (!w) return;
    w->child_visible = is_visible ? 1 : 0;
    okgtk_request_redraw(w);
}
gboolean gtk_widget_get_no_show_all(GtkWidget *w) { return w && w->no_show_all ? TRUE : FALSE; }
gboolean gtk_widget_get_can_default(GtkWidget *w) { return w && w->can_default ? TRUE : FALSE; }
gboolean gtk_widget_get_receives_default(GtkWidget *w) { return w && w->receives_default ? TRUE : FALSE; }
void gtk_widget_set_receives_default(GtkWidget *w, gboolean receives_default) { if (w) w->receives_default = receives_default ? 1 : 0; }
gboolean gtk_widget_has_default(GtkWidget *w) {
    if (!w) return FALSE;
    GtkWidget *top = okgtk_window_of(w);
    return top && top->default_widget == w;
}
gboolean gtk_widget_get_app_paintable(GtkWidget *w) { return w && w->app_paintable ? TRUE : FALSE; }
gboolean gtk_widget_get_focus_on_click(GtkWidget *w) { return w && w->focus_on_click ? TRUE : FALSE; }
GtkTextDirection gtk_widget_get_default_direction(void) { return g_widget_default_direction; }
void gtk_widget_set_default_direction(GtkTextDirection dir) { g_widget_default_direction = dir; }
GtkTextDirection gtk_widget_get_direction(GtkWidget *w) {
    if (w && w->direction) return (GtkTextDirection)w->direction;
    return g_widget_default_direction ? g_widget_default_direction : GTK_TEXT_DIR_LTR;
}
GtkStateFlags gtk_widget_get_state_flags(GtkWidget *w) {
    if (!w) return GTK_STATE_FLAG_NORMAL;
    guint f = w->state_flags;
    if (!w->sensitive) f |= GTK_STATE_FLAG_INSENSITIVE;
    if (w->okw && w->okw->focused) f |= GTK_STATE_FLAG_FOCUSED;
    return (GtkStateFlags)f;
}
void gtk_widget_set_state_flags(GtkWidget *w, GtkStateFlags flags, gboolean clear) {
    if (!w) return;
    if (clear) w->state_flags = (guint)flags;
    else w->state_flags |= (guint)flags;
    if (w->state_flags & GTK_STATE_FLAG_INSENSITIVE) {
        w->sensitive = 0;
    } else if (!(w->state_flags & GTK_STATE_FLAG_INSENSITIVE)) {
        w->sensitive = 1;
    }
    okgtk_request_redraw(w);
}
void gtk_widget_unset_state_flags(GtkWidget *w, GtkStateFlags flags) {
    if (!w) return;
    w->state_flags &= ~(guint)flags;
    if (!(w->state_flags & GTK_STATE_FLAG_INSENSITIVE)) w->sensitive = 1;
    okgtk_request_redraw(w);
}
GtkStateType gtk_widget_get_state(GtkWidget *w) {
    GtkStateFlags f = gtk_widget_get_state_flags(w);
    if (f & GTK_STATE_FLAG_INSENSITIVE) return GTK_STATE_INSENSITIVE;
    if (f & GTK_STATE_FLAG_INCONSISTENT) return GTK_STATE_INCONSISTENT;
    if (f & GTK_STATE_FLAG_SELECTED) return GTK_STATE_SELECTED;
    if (f & GTK_STATE_FLAG_ACTIVE) return GTK_STATE_ACTIVE;
    if (f & GTK_STATE_FLAG_PRELIGHT) return GTK_STATE_PRELIGHT;
    if (f & GTK_STATE_FLAG_FOCUSED) return GTK_STATE_FOCUSED;
    return GTK_STATE_NORMAL;
}
void gtk_widget_set_state(GtkWidget *w, GtkStateType state) {
    if (!w) return;
    guint f = 0;
    switch (state) {
        case GTK_STATE_ACTIVE: f = GTK_STATE_FLAG_ACTIVE; break;
        case GTK_STATE_PRELIGHT: f = GTK_STATE_FLAG_PRELIGHT; break;
        case GTK_STATE_SELECTED: f = GTK_STATE_FLAG_SELECTED; break;
        case GTK_STATE_INSENSITIVE: f = GTK_STATE_FLAG_INSENSITIVE; break;
        case GTK_STATE_INCONSISTENT: f = GTK_STATE_FLAG_INCONSISTENT; break;
        case GTK_STATE_FOCUSED: f = GTK_STATE_FLAG_FOCUSED; break;
        default: f = 0; break;
    }
    gtk_widget_set_state_flags(w, (GtkStateFlags)f, TRUE);
}
gint gtk_widget_get_events(GtkWidget *w) { return w ? (gint)w->events : 0; }
GdkEventMask gtk_widget_get_device_events(GtkWidget *w, GdkDevice *d) { (void)d; return w ? (GdkEventMask)w->device_events : 0; }
void gtk_widget_set_device_events(GtkWidget *w, GdkDevice *d, GdkEventMask events) { (void)d; if (w) w->device_events = (int)events; }
void gtk_widget_add_device_events(GtkWidget *w, GdkDevice *d, GdkEventMask events) { (void)d; if (w) w->device_events |= (int)events; }
gboolean gtk_widget_get_device_enabled(GtkWidget *w, GdkDevice *d) { (void)d; return w && w->device_enabled ? TRUE : FALSE; }
void gtk_widget_set_device_enabled(GtkWidget *w, GdkDevice *d, gboolean enabled) { (void)d; if (w) w->device_enabled = enabled ? 1 : 0; }
gboolean gtk_widget_get_realized(GtkWidget *w) {
    if (!w) return FALSE;
    return (w->realized || w->okw != NULL || (is_toplevel(w) && w->shown)) ? TRUE : FALSE;
}
gboolean gtk_widget_get_mapped(GtkWidget *w) { return w && (w->mapped || (w->visible && w->okw)) ? TRUE : FALSE; }
void gtk_widget_set_mapped(GtkWidget *w, gboolean mapped) { if (w) w->mapped = mapped ? 1 : 0; }
gboolean gtk_widget_is_drawable(GtkWidget *w) { return gtk_widget_get_mapped(w) && gtk_widget_get_realized(w); }
gboolean gtk_widget_is_toplevel(GtkWidget *w) { return w && is_toplevel(w); }
gboolean gtk_widget_is_composited(GtkWidget *w) { (void)w; return FALSE; }
gboolean gtk_widget_in_destruction(GtkWidget *w) { return w && w->closed ? TRUE : FALSE; }
gboolean gtk_widget_get_support_multidevice(GtkWidget *w) { return w && w->support_multidevice ? TRUE : FALSE; }
void gtk_widget_set_support_multidevice(GtkWidget *w, gboolean s) { if (w) w->support_multidevice = s ? 1 : 0; }
gboolean gtk_widget_get_double_buffered(GtkWidget *w) { return w && w->double_buffered ? TRUE : FALSE; }
gboolean gtk_widget_get_has_window(GtkWidget *w) { return w && w->has_window ? TRUE : FALSE; }
gboolean gtk_widget_get_redraw_on_allocate(GtkWidget *w) { return w && w->redraw_on_allocate ? TRUE : FALSE; }
void gtk_widget_set_redraw_on_allocate(GtkWidget *w, gboolean redraw) { if (w) w->redraw_on_allocate = redraw ? 1 : 0; }
void gtk_widget_map(GtkWidget *w) {
    if (!w) return;
    w->visible = 1;
    w->mapped = 1;
    w->realized = 1;
    gtk_widget_show(w);
}
void gtk_widget_unmap(GtkWidget *w) { if (w) { w->mapped = 0; gtk_widget_hide(w); } }
void gtk_widget_unrealize(GtkWidget *w) { if (w) { w->realized = 0; w->mapped = 0; } }
gint gtk_widget_get_scale_factor(GtkWidget *w) { (void)w; return 1; }
static int g_widget_display_dummy = 0;
GdkDisplay *gtk_widget_get_display(GtkWidget *w) {
    if (w && w->uictx) return gtk_clipboard_get_display(gtk_clipboard_get(GDK_SELECTION_CLIPBOARD));
    return (GdkDisplay *)&g_widget_display_dummy;
}
GdkScreen *gtk_widget_get_screen(GtkWidget *w) { (void)w; return (GdkScreen *)&g_widget_display_dummy; }
GtkSettings *gtk_widget_get_settings(GtkWidget *w) { (void)w; return NULL; }
GdkVisual *gtk_widget_get_visual(GtkWidget *w) { (void)w; return NULL; }
void gtk_widget_set_visual(GtkWidget *w, GdkVisual *visual) { (void)w; (void)visual; }
gboolean gtk_widget_has_screen(GtkWidget *w) { return w != NULL; }
GdkWindow *gtk_widget_get_parent_window(GtkWidget *w) { (void)w; return NULL; }
GdkWindow *gtk_widget_get_root_window(GtkWidget *w) { (void)w; return NULL; }
void gtk_widget_set_window(GtkWidget *w, GdkWindow *window) { (void)w; (void)window; }
GtkClipboard *gtk_widget_get_clipboard(GtkWidget *w, GdkAtom selection) { (void)w; return gtk_clipboard_get(selection); }
GdkFrameClock *gtk_widget_get_frame_clock(GtkWidget *w) { (void)w; return NULL; }
GdkModifierType gtk_widget_get_modifier_mask(GtkWidget *w, GdkModifierTypeIntent intent) { (void)w; (void)intent; return 0; }
void gtk_widget_get_pointer(GtkWidget *w, gint *x, gint *y) { (void)w; if (x) *x = 0; if (y) *y = 0; }
gboolean gtk_widget_get_preferred_size(GtkWidget *w, GtkRequisition *minimum_size, GtkRequisition *natural_size) {
    if (!w) return FALSE;
    okgtk_measure(w);
    if (minimum_size) { minimum_size->width = w->natural_w; minimum_size->height = w->natural_h; }
    if (natural_size) { natural_size->width = w->natural_w; natural_size->height = w->natural_h; }
    return TRUE;
}
void gtk_widget_get_preferred_width_for_height(GtkWidget *w, gint height, gint *minimum_width, gint *natural_width) {
    (void)height;
    gtk_widget_get_preferred_width(w, minimum_width, natural_width);
}
void gtk_widget_get_preferred_height_for_width(GtkWidget *w, gint width, gint *minimum_height, gint *natural_height) {
    (void)width;
    gtk_widget_get_preferred_height(w, minimum_height, natural_height);
}
void gtk_widget_get_preferred_height_and_baseline_for_width(GtkWidget *w, gint width, gint *minimum_height,
                                                            gint *natural_height, gint *minimum_baseline, gint *natural_baseline) {
    (void)width;
    gtk_widget_get_preferred_height(w, minimum_height, natural_height);
    if (minimum_baseline) *minimum_baseline = -1;
    if (natural_baseline) *natural_baseline = -1;
}
GtkSizeRequestMode gtk_widget_get_request_mode(GtkWidget *w) { (void)w; return GTK_SIZE_REQUEST_CONSTANT_SIZE; }
void gtk_widget_get_child_requisition(GtkWidget *w, GtkRequisition *r) {
    if (!r) return;
    if (!w) { r->width = r->height = 0; return; }
    okgtk_measure(w);
    r->width = w->natural_w; r->height = w->natural_h;
}
void gtk_widget_size_request(GtkWidget *w, GtkRequisition *r) { gtk_widget_get_child_requisition(w, r); }
gint gtk_widget_get_allocated_baseline(GtkWidget *w) { return w ? w->allocated_baseline : -1; }
void gtk_widget_get_allocated_size(GtkWidget *w, GtkAllocation *allocation, gint *baseline) {
    if (allocation) {
        if (w) { allocation->x = w->alloc_x; allocation->y = w->alloc_y; allocation->width = w->alloc_w; allocation->height = w->alloc_h; }
        else { allocation->x = allocation->y = allocation->width = allocation->height = 0; }
    }
    if (baseline) *baseline = w ? (w->allocated_baseline ? w->allocated_baseline : -1) : -1;
}
void gtk_widget_set_allocation(GtkWidget *w, const GtkAllocation *a) {
    if (!w || !a) return;
    w->alloc_x = a->x; w->alloc_y = a->y; w->alloc_w = a->width; w->alloc_h = a->height;
}
void gtk_widget_get_clip(GtkWidget *w, GdkRectangle *clip) {
    if (!clip) return;
    if (w && w->has_clip) *clip = w->clip_rect;
    else if (w) { clip->x = w->alloc_x; clip->y = w->alloc_y; clip->width = w->alloc_w; clip->height = w->alloc_h; }
    else { clip->x = clip->y = clip->width = clip->height = 0; }
}
void gtk_widget_set_clip(GtkWidget *w, const GdkRectangle *clip) {
    if (!w) return;
    if (clip) { w->clip_rect = *clip; w->has_clip = 1; }
    else w->has_clip = 0;
}
gboolean gtk_widget_intersect(GtkWidget *w, const GdkRectangle *area, GdkRectangle *intersection) {
    if (!w || !area) return FALSE;
    GdkRectangle r = { w->alloc_x, w->alloc_y, w->alloc_w, w->alloc_h };
    gint x1 = r.x > area->x ? r.x : area->x;
    gint y1 = r.y > area->y ? r.y : area->y;
    gint x2 = (r.x + r.width) < (area->x + area->width) ? (r.x + r.width) : (area->x + area->width);
    gint y2 = (r.y + r.height) < (area->y + area->height) ? (r.y + r.height) : (area->y + area->height);
    if (x1 >= x2 || y1 >= y2) return FALSE;
    if (intersection) { intersection->x = x1; intersection->y = y1; intersection->width = x2 - x1; intersection->height = y2 - y1; }
    return TRUE;
}
static void widget_abs_origin(GtkWidget *w, gdouble *ax, gdouble *ay) {
    gdouble x = 0, y = 0;
    for (GtkWidget *cur = w; cur; cur = cur->parent) { x += cur->alloc_x; y += cur->alloc_y; }
    *ax = x; *ay = y;
}
gboolean gtk_widget_translate_coordinates(GtkWidget *src, GtkWidget *dest, gdouble src_x, gdouble src_y,
                                          gdouble *dest_x, gdouble *dest_y) {
    if (!src) return FALSE;
    gdouble sx, sy, dx = 0, dy = 0;
    widget_abs_origin(src, &sx, &sy);
    if (dest) widget_abs_origin(dest, &dx, &dy);
    if (dest_x) *dest_x = sx + src_x - dx;
    if (dest_y) *dest_y = sy + src_y - dy;
    return TRUE;
}
gboolean gtk_widget_is_ancestor(GtkWidget *w, GtkWidget *ancestor) {
    if (!w || !ancestor) return FALSE;
    for (GtkWidget *cur = w->parent; cur; cur = cur->parent) if (cur == ancestor) return TRUE;
    return FALSE;
}
void gtk_widget_queue_draw_area(GtkWidget *w, gint x, gint y, gint width, gint height) {
    (void)x; (void)y; (void)width; (void)height;
    okgtk_request_redraw(w);
}
void gtk_widget_queue_draw_region(GtkWidget *w, const cairo_region_t *region) { (void)region; okgtk_request_redraw(w); }
void gtk_widget_queue_allocate(GtkWidget *w) { okgtk_request_redraw(w); }
void gtk_widget_queue_resize_no_redraw(GtkWidget *w) { (void)w; }
void gtk_widget_queue_compute_expand(GtkWidget *w) { (void)w; }
void gtk_widget_freeze_child_notify(GtkWidget *w) { (void)w; }
void gtk_widget_thaw_child_notify(GtkWidget *w) { (void)w; }
void gtk_widget_child_notify(GtkWidget *w, const gchar *child_property) { (void)w; (void)child_property; }
gboolean gtk_widget_activate(GtkWidget *w) {
    if (!w || !w->sensitive || !w->visible) return FALSE;
    if (w->kind == OKGTK_KIND_BUTTON || w->kind == OKGTK_KIND_TOGGLE_BUTTON ||
        w->kind == OKGTK_KIND_CHECK_BUTTON || w->kind == OKGTK_KIND_RADIO_BUTTON) {
        gtk_button_clicked((GtkButton *)w);
        return TRUE;
    }
    okgtk_emit_void((GObject *)w, "activate");
    return TRUE;
}
gboolean gtk_widget_can_activate_accel(GtkWidget *w, guint signal_id) { (void)signal_id; return w && w->sensitive && w->visible ? TRUE : FALSE; }
gboolean gtk_widget_child_focus(GtkWidget *w, GtkDirectionType direction) { (void)w; (void)direction; return FALSE; }
gboolean gtk_widget_keynav_failed(GtkWidget *w, GtkDirectionType direction) { (void)w; (void)direction; return FALSE; }
gboolean gtk_widget_mnemonic_activate(GtkWidget *w, gboolean group_cycling) {
    (void)group_cycling;
    return gtk_widget_activate(w);
}
void gtk_widget_error_bell(GtkWidget *w) { (void)w; }
gboolean gtk_widget_has_focus(GtkWidget *w) { return w && w->okw && w->okw->focused ? TRUE : FALSE; }
gboolean gtk_widget_is_focus(GtkWidget *w) { return gtk_widget_has_focus(w); }
gboolean gtk_widget_has_grab(GtkWidget *w) { (void)w; return FALSE; }
gboolean gtk_widget_has_visible_focus(GtkWidget *w) { return gtk_widget_has_focus(w); }
gboolean gtk_widget_event(GtkWidget *w, GdkEvent *event) { (void)w; (void)event; return FALSE; }
gboolean gtk_widget_send_expose(GtkWidget *w, GdkEvent *event) { (void)event; okgtk_request_redraw(w); return FALSE; }
gboolean gtk_widget_send_focus_change(GtkWidget *w, GdkEvent *event) { (void)w; (void)event; return FALSE; }
void gtk_widget_destroyed(GtkWidget *w, GtkWidget **widget_pointer) {
    if (widget_pointer && *widget_pointer == w) *widget_pointer = NULL;
}
PangoContext *gtk_widget_create_pango_context(GtkWidget *w) { (void)w; return NULL; }
PangoLayout *gtk_widget_create_pango_layout(GtkWidget *w, const gchar *text) { (void)w; (void)text; return NULL; }
PangoContext *gtk_widget_get_pango_context(GtkWidget *w) { (void)w; return NULL; }
PangoFontMap *gtk_widget_get_font_map(GtkWidget *w) { (void)w; return NULL; }
void gtk_widget_set_font_map(GtkWidget *w, PangoFontMap *font_map) { (void)w; (void)font_map; }
GtkWidgetPath *gtk_widget_get_path(GtkWidget *w) { (void)w; return NULL; }
void gtk_widget_reset_style(GtkWidget *w) { (void)w; }
void gtk_widget_style_get_property(GtkWidget *w, const gchar *property, GValue *value) { (void)w; (void)property; (void)value; }
void gtk_widget_style_get_valist(GtkWidget *w, const gchar *first_property_name, va_list var_args) {
    (void)w; (void)first_property_name; (void)var_args;
}
void gtk_widget_style_get(GtkWidget *w, const gchar *first_property_name, ...) { (void)w; (void)first_property_name; }
void gtk_widget_override_cursor(GtkWidget *w, GdkCursor *cursor, GdkCursor *secondary) { (void)w; (void)cursor; (void)secondary; }
void gtk_widget_override_symbolic_color(GtkWidget *w, const gchar *name, const GdkRGBA *color) { (void)w; (void)name; (void)color; }
void gtk_widget_set_accel_path(GtkWidget *w, const gchar *path, GtkAccelGroup *group) { (void)w; (void)path; (void)group; }
void gtk_widget_register_window(GtkWidget *w, GdkWindow *window) { (void)w; (void)window; }
void gtk_widget_unregister_window(GtkWidget *w, GdkWindow *window) { (void)w; (void)window; }
void gtk_widget_input_shape_combine_region(GtkWidget *w, const cairo_region_t *region) { (void)w; (void)region; }
void gtk_widget_shape_combine_region(GtkWidget *w, const cairo_region_t *region) { (void)w; (void)region; }
GtkWidget *gtk_widget_render_icon_pixbuf(GtkWidget *w, const gchar *stock_id, GtkIconSize size) {
    (void)w; (void)stock_id; (void)size;
    return NULL;
}
void gtk_widget_push_composite_child(void) { g_widget_composite_depth++; }
void gtk_widget_pop_composite_child(void) { if (g_widget_composite_depth > 0) g_widget_composite_depth--; }
gchar *gtk_widget_get_composite_name(GtkWidget *w) {
    if (!w) return NULL;
    return g_strdup(g_widget_composite_depth > 0 ? gtk_widget_get_name(w) : gtk_widget_get_name(w));
}
void gtk_widget_set_composite_name(GtkWidget *w, const gchar *name) { gtk_widget_set_name(w, name); }
