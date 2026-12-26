/* Round 34: GtkRecentChooser */
#include "gtk_internal.h"
#include <string.h>

static GList *rc_find(GList *l, const char *uri) { for (; l; l = l->next) if (strcmp((char *)l->data, uri) == 0) return l; return NULL; }
GType gtk_recent_chooser_get_type(void) { return 0x3401; }
GType gtk_recent_chooser_widget_get_type(void) { return 0x3402; }
GType gtk_recent_chooser_menu_get_type(void) { return 0x3403; }
GType gtk_recent_chooser_dialog_get_type(void) { return 0x3404; }
static void rc_init(GtkWidget *w) { if (!w) return; w->rc_limit = 50; w->rc_local_only = 1; w->rc_show_icons = 1; w->rc_show_not_found = 1; w->rc_show_tips = 0; w->rc_sort_type = GTK_RECENT_SORT_MRU; }
static GtkWidget *rc_widget_new(GtkRecentManager *m) { GtkWidget *w = gtk_box_new(GTK_ORIENTATION_VERTICAL, 0); rc_init(w); if (w) w->rc_manager = m; return w; }
static GtkWidget *rc_menu_new(GtkRecentManager *m) { GtkWidget *w = gtk_menu_new(); rc_init(w); if (w) { w->rc_manager = m; w->rc_is_menu = 1; w->rc_show_numbers = 0; } return w; }
GtkWidget *gtk_recent_chooser_widget_new(void) { return rc_widget_new(gtk_recent_manager_get_default()); }
GtkWidget *gtk_recent_chooser_widget_new_for_manager(GtkRecentManager *m) { return rc_widget_new(m); }
GtkWidget *gtk_recent_chooser_menu_new(void) { return rc_menu_new(gtk_recent_manager_get_default()); }
GtkWidget *gtk_recent_chooser_menu_new_for_manager(GtkRecentManager *m) { return rc_menu_new(m); }
GtkWidget *gtk_recent_chooser_dialog_new(const gchar *title, GtkWindow *parent, const gchar *first_button_text, ...) { GtkWidget *w = gtk_dialog_new(); rc_init(w); if (w) w->text = g_strdup(title); (void)parent; (void)first_button_text; return w; }
GtkWidget *gtk_recent_chooser_dialog_new_for_manager(const gchar *title, GtkWindow *parent, GtkRecentManager *m, const gchar *first_button_text, ...) { GtkWidget *w = gtk_recent_chooser_dialog_new(title, parent, first_button_text, NULL); if (w) w->rc_manager = m; return w; }
GtkRecentManager *gtk_recent_chooser_get_manager(gpointer c) { GtkWidget *w = (GtkWidget *)c; return w ? (GtkRecentManager *)w->rc_manager : NULL; }
void gtk_recent_chooser_set_current_uri(gpointer c, const gchar *uri) { GtkWidget *w = (GtkWidget *)c; if (w) { g_free(w->rc_current_uri); w->rc_current_uri = g_strdup(uri); if (uri) gtk_recent_chooser_select_uri(c, uri); } }
gchar *gtk_recent_chooser_get_current_uri(gpointer c) { GtkWidget *w = (GtkWidget *)c; return w ? g_strdup(w->rc_current_uri) : NULL; }
GtkRecentInfo *gtk_recent_chooser_get_current_item(gpointer c) { (void)c; return NULL; }
gboolean gtk_recent_chooser_select_uri(gpointer c, const gchar *uri) { GtkWidget *w = (GtkWidget *)c; if (!w || !uri) return FALSE; if (!rc_find(w->rc_uris, uri)) w->rc_uris = g_list_append(w->rc_uris, g_strdup(uri)); return TRUE; }
void gtk_recent_chooser_unselect_uri(gpointer c, const gchar *uri) { GtkWidget *w = (GtkWidget *)c; if (!w || !uri) return; GList *l = rc_find(w->rc_uris, uri); if (l) { g_free(l->data); w->rc_uris = g_list_delete_link(w->rc_uris, l); } }
void gtk_recent_chooser_select_all(gpointer c) { (void)c; }
void gtk_recent_chooser_unselect_all(gpointer c) { GtkWidget *w = (GtkWidget *)c; if (w) { for (GList *l = w->rc_uris; l; l = l->next) g_free(l->data); g_list_free(w->rc_uris); w->rc_uris = NULL; } }
GList *gtk_recent_chooser_get_uris(gpointer c) { GtkWidget *w = (GtkWidget *)c; if (!w) return NULL; GList *r = NULL; for (GList *l = w->rc_uris; l; l = l->next) r = g_list_append(r, g_strdup(l->data)); return r; }
GList *gtk_recent_chooser_get_items(gpointer c) { (void)c; return NULL; }
void gtk_recent_chooser_add_filter(gpointer c, GtkRecentFilter *f) { GtkWidget *w = (GtkWidget *)c; if (w && f) w->rc_filters = g_list_append(w->rc_filters, f); }
void gtk_recent_chooser_remove_filter(gpointer c, GtkRecentFilter *f) { GtkWidget *w = (GtkWidget *)c; if (w) w->rc_filters = g_list_remove(w->rc_filters, f); }
GList *gtk_recent_chooser_list_filters(gpointer c) { GtkWidget *w = (GtkWidget *)c; return w ? g_list_copy(w->rc_filters) : NULL; }
void gtk_recent_chooser_set_filter(gpointer c, GtkRecentFilter *f) { GtkWidget *w = (GtkWidget *)c; if (w) w->rc_filter = f; }
GtkRecentFilter *gtk_recent_chooser_get_filter(gpointer c) { GtkWidget *w = (GtkWidget *)c; return w ? (GtkRecentFilter *)w->rc_filter : NULL; }
void gtk_recent_chooser_set_limit(gpointer c, gint n) { GtkWidget *w = (GtkWidget *)c; if (w) w->rc_limit = n; }
gint gtk_recent_chooser_get_limit(gpointer c) { GtkWidget *w = (GtkWidget *)c; return w ? w->rc_limit : 0; }
void gtk_recent_chooser_set_local_only(gpointer c, gboolean v) { GtkWidget *w = (GtkWidget *)c; if (w) w->rc_local_only = v ? 1 : 0; }
gboolean gtk_recent_chooser_get_local_only(gpointer c) { GtkWidget *w = (GtkWidget *)c; return w && w->rc_local_only; }
void gtk_recent_chooser_set_select_multiple(gpointer c, gboolean v) { GtkWidget *w = (GtkWidget *)c; if (w) w->rc_select_multiple = v ? 1 : 0; }
gboolean gtk_recent_chooser_get_select_multiple(gpointer c) { GtkWidget *w = (GtkWidget *)c; return w && w->rc_select_multiple; }
void gtk_recent_chooser_set_show_icons(gpointer c, gboolean v) { GtkWidget *w = (GtkWidget *)c; if (w) w->rc_show_icons = v ? 1 : 0; }
gboolean gtk_recent_chooser_get_show_icons(gpointer c) { GtkWidget *w = (GtkWidget *)c; return w && w->rc_show_icons; }
void gtk_recent_chooser_set_show_not_found(gpointer c, gboolean v) { GtkWidget *w = (GtkWidget *)c; if (w) w->rc_show_not_found = v ? 1 : 0; }
gboolean gtk_recent_chooser_get_show_not_found(gpointer c) { GtkWidget *w = (GtkWidget *)c; return w && w->rc_show_not_found; }
void gtk_recent_chooser_set_show_private(gpointer c, gboolean v) { GtkWidget *w = (GtkWidget *)c; if (w) w->rc_show_private = v ? 1 : 0; }
gboolean gtk_recent_chooser_get_show_private(gpointer c) { GtkWidget *w = (GtkWidget *)c; return w && w->rc_show_private; }
void gtk_recent_chooser_set_show_tips(gpointer c, gboolean v) { GtkWidget *w = (GtkWidget *)c; if (w) w->rc_show_tips = v ? 1 : 0; }
gboolean gtk_recent_chooser_get_show_tips(gpointer c) { GtkWidget *w = (GtkWidget *)c; return w && w->rc_show_tips; }
void gtk_recent_chooser_set_sort_type(gpointer c, GtkRecentSortType t) { GtkWidget *w = (GtkWidget *)c; if (w) w->rc_sort_type = (int)t; }
GtkRecentSortType gtk_recent_chooser_get_sort_type(gpointer c) { GtkWidget *w = (GtkWidget *)c; return w ? (GtkRecentSortType)w->rc_sort_type : GTK_RECENT_SORT_NONE; }
void gtk_recent_chooser_set_sort_func(gpointer c, gpointer f, gpointer d, gpointer destroy) { (void)destroy; GtkWidget *w = (GtkWidget *)c; if (w) { w->rc_sort_func = f; w->rc_sort_data = d; } }
void gtk_recent_chooser_menu_set_show_numbers(GtkRecentChooserMenu *m, gboolean v) { GtkWidget *w = (GtkWidget *)m; if (w) w->rc_show_numbers = v ? 1 : 0; }
gboolean gtk_recent_chooser_menu_get_show_numbers(GtkRecentChooserMenu *m) { GtkWidget *w = (GtkWidget *)m; return w && w->rc_show_numbers; }
