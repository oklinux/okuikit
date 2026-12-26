/* Round 53: native dialog, layout, lock button, offscreen, pad, accessible, grab, misc type getters */
#include "gtk_internal.h"
#include <string.h>
#include <stdarg.h>
#include <math.h>
static GtkWidget *W(gpointer p) { return (GtkWidget *)p; }
/* Native dialog */
typedef struct OkCompatNativeDialog { GtkWindow *transient; char *title; int modal, visible, refs; gpointer screen; } OkCompatNativeDialog;
void gtk_native_dialog_destroy(GtkNativeDialog *d) { OkCompatNativeDialog *o = (OkCompatNativeDialog *)d; if (o) { if (--o->refs <= 0) { g_free(o->title); g_free(o); } } }
void gtk_native_dialog_set_modal(GtkNativeDialog *d, gboolean m) { OkCompatNativeDialog *o = (OkCompatNativeDialog *)d; if (o) o->modal = m ? 1 : 0; }
gboolean gtk_native_dialog_get_modal(GtkNativeDialog *d) { OkCompatNativeDialog *o = (OkCompatNativeDialog *)d; return o && o->modal; }
void gtk_native_dialog_set_title(GtkNativeDialog *d, const char *t) { OkCompatNativeDialog *o = (OkCompatNativeDialog *)d; if (o) { g_free(o->title); o->title = g_strdup(t); } }
const char *gtk_native_dialog_get_title(GtkNativeDialog *d) { OkCompatNativeDialog *o = (OkCompatNativeDialog *)d; return o ? o->title : NULL; }
void gtk_native_dialog_set_transient_for(GtkNativeDialog *d, GtkWindow *p) { OkCompatNativeDialog *o = (OkCompatNativeDialog *)d; if (o) o->transient = p; }
GtkWindow *gtk_native_dialog_get_transient_for(GtkNativeDialog *d) { OkCompatNativeDialog *o = (OkCompatNativeDialog *)d; return o ? o->transient : NULL; }
void gtk_native_dialog_show(GtkNativeDialog *d) { OkCompatNativeDialog *o = (OkCompatNativeDialog *)d; if (o) o->visible = 1; }
void gtk_native_dialog_hide(GtkNativeDialog *d) { OkCompatNativeDialog *o = (OkCompatNativeDialog *)d; if (o) o->visible = 0; }
gboolean gtk_native_dialog_get_visible(GtkNativeDialog *d) { OkCompatNativeDialog *o = (OkCompatNativeDialog *)d; return o && o->visible; }
gint gtk_native_dialog_run(GtkNativeDialog *d) { gtk_native_dialog_show(d); return 0; }
/* Layout */
GType gtk_layout_get_type(void) { return 0x5301; }
GdkWindow *gtk_layout_get_bin_window(GtkLayout *l) { (void)l; return NULL; }
void gtk_layout_set_hadjustment(GtkLayout *l, GtkAdjustment *a) { GtkWidget *w = W(l); if (w) w->r53_lhadj = a; }
void gtk_layout_set_vadjustment(GtkLayout *l, GtkAdjustment *a) { GtkWidget *w = W(l); if (w) w->r53_lvadj = a; }
/* Lock button */
GType gtk_lock_button_get_type(void) { return 0x5302; }
GtkWidget *gtk_lock_button_new(GPermission *p) { GtkWidget *w = gtk_button_new(); if (w) w->r53_lock_perm = p; return w; }
GPermission *gtk_lock_button_get_permission(GtkLockButton *b) { GtkWidget *w = W(b); return w ? (GPermission *)w->r53_lock_perm : NULL; }
void gtk_lock_button_set_permission(GtkLockButton *b, GPermission *p) { GtkWidget *w = W(b); if (w) w->r53_lock_perm = p; }
/* Offscreen */
GType gtk_offscreen_window_get_type(void) { return 0x5303; }
GtkWidget *gtk_offscreen_window_new(void) { GtkWidget *w = gtk_window_new(GTK_WINDOW_TOPLEVEL); if (w) w->r53_edit_ok = 1; return w; }
GdkPixbuf *gtk_offscreen_window_get_pixbuf(GtkOffscreenWindow *o) { (void)o; return NULL; }
cairo_surface_t *gtk_offscreen_window_get_surface(GtkOffscreenWindow *o) { (void)o; return NULL; }
/* Pad controller */
typedef struct OkPad { GtkWindow *window; GActionGroup *group; GdkDevice *pad; GList *actions; } OkPad;
GType gtk_pad_controller_get_type(void) { return 0x5304; }
GtkPadController *gtk_pad_controller_new(GtkWindow *w, GActionGroup *g, GdkDevice *p) { OkPad *o = g_new0(OkPad, 1); o->window = w; o->group = g; o->pad = p; return (GtkPadController *)o; }
void gtk_pad_controller_set_action(GtkPadController *c, GtkPadActionType t, gint index, gint mode, const gchar *label, const gchar *name) { OkPad *o = (OkPad *)c; if (!o) return; char *s = g_strdup(name ? name : ""); (void)t; (void)index; (void)mode; (void)label; o->actions = g_list_append(o->actions, s); }
void gtk_pad_controller_set_action_entries(GtkPadController *c, const GtkPadActionEntry *es, gint n) { OkPad *o = (OkPad *)c; if (!o) return; for (int i = 0; i < n; i++) o->actions = g_list_append(o->actions, g_strdup("")); }
/* Accessible */
GtkWidget *gtk_accessible_get_widget(GtkAccessible *a) { GtkWidget *w = W(a); return w ? (GtkWidget *)w->r53_accessible_widget : NULL; }
void gtk_accessible_set_widget(GtkAccessible *a, GtkWidget *widget) { GtkWidget *w = W(a); if (w) w->r53_accessible_widget = widget; }
void gtk_accessible_connect_widget_destroyed(GtkAccessible *a) { (void)a; }
/* Grab */
static GtkWidget *g_grab_widget;
void gtk_grab_add(GtkWidget *w) { if (w) g_grab_widget = w; }
GtkWidget *gtk_grab_get_current(void) { return g_grab_widget; }
void gtk_grab_remove(GtkWidget *w) { if (g_grab_widget == w) g_grab_widget = NULL; }
void gtk_device_grab_add(GtkWidget *w, GdkDevice *d, gboolean b) { (void)d; (void)b; if (w) g_grab_widget = w; }
void gtk_device_grab_remove(GtkWidget *w, GdkDevice *d) { (void)d; if (g_grab_widget == w) g_grab_widget = NULL; }
/* Misc event / menu / overlay */
GtkWidget *gtk_get_event_widget(GdkEvent *ev) { (void)ev; return NULL; }
void gtk_main_do_event(GdkEvent *ev) { (void)ev; }
guint gtk_main_level(void) { return 0; }
gboolean gtk_bindings_activate(GObject *o, guint key, GdkModifierType mods) { (void)o; (void)key; (void)mods; return FALSE; }
gboolean gtk_bindings_activate_event(GObject *o, GdkEventKey *ev) { (void)o; (void)ev; return FALSE; }
void gtk_propagate_event(GtkWidget *w, GdkEvent *ev) { (void)w; (void)ev; }
void gtk_menu_shell_bind_model(GtkMenuShell *m, GMenuModel *model, const gchar *ns, gboolean sep) { (void)m; (void)model; (void)ns; (void)sep; }
void gtk_menu_shell_deselect(GtkMenuShell *m) { (void)m; }
gboolean gtk_menu_shell_get_take_focus(GtkMenuShell *m) { GtkWidget *w = W(m); return !w || w->r53_take_focus; }
gboolean gtk_overlay_get_overlay_pass_through(GtkOverlay *o, GtkWidget *c) { GtkWidget *w = W(o); return w && g_list_find(w->r53_pass_list, c) != NULL; }
void gtk_overlay_reorder_overlay(GtkOverlay *o, GtkWidget *c, int idx) { gtk_box_reorder_child((GtkBox *)o, c, idx); }
/* Checks, versions, color conversion, sizes */
const gchar *gtk_check_version(guint maj, guint min, guint mic) {
    if (maj < 3 || (maj == 3 && min < 24) || (maj == 3 && min == 24 && mic <= 41)) return NULL;
    return "GTK version too new";
}
void gtk_hsv_to_rgb(gdouble h, gdouble s, gdouble v, gdouble *r, gdouble *g, gdouble *b) {
    if (h < 0) h = 0; if (h > 360) h = 360; h /= 60.0; int i = (int)h; double f = h - i; double p = v * (1 - s), q = v * (1 - s * f), t = v * (1 - s * (1 - f));
    double rr = 0, gg = 0, bb = 0; switch (i % 6) { case 0: rr = v; gg = t; bb = p; break; case 1: rr = q; gg = v; bb = p; break; case 2: rr = p; gg = v; bb = t; break; case 3: rr = p; gg = q; bb = v; break; case 4: rr = t; gg = p; bb = v; break; default: rr = v; gg = p; bb = q; break; }
    if (r) *r = rr; if (g) *g = gg; if (b) *b = bb;
}
void gtk_rgb_to_hsv(gdouble r, gdouble g, gdouble b, gdouble *h, gdouble *s, gdouble *v) {
    double mx = r > g ? (r > b ? r : b) : (g > b ? g : b), mn = r < g ? (r < b ? r : b) : (g < b ? g : b), d = mx - mn;
    double hh = 0; if (d > 0) { if (mx == r) hh = 60 * (((g - b) / d) - floor(((g - b) / d) / 6) * 6); else if (mx == g) hh = 60 * ((b - r) / d + 2); else hh = 60 * ((r - g) / d + 4); } if (hh < 0) hh += 360;
    if (h) *h = hh; if (s) *s = mx > 0 ? d / mx : 0; if (v) *v = mx;
}
typedef struct OkReqSize { gint min_size, natural_size; gpointer data; } OkReqSize;
gint gtk_distribute_natural_allocation(gint extra, guint n, GtkRequestedSize *sz) { OkReqSize *r = (OkReqSize *)sz; if (extra <= 0 || !r) return 0; int used = 0; for (guint i = 0; i < n && extra > 0; i++) { int add = extra / (int)(n - i); if (add > r[i].natural_size) add = r[i].natural_size; extra -= add; used += add; } return used; }
void gtk_init_abi_check(int *argc, char ***argv, int n, size_t a, size_t b) { (void)argc; (void)argv; (void)n; (void)a; (void)b; }
gboolean gtk_init_check_abi_check(int *argc, char ***argv, int n, size_t a, size_t b) { (void)argc; (void)argv; (void)n; (void)a; (void)b; return TRUE; }
gboolean gtk_init_with_args(gint *argc, gchar ***argv, const gchar *p, const GOptionEntry *e, const gchar *d, GError **err) { (void)argc; (void)argv; (void)p; (void)e; (void)d; if (err) *err = NULL; return TRUE; }
gboolean gtk_parse_args(int *argc, char ***argv) { (void)argc; (void)argv; return TRUE; }
void gtk_show_about_dialog(GtkWindow *p, const gchar *first, ...) { (void)p; (void)first; }
gboolean gtk_show_uri(GdkScreen *s, const gchar *uri, guint32 t, GError **e) { (void)s; (void)uri; (void)t; if (e) *e = NULL; return FALSE; }
gboolean gtk_show_uri_on_window(GtkWindow *p, const char *uri, guint32 t, GError **e) { (void)p; (void)uri; (void)t; if (e) *e = NULL; return FALSE; }
GtkPageSetup *gtk_print_run_page_setup_dialog(GtkWindow *p, GtkPageSetup *ps, GtkPrintSettings *st) { (void)p; (void)st; return ps; }
void gtk_print_run_page_setup_dialog_async(GtkWindow *p, GtkPageSetup *ps, GtkPrintSettings *st, GtkPageSetupDoneFunc done, gpointer data) { (void)p; (void)st; (void)done; (void)data; }
GtkWidget *gtk_scrollbar_new(GtkOrientation ori, GtkAdjustment *adj) { GtkWidget *w = gtk_scale_new(ori, adj); return w; }
void gtk_spin_button_set_adjustment(GtkSpinButton *s, GtkAdjustment *a) { gtk_spin_button_configure(s, a, 1.0, 0); }
gint gtk_text_view_get_indent(GtkTextView *t) { GtkWidget *w = W(t); return w ? w->r53_indent : 0; }
GdkScreen *gtk_window_get_screen(GtkWindow *w) { (void)w; return NULL; }
GtkWindowType gtk_window_get_window_type(GtkWindow *w) { GtkWidget *x = W(w); return x ? x->win_type : GTK_WINDOW_TOPLEVEL; }
GtkWidget *gtk_radio_button_new_with_mnemonic_from_widget(GtkRadioButton *g, const gchar *label) { (void)g; GtkWidget *w = gtk_toggle_button_new_with_label(label ? label : ""); return w; }
void gtk_radio_button_join_group(GtkRadioButton *r, GtkRadioButton *g) { (void)r; (void)g; }
guint gtk_key_snooper_install(GtkKeySnoopFunc f, gpointer d) { (void)f; (void)d; return 0; }
void gtk_key_snooper_remove(guint id) { (void)id; }
void gtk_list_box_invalidate_headers(GtkListBox *b) { (void)b; }
void gtk_init_abi_check_dummy(void);
/* Remaining type IDs */
#define TG(fn, id) GType fn(void) { return id; }
TG(gtk_shortcuts_group_get_type,0x5310) TG(gtk_shortcuts_section_get_type,0x5311) TG(gtk_shortcuts_shortcut_get_type,0x5312) TG(gtk_shortcuts_window_get_type,0x5313)
TG(gtk_separator_get_type,0x5314) TG(gtk_separator_menu_item_get_type,0x5315) TG(gtk_separator_tool_item_get_type,0x5316)
TG(gtk_event_box_get_type,0x5317) TG(gtk_event_controller_key_get_type,0x5318) TG(gtk_search_bar_get_type,0x5319) TG(gtk_search_entry_get_type,0x5320)
TG(gtk_info_bar_get_type,0x5321) TG(gtk_check_button_get_type,0x5322) TG(gtk_radio_button_get_type,0x5323) TG(gtk_model_button_get_type,0x5324)
TG(gtk_action_bar_get_type,0x5325) TG(gtk_aspect_frame_get_type,0x5326) TG(gtk_bin_get_type,0x5327) TG(gtk_color_button_get_type,0x5328) TG(gtk_combo_box_text_get_type,0x5329)
TG(gtk_drawing_area_get_type,0x5330) TG(gtk_fixed_get_type,0x5331) TG(gtk_link_button_get_type,0x5332) TG(gtk_spinner_get_type,0x5333) TG(gtk_statusbar_get_type,0x5334)
TG(gtk_switch_get_type,0x5335) TG(gtk_volume_button_get_type,0x5336) TG(gtk_scrollbar_get_type,0x5337) TG(gtk_paned_get_type,0x5338) TG(gtk_overlay_get_type,0x5339)
GtkWidget *gtk_model_button_new(void) { return gtk_button_new(); }
void gtk_info_bar_add_buttons(GtkInfoBar *b, const gchar *first, ...) { va_list ap; va_start(ap, first); const char *l = first; while (l) { int id = va_arg(ap, int); gtk_dialog_add_button((GtkDialog *)b, l, id); l = va_arg(ap, const gchar *); } va_end(ap); }
GdkWindow *gtk_paned_get_handle_window(GtkPaned *p) { (void)p; return NULL; }
gboolean gtk_search_entry_handle_event(GtkSearchEntry *e, GdkEvent *ev) { (void)e; (void)ev; return FALSE; }
gboolean gtk_alternative_dialog_button_order(GdkScreen *s) { (void)s; return FALSE; }
void gtk_draw_insertion_cursor(GtkWidget *w, cairo_t *cr, const GdkRectangle *loc, gboolean primary, GtkTextDirection dir, gboolean arrow) { (void)w; (void)primary; (void)dir; (void)arrow; if (loc) gtk_render_insertion_cursor(NULL, cr, loc->x, loc->y, NULL, 0, 0); }
void gtk_set_debug_flags(guint f) { (void)f; }
void gtk_disable_setlocale(void) { }
void gtk_module_init(gint *a, gchar ***b) { (void)a; (void)b; }
void gtk_module_display_init(gpointer d) { (void)d; }
gboolean gtk_true(void) { return TRUE; }
gboolean gtk_false(void) { return FALSE; }
