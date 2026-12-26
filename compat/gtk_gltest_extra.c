/* Round 45: real GtkGLArea state and gtk_test_* helpers */
#include "gtk_internal.h"
#include <string.h>
#include <stdarg.h>
static GtkWidget *GL(gpointer p) { return (GtkWidget *)p; }
GType gtk_gl_area_get_type(void) { return 0x4501; }
GtkWidget *gtk_gl_area_new(void) { GtkWidget *w = gtk_box_new(GTK_ORIENTATION_VERTICAL, 0); if (w) { w->r44_gl_auto = 1; w->r44_gl_depth = 1; w->r44_gl_req_major = 3; w->r44_gl_req_minor = 2; } return w; }
gboolean gtk_gl_area_get_auto_render(GtkGLArea *a) { GtkWidget *w = GL(a); return w && w->r44_gl_auto; }
void gtk_gl_area_set_auto_render(GtkGLArea *a, gboolean v) { GtkWidget *w = GL(a); if (w) w->r44_gl_auto = v ? 1 : 0; }
GdkGLContext *gtk_gl_area_get_context(GtkGLArea *a) { (void)a; return NULL; }
GError *gtk_gl_area_get_error(GtkGLArea *a) { GtkWidget *w = GL(a); return w && w->r44_gl_err ? (GError *)0x1 : NULL; }
gboolean gtk_gl_area_get_has_alpha(GtkGLArea *a) { GtkWidget *w = GL(a); return w && w->r44_gl_alpha; }
void gtk_gl_area_set_has_alpha(GtkGLArea *a, gboolean v) { GtkWidget *w = GL(a); if (w) w->r44_gl_alpha = v ? 1 : 0; }
gboolean gtk_gl_area_get_has_depth_buffer(GtkGLArea *a) { GtkWidget *w = GL(a); return w && w->r44_gl_depth; }
void gtk_gl_area_set_has_depth_buffer(GtkGLArea *a, gboolean v) { GtkWidget *w = GL(a); if (w) w->r44_gl_depth = v ? 1 : 0; }
gboolean gtk_gl_area_get_has_stencil_buffer(GtkGLArea *a) { GtkWidget *w = GL(a); return w && w->r44_gl_stencil; }
void gtk_gl_area_set_has_stencil_buffer(GtkGLArea *a, gboolean v) { GtkWidget *w = GL(a); if (w) w->r44_gl_stencil = v ? 1 : 0; }
void gtk_gl_area_get_required_version(GtkGLArea *a, gint *major, gint *minor) { GtkWidget *w = GL(a); if (major) *major = w ? w->r44_gl_req_major : 0; if (minor) *minor = w ? w->r44_gl_req_minor : 0; }
void gtk_gl_area_set_required_version(GtkGLArea *a, gint major, gint minor) { GtkWidget *w = GL(a); if (w) { w->r44_gl_req_major = major; w->r44_gl_req_minor = minor; } }
gboolean gtk_gl_area_get_use_es(GtkGLArea *a) { GtkWidget *w = GL(a); return w && w->r44_gl_es; }
void gtk_gl_area_set_use_es(GtkGLArea *a, gboolean v) { GtkWidget *w = GL(a); if (w) w->r44_gl_es = v ? 1 : 0; }
void gtk_gl_area_set_error(GtkGLArea *a, const GError *e) { GtkWidget *w = GL(a); if (w) w->r44_gl_err = e ? g_strdup("error") : NULL; }
void gtk_gl_area_queue_render(GtkGLArea *a) { (void)a; gtk_widget_queue_draw((GtkWidget *)a); }
void gtk_gl_area_make_current(GtkGLArea *a) { (void)a; }
void gtk_gl_area_attach_buffers(GtkGLArea *a) { (void)a; }

static GtkWidget *find_type(GtkWidget *w, GType t) { if (!w) return NULL; if ((GType)w->parent_instance.type_tag == t) return w; for (int i = 0; i < w->n_children; i++) { GtkWidget *r = find_type(w->children[i], t); if (r) return r; } return NULL; }
GtkWidget *gtk_test_create_widget(GType type, const gchar *first_name, ...) { (void)first_name; return g_object_new(type, NULL); }
GtkWidget *gtk_test_create_simple_window(const gchar *title, const gchar *text) { GtkWidget *w = gtk_window_new(GTK_WINDOW_TOPLEVEL); if (title) gtk_window_set_title((GtkWindow *)w, title); if (text) { GtkWidget *l = gtk_label_new(text); gtk_container_add((GtkContainer *)w, l); } return w; }
GtkWidget *gtk_test_display_button_window(const gchar *title, const gchar *text, ...) { return gtk_test_create_simple_window(title, text); }
GtkWidget *gtk_test_find_widget(GtkWidget *widget, const gchar *pattern, GType type) { if (!widget) return NULL; if ((type == 0 || (GType)widget->parent_instance.type_tag == type)) { const char *txt = widget->r42_editable_text ? widget->r42_editable_text : widget->text; if (!pattern || (txt && strstr(txt, pattern))) return widget; } for (int i = 0; i < widget->n_children; i++) { GtkWidget *r = gtk_test_find_widget(widget->children[i], pattern, type); if (r) return r; } return NULL; }
GtkWidget *gtk_test_find_label(GtkWidget *widget, const gchar *pattern) { return gtk_test_find_widget(widget, pattern, GTK_TYPE_LABEL); }
GtkWidget *gtk_test_find_sibling(GtkWidget *base, GType type) { return base && base->parent ? find_type(base->parent, type) : NULL; }
void gtk_test_init(int *argcp, char ***argvp, ...) { (void)argcp; (void)argvp; }
static const GType test_types[] = { GTK_TYPE_BUTTON, GTK_TYPE_LABEL, GTK_TYPE_ENTRY, GTK_TYPE_WINDOW, GTK_TYPE_BOX };
const GType *gtk_test_list_all_types(guint *n) { if (n) *n = (guint)(sizeof(test_types) / sizeof(test_types[0])); return test_types; }
void gtk_test_register_all_types(void) { }
double gtk_test_slider_get_value(GtkWidget *w) { return w ? w->range_value : 0; }
void gtk_test_slider_set_perc(GtkWidget *w, double pct) { if (!w) return; double v = w->range_min + (w->range_max - w->range_min) * pct / 100.0; w->range_value = v; gtk_range_set_value((GtkRange *)w, v); }
gboolean gtk_test_spin_button_click(GtkSpinButton *s, guint button, gboolean up) { GtkWidget *w = (GtkWidget *)s; if (!w) return FALSE; double v = w->range_value + (up ? 1 : -1) * w->range_step; if (v < w->range_min) v = w->range_min; if (v > w->range_max) v = w->range_max; w->range_value = v; (void)button; return TRUE; }
gchar *gtk_test_text_get(GtkWidget *w) { if (!w) return NULL; return g_strdup(w->r42_editable_text ? w->r42_editable_text : (w->text ? w->text : "")); }
void gtk_test_text_set(GtkWidget *w, const gchar *s) { if (!w) return; g_free(w->r42_editable_text); w->r42_editable_text = g_strdup(s ? s : ""); }
gboolean gtk_test_widget_click(GtkWidget *w, guint button, GdkModifierType mods) { (void)button; (void)mods; if (!w) return FALSE; if ((GType)w->parent_instance.type_tag == GTK_TYPE_BUTTON) gtk_button_clicked((GtkButton *)w); return TRUE; }
gboolean gtk_test_widget_send_key(GtkWidget *w, guint keyval, GdkModifierType mods) { (void)w; (void)keyval; (void)mods; return FALSE; }
void gtk_test_widget_wait_for_draw(GtkWidget *w) { (void)w; }
