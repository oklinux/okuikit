/* Round 16: recent manager, recent info and recent filter */
#include "gtk_internal.h"
#include <string.h>
#include <stdlib.h>
#include <time.h>

typedef struct _GtkRecentData {
    gchar *display_name; gchar *description; gchar *mime_type; gchar *app_name; gchar *app_exec;
    gchar **groups; gboolean is_private;
} GtkRecentData;
struct _GtkRecentInfo {
    gchar *uri, *display_name, *description, *mime_type, *app_name, *icon_name;
    gchar **groups; gint n_groups;
    time_t added, modified, visited;
    gboolean is_private;
    gint refs;
};
typedef struct _GtkRecentInfo GtkRecentInfo;
struct _GtkRecentManager { GHashTable *items; gint refs; };
typedef struct _GtkRecentManager GtkRecentManager;
struct _GtkRecentFilter { gchar *name; GtkRecentFilterFlags needed; gint age; gint refs; };
typedef struct _GtkRecentFilter GtkRecentFilter;

static GtkRecentManager recent_default = { NULL, 1 };
static GtkRecentInfo *ri_ref(GtkRecentInfo *i) { if (i) i->refs++; return i; }
static void ri_free(GtkRecentInfo *i) {
    if (!i) return; g_free(i->uri); g_free(i->display_name); g_free(i->description); g_free(i->mime_type); g_free(i->app_name); g_free(i->icon_name);
    if (i->groups) { for (gint x = 0; x < i->n_groups; x++) g_free(i->groups[x]); g_free(i->groups); } g_free(i);
}
static GtkRecentInfo *ri_new(const gchar *uri) {
    GtkRecentInfo *i = g_new0(GtkRecentInfo, 1); i->refs = 1; i->uri = g_strdup(uri);
    const gchar *base = uri ? strrchr(uri, '/') : NULL; i->display_name = g_strdup(base ? base + 1 : (uri ? uri : ""));
    i->description = g_strdup(""); i->mime_type = g_strdup("application/octet-stream"); i->app_name = g_strdup(""); i->icon_name = g_strdup("text-x-generic");
    i->added = i->modified = i->visited = time(NULL); return i;
}
static GtkRecentInfo *ri_copy_new(GtkRecentInfo *i) {
    if (!i) return NULL; GtkRecentInfo *c = ri_new(i->uri);
    g_free(c->display_name); c->display_name = g_strdup(i->display_name); g_free(c->description); c->description = g_strdup(i->description);
    g_free(c->mime_type); c->mime_type = g_strdup(i->mime_type); g_free(c->app_name); c->app_name = g_strdup(i->app_name); g_free(c->icon_name); c->icon_name = g_strdup(i->icon_name);
    c->added = i->added; c->modified = i->modified; c->visited = i->visited; c->is_private = i->is_private;
    c->n_groups = i->n_groups; c->groups = c->n_groups ? g_new0(gchar *, c->n_groups) : NULL;
    for (gint x = 0; x < c->n_groups; x++) c->groups[x] = g_strdup(i->groups[x]); return c;
}
static void ri_unref(GtkRecentInfo *i) { if (!i) return; if (--i->refs <= 0) ri_free(i); }
static void rm_init(GtkRecentManager *m) { if (!m->items) m->items = g_hash_table_new_full(g_str_hash, g_str_equal, g_free, (GDestroyNotify)ri_unref); }
guint gtk_recent_manager_error_quark(void) { return 0x4f4b52; }
GType gtk_recent_manager_get_type(void) { return 0x1601; }
GType gtk_recent_info_get_type(void) { return 0x1602; }
GType gtk_recent_filter_get_type(void) { return 0x1603; }
guint gtk_recent_chooser_error_quark(void) { return 0x4f4b51; }

GtkRecentManager *gtk_recent_manager_new(void) { GtkRecentManager *m = g_new0(GtkRecentManager, 1); m->refs = 1; rm_init(m); return m; }
GtkRecentManager *gtk_recent_manager_get_default(void) { rm_init(&recent_default); return &recent_default; }
gboolean gtk_recent_manager_add_item(GtkRecentManager *m, const gchar *uri) {
    if (!uri) return FALSE; if (!m) m = gtk_recent_manager_get_default(); rm_init(m);
    GtkRecentInfo *i = ri_new(uri); g_hash_table_insert(m->items, g_strdup(uri), i); return TRUE;
}
gboolean gtk_recent_manager_add_full(GtkRecentManager *m, const gchar *uri, const GtkRecentData *data) {
    if (!uri) return FALSE; if (!m) m = gtk_recent_manager_get_default(); rm_init(m);
    GtkRecentInfo *i = ri_new(uri); if (data) {
        g_free(i->display_name); i->display_name = g_strdup(data->display_name ? data->display_name : uri);
        g_free(i->description); i->description = g_strdup(data->description ? data->description : "");
        g_free(i->mime_type); i->mime_type = g_strdup(data->mime_type ? data->mime_type : "application/octet-stream");
        g_free(i->app_name); i->app_name = g_strdup(data->app_name ? data->app_name : ""); i->is_private = data->is_private;
        if (data->groups) { gint n = 0; while (data->groups[n]) n++; i->n_groups = n; i->groups = n ? g_new0(gchar *, n) : NULL; for (gint x = 0; x < n; x++) i->groups[x] = g_strdup(data->groups[x]); }
    }
    g_hash_table_insert(m->items, g_strdup(uri), i); return TRUE;
}
gboolean gtk_recent_manager_remove_item(GtkRecentManager *m, const gchar *uri, GError **err) { if (err) *err = NULL; if (!m || !uri) return FALSE; rm_init(m); return g_hash_table_remove(m->items, uri); }
GtkRecentInfo *gtk_recent_manager_lookup_item(GtkRecentManager *m, const gchar *uri, GError **err) { if (err) *err = NULL; if (!m || !uri) return NULL; rm_init(m); GtkRecentInfo *i = g_hash_table_lookup(m->items, uri); return i ? gtk_recent_info_ref(i) : NULL; }
gboolean gtk_recent_manager_has_item(GtkRecentManager *m, const gchar *uri) { if (!m || !uri) return FALSE; rm_init(m); return g_hash_table_lookup(m->items, uri) != NULL; }
gboolean gtk_recent_manager_move_item(GtkRecentManager *m, const gchar *uri, const gchar *new_uri, GError **err) {
    if (err) *err = NULL; if (!m || !uri || !new_uri) return FALSE; rm_init(m);
    GtkRecentInfo *old = g_hash_table_lookup(m->items, uri); if (!old) return FALSE;
    GtkRecentInfo *ni = ri_copy_new(old); g_free(ni->uri); ni->uri = g_strdup(new_uri);
    g_hash_table_insert(m->items, g_strdup(new_uri), ni); g_hash_table_remove(m->items, uri); return TRUE;
}
static void rm_collect_cb(gpointer k, gpointer v, gpointer d) { (void)k; GList **l = d; *l = g_list_prepend(*l, ri_copy_new(v)); }
GList *gtk_recent_manager_get_items(GtkRecentManager *m) { if (!m) m = gtk_recent_manager_get_default(); rm_init(m); GList *l = NULL; g_hash_table_foreach(m->items, rm_collect_cb, &l); return l; }
static void rm_count_cb(gpointer k, gpointer v, gpointer d) { (void)k; (void)v; (*(gint *)d)++; }
gint gtk_recent_manager_purge_items(GtkRecentManager *m, GError **err) { if (err) *err = NULL; if (!m) return 0; gint n = 0; if (m->items) { g_hash_table_foreach(m->items, rm_count_cb, &n); GHashTable *old = m->items; m->items = g_hash_table_new_full(g_str_hash, g_str_equal, g_free, (GDestroyNotify)ri_unref); g_hash_table_destroy(old); } return n; }
GtkRecentInfo *gtk_recent_info_ref(GtkRecentInfo *i) { return ri_ref(i); }
void gtk_recent_info_unref(GtkRecentInfo *i) { ri_unref(i); }
const gchar *gtk_recent_info_get_uri(GtkRecentInfo *i) { return i ? i->uri : NULL; }
const gchar *gtk_recent_info_get_display_name(GtkRecentInfo *i) { return i ? i->display_name : NULL; }
const gchar *gtk_recent_info_get_description(GtkRecentInfo *i) { return i ? i->description : NULL; }
const gchar *gtk_recent_info_get_mime_type(GtkRecentInfo *i) { return i ? i->mime_type : NULL; }
time_t gtk_recent_info_get_added(GtkRecentInfo *i) { return i ? i->added : 0; }
time_t gtk_recent_info_get_modified(GtkRecentInfo *i) { return i ? i->modified : 0; }
time_t gtk_recent_info_get_visited(GtkRecentInfo *i) { return i ? i->visited : 0; }
gboolean gtk_recent_info_get_private_hint(GtkRecentInfo *i) { return i ? i->is_private : FALSE; }
gboolean gtk_recent_info_get_application_info(GtkRecentInfo *i, const gchar *app, const gchar **exec, guint *count, time_t *stamp) {
    if (!i || !app || g_strcmp0(app, i->app_name)) return FALSE;
    if (exec) *exec = i->app_name; if (count) *count = 1; if (stamp) *stamp = i->visited; return TRUE;
}
gpointer gtk_recent_info_create_app_info(GtkRecentInfo *i, const gchar *app, GError **err) { (void)i; (void)app; if (err) *err = NULL; return NULL; }
gchar **gtk_recent_info_get_applications(GtkRecentInfo *i, gsize *n) { if (n) *n = 0; if (!i) return NULL; return g_new0(gchar *, 1); }
gchar *gtk_recent_info_last_application(GtkRecentInfo *i) { return i ? g_strdup(i->app_name) : NULL; }
gboolean gtk_recent_info_has_application(GtkRecentInfo *i, const gchar *app) { return i && app && g_strcmp0(app, i->app_name) == 0; }
gchar **gtk_recent_info_get_groups(GtkRecentInfo *i, gsize *n) { if (n) *n = i ? i->n_groups : 0; if (!i || !i->n_groups) return NULL; gchar **g = g_new0(gchar *, i->n_groups + 1); for (gint x = 0; x < i->n_groups; x++) g[x] = g_strdup(i->groups[x]); return g; }
gboolean gtk_recent_info_has_group(GtkRecentInfo *i, const gchar *group) { if (!i || !group) return FALSE; for (gint x = 0; x < i->n_groups; x++) if (!strcmp(i->groups[x], group)) return TRUE; return FALSE; }
GdkPixbuf *gtk_recent_info_get_icon(GtkRecentInfo *i, gint size) { (void)i; return gdk_pixbuf_new(GDK_COLORSPACE_RGB, TRUE, 8, size > 0 ? size : 16, size > 0 ? size : 16); }
gpointer gtk_recent_info_get_gicon(GtkRecentInfo *i) { (void)i; return NULL; }
gchar *gtk_recent_info_get_short_name(GtkRecentInfo *i) { return i ? g_strdup(i->display_name) : NULL; }
gchar *gtk_recent_info_get_uri_display(GtkRecentInfo *i) { return i ? g_strdup(i->uri) : NULL; }
gint gtk_recent_info_get_age(GtkRecentInfo *i) { return i ? (gint)(time(NULL) - i->visited) : -1; }
gboolean gtk_recent_info_is_local(GtkRecentInfo *i) { return i && i->uri && (!strncmp(i->uri, "file:", 5) || strchr(i->uri, ':') == NULL); }
gboolean gtk_recent_info_exists(GtkRecentInfo *i) { return i && i->uri && i->uri[0]; }
gboolean gtk_recent_info_match(GtkRecentInfo *a, GtkRecentInfo *b) { return a && b && g_strcmp0(a->uri, b->uri) == 0; }

GtkRecentFilter *gtk_recent_filter_new(void) { GtkRecentFilter *f = g_new0(GtkRecentFilter, 1); f->refs = 1; f->age = 0; return f; }
void gtk_recent_filter_set_name(GtkRecentFilter *f, const gchar *n) { if (!f) return; g_free(f->name); f->name = g_strdup(n); }
const gchar *gtk_recent_filter_get_name(GtkRecentFilter *f) { return f ? f->name : NULL; }
#define RF_ADD(name, flag) void gtk_recent_filter_add_##name(GtkRecentFilter *f, const gchar *v) { (void)v; if (f) f->needed |= (flag); }
RF_ADD(mime_type, 1 << 1)
RF_ADD(pattern, 1 << 0)
RF_ADD(application, 1 << 3)
RF_ADD(group, 1 << 4)
void gtk_recent_filter_add_pixbuf_formats(GtkRecentFilter *f) { if (f) f->needed |= (1 << 6); }
void gtk_recent_filter_add_age(GtkRecentFilter *f, gint days) { if (f) { f->needed |= (1 << 5); f->age = days; } }
void gtk_recent_filter_add_custom(GtkRecentFilter *f, GtkRecentFilterFlags needed, gpointer fn, gpointer data, gpointer notify) { (void)fn; (void)data; (void)notify; if (f) f->needed |= needed; }
GtkRecentFilterFlags gtk_recent_filter_get_needed(GtkRecentFilter *f) { return f ? f->needed : 0; }
gboolean gtk_recent_filter_filter(GtkRecentFilter *f, const GtkRecentFilterInfo *info) {
    if (!f) return TRUE; if (!info) return FALSE;
    if (f->age > 0 && info->age > f->age) return FALSE; return TRUE;
}
GtkRecentFilter *gtk_recent_filter_ref(GtkRecentFilter *f) { if (f) f->refs++; return f; }
void gtk_recent_filter_unref(GtkRecentFilter *f) { if (f && --f->refs <= 0) { g_free(f->name); g_free(f); } }
