/* Round 14: icon theme / icon info / icon source / icon set / icon factory */
#include "gtk_internal.h"
#include <string.h>
#include <stdlib.h>

#define OK_ICON_SMALL 16
#define OK_ICON_DND 32
#define OK_ICON_BUTTON 16
#define OK_ICON_LARGE 48
#define OK_ICON_DIALOG 32
#define OK_ICON_MENU 16
#define OK_ICON_GTK 16
#define OK_ICON_GTK_BUTTON 16
#define OK_ICON_GTK_DIALOG 32
#define OK_ICON_GTK_DND 32
#define OK_ICON_GTK_MENU 16
#define OK_ICON_GTK_SMALL_TOOLBAR 16
#define OK_ICON_GTK_LARGE_TOOLBAR 24
#define OK_ICON_INVALID -1

struct _GtkIconSource {
    gchar *filename;
    gchar *icon_name;
    GdkPixbuf *pixbuf;
    GtkIconSize size;
    gboolean size_wc;
    GtkStateType state;
    gboolean state_wc;
    GtkTextDirection direction;
    gboolean dir_wc;
};
typedef struct _GtkIconSource GtkIconSource;

struct _GtkIconInfo {
    gchar *filename, *display_name, *icon_name;
    GdkPixbuf *pixbuf;
    GdkRectangle embedded;
    GdkPoint *points;
    gint n_points;
    gint base_size, base_scale;
    gboolean symbolic;
};
struct _GtkIconSet { GtkIconSource src; gint refs; };
struct _GtkIconFactory { GHashTable *map; gint refs; };
struct _GtkIconTheme {
    gchar **path;
    gint n_path;
    gchar *theme_name;
    GdkScreen *screen;
    gint refs;
    GHashTable *builtin;
};

static GtkIconTheme icon_default_theme = { NULL, 0, NULL, NULL, 1, NULL };
static GtkIconFactory *icon_default_factory;
static GHashTable *icon_factories;

GType gtk_icon_source_get_type(void) { return 0x1401; }
GtkIconSource *gtk_icon_source_new(void) { GtkIconSource *s = g_new0(GtkIconSource, 1); s->size = (GtkIconSize)1; s->state = GTK_STATE_NORMAL; s->direction = GTK_TEXT_DIR_LTR; return s; }
GtkIconSource *gtk_icon_source_copy(const GtkIconSource *s) {
    GtkIconSource *c = gtk_icon_source_new(); if (!s) return c;
    g_free(c->filename); g_free(c->icon_name); if (c->pixbuf) g_object_unref(c->pixbuf);
    *c = *s; c->filename = s->filename ? g_strdup(s->filename) : NULL; c->icon_name = s->icon_name ? g_strdup(s->icon_name) : NULL;
    if (c->pixbuf) g_object_ref(c->pixbuf); return c;
}
void gtk_icon_source_free(GtkIconSource *s) { if (!s) return; g_free(s->filename); g_free(s->icon_name); if (s->pixbuf) g_object_unref(s->pixbuf); g_free(s); }
void gtk_icon_source_set_filename(GtkIconSource *s, const gchar *f) { g_free(s->filename); s->filename = g_strdup(f); }
const gchar *gtk_icon_source_get_filename(const GtkIconSource *s) { return s ? s->filename : NULL; }
void gtk_icon_source_set_icon_name(GtkIconSource *s, const gchar *n) { g_free(s->icon_name); s->icon_name = g_strdup(n); }
const gchar *gtk_icon_source_get_icon_name(const GtkIconSource *s) { return s ? s->icon_name : NULL; }
void gtk_icon_source_set_pixbuf(GtkIconSource *s, GdkPixbuf *p) { if (s->pixbuf) g_object_unref(s->pixbuf); s->pixbuf = p ? g_object_ref(p) : NULL; }
GdkPixbuf *gtk_icon_source_get_pixbuf(const GtkIconSource *s) { return s ? s->pixbuf : NULL; }
void gtk_icon_source_set_size(GtkIconSource *s, GtkIconSize z) { s->size = z; }
GtkIconSize gtk_icon_source_get_size(const GtkIconSource *s) { return s ? s->size : OK_ICON_INVALID; }
void gtk_icon_source_set_size_wildcarded(GtkIconSource *s, gboolean v) { s->size_wc = v; }
gboolean gtk_icon_source_get_size_wildcarded(const GtkIconSource *s) { return s ? s->size_wc : FALSE; }
void gtk_icon_source_set_state(GtkIconSource *s, GtkStateType v) { s->state = v; }
GtkStateType gtk_icon_source_get_state(const GtkIconSource *s) { return s ? s->state : GTK_STATE_NORMAL; }
void gtk_icon_source_set_state_wildcarded(GtkIconSource *s, gboolean v) { s->state_wc = v; }
gboolean gtk_icon_source_get_state_wildcarded(const GtkIconSource *s) { return s ? s->state_wc : FALSE; }
void gtk_icon_source_set_direction(GtkIconSource *s, GtkTextDirection v) { s->direction = v; }
GtkTextDirection gtk_icon_source_get_direction(const GtkIconSource *s) { return s ? s->direction : GTK_TEXT_DIR_LTR; }
void gtk_icon_source_set_direction_wildcarded(GtkIconSource *s, gboolean v) { s->dir_wc = v; }
gboolean gtk_icon_source_get_direction_wildcarded(const GtkIconSource *s) { return s ? s->dir_wc : FALSE; }

GType gtk_icon_info_get_type(void) { return 0x1402; }
GtkIconInfo *gtk_icon_info_new_for_pixbuf(GtkIconTheme *t, GdkPixbuf *p) {
    (void)t; GtkIconInfo *i = g_new0(GtkIconInfo, 1); i->pixbuf = p ? g_object_ref(p) : NULL; i->base_size = 16; i->base_scale = 1; return i;
}
GtkIconInfo *gtk_icon_info_copy(GtkIconInfo *i) {
    if (!i) return NULL; GtkIconInfo *c = g_new0(GtkIconInfo, 1); *c = *i;
    c->filename = g_strdup(i->filename); c->display_name = g_strdup(i->display_name); c->icon_name = g_strdup(i->icon_name);
    if (c->pixbuf) g_object_ref(c->pixbuf);
    if (i->n_points) { c->points = g_new0(GdkPoint, i->n_points); memcpy(c->points, i->points, sizeof(GdkPoint) * i->n_points); } return c;
}
void gtk_icon_info_free(GtkIconInfo *i) { if (!i) return; g_free(i->filename); g_free(i->display_name); g_free(i->icon_name); g_free(i->points); if (i->pixbuf) g_object_unref(i->pixbuf); g_free(i); }
gchar *gtk_icon_info_get_filename(GtkIconInfo *i) { return i ? g_strdup(i->filename) : NULL; }
gchar *gtk_icon_info_get_display_name(GtkIconInfo *i) { return i ? g_strdup(i->display_name ? i->display_name : i->filename) : NULL; }
GdkPixbuf *gtk_icon_info_get_builtin_pixbuf(GtkIconInfo *i) { return i && i->pixbuf ? g_object_ref(i->pixbuf) : NULL; }
gboolean gtk_icon_info_get_embedded_rect(GtkIconInfo *i, GdkRectangle *r) { if (!i || !r) return FALSE; *r = i->embedded; return i->embedded.width > 0 || i->embedded.height > 0; }
gboolean gtk_icon_info_get_attach_points(GtkIconInfo *i, GdkPoint **p, gint *n) {
    if (p) *p = NULL; if (n) *n = 0; if (!i || i->n_points == 0) return FALSE;
    if (p) { *p = g_new0(GdkPoint, i->n_points); memcpy(*p, i->points, sizeof(GdkPoint) * i->n_points); } if (n) *n = i->n_points; return TRUE;
}
gint gtk_icon_info_get_base_size(GtkIconInfo *i) { return i ? i->base_size : 0; }
gint gtk_icon_info_get_base_scale(GtkIconInfo *i) { return i ? i->base_scale : 1; }
gboolean gtk_icon_info_is_symbolic(GtkIconInfo *i) { return i ? i->symbolic : FALSE; }
void gtk_icon_info_set_raw_coordinates(GtkIconInfo *i, gboolean v) { (void)i; (void)v; }
static GdkPixbuf *icon_make_pixbuf(GtkIconInfo *i) {
    if (!i) return NULL; if (i->pixbuf) return g_object_ref(i->pixbuf);
    GdkPixbuf *p = gdk_pixbuf_new(GDK_COLORSPACE_RGB, TRUE, 8, 16, 16); return p;
}
GdkPixbuf *gtk_icon_info_load_icon(GtkIconInfo *i, GError **err) { if (err) *err = NULL; return icon_make_pixbuf(i); }
GdkPixbuf *gtk_icon_info_load_symbolic(GtkIconInfo *i, const GdkRGBA *fg, const GdkRGBA *succ, const GdkRGBA *warn, const GdkRGBA *errc, gboolean *was_sym, GError **err) {
    (void)fg; (void)succ; (void)warn; (void)errc; (void)err; if (was_sym) *was_sym = i ? i->symbolic : FALSE; return icon_make_pixbuf(i);
}
GdkPixbuf *gtk_icon_info_load_symbolic_for_context(GtkIconInfo *i, GtkStyleContext *ctx, gboolean *was_sym, GError **err) { (void)ctx; return gtk_icon_info_load_symbolic(i, NULL, NULL, NULL, NULL, was_sym, err); }
GdkPixbuf *gtk_icon_info_load_symbolic_for_style(GtkIconInfo *i, GtkStyle *st, GtkStateType s, gboolean *was_sym, GError **err) { (void)st; (void)s; return gtk_icon_info_load_symbolic(i, NULL, NULL, NULL, NULL, was_sym, err); }
gpointer gtk_icon_info_load_surface(GtkIconInfo *i, gpointer display, GError **err) { (void)display; if (err) *err = NULL; return icon_make_pixbuf(i); }
typedef void (*OkIconAsyncCb)(gpointer source, gpointer res, gpointer data);
void gtk_icon_info_load_icon_async(GtkIconInfo *i, gpointer cancellable, gpointer cb, gpointer data) { (void)cancellable; if (cb) ((OkIconAsyncCb)cb)(i, i, data); }
GdkPixbuf *gtk_icon_info_load_icon_finish(GtkIconInfo *i, gpointer res, GError **err) { (void)res; return gtk_icon_info_load_icon(i, err); }
void gtk_icon_info_load_symbolic_async(GtkIconInfo *i, const GdkRGBA *fg, const GdkRGBA *succ, const GdkRGBA *warn, const GdkRGBA *errc, gpointer cancellable, gpointer cb, gpointer data) {
    (void)fg; (void)succ; (void)warn; (void)errc; (void)cancellable; if (cb) ((OkIconAsyncCb)cb)(i, i, data);
}
GdkPixbuf *gtk_icon_info_load_symbolic_finish(GtkIconInfo *i, gpointer res, gboolean *was_sym, GError **err) { (void)res; return gtk_icon_info_load_symbolic(i, NULL, NULL, NULL, NULL, was_sym, err); }
void gtk_icon_info_load_symbolic_for_context_async(GtkIconInfo *i, GtkStyleContext *ctx, gpointer cancellable, gpointer cb, gpointer data) { (void)ctx; (void)cancellable; if (cb) ((OkIconAsyncCb)cb)(i, i, data); }
GdkPixbuf *gtk_icon_info_load_symbolic_for_context_finish(GtkIconInfo *i, gpointer res, gboolean *was_sym, GError **err) { (void)res; return gtk_icon_info_load_symbolic(i, NULL, NULL, NULL, NULL, was_sym, err); }

static GHashTable *icon_size_names;
typedef struct { GtkIconSize id; gchar *name; } OkIconSizeRec;
static OkIconSizeRec icon_sizes[64]; static gint n_icon_sizes;
GtkIconSize gtk_icon_size_register(const gchar *name, gint w, gint h) {
    if (!icon_size_names) icon_size_names = g_hash_table_new(g_str_hash, g_str_equal);
    if (name && g_hash_table_lookup(icon_size_names, name)) return (int)(long)g_hash_table_lookup(icon_size_names, name);
    (void)w; (void)h; GtkIconSize id = n_icon_sizes < 64 ? ++n_icon_sizes : 1;
    if (n_icon_sizes < 64) { icon_sizes[n_icon_sizes-1].id = id; icon_sizes[n_icon_sizes-1].name = g_strdup(name); }
    if (name) g_hash_table_insert(icon_size_names, g_strdup(name), (gpointer)(long)id); return id;
}
void gtk_icon_size_register_alias(const gchar *alias, GtkIconSize target) { if (!icon_size_names) icon_size_names = g_hash_table_new(g_str_hash, g_str_equal); if (alias) g_hash_table_insert(icon_size_names, g_strdup(alias), (gpointer)(long)target); }
GtkIconSize gtk_icon_size_from_name(const gchar *name) { if (!name || !icon_size_names) return OK_ICON_INVALID; gpointer v = g_hash_table_lookup(icon_size_names, name); return v ? (GtkIconSize)(long)v : OK_ICON_INVALID; }
const gchar *gtk_icon_size_get_name(GtkIconSize id) { for (gint i = 0; i < n_icon_sizes; i++) if (icon_sizes[i].id == id) return icon_sizes[i].name; return NULL; }
gboolean gtk_icon_size_lookup(GtkIconSize id, gint *w, gint *h) {
    gint v = -1; switch (id) { case 1: v = 16; break; case 2: v = 24; break; case 3: v = 32; break; case 4: v = 48; break; case 5: v = 32; break; case 6: v = 16; break; default: v = -1; }
    if (v < 0) return FALSE; if (w) *w = v; if (h) *h = v; return TRUE;
}
gboolean gtk_icon_size_lookup_for_settings(gpointer settings, GtkIconSize id, gint *w, gint *h) { (void)settings; return gtk_icon_size_lookup(id, w, h); }

GType gtk_icon_set_get_type(void) { return 0x1403; }
GtkIconSet *gtk_icon_set_new(void) { GtkIconSet *s = g_new0(GtkIconSet, 1); s->refs = 1; s->src.size = (GtkIconSize)1; return s; }
GtkIconSet *gtk_icon_set_new_from_pixbuf(GdkPixbuf *p) { GtkIconSet *s = gtk_icon_set_new(); gtk_icon_source_set_pixbuf(&s->src, p); return s; }
GtkIconSet *gtk_icon_set_ref(GtkIconSet *s) { if (s) s->refs++; return s; }
void gtk_icon_set_unref(GtkIconSet *s) { if (s && --s->refs <= 0) { g_free(s->src.filename); g_free(s->src.icon_name); if (s->src.pixbuf) g_object_unref(s->src.pixbuf); g_free(s); } }
GtkIconSet *gtk_icon_set_copy(GtkIconSet *s) { if (!s) return NULL; GtkIconSet *c = gtk_icon_set_new(); c->src = s->src; c->src.filename = g_strdup(s->src.filename); c->src.icon_name = g_strdup(s->src.icon_name); if (c->src.pixbuf) g_object_ref(c->src.pixbuf); return c; }
void gtk_icon_set_add_source(GtkIconSet *s, const GtkIconSource *src) { if (s && src) { g_free(s->src.filename); g_free(s->src.icon_name); if (s->src.pixbuf) g_object_unref(s->src.pixbuf); s->src = *src; s->src.filename = g_strdup(src->filename); s->src.icon_name = g_strdup(src->icon_name); if (s->src.pixbuf) g_object_ref(s->src.pixbuf); } }
void gtk_icon_set_get_sizes(GtkIconSet *s, GtkIconSize **sz, gint *n) { if (sz) { *sz = g_new(GtkIconSize, 1); (*sz)[0] = s ? s->src.size : 1; } if (n) *n = 1; }
GdkPixbuf *gtk_icon_set_render_icon_pixbuf(GtkIconSet *s, GtkStyleContext *ctx, GtkIconSize size) {
    (void)ctx; (void)size; if (!s) return NULL;
    if (s->src.pixbuf) return g_object_ref(s->src.pixbuf);
    return gdk_pixbuf_new(GDK_COLORSPACE_RGB, TRUE, 8, 16, 16);
}
GdkPixbuf *gtk_icon_set_render_icon(GtkIconSet *s, GtkStyle *st, GtkTextDirection d, GtkStateType stt, GtkIconSize size, GtkWidget *w, const gchar *detail) { (void)st; (void)d; (void)stt; (void)w; (void)detail; return gtk_icon_set_render_icon_pixbuf(s, NULL, size); }
gpointer gtk_icon_set_render_icon_surface(GtkIconSet *s, GtkStyleContext *ctx, GtkIconSize size, gdouble scale, gpointer win, const gchar *detail, gpointer display) { (void)ctx; (void)size; (void)scale; (void)win; (void)detail; (void)display; return s ? (gpointer)gtk_icon_set_render_icon_pixbuf(s, NULL, size) : NULL; }

GType gtk_icon_factory_get_type(void) { return 0x1404; }
GtkIconFactory *gtk_icon_factory_new(void) { GtkIconFactory *f = g_new0(GtkIconFactory, 1); f->map = g_hash_table_new(g_str_hash, g_str_equal); f->refs = 1; return f; }
void gtk_icon_factory_add(GtkIconFactory *f, const gchar *id, GtkIconSet *s) { if (f && id && s) g_hash_table_insert(f->map, g_strdup(id), gtk_icon_set_ref(s)); }
GtkIconSet *gtk_icon_factory_lookup(GtkIconFactory *f, const gchar *id) { return (f && id) ? g_hash_table_lookup(f->map, id) : NULL; }
static void icon_factory_install(GtkIconFactory *f) {
    if (!icon_factories) icon_factories = g_hash_table_new(g_str_hash, g_str_equal);
    GList *keys = g_hash_table_get_keys(f->map); for (GList *l = keys; l; l = l->next) g_hash_table_insert(icon_factories, g_strdup(l->data), gtk_icon_set_ref(g_hash_table_lookup(f->map, l->data))); if (keys) g_list_free(keys);
}
void gtk_icon_factory_add_default(GtkIconFactory *f) { icon_factory_install(f); if (!icon_default_factory) icon_default_factory = f; }
void gtk_icon_factory_remove_default(GtkIconFactory *f) { (void)f; icon_default_factory = NULL; if (icon_factories) { g_hash_table_destroy(icon_factories); icon_factories = NULL; } }
GtkIconSet *gtk_icon_factory_lookup_default(const gchar *id) { return (icon_factories && id) ? g_hash_table_lookup(icon_factories, id) : NULL; }

GType gtk_icon_theme_get_type(void) { return 0x1405; }
GtkIconTheme *gtk_icon_theme_new(void) { GtkIconTheme *t = g_new0(GtkIconTheme, 1); t->refs = 1; return t; }
GtkIconTheme *gtk_icon_theme_get_default(void) { return &icon_default_theme; }
GtkIconTheme *gtk_icon_theme_get_for_screen(GdkScreen *screen) { (void)screen; return &icon_default_theme; }
void gtk_icon_theme_set_screen(GtkIconTheme *t, GdkScreen *screen) { if (t) t->screen = screen; }
void gtk_icon_theme_set_search_path(GtkIconTheme *t, const gchar *const *path, gint n) { if (!t) return; for (gint i = 0; i < t->n_path; i++) g_free(t->path[i]); g_free(t->path); t->n_path = n < 0 ? 0 : n; t->path = t->n_path ? g_new0(gchar *, t->n_path) : NULL; for (gint i = 0; i < t->n_path; i++) t->path[i] = g_strdup(path[i]); }
void gtk_icon_theme_get_search_path(GtkIconTheme *t, gchar ***path, gint *n) { if (path) *path = NULL; if (n) *n = 0; }
void gtk_icon_theme_append_search_path(GtkIconTheme *t, const gchar *p) { gtk_icon_theme_set_search_path(t, (const gchar *const *)&p, t ? t->n_path + 1 : 0); }
void gtk_icon_theme_prepend_search_path(GtkIconTheme *t, const gchar *p) { if (!t) return; gchar **np = g_new0(gchar *, t->n_path + 1); np[0] = g_strdup(p); for (gint i = 0; i < t->n_path; i++) np[i+1] = t->path[i]; g_free(t->path); t->path = np; t->n_path++; }
void gtk_icon_theme_add_resource_path(GtkIconTheme *t, const gchar *p) { (void)t; (void)p; }
void gtk_icon_theme_set_custom_theme(GtkIconTheme *t, const gchar *name) { if (!t) return; g_free(t->theme_name); t->theme_name = g_strdup(name); }
void gtk_icon_theme_add_builtin_icon(const gchar *name, gint size, GdkPixbuf *p) { (void)size; if (!icon_default_theme.builtin) icon_default_theme.builtin = g_hash_table_new(g_str_hash, g_str_equal); if (name && p) g_hash_table_insert(icon_default_theme.builtin, g_strdup(name), g_object_ref(p)); }
gboolean gtk_icon_theme_has_icon(GtkIconTheme *t, const gchar *name) { (void)t; return name && icon_default_theme.builtin && g_hash_table_lookup(icon_default_theme.builtin, name); }
gchar **gtk_icon_theme_list_icons(GtkIconTheme *t, const gchar *ctx) { (void)t; (void)ctx; return NULL; }
gchar **gtk_icon_theme_list_contexts(GtkIconTheme *t) { (void)t; return NULL; }
gchar *gtk_icon_theme_get_example_icon_name(GtkIconTheme *t) { (void)t; return NULL; }
gint *gtk_icon_theme_get_icon_sizes(GtkIconTheme *t, const gchar *n) { (void)t; (void)n; gint *s = g_new0(gint, 1); s[0] = 0; return s; }
gboolean gtk_icon_theme_rescan_if_needed(GtkIconTheme *t) { (void)t; return FALSE; }
GtkIconInfo *gtk_icon_theme_lookup_icon(GtkIconTheme *t, const gchar *name, gint size, gint flags) { return gtk_icon_theme_lookup_icon_for_scale(t, name, size, 1, flags); }
GtkIconInfo *gtk_icon_theme_lookup_icon_for_scale(GtkIconTheme *t, const gchar *name, gint size, gint scale, gint flags) {
    (void)flags; if (!name) return NULL; GtkIconInfo *i = g_new0(GtkIconInfo, 1); i->icon_name = g_strdup(name); i->display_name = g_strdup(name); i->filename = g_strdup(name); i->base_size = size > 0 ? size : 16; i->base_scale = scale > 0 ? scale : 1;
    if (t == NULL) t = &icon_default_theme;
    if (t->builtin && g_hash_table_lookup(t->builtin, name)) i->pixbuf = g_object_ref(g_hash_table_lookup(t->builtin, name));
    return i;
}
GtkIconInfo *gtk_icon_theme_lookup_by_gicon(GtkIconTheme *t, gpointer icon, gint size, gint flags) { (void)t; (void)icon; (void)size; (void)flags; return NULL; }
GtkIconInfo *gtk_icon_theme_lookup_by_gicon_for_scale(GtkIconTheme *t, gpointer icon, gint size, gint scale, gint flags) { (void)t; (void)icon; (void)size; (void)scale; (void)flags; return NULL; }
GdkPixbuf *gtk_icon_theme_load_icon(GtkIconTheme *t, const gchar *name, gint size, gint flags, GError **err) { GtkIconInfo *i = gtk_icon_theme_lookup_icon(t, name, size, flags); GdkPixbuf *p = gtk_icon_info_load_icon(i, err); gtk_icon_info_free(i); return p; }
GdkPixbuf *gtk_icon_theme_load_icon_for_scale(GtkIconTheme *t, const gchar *name, gint size, gint scale, gint flags, GError **err) { GtkIconInfo *i = gtk_icon_theme_lookup_icon_for_scale(t, name, size, scale, flags); GdkPixbuf *p = gtk_icon_info_load_icon(i, err); gtk_icon_info_free(i); return p; }
gpointer gtk_icon_theme_load_surface(GtkIconTheme *t, const gchar *name, gint size, gint scale, gpointer win, gint flags, GError **err) { (void)win; return gtk_icon_theme_load_icon_for_scale(t, name, size, scale, flags, err); }
GdkPixbuf *gtk_icon_theme_choose_icon(GtkIconTheme *t, const gchar **names, gint size, gint flags) { if (!names) return NULL; return gtk_icon_theme_load_icon(t, names[0], size, flags, NULL); }
GdkPixbuf *gtk_icon_theme_choose_icon_for_scale(GtkIconTheme *t, const gchar **names, gint size, gint scale, gint flags) { if (!names) return NULL; return gtk_icon_theme_load_icon_for_scale(t, names[0], size, scale, flags, NULL); }
guint gtk_icon_theme_error_quark(void) { return 0x4f4b49; }
