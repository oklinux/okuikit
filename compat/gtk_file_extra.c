/* Round 23: file chooser and file filter extras */
#include "gtk_internal.h"
#include <string.h>
struct _GtkFileChooserNative { GObject parent_instance; char *title, *accept_label, *cancel_label; int action, modal, visible; GtkWindow *transient; };
typedef struct _GtkFileChooserNative GtkFileChooserNative;
GType gtk_file_chooser_get_type(void) { return 0x2301; }
GType gtk_file_chooser_dialog_get_type(void) { return 0x2302; }
GType gtk_file_chooser_button_get_type(void) { return 0x2303; }
GType gtk_file_chooser_widget_get_type(void) { return 0x2304; }
GType gtk_file_chooser_native_get_type(void) { return 0x2305; }
GType gtk_file_filter_get_type(void) { return 0x2306; }
guint gtk_file_chooser_error_quark(void) { return 0x4f4b46; }
static GtkWidget *fw(gpointer p) { return (GtkWidget *)p; }
static void fstr(char **p, const char *v) { if (!p) return; g_free(*p); *p = g_strdup(v ? v : ""); }
void gtk_file_chooser_add_choice(GtkFileChooser *c, const gchar *id, const gchar *label, const gchar **opts, const gchar **names) { (void)c; (void)id; (void)label; (void)opts; (void)names; }
void gtk_file_chooser_remove_choice(GtkFileChooser *c, const gchar *id) { (void)c; (void)id; }
gchar *gtk_file_chooser_get_choice(GtkFileChooser *c, const gchar *id) { (void)c; (void)id; return NULL; }
void gtk_file_chooser_set_choice(GtkFileChooser *c, const gchar *id, const gchar *v) { (void)c; (void)id; (void)v; }
gboolean gtk_file_chooser_add_shortcut_folder(GtkFileChooser *c, const gchar *folder, GError **e) { (void)c; (void)folder; if (e) *e = NULL; return TRUE; }
gboolean gtk_file_chooser_add_shortcut_folder_uri(GtkFileChooser *c, const gchar *uri, GError **e) { (void)c; (void)uri; if (e) *e = NULL; return TRUE; }
GSList *gtk_file_chooser_list_shortcut_folders(GtkFileChooser *c) { (void)c; return NULL; }
GSList *gtk_file_chooser_list_shortcut_folder_uris(GtkFileChooser *c) { (void)c; return NULL; }
gboolean gtk_file_chooser_remove_shortcut_folder(GtkFileChooser *c, const gchar *folder, GError **e) { (void)c; (void)folder; if (e) *e = NULL; return TRUE; }
gboolean gtk_file_chooser_remove_shortcut_folder_uri(GtkFileChooser *c, const gchar *uri, GError **e) { (void)c; (void)uri; if (e) *e = NULL; return TRUE; }
gboolean gtk_file_chooser_button_get_focus_on_click(GtkFileChooserButton *b) { return b ? fw(b)->can_focus != 0 : FALSE; }
void gtk_file_chooser_button_set_focus_on_click(GtkFileChooserButton *b, gboolean v) { if (b) fw(b)->can_focus = v ? 1 : 0; }
GtkFileChooserAction gtk_file_chooser_get_action(GtkFileChooser *c) { return c ? (GtkFileChooserAction)fw(c)->chooser_action : GTK_FILE_CHOOSER_ACTION_OPEN; }
void gtk_file_chooser_set_action(GtkFileChooser *c, GtkFileChooserAction a) { if (c) fw(c)->chooser_action = (int)a; }
gboolean gtk_file_chooser_get_create_folders(GtkFileChooser *c) { return c && fw(c)->chooser_create_folders; }
void gtk_file_chooser_set_create_folders(GtkFileChooser *c, gboolean v) { if (c) fw(c)->chooser_create_folders = v ? 1 : 0; }
gpointer gtk_file_chooser_get_current_folder_file(GtkFileChooser *c) { (void)c; return NULL; }
gboolean gtk_file_chooser_set_current_folder_file(GtkFileChooser *c, gpointer file, GError **e) { (void)c; (void)file; if (e) *e = NULL; return FALSE; }
gchar *gtk_file_chooser_get_current_folder_uri(GtkFileChooser *c) { GtkWidget *w = fw(c); return w ? g_strdup_printf("file://%s", w->chooser_folder ? w->chooser_folder : "/") : NULL; }
gboolean gtk_file_chooser_set_current_folder_uri(GtkFileChooser *c, const gchar *uri) {
    if (!c || !uri) return FALSE; const char *p = !strncmp(uri, "file://", 7) ? uri + 7 : uri; gtk_file_chooser_set_current_folder(c, p); return TRUE;
}
gboolean gtk_file_chooser_get_do_overwrite_confirmation(GtkFileChooser *c) { return c && fw(c)->chooser_do_overwrite; }
void gtk_file_chooser_set_do_overwrite_confirmation(GtkFileChooser *c, gboolean v) { if (c) fw(c)->chooser_do_overwrite = v ? 1 : 0; }
GtkWidget *gtk_file_chooser_get_extra_widget(GtkFileChooser *c) { return c ? fw(c)->chooser_extra : NULL; }
void gtk_file_chooser_set_extra_widget(GtkFileChooser *c, GtkWidget *w) { if (c) fw(c)->chooser_extra = w; }
gpointer gtk_file_chooser_get_file(GtkFileChooser *c) { (void)c; return NULL; }
gboolean gtk_file_chooser_set_file(GtkFileChooser *c, gpointer file, GError **e) { (void)c; (void)file; if (e) *e = NULL; return FALSE; }
GSList *gtk_file_chooser_get_files(GtkFileChooser *c) { (void)c; return NULL; }
gpointer gtk_file_chooser_get_preview_file(GtkFileChooser *c) { (void)c; return NULL; }
gchar *gtk_file_chooser_get_preview_filename(GtkFileChooser *c) { (void)c; return NULL; }
gchar *gtk_file_chooser_get_preview_uri(GtkFileChooser *c) { (void)c; return NULL; }
GtkWidget *gtk_file_chooser_get_preview_widget(GtkFileChooser *c) { return c ? fw(c)->chooser_preview : NULL; }
void gtk_file_chooser_set_preview_widget(GtkFileChooser *c, GtkWidget *w) { if (c) fw(c)->chooser_preview = w; }
gboolean gtk_file_chooser_get_preview_widget_active(GtkFileChooser *c) { return c && fw(c)->chooser_preview_active; }
void gtk_file_chooser_set_preview_widget_active(GtkFileChooser *c, gboolean v) { if (c) fw(c)->chooser_preview_active = v ? 1 : 0; }
gboolean gtk_file_chooser_get_show_hidden(GtkFileChooser *c) { return c && fw(c)->chooser_show_hidden; }
void gtk_file_chooser_set_show_hidden(GtkFileChooser *c, gboolean v) { if (c) fw(c)->chooser_show_hidden = v ? 1 : 0; }
gboolean gtk_file_chooser_get_use_preview_label(GtkFileChooser *c) { return c && fw(c)->chooser_use_preview_label; }
void gtk_file_chooser_set_use_preview_label(GtkFileChooser *c, gboolean v) { if (c) fw(c)->chooser_use_preview_label = v ? 1 : 0; }
gchar *gtk_file_chooser_get_uri(GtkFileChooser *c) {
    GtkWidget *w = fw(c); if (!w) return NULL; if (w->chooser_uri) return g_strdup(w->chooser_uri);
    if (w->chooser_name && w->chooser_name[0]) return g_strdup_printf("file://%s", w->chooser_name); return g_strdup("");
}
GSList *gtk_file_chooser_get_uris(GtkFileChooser *c) { gchar *u = gtk_file_chooser_get_uri(c); GSList *l = NULL; if (u && u[0]) l = g_slist_append(l, u); else g_free(u); return l; }
void gtk_file_chooser_set_uri(GtkFileChooser *c, const gchar *uri) { if (!c || !uri) return; GtkWidget *w = fw(c); g_free(w->chooser_uri); w->chooser_uri = g_strdup(uri); const char *p = !strncmp(uri, "file://", 7) ? uri + 7 : uri; gtk_file_chooser_set_filename(c, p); }
void gtk_file_chooser_select_all(GtkFileChooser *c) { (void)c; }
void gtk_file_chooser_unselect_all(GtkFileChooser *c) { if (c) { GtkWidget *w = fw(c); fstr(&w->chooser_name, ""); fstr(&w->chooser_uri, ""); } }
gboolean gtk_file_chooser_select_file(GtkFileChooser *c, gpointer f, GError **e) { (void)c; (void)f; if (e) *e = NULL; return FALSE; }
void gtk_file_chooser_select_filename(GtkFileChooser *c, const gchar *fn) { if (c && fn) { fw(c)->chooser_name = g_strdup(fn); } }
void gtk_file_chooser_select_uri(GtkFileChooser *c, const gchar *uri) { if (c && uri) { GtkWidget *w = fw(c); g_free(w->chooser_name); w->chooser_name = g_strdup(!strncmp(uri, "file://", 7) ? uri + 7 : uri); g_free(w->chooser_uri); w->chooser_uri = g_strdup(uri); } }
void gtk_file_chooser_unselect_file(GtkFileChooser *c, gpointer f) { (void)c; (void)f; }
void gtk_file_chooser_unselect_filename(GtkFileChooser *c, const gchar *fn) { if (c && fn && !g_strcmp0(fw(c)->chooser_name, fn)) fstr(&fw(c)->chooser_name, ""); }
void gtk_file_chooser_unselect_uri(GtkFileChooser *c, const gchar *uri) { if (c && uri) { GtkWidget *w = fw(c); const char *p = !strncmp(uri, "file://", 7) ? uri + 7 : uri; if (!g_strcmp0(w->chooser_name, p)) fstr(&w->chooser_name, ""); } }
GSList *gtk_file_chooser_list_filters(GtkFileChooser *c) { GSList *r = NULL; if (c) for (GList *l = fw(c)->chooser_filters; l; l = l->next) r = g_slist_append(r, l->data); return r; }
void gtk_file_chooser_remove_filter(GtkFileChooser *c, GtkFileFilter *f) { if (c && f) { GtkWidget *w = fw(c); w->chooser_filters = g_list_remove(w->chooser_filters, f); if (w->chooser_filter == f) w->chooser_filter = NULL; } }
GtkWidget *gtk_file_chooser_widget_new(GtkFileChooserAction a) { return gtk_file_chooser_button_new("", a); }
GtkFileChooserNative *gtk_file_chooser_native_new(const gchar *title, GtkWindow *parent, GtkFileChooserAction action, const gchar *accept, const gchar *cancel) {
    GtkFileChooserNative *n = g_malloc0(sizeof(GtkFileChooserNative)); n->title = g_strdup(title); n->transient = parent; n->action = (int)action; n->accept_label = g_strdup(accept); n->cancel_label = g_strdup(cancel); n->modal = 1; return n;
}
const gchar *gtk_file_chooser_native_get_accept_label(GtkFileChooserNative *n) { return n ? n->accept_label : NULL; }
void gtk_file_chooser_native_set_accept_label(GtkFileChooserNative *n, const gchar *l) { if (n) { g_free(n->accept_label); n->accept_label = g_strdup(l); } }
const gchar *gtk_file_chooser_native_get_cancel_label(GtkFileChooserNative *n) { return n ? n->cancel_label : NULL; }
void gtk_file_chooser_native_set_cancel_label(GtkFileChooserNative *n, const gchar *l) { if (n) { g_free(n->cancel_label); n->cancel_label = g_strdup(l); } }
gboolean gtk_file_filter_filter(GtkFileFilter *f, const GtkFileFilterInfo *i) { if (!f) return TRUE; if (!i) return FALSE; if (i->filename) { for (GList *l = f->patterns; l; l = l->next) { const char *d = strrchr(i->filename, '.'); const char *p = strrchr(l->data, '.'); if (d && p && !strcmp(d, p)) return TRUE; } } return f->needed == 0; }
GtkFileFilterFlags gtk_file_filter_get_needed(GtkFileFilter *f) { return f ? f->needed : 0; }
void gtk_file_filter_add_custom(GtkFileFilter *f, GtkFileFilterFlags needed, gpointer fn, gpointer data, gpointer destroy) { if (f) { f->needed |= needed; f->custom_func = fn; f->custom_data = data; f->custom_destroy = destroy; } }
void gtk_file_filter_add_mime_type(GtkFileFilter *f, const gchar *mime) { if (f && mime) { f->mime_types = g_list_append(f->mime_types, g_strdup(mime)); f->needed |= GTK_FILE_FILTER_MIME_TYPE; } }
void gtk_file_filter_add_pixbuf_formats(GtkFileFilter *f) { if (f) f->needed |= GTK_FILE_FILTER_MIME_TYPE; }
GtkFileFilter *gtk_file_filter_new_from_gvariant(gpointer v) { (void)v; return gtk_file_filter_new(); }
gpointer gtk_file_filter_to_gvariant(GtkFileFilter *f) { (void)f; return NULL; }
