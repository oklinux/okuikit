/* Round 25: accelerators and accelerator map */
#include "gtk_internal.h"
#include <string.h>
#include <strings.h>

typedef struct OkAccelEntry { guint key; GdkModifierType mods; guint flags; gpointer closure; gchar *path; GtkAccelKey pub; } OkAccelEntry;
struct _GtkAccelGroup { GList *entries; gboolean locked; GdkModifierType mask; };
typedef struct OkAccelMapEntry { gchar *path; guint key; GdkModifierType mods; guint flags; gboolean locked; } OkAccelMapEntry;
static GList *ok_accel_map = NULL;
static GdkModifierType ok_default_mods = 0;
static OkAccelMapEntry *map_find(const gchar *path) { for (GList *l = ok_accel_map; l; l = l->next) { OkAccelMapEntry *e = l->data; if (g_strcmp0(e->path, path) == 0) return e; } return NULL; }
static void entry_free(gpointer p) { OkAccelEntry *e = p; if (e) { g_free(e->path); g_free(e); } }
GType gtk_accel_group_get_type(void) { return 0x2310; }
GtkAccelGroup *gtk_accel_group_new(void) { GtkAccelGroup *g = g_new0(GtkAccelGroup, 1); return g; }
gboolean gtk_accel_group_get_is_locked(GtkAccelGroup *g) { return g && g->locked; }
GdkModifierType gtk_accel_group_get_modifier_mask(GtkAccelGroup *g) { return g ? g->mask : 0; }
void gtk_accel_group_lock(GtkAccelGroup *g) { if (g) g->locked = TRUE; }
void gtk_accel_group_unlock(GtkAccelGroup *g) { if (g) g->locked = FALSE; }
void gtk_accel_group_connect(GtkAccelGroup *g, guint key, GdkModifierType mods, guint flags, GClosure *closure) { if (!g) return; OkAccelEntry *e = g_new0(OkAccelEntry, 1); e->key = key; e->mods = mods; e->flags = flags; e->closure = closure; g->entries = g_list_append(g->entries, e); }
void gtk_accel_group_connect_by_path(GtkAccelGroup *g, const gchar *path, GClosure *closure) { OkAccelMapEntry *m = map_find(path); if (m) { gtk_accel_group_connect(g, m->key, m->mods, m->flags, closure); if (g && g->entries) ((OkAccelEntry *)g_list_last(g->entries)->data)->path = g_strdup(path); } }
gboolean gtk_accel_group_disconnect(GtkAccelGroup *g, GClosure *closure) { if (!g) return FALSE; for (GList *l = g->entries; l; l = l->next) { OkAccelEntry *e = l->data; if (!closure || e->closure == closure) { g->entries = g_list_delete_link(g->entries, l); entry_free(e); return TRUE; } } return FALSE; }
gboolean gtk_accel_group_disconnect_key(GtkAccelGroup *g, guint key, GdkModifierType mods) { if (!g) return FALSE; for (GList *l = g->entries; l; l = l->next) { OkAccelEntry *e = l->data; if (e->key == key && e->mods == mods) { g->entries = g_list_delete_link(g->entries, l); entry_free(e); return TRUE; } } return FALSE; }
GtkAccelGroup *gtk_accel_group_from_accel_closure(GClosure *closure) { (void)closure; return NULL; }
GtkAccelKey *gtk_accel_group_find(GtkAccelGroup *g, GtkAccelGroupFindFunc find_func, gpointer data) { if (!g || !find_func) return NULL; for (GList *l = g->entries; l; l = l->next) { OkAccelEntry *e = l->data; e->pub.accel_key = e->key; e->pub.accel_mods = e->mods; e->pub.accel_flags = e->flags; if (find_func(&e->pub, (GClosure *)e->closure, data)) return &e->pub; } return NULL; }
GtkAccelGroupEntry *gtk_accel_group_query(GtkAccelGroup *g, guint key, GdkModifierType mods, guint *n_entries) { static GtkAccelGroupEntry qe; if (n_entries) *n_entries = 0; if (!g) return NULL; for (GList *l = g->entries; l; l = l->next) { OkAccelEntry *e = l->data; if (e->key == key && e->mods == mods) { qe.key.accel_key = e->key; qe.key.accel_mods = e->mods; qe.key.accel_flags = e->flags; qe.closure = (GClosure *)e->closure; qe.accel_path_quark = e->path ? g_quark_from_string(e->path) : 0; if (n_entries) *n_entries = 1; return &qe; } } return NULL; }
gboolean gtk_accel_groups_activate(GObject *object, guint key, GdkModifierType mods) { (void)object; (void)key; (void)mods; return FALSE; }
GSList *gtk_accel_groups_from_object(GObject *object) { (void)object; return NULL; }
gboolean gtk_accel_group_activate(GtkAccelGroup *g, GQuark quark, GObject *object, guint key, GdkModifierType mods) { (void)g; (void)quark; (void)object; (void)key; (void)mods; return FALSE; }
static guint named_key(const gchar *s) {
    if (!s || !*s) return 0; if (strlen(s) == 1) { char c = s[0]; if (c >= 'A' && c <= 'Z') c += 32; return (guint)(unsigned char)c; }
    if (strcasecmp(s, "space") == 0) return ' '; if (strcasecmp(s, "Return") == 0 || strcasecmp(s, "Enter") == 0) return 0xff0d;
    if (strcasecmp(s, "Escape") == 0) return 0xff1b; if (strcasecmp(s, "Tab") == 0) return 0xff09;
    if (strcasecmp(s, "BackSpace") == 0) return 0xff08; if (strcasecmp(s, "Delete") == 0) return 0xffff;
    if ((s[0] == 'F' || s[0] == 'f') && s[1] >= '1' && s[1] <= '9') return 0xffbe + (guint)(atoi(s + 1) - 1);
    return 0;
}
void gtk_accelerator_parse(const gchar *accel, guint *key, GdkModifierType *mods) { guint k = 0; GdkModifierType m = 0; const gchar *p = accel; if (p) { while (*p == '<') { const gchar *e = strchr(p, '>'); if (!e) break; size_t n = (size_t)(e - p - 1); if (n == 7 && strncasecmp(p + 1, "Control", 7) == 0) m |= GDK_CONTROL_MASK; else if (n == 5 && strncasecmp(p + 1, "Shift", 5) == 0) m |= GDK_SHIFT_MASK; else if (n == 3 && strncasecmp(p + 1, "Alt", 3) == 0) m |= GDK_MOD1_MASK; else if (n == 5 && strncasecmp(p + 1, "Super", 5) == 0) m |= (1 << 26); p = e + 1; } k = named_key(p); } if (key) *key = k; if (mods) *mods = m; }
void gtk_accelerator_parse_with_keycode(const gchar *accel, GdkDisplay *display, guint *key, guint **codes, GdkModifierType *mods) { (void)display; if (codes) *codes = NULL; gtk_accelerator_parse(accel, key, mods); }
gchar *gtk_accelerator_name(guint key, GdkModifierType mods) { GString *s = g_string_new(""); if (mods & GDK_CONTROL_MASK) g_string_append(s, "<Control>"); if (mods & GDK_SHIFT_MASK) g_string_append(s, "<Shift>"); if (mods & GDK_MOD1_MASK) g_string_append(s, "<Alt>"); if (mods & (1 << 26)) g_string_append(s, "<Super>"); if (key >= ' ' && key < 127) { char c = (char)key; g_string_append_c(s, (key >= 'A' && key <= 'Z') ? (char)(key + 32) : c); } else if (key == 0xff0d) g_string_append(s, "Return"); else if (key == 0xff1b) g_string_append(s, "Escape"); else if (key == 0xff09) g_string_append(s, "Tab"); else if (key == 0xff08) g_string_append(s, "BackSpace"); else if (key == 0xffff) g_string_append(s, "Delete"); else if (key >= 0xffbe && key <= 0xffc7) g_string_append_printf(s, "F%u", key - 0xffbd + 1); gchar *r = s->str; s->str = NULL; g_string_free(s, TRUE); return r; }
gchar *gtk_accelerator_name_with_keycode(GdkDisplay *d, guint key, guint code, GdkModifierType mods) { (void)d; (void)code; return gtk_accelerator_name(key, mods); }
gchar *gtk_accelerator_get_label(guint key, GdkModifierType mods) { if (mods & GDK_CONTROL_MASK) { gchar *k = gtk_accelerator_name(key, 0); gchar *r = g_strdup_printf("Ctrl+%s", k); g_free(k); return r; } return gtk_accelerator_name(key, mods); }
gchar *gtk_accelerator_get_label_with_keycode(GdkDisplay *d, guint key, guint code, GdkModifierType mods) { (void)d; (void)code; return gtk_accelerator_get_label(key, mods); }
gboolean gtk_accelerator_valid(guint key, GdkModifierType mods) { (void)mods; return key != 0; }
void gtk_accelerator_set_default_mod_mask(GdkModifierType mods) { ok_default_mods = mods; }
GdkModifierType gtk_accelerator_get_default_mod_mask(void) { return ok_default_mods ? ok_default_mods : (GDK_CONTROL_MASK | GDK_SHIFT_MASK | GDK_MOD1_MASK); }
GType gtk_accel_map_get_type(void) { return 0x2311; }
void gtk_accel_map_add_entry(const gchar *path, guint key, GdkModifierType mods) { if (!path) return; OkAccelMapEntry *e = map_find(path); if (!e) { e = g_new0(OkAccelMapEntry, 1); e->path = g_strdup(path); ok_accel_map = g_list_append(ok_accel_map, e); } e->key = key; e->mods = mods; e->flags = 0; }
gboolean gtk_accel_map_change_entry(const gchar *path, guint key, GdkModifierType mods, gboolean replace) { (void)replace; OkAccelMapEntry *e = map_find(path); if (!e) return FALSE; e->key = key; e->mods = mods; return TRUE; }
gboolean gtk_accel_map_lookup_entry(const gchar *path, GtkAccelKey *key) { OkAccelMapEntry *e = map_find(path); if (!e) return FALSE; if (key) { key->accel_key = e->key; key->accel_mods = e->mods; key->accel_flags = e->flags; } return TRUE; }
void gtk_accel_map_lock_path(const gchar *path) { OkAccelMapEntry *e = map_find(path); if (e) e->locked = TRUE; }
void gtk_accel_map_unlock_path(const gchar *path) { OkAccelMapEntry *e = map_find(path); if (e) e->locked = FALSE; }
void gtk_accel_map_load(const gchar *file) { (void)file; }
void gtk_accel_map_load_fd(gint fd) { (void)fd; }
void gtk_accel_map_load_scanner(gpointer scanner) { (void)scanner; }
void gtk_accel_map_save(const gchar *file) { (void)file; }
void gtk_accel_map_save_fd(gint fd) { (void)fd; }
void gtk_accel_map_add_filter(const gchar *filter) { (void)filter; }
void gtk_accel_map_foreach(gpointer data, GtkAccelMapForeach fn) { if (fn) for (GList *l = ok_accel_map; l; l = l->next) { OkAccelMapEntry *e = l->data; fn(data, e->path, e->key, e->mods, FALSE); } }
void gtk_accel_map_foreach_unfiltered(gpointer data, GtkAccelMapForeach fn) { gtk_accel_map_foreach(data, fn); }
gpointer gtk_accel_map_get(void) { return NULL; }
GType gtk_accel_label_get_type(void) { return 0x2312; }
GtkWidget *gtk_accel_label_new(const gchar *string) { return gtk_label_new(string); }
gboolean gtk_accel_label_get_accel_width(GtkAccelLabel *w) { (void)w; return 0; }
void gtk_accel_label_set_accel(GtkAccelLabel *w, guint key, GdkModifierType mods) { GtkWidget *x = (GtkWidget *)w; if (x) { x->accel_label_key = key; x->accel_label_mods = mods; } }
GtkWidget *gtk_accel_label_get_accel_widget(GtkAccelLabel *w) { GtkWidget *x = (GtkWidget *)w; return x ? x->accel_label_widget : NULL; }
void gtk_accel_label_set_accel_widget(GtkAccelLabel *w, GtkWidget *widget) { GtkWidget *x = (GtkWidget *)w; if (x) x->accel_label_widget = widget; }
void gtk_accel_label_set_accel_closure(GtkAccelLabel *w, GClosure *closure) { (void)w; (void)closure; }
guint gtk_accel_label_get_accel(GtkAccelLabel *w, GdkModifierType *mods) { GtkWidget *x = (GtkWidget *)w; if (!x) { if (mods) *mods = 0; return 0; } if (mods) *mods = x->accel_label_mods; return x->accel_label_key; }
void gtk_accel_label_refetch(GtkAccelLabel *w) { (void)w; }
