/* Round 51: stateful implementations for window groups, box, dialog, frame, toggle, revealer, orientable, size group, calendar, level bar, popover, header bar, shortcut label, invisible, mount operation, message dialog */
#include "gtk_internal.h"
#include <string.h>
#include <stdarg.h>
static GtkWidget *W(gpointer p) { return (GtkWidget *)p; }
/* Window group */
typedef struct OkCompatWindowGroup { GList *wins; gpointer grab_widget; gpointer grab_dev; } OkCompatWindowGroup;
GType gtk_window_group_get_type(void) { return 0x5100; }
GtkWindowGroup *gtk_window_group_new(void) { return (GtkWindowGroup *)g_new0(OkCompatWindowGroup, 1); }
void gtk_window_group_add_window(GtkWindowGroup *g, GtkWindow *w) { OkCompatWindowGroup *o = (OkCompatWindowGroup *)g; if (o && w && !g_list_find(o->wins, w)) o->wins = g_list_append(o->wins, w); }
void gtk_window_group_remove_window(GtkWindowGroup *g, GtkWindow *w) { OkCompatWindowGroup *o = (OkCompatWindowGroup *)g; if (o) o->wins = g_list_remove(o->wins, w); }
GList *gtk_window_group_list_windows(GtkWindowGroup *g) { OkCompatWindowGroup *o = (OkCompatWindowGroup *)g; return o ? g_list_copy(o->wins) : NULL; }
GtkWidget *gtk_window_group_get_current_grab(GtkWindowGroup *g) { OkCompatWindowGroup *o = (OkCompatWindowGroup *)g; return o ? (GtkWidget *)o->grab_widget : NULL; }
GtkWidget *gtk_window_group_get_current_device_grab(GtkWindowGroup *g, GdkDevice *d) { (void)d; return gtk_window_group_get_current_grab(g); }
/* Box */
GType gtk_box_get_type(void) { return 0x5101; }
GtkBaselinePosition gtk_box_get_baseline_position(GtkBox *b) { GtkWidget *w = W(b); return w ? (GtkBaselinePosition)w->r51_box_base : GTK_BASELINE_POSITION_CENTER; }
void gtk_box_set_baseline_position(GtkBox *b, GtkBaselinePosition p) { GtkWidget *w = W(b); if (w) w->r51_box_base = (int)p; }
GtkWidget *gtk_box_get_center_widget(GtkBox *b) { GtkWidget *w = W(b); return w ? w->center_widget : NULL; }
void gtk_box_set_center_widget(GtkBox *b, GtkWidget *c) { GtkWidget *w = W(b); if (w) w->center_widget = c; }
void gtk_box_query_child_packing(GtkBox *b, GtkWidget *child, gboolean *expand, gboolean *fill, guint *padding, GtkPackType *type) {
    (void)b; (void)child; if (expand) *expand = FALSE; if (fill) *fill = TRUE; if (padding) *padding = 0; if (type) *type = GTK_PACK_START;
}
void gtk_box_set_child_packing(GtkBox *b, GtkWidget *child, gboolean expand, gboolean fill, guint padding, GtkPackType type) { (void)b; (void)child; (void)expand; (void)fill; (void)padding; (void)type; }
void gtk_box_reorder_child(GtkBox *b, GtkWidget *child, gint pos) { GtkWidget *w = W(b); if (!w || !child || pos < 0 || pos >= w->n_children) return; int old = -1; for (int i = 0; i < w->n_children; i++) if (w->children[i] == child) { old = i; break; } if (old < 0) return; GtkWidget *tmp = w->children[old]; if (old < pos) { for (int i = old; i < pos; i++) w->children[i] = w->children[i + 1]; } else { for (int i = old; i > pos; i--) w->children[i] = w->children[i - 1]; } w->children[pos] = tmp; }
/* Dialog */
GType gtk_dialog_get_type(void) { return 0x5102; }
void gtk_dialog_add_buttons(GtkDialog *d, const gchar *first, ...) { va_list ap; va_start(ap, first); const char *label = first; while (label) { int id = va_arg(ap, int); gtk_dialog_add_button(d, label, id); label = va_arg(ap, const gchar *); } va_end(ap); }
void gtk_dialog_set_response_sensitive(GtkDialog *d, gint id, gboolean s) { GtkWidget *w = gtk_dialog_get_widget_for_response(d, id); if (w) gtk_widget_set_sensitive(w, s); }
void gtk_dialog_set_alternative_button_order(GtkDialog *d, gint first, ...) { GtkWidget *w = W(d); if (!w) return; g_free(w->r55_alt_order); w->r55_alt_order = NULL; w->r55_dialog_alt_n = 0; int cap = 4; w->r55_alt_order = g_new0(gint, cap); va_list ap; va_start(ap, first); gint id = first; while (id != -1) { if (w->r55_dialog_alt_n == cap) { cap *= 2; w->r55_alt_order = g_renew(gint, w->r55_alt_order, cap); } w->r55_alt_order[w->r55_dialog_alt_n++] = id; id = va_arg(ap, gint); } va_end(ap); }
GtkWidget *gtk_dialog_get_widget_for_response(GtkDialog *d, gint id) { GtkWidget *w = W(d); if (!w || !w->dialog_action) return NULL; for (int i = 0; i < w->dialog_action->n_children; i++) { GtkWidget *c = w->dialog_action->children[i]; if (c && c->response_id == id) return c; } return NULL; }
gint gtk_dialog_get_response_for_widget(GtkDialog *d, GtkWidget *w) { GtkWidget *dlg = W(d); if (!dlg || !w || !dlg->dialog_action) return -1; for (int i = 0; i < dlg->dialog_action->n_children; i++) if (dlg->dialog_action->children[i] == w) return w->response_id; return -1; }
GtkWidget *gtk_dialog_get_header_bar(GtkDialog *d) { GtkWidget *w = W(d); return w ? (GtkWidget *)w->r51_dialog_header : NULL; }
/* Frame */
GType gtk_frame_get_type(void) { return 0x5103; }
void gtk_frame_get_label_align(GtkFrame *f, gfloat *x, gfloat *y) { GtkWidget *w = W(f); if (x) *x = w ? w->r51_frame_xa : 0.5f; if (y) *y = w ? w->r51_frame_ya : 0.5f; }
GtkShadowType gtk_frame_get_shadow_type(GtkFrame *f) { GtkWidget *w = W(f); return w ? (GtkShadowType)w->r51_frame_shadow : GTK_SHADOW_ETCHED_IN; }
GtkWidget *gtk_frame_get_label_widget(GtkFrame *f) { GtkWidget *w = W(f); return w ? (GtkWidget *)w->r55_frame_label : NULL; }
void gtk_frame_set_label_widget(GtkFrame *f, GtkWidget *l) { GtkWidget *w = W(f); if (w) { w->r55_frame_label = l; if (l) gtk_widget_set_parent(l, w); } }
/* Toggle button */
GType gtk_toggle_button_get_type(void) { return 0x5104; }
gboolean gtk_toggle_button_get_inconsistent(GtkToggleButton *t) { GtkWidget *w = W(t); return w && w->r51_toggle_inconsistent; }
void gtk_toggle_button_set_inconsistent(GtkToggleButton *t, gboolean v) { GtkWidget *w = W(t); if (w) w->r51_toggle_inconsistent = v ? 1 : 0; }
gboolean gtk_toggle_button_get_mode(GtkToggleButton *t) { GtkWidget *w = W(t); return w ? (w->r51_toggle_mode ? FALSE : TRUE) : TRUE; }
/* Revealer */
GType gtk_revealer_get_type(void) { return 0x5105; }
gboolean gtk_revealer_get_child_revealed(GtkRevealer *r) { GtkWidget *w = W(r); return w && w->reveal_child; }
guint gtk_revealer_get_transition_duration(GtkRevealer *r) { GtkWidget *w = W(r); return w ? (guint)w->r51_rev_dur : 0; }
gint gtk_revealer_get_transition_type(GtkRevealer *r) { GtkWidget *w = W(r); return w ? w->r51_rev_type : 0; }
/* Orientable */
GType gtk_orientable_get_type(void) { return 0x5106; }
GtkOrientation gtk_orientable_get_orientation(GtkOrientable *o) { GtkWidget *w = W(o); return w ? w->orientation : GTK_ORIENTATION_HORIZONTAL; }
void gtk_orientable_set_orientation(GtkOrientable *o, GtkOrientation ori) { GtkWidget *w = W(o); if (w) w->orientation = ori; }
/* Size group */
typedef struct OkCompatSizeGroup { int ignore_hidden; GList *widgets; } OkCompatSizeGroup;
GType gtk_size_group_get_type(void) { return 0x5107; }
void gtk_size_group_set_ignore_hidden(GtkSizeGroup *g, gboolean v) { OkCompatSizeGroup *s = (OkCompatSizeGroup *)g; if (s) s->ignore_hidden = v ? 1 : 0; }
gboolean gtk_size_group_get_ignore_hidden(GtkSizeGroup *g) { OkCompatSizeGroup *s = (OkCompatSizeGroup *)g; return s && s->ignore_hidden; }
/* Calendar */
GType gtk_calendar_get_type(void) { return 0x5108; }
gint gtk_calendar_get_detail_height_rows(GtkCalendar *c) { GtkWidget *w = W(c); return w ? w->r51_cal_rows : 0; }
void gtk_calendar_set_detail_height_rows(GtkCalendar *c, gint r) { GtkWidget *w = W(c); if (w) w->r51_cal_rows = r; }
gint gtk_calendar_get_detail_width_chars(GtkCalendar *c) { GtkWidget *w = W(c); return w ? w->r51_cal_cols : 0; }
void gtk_calendar_set_detail_width_chars(GtkCalendar *c, gint n) { GtkWidget *w = W(c); if (w) w->r51_cal_cols = n; }
/* Level bar */
GType gtk_level_bar_get_type(void) { return 0x5109; }
gboolean gtk_level_bar_get_inverted(GtkLevelBar *b) { GtkWidget *w = W(b); return w && w->r51_level_inv; }
void gtk_level_bar_set_inverted(GtkLevelBar *b, gboolean v) { GtkWidget *w = W(b); if (w) w->r51_level_inv = v ? 1 : 0; }
/* Progress bar pulse */
GType gtk_progress_bar_get_type(void) { return 0x5110; }
gdouble gtk_progress_bar_get_pulse_step(GtkProgressBar *p) { GtkWidget *w = W(p); return w ? w->r51_pulse : 0.1; }
void gtk_progress_bar_set_pulse_step(GtkProgressBar *p, gdouble v) { GtkWidget *w = W(p); if (w) w->r51_pulse = v; }
/* Popover */
GType gtk_popover_get_type(void) { return 0x5111; }
GType gtk_popover_menu_get_type(void) { return 0x5112; }
GtkWidget *gtk_popover_new_from_model(GtkWidget *rel, GMenuModel *model) { GtkWidget *p = gtk_popover_new(rel); if (p) p->r51_pop_model = model; return p; }
void gtk_popover_bind_model(GtkPopover *p, GMenuModel *model, const gchar *ns) { GtkWidget *w = W(p); (void)ns; if (w) w->r51_pop_model = model; }
gboolean gtk_popover_get_transitions_enabled(GtkPopover *p) { GtkWidget *w = W(p); return !w || w->r51_pop_trans; }
void gtk_popover_set_default_widget(GtkPopover *p, GtkWidget *c) { GtkWidget *w = W(p); if (w) w->r51_pop_default = c; }
GtkWidget *gtk_popover_get_default_widget(GtkPopover *p) { GtkWidget *w = W(p); return w ? (GtkWidget *)w->r51_pop_default : NULL; }
/* Header bar */
GType gtk_header_bar_get_type(void) { return 0x5113; }
gboolean gtk_header_bar_get_show_close_button(GtkHeaderBar *b) { GtkWidget *w = W(b); return !w || w->r51_hdr_show_close; }
gboolean gtk_header_bar_get_has_subtitle(GtkHeaderBar *b) { GtkWidget *w = W(b); return !w || w->r51_hdr_subtitle_show; }
void gtk_header_bar_set_has_subtitle(GtkHeaderBar *b, gboolean v) { GtkWidget *w = W(b); if (w) w->r51_hdr_subtitle_show = v ? 1 : 0; }
const gchar *gtk_header_bar_get_decoration_layout(GtkHeaderBar *b) { GtkWidget *w = W(b); return w ? w->r51_hdr_decoration : NULL; }
GtkWidget *gtk_header_bar_get_custom_title(GtkHeaderBar *b) { GtkWidget *w = W(b); return w ? (GtkWidget *)w->r51_hdr_custom : NULL; }
/* Shortcut label */
typedef struct OkCompatShortcutLabel { char *accel, *disabled; } OkCompatShortcutLabel;
GType gtk_shortcut_label_get_type(void) { return 0x5114; }
GtkWidget *gtk_shortcut_label_new(const gchar *accel) { GtkWidget *w = gtk_label_new(accel ? accel : ""); if (w) w->r49_mlen = 1; return w; }
void gtk_shortcut_label_set_accelerator(GtkShortcutLabel *s, const gchar *a) { GtkWidget *w = W(s); if (w) { g_free(w->text); w->text = g_strdup(a); } }
const gchar *gtk_shortcut_label_get_accelerator(GtkShortcutLabel *s) { GtkWidget *w = W(s); return w ? w->text : NULL; }
void gtk_shortcut_label_set_disabled_text(GtkShortcutLabel *s, const gchar *t) { GtkWidget *w = W(s); if (w) w->r42_places_loc = g_strdup(t); }
const gchar *gtk_shortcut_label_get_disabled_text(GtkShortcutLabel *s) { GtkWidget *w = W(s); return w ? w->r42_places_loc : NULL; }
/* Invisible */
GType gtk_invisible_get_type(void) { return 0x5115; }
GtkWidget *gtk_invisible_new(void) { return gtk_label_new(""); }
GtkWidget *gtk_invisible_new_for_screen(GdkScreen *screen) { (void)screen; return gtk_invisible_new(); }
GdkScreen *gtk_invisible_get_screen(GtkInvisible *in) { (void)in; return NULL; }
void gtk_invisible_set_screen(GtkInvisible *in, GdkScreen *screen) { (void)in; (void)screen; }
/* Mount operation */
typedef struct OkMount { GtkWindow *parent; GdkScreen *screen; int showing; } OkMount;
GType gtk_mount_operation_get_type(void) { return 0x5116; }
GtkMountOperation *gtk_mount_operation_new(GtkWindow *parent) { OkMount *m = g_new0(OkMount, 1); m->parent = parent; return (GtkMountOperation *)m; }
GtkWindow *gtk_mount_operation_get_parent(GtkMountOperation *o) { OkMount *m = (OkMount *)o; return m ? m->parent : NULL; }
void gtk_mount_operation_set_parent(GtkMountOperation *o, GtkWindow *p) { OkMount *m = (OkMount *)o; if (m) m->parent = p; }
GdkScreen *gtk_mount_operation_get_screen(GtkMountOperation *o) { OkMount *m = (OkMount *)o; return m ? m->screen : NULL; }
void gtk_mount_operation_set_screen(GtkMountOperation *o, GdkScreen *s) { OkMount *m = (OkMount *)o; if (m) m->screen = s; }
gboolean gtk_mount_operation_is_showing(GtkMountOperation *o) { OkMount *m = (OkMount *)o; return m && m->showing; }
/* Message dialog */
GType gtk_message_dialog_get_type(void) { return 0x5117; }
void gtk_message_dialog_format_secondary_markup(GtkMessageDialog *d, const gchar *fmt, ...) { (void)d; (void)fmt; }
GtkWidget *gtk_message_dialog_get_image(GtkMessageDialog *d) { (void)d; return NULL; }
void gtk_message_dialog_set_image(GtkMessageDialog *d, GtkWidget *im) { (void)d; (void)im; }
GtkWidget *gtk_message_dialog_get_message_area(GtkMessageDialog *d) { return gtk_dialog_get_content_area((GtkDialog *)d); }
