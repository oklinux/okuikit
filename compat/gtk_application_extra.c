/* Round 39: GtkApplication extras and GtkAppChooser family */
#include "gtk_internal.h"
#include <string.h>
typedef struct OkActionAccel { char *action; GList *accels; } OkActionAccel;
static GtkWidget *aw(gpointer p) { return (GtkWidget *)p; }
GType gtk_application_get_type(void) { return 0x3901; }
GType gtk_application_window_get_type(void) { return 0x3902; }
void gtk_application_add_window(GtkApplication *app, GtkWindow *win) { if (!app || !win) return; if (!g_list_find(app->windows, win)) app->windows = g_list_append(app->windows, win); GtkWidget *w = aw(win); w->app = app; if (!w->appwin_id) w->appwin_id = ++app->next_win_id; app->active_window = w; }
void gtk_application_remove_window(GtkApplication *app, GtkWindow *win) { if (!app || !win) return; app->windows = g_list_remove(app->windows, win); if (app->active_window == (GtkWidget *)win) app->active_window = app->windows ? (GtkWidget *)g_list_last(app->windows)->data : NULL; GtkWidget *w = aw(win); if (w) w->app = NULL; }
GList *gtk_application_get_windows(GtkApplication *app) { return app ? g_list_copy(app->windows) : NULL; }
GtkWindow *gtk_application_get_active_window(GtkApplication *app) { return app ? (GtkWindow *)app->active_window : NULL; }
GtkWindow *gtk_application_get_window_by_id(GtkApplication *app, guint id) { if (!app) return NULL; for (GList *l = app->windows; l; l = l->next) { GtkWidget *w = aw(l->data); if (w && w->appwin_id == id) return (GtkWindow *)w; } return NULL; }
guint gtk_application_window_get_id(GtkApplicationWindow *w) { GtkWidget *x = aw(w); return x ? x->appwin_id : 0; }
void gtk_application_window_set_show_menubar(GtkApplicationWindow *w, gboolean b) { GtkWidget *x = aw(w); if (x) x->appwin_show_menubar = b ? 1 : 0; }
gboolean gtk_application_window_get_show_menubar(GtkApplicationWindow *w) { GtkWidget *x = aw(w); return x && x->appwin_show_menubar; }
void gtk_application_window_set_help_overlay(GtkApplicationWindow *w, GtkShortcutsWindow *o) { GtkWidget *x = aw(w); if (x) x->ac_help_overlay = o; }
GtkShortcutsWindow *gtk_application_window_get_help_overlay(GtkApplicationWindow *w) { GtkWidget *x = aw(w); return x ? (GtkShortcutsWindow *)x->ac_help_overlay : NULL; }
static OkActionAccel *aa_find(GtkApplication *app, const char *action, int create) { for (GList *l = app->accels; l; l = l->next) { OkActionAccel *a = l->data; if (g_strcmp0(a->action, action) == 0) return a; } if (!create) return NULL; OkActionAccel *a = g_new0(OkActionAccel, 1); a->action = g_strdup(action); app->accels = g_list_append(app->accels, a); return a; }
void gtk_application_set_accels_for_action(GtkApplication *app, const gchar *action, const gchar * const *accels) { if (!app || !action) return; OkActionAccel *a = aa_find(app, action, 1); if (!a) return; for (GList *l = a->accels; l; l = l->next) g_free(l->data); g_list_free(a->accels); a->accels = NULL; if (accels) for (int i = 0; accels[i]; i++) a->accels = g_list_append(a->accels, g_strdup(accels[i])); }
gchar **gtk_application_get_accels_for_action(GtkApplication *app, const gchar *action) { OkActionAccel *a = app ? aa_find(app, action, 0) : NULL; if (!a) return g_new0(gchar *, 1); int n = (int)g_list_length(a->accels); gchar **r = g_new0(gchar *, (gsize)n + 1); int i = 0; for (GList *l = a->accels; l; l = l->next) r[i++] = g_strdup(l->data); return r; }
gchar **gtk_application_get_actions_for_accel(GtkApplication *app, const gchar *accel) { int n = 0; if (app && accel) for (GList *l = app->accels; l; l = l->next) { OkActionAccel *a = l->data; for (GList *k = a->accels; k; k = k->next) if (g_strcmp0(k->data, accel) == 0) n++; } gchar **r = g_new0(gchar *, (gsize)n + 1); int i = 0; if (app && accel) for (GList *l = app->accels; l; l = l->next) { OkActionAccel *a = l->data; for (GList *k = a->accels; k; k = k->next) if (g_strcmp0(k->data, accel) == 0) r[i++] = g_strdup(a->action); } return r; }
void gtk_application_add_accelerator(GtkApplication *app, const gchar *accel, const gchar *id, gpointer variant) { (void)variant; if (!app || !accel || !id) return; OkActionAccel *a = aa_find(app, id, 1); if (a) { int found = 0; for (GList *k = a->accels; k; k = k->next) if (strcmp(k->data, accel) == 0) found = 1; if (!found) a->accels = g_list_append(a->accels, g_strdup(accel)); } }
void gtk_application_remove_accelerator(GtkApplication *app, const gchar *id, gpointer target) { (void)target; OkActionAccel *a = app ? aa_find(app, id, 0) : NULL; if (a && a->accels) { g_free(a->accels->data); a->accels = g_list_delete_link(a->accels, a->accels); } }
void gtk_application_set_app_menu(GtkApplication *app, gpointer menu) { if (app) app->app_menu = menu; }
gpointer gtk_application_get_app_menu(GtkApplication *app) { return app ? app->app_menu : NULL; }
void gtk_application_set_menubar(GtkApplication *app, gpointer menu) { if (app) app->menubar = menu; }
gpointer gtk_application_get_menubar(GtkApplication *app) { return app ? app->menubar : NULL; }
gpointer gtk_application_get_menu_by_id(GtkApplication *app, const gchar *id) { (void)app; (void)id; return NULL; }
gchar **gtk_application_list_action_descriptions(GtkApplication *app) { (void)app; return g_new0(gchar *, 1); }
gboolean gtk_application_prefers_app_menu(GtkApplication *app) { (void)app; return FALSE; }
guint gtk_application_inhibit(GtkApplication *app, GtkWindow *w, guint flags, const gchar *reason) { (void)w; (void)flags; (void)reason; if (!app) return 0; return (guint)++app->inhibit_count; }
void gtk_application_uninhibit(GtkApplication *app, guint cookie) { (void)cookie; if (app && app->inhibit_count > 0) app->inhibit_count--; }
gboolean gtk_application_is_inhibited(GtkApplication *app, guint flags) { (void)flags; return app && app->inhibit_count > 0; }

GType gtk_app_chooser_get_type(void) { return 0x3910; }
GType gtk_app_chooser_widget_get_type(void) { return 0x3911; }
GType gtk_app_chooser_dialog_get_type(void) { return 0x3912; }
GType gtk_app_chooser_button_get_type(void) { return 0x3913; }
static void ac_set_type(GtkWidget *w, const char *ct) { if (w) { g_free(w->ac_content_type); w->ac_content_type = g_strdup(ct ? ct : "application/octet-stream"); } }
GtkWidget *gtk_app_chooser_widget_new(const gchar *content_type) { GtkWidget *w = gtk_box_new(GTK_ORIENTATION_VERTICAL, 0); ac_set_type(w, content_type); if (w) { w->ac_show_default = w->ac_show_fallback = w->ac_show_other = w->ac_show_recommended = w->ac_show_all = 1; } return w; }
GtkWidget *gtk_app_chooser_dialog_new(GtkWindow *parent, GtkDialogFlags flags, const gchar *content_type) { (void)flags; GtkWidget *w = gtk_dialog_new(); ac_set_type(w, content_type); (void)parent; return w; }
GtkWidget *gtk_app_chooser_dialog_new_for_content_type(GtkWindow *parent, GtkDialogFlags flags, const gchar *content_type) { return gtk_app_chooser_dialog_new(parent, flags, content_type); }
GtkWidget *gtk_app_chooser_button_new(const gchar *content_type) { GtkWidget *w = gtk_button_new(); ac_set_type(w, content_type); if (w) { w->ac_show_dialog_item = w->ac_show_default_item = 1; } return w; }
gpointer gtk_app_chooser_get_app_info(GtkAppChooser *c) { (void)c; return NULL; }
gchar *gtk_app_chooser_get_content_type(GtkAppChooser *c) { GtkWidget *w = aw(c); return w ? g_strdup(w->ac_content_type ? w->ac_content_type : "application/octet-stream") : NULL; }
void gtk_app_chooser_refresh(GtkAppChooser *c) { (void)c; }
GtkWidget *gtk_app_chooser_dialog_get_widget(GtkAppChooserDialog *d) { (void)d; return NULL; }
const gchar *gtk_app_chooser_dialog_get_heading(GtkAppChooserDialog *d) { GtkWidget *w = aw(d); return w ? w->ac_heading : NULL; }
void gtk_app_chooser_dialog_set_heading(GtkAppChooserDialog *d, const gchar *h) { GtkWidget *w = aw(d); if (w) { g_free(w->ac_heading); w->ac_heading = g_strdup(h); } }
const gchar *gtk_app_chooser_widget_get_default_text(GtkAppChooserWidget *w) { GtkWidget *x = aw(w); return x ? x->ac_default_text : NULL; }
void gtk_app_chooser_widget_set_default_text(GtkAppChooserWidget *w, const gchar *t) { GtkWidget *x = aw(w); if (x) { g_free(x->ac_default_text); x->ac_default_text = g_strdup(t); } }
#define AC_BOOL(field) gboolean gtk_app_chooser_widget_get_show_##field(GtkAppChooserWidget *w) { GtkWidget *x = aw(w); return x && x->ac_show_##field; } void gtk_app_chooser_widget_set_show_##field(GtkAppChooserWidget *w, gboolean v) { GtkWidget *x = aw(w); if (x) x->ac_show_##field = v ? 1 : 0; }
AC_BOOL(all) AC_BOOL(default) AC_BOOL(fallback) AC_BOOL(other) AC_BOOL(recommended)
const gchar *gtk_app_chooser_button_get_heading(GtkAppChooserButton *b) { GtkWidget *w = aw(b); return w ? w->ac_heading : NULL; }
void gtk_app_chooser_button_set_heading(GtkAppChooserButton *b, const gchar *h) { GtkWidget *w = aw(b); if (w) { g_free(w->ac_heading); w->ac_heading = g_strdup(h); } }
gboolean gtk_app_chooser_button_get_show_default_item(GtkAppChooserButton *b) { GtkWidget *w = aw(b); return w && w->ac_show_default_item; }
void gtk_app_chooser_button_set_show_default_item(GtkAppChooserButton *b, gboolean v) { GtkWidget *w = aw(b); if (w) w->ac_show_default_item = v ? 1 : 0; }
gboolean gtk_app_chooser_button_get_show_dialog_item(GtkAppChooserButton *b) { GtkWidget *w = aw(b); return w && w->ac_show_dialog_item; }
void gtk_app_chooser_button_set_show_dialog_item(GtkAppChooserButton *b, gboolean v) { GtkWidget *w = aw(b); if (w) w->ac_show_dialog_item = v ? 1 : 0; }
void gtk_app_chooser_button_append_custom_item(GtkAppChooserButton *b, const gchar *name, const gchar *label, gpointer icon) { (void)icon; GtkWidget *w = aw(b); if (w && name) { g_free(w->ac_default_text); w->ac_default_text = g_strdup(label ? label : name); (void)label; } }
void gtk_app_chooser_button_append_separator(GtkAppChooserButton *b) { (void)b; }
void gtk_app_chooser_button_set_active_custom_item(GtkAppChooserButton *b, const gchar *name) { GtkWidget *w = aw(b); if (w) w->ac_active_custom = name ? 1 : 0; }
