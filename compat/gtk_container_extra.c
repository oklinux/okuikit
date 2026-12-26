/* Round 26: container helpers */
#include "gtk_internal.h"
#include <stdarg.h>
#include <string.h>

typedef void (*OkCompatCallback)(GtkWidget *, gpointer);
GType gtk_container_get_type(void) { return 0x2401; }
void gtk_container_add_with_properties(GtkContainer *container, GtkWidget *widget, const gchar *first_prop_name, ...) { if (!container || !widget) return; va_list ap; va_start(ap, first_prop_name); for (const gchar *n = first_prop_name; n; n = va_arg(ap, const gchar *)) { if (strcmp(n, "expand") == 0) widget->hexpand = widget->vexpand = va_arg(ap, int) != 0; else if (strcmp(n, "hexpand") == 0) widget->hexpand = va_arg(ap, int) != 0; else if (strcmp(n, "vexpand") == 0) widget->vexpand = va_arg(ap, int) != 0; else (void)va_arg(ap, gpointer); } va_end(ap); gtk_container_add(container, widget); }
GtkWidget *gtk_container_get_focus_child(GtkContainer *c) { return c ? ((GtkWidget *)c)->focus_child : NULL; }
void gtk_container_set_focus_child(GtkContainer *c, GtkWidget *child) { if (c) ((GtkWidget *)c)->focus_child = child; }
GList *gtk_container_get_focus_chain(GtkContainer *c) { return c ? g_list_copy(((GtkWidget *)c)->focus_chain) : NULL; }
void gtk_container_set_focus_chain(GtkContainer *c, GList *list) { GtkWidget *w = (GtkWidget *)c; if (!w) return; g_list_free(w->focus_chain); w->focus_chain = g_list_copy(list); }
void gtk_container_unset_focus_chain(GtkContainer *c) { GtkWidget *w = (GtkWidget *)c; if (!w) return; g_list_free(w->focus_chain); w->focus_chain = NULL; }
GtkAdjustment *gtk_container_get_focus_hadjustment(GtkContainer *c) { return c ? ((GtkWidget *)c)->focus_hadj : NULL; }
void gtk_container_set_focus_hadjustment(GtkContainer *c, GtkAdjustment *a) { if (c) ((GtkWidget *)c)->focus_hadj = a; }
GtkAdjustment *gtk_container_get_focus_vadjustment(GtkContainer *c) { return c ? ((GtkWidget *)c)->focus_vadj : NULL; }
void gtk_container_set_focus_vadjustment(GtkContainer *c, GtkAdjustment *a) { if (c) ((GtkWidget *)c)->focus_vadj = a; }
GtkResizeMode gtk_container_get_resize_mode(GtkContainer *c) { return c ? (GtkResizeMode)((GtkWidget *)c)->resize_mode : GTK_RESIZE_PARENT; }
void gtk_container_set_resize_mode(GtkContainer *c, GtkResizeMode m) { if (c) ((GtkWidget *)c)->resize_mode = (int)m; }
void gtk_container_set_reallocate_redraws(GtkContainer *c, gboolean redraws) { (void)c; (void)redraws; }
void gtk_container_resize_children(GtkContainer *c) { (void)c; }
GtkWidgetPath *gtk_container_get_path_for_child(GtkContainer *c, GtkWidget *child) { (void)c; (void)child; return NULL; }
void gtk_container_forall(GtkContainer *c, OkCompatCallback cb, gpointer data) { GtkWidget *w = (GtkWidget *)c; if (!w || !cb) return; for (int i = 0; i < w->n_children; i++) cb(w->children[i], data); }
gboolean gtk_container_propagate_draw(GtkContainer *c, GtkWidget *child, gpointer cr) { (void)c; (void)child; (void)cr; return FALSE; }
GType gtk_container_child_type(GtkContainer *c) { (void)c; return 0; }
GList *gtk_container_class_list_child_properties(gpointer klass, guint *n) { (void)klass; if (n) *n = 0; return NULL; }
gpointer gtk_container_class_find_child_property(gpointer klass, const gchar *name) { (void)klass; (void)name; return NULL; }
void gtk_container_class_install_child_property(gpointer klass, guint id, gpointer pspec) { (void)klass; (void)id; (void)pspec; }
void gtk_container_class_install_child_properties(gpointer klass, guint n, gpointer pspecs) { (void)klass; (void)n; (void)pspecs; }
void gtk_container_class_handle_border_width(gpointer klass) { (void)klass; }
static void cprop_set(GtkWidget *child, const gchar *name, va_list *ap) { if (!child || !name) return; if (strcmp(name, "expand") == 0) { gboolean v = va_arg(*ap, int); child->hexpand = child->vexpand = v != 0; } else if (strcmp(name, "hexpand") == 0) child->hexpand = va_arg(*ap, int) != 0; else if (strcmp(name, "vexpand") == 0) child->vexpand = va_arg(*ap, int) != 0; else if (strcmp(name, "halign") == 0) child->halign = va_arg(*ap, GtkAlign); else if (strcmp(name, "valign") == 0) child->valign = va_arg(*ap, GtkAlign); else if (strcmp(name, "margin-start") == 0) child->margin_start = va_arg(*ap, int); else if (strcmp(name, "margin-end") == 0) child->margin_end = va_arg(*ap, int); else if (strcmp(name, "margin-top") == 0) child->margin_top = va_arg(*ap, int); else if (strcmp(name, "margin-bottom") == 0) child->margin_bottom = va_arg(*ap, int); else if (strcmp(name, "xalign") == 0) child->label_xalign = (float)va_arg(*ap, double); else (void)va_arg(*ap, gpointer); }
void gtk_container_child_set(GtkContainer *c, GtkWidget *child, const gchar *first, ...) { (void)c; va_list ap; va_start(ap, first); const gchar *n = first; while (n) { cprop_set(child, n, &ap); n = va_arg(ap, const gchar *); if (n) { /* value already consumed in cprop_set */ } } va_end(ap); }
void gtk_container_child_get(GtkContainer *c, GtkWidget *child, const gchar *first, ...) { (void)c; va_list ap; va_start(ap, first); const gchar *n = first; while (n) { gpointer out = va_arg(ap, gpointer); if (!child || !out) { } else if (strcmp(n, "expand") == 0) *(gboolean *)out = child->hexpand && child->vexpand; else if (strcmp(n, "hexpand") == 0) *(gboolean *)out = child->hexpand != 0; else if (strcmp(n, "vexpand") == 0) *(gboolean *)out = child->vexpand != 0; n = va_arg(ap, const gchar *); } va_end(ap); }
void gtk_container_child_set_property(GtkContainer *c, GtkWidget *child, const gchar *name, const GValue *value) { (void)c; if (!child || !name || !value) return; if (strcmp(name, "expand") == 0) child->hexpand = child->vexpand = g_value_get_boolean(value); }
void gtk_container_child_get_property(GtkContainer *c, GtkWidget *child, const gchar *name, GValue *value) { (void)c; if (!child || !name || !value) return; if (strcmp(name, "expand") == 0) { g_value_init(value, G_TYPE_BOOLEAN); g_value_set_boolean(value, child->hexpand && child->vexpand); } }
void gtk_container_child_set_valist(GtkContainer *c, GtkWidget *child, const gchar *first, va_list ap) { (void)c; va_list cp; va_copy(cp, ap); for (const gchar *n = first; n; n = va_arg(cp, const gchar *)) { if (strcmp(n, "expand") == 0) child->hexpand = child->vexpand = va_arg(cp, int) != 0; else if (strcmp(n, "hexpand") == 0) child->hexpand = va_arg(cp, int) != 0; else if (strcmp(n, "vexpand") == 0) child->vexpand = va_arg(cp, int) != 0; else (void)va_arg(cp, gpointer); } va_end(cp); }
void gtk_container_child_get_valist(GtkContainer *c, GtkWidget *child, const gchar *first, va_list ap) { (void)c; (void)child; (void)first; (void)ap; }
void gtk_container_child_notify(GtkContainer *c, GtkWidget *child, const gchar *name) { (void)c; (void)child; (void)name; }
void gtk_container_child_notify_by_pspec(GtkContainer *c, GtkWidget *child, gpointer pspec) { (void)c; (void)child; (void)pspec; }
