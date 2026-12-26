/* Round 47: scrollable, buildable, color chooser and progress bar accessors */
#include "gtk_internal.h"
#include <string.h>
static GtkWidget *IW(gpointer p) { return (GtkWidget *)p; }
GType gtk_scrollable_get_type(void) { return 0x4701; }
GType gtk_buildable_get_type(void) { return 0x4702; }
GType gtk_color_chooser_get_type(void) { return 0x4703; }
GType gtk_color_chooser_widget_get_type(void) { return 0x4704; }
GType gtk_color_chooser_dialog_get_type(void) { return 0x4705; }
GtkAdjustment *gtk_scrollable_get_hadjustment(GtkScrollable *s) { GtkWidget *w = IW(s); return w ? (GtkAdjustment *)w->r47_hadj : NULL; }
void gtk_scrollable_set_hadjustment(GtkScrollable *s, GtkAdjustment *a) { GtkWidget *w = IW(s); if (w) w->r47_hadj = a; }
GtkAdjustment *gtk_scrollable_get_vadjustment(GtkScrollable *s) { GtkWidget *w = IW(s); return w ? (GtkAdjustment *)w->r47_vadj : NULL; }
void gtk_scrollable_set_vadjustment(GtkScrollable *s, GtkAdjustment *a) { GtkWidget *w = IW(s); if (w) w->r47_vadj = a; }
GtkScrollablePolicy gtk_scrollable_get_hscroll_policy(GtkScrollable *s) { GtkWidget *w = IW(s); return w ? (GtkScrollablePolicy)w->r47_hpol : 0; }
void gtk_scrollable_set_hscroll_policy(GtkScrollable *s, GtkScrollablePolicy p) { GtkWidget *w = IW(s); if (w) w->r47_hpol = (int)p; }
GtkScrollablePolicy gtk_scrollable_get_vscroll_policy(GtkScrollable *s) { GtkWidget *w = IW(s); return w ? (GtkScrollablePolicy)w->r47_vpol : 0; }
void gtk_scrollable_set_vscroll_policy(GtkScrollable *s, GtkScrollablePolicy p) { GtkWidget *w = IW(s); if (w) w->r47_vpol = (int)p; }
gboolean gtk_scrollable_get_border(GtkScrollable *s, GtkBorder *b) { (void)s; if (b) { b->left = b->right = b->top = b->bottom = 0; } return TRUE; }
void gtk_buildable_set_name(GtkBuildable *b, const gchar *name) { GtkWidget *w = IW(b); if (w) { g_free(w->widget_name); w->widget_name = g_strdup(name); } }
const gchar *gtk_buildable_get_name(GtkBuildable *b) { GtkWidget *w = IW(b); return w ? w->widget_name : NULL; }
void gtk_buildable_add_child(GtkBuildable *b, GtkBuilder *builder, GObject *child, const gchar *type) { (void)builder; (void)type; GtkWidget *w = IW(b); if (w && child) gtk_container_add((GtkContainer *)w, (GtkWidget *)child); }
GObject *gtk_buildable_construct_child(GtkBuildable *b, GtkBuilder *builder, const gchar *name) { (void)b; (void)builder; (void)name; return NULL; }
GObject *gtk_buildable_get_internal_child(GtkBuildable *b, GtkBuilder *builder, const gchar *name) { (void)b; (void)builder; (void)name; return NULL; }
void gtk_buildable_parser_finished(GtkBuildable *b, GtkBuilder *builder) { (void)b; (void)builder; }
void gtk_buildable_custom_finished(GtkBuildable *b, GtkBuilder *builder, GObject *child, const gchar *tag, gpointer data) { (void)b; (void)builder; (void)child; (void)tag; (void)data; }
void gtk_buildable_custom_tag_end(GtkBuildable *b, GtkBuilder *builder, GObject *child, const gchar *tag, gpointer *data) { (void)b; (void)builder; (void)child; (void)tag; (void)data; }
gboolean gtk_buildable_custom_tag_start(GtkBuildable *b, GtkBuilder *builder, GObject *child, const gchar *tag, GMarkupParser *parser, gpointer *data) { (void)b; (void)builder; (void)child; (void)tag; (void)parser; (void)data; return FALSE; }
void gtk_buildable_set_buildable_property(GtkBuildable *b, GtkBuilder *builder, const gchar *name, const GValue *value) { (void)b; (void)builder; (void)name; (void)value; }
GtkWidget *gtk_color_chooser_widget_new(void) { GtkWidget *w = gtk_box_new(GTK_ORIENTATION_VERTICAL, 0); if (w) { w->r47_ca = 1.0; } return w; }
GtkWidget *gtk_color_chooser_dialog_new(const gchar *title, GtkWindow *parent) { (void)parent; GtkWidget *w = gtk_dialog_new(); if (title) gtk_window_set_title((GtkWindow *)w, title); if (w) { w->r47_ca = 1.0; } return w; }
void gtk_color_chooser_set_rgba(GtkColorChooser *c, const GdkRGBA *col) { GtkWidget *w = IW(c); if (w && col) { w->r47_cr = col->red; w->r47_cg = col->green; w->r47_cb = col->blue; w->r47_ca = col->alpha; w->r47_color_set = 1; } }
void gtk_color_chooser_get_rgba(GtkColorChooser *c, GdkRGBA *col) { GtkWidget *w = IW(c); if (col) { col->red = w ? w->r47_cr : 0; col->green = w ? w->r47_cg : 0; col->blue = w ? w->r47_cb : 0; col->alpha = w ? w->r47_ca : 1; } }
gboolean gtk_color_chooser_get_use_alpha(GtkColorChooser *c) { GtkWidget *w = IW(c); return w && w->r47_use_alpha; }
void gtk_color_chooser_set_use_alpha(GtkColorChooser *c, gboolean v) { GtkWidget *w = IW(c); if (w) w->r47_use_alpha = v ? 1 : 0; }
void gtk_color_chooser_add_palette(GtkColorChooser *c, GtkOrientation o, gint per_line, gint n, GdkRGBA *colors) { (void)c; (void)o; (void)per_line; (void)n; (void)colors; }
gboolean gtk_progress_bar_get_inverted(GtkProgressBar *p) { GtkWidget *w = IW(p); return w && w->r47_pb_inv; }
gboolean gtk_progress_bar_get_show_text(GtkProgressBar *p) { GtkWidget *w = IW(p); return w && w->show_text; }
const gchar *gtk_progress_bar_get_text(GtkProgressBar *p) { GtkWidget *w = IW(p); return w ? w->text : NULL; }
PangoEllipsizeMode gtk_progress_bar_get_ellipsize(GtkProgressBar *p) { GtkWidget *w = IW(p); return w ? (PangoEllipsizeMode)w->r47_pb_ellipsize : 0; }
void gtk_progress_bar_set_ellipsize(GtkProgressBar *p, PangoEllipsizeMode m) { GtkWidget *w = IW(p); if (w) w->r47_pb_ellipsize = (int)m; }
