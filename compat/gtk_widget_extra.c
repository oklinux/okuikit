/* Round 21: GtkWidget auxiliary APIs */
#include "gtk_internal.h"
#include <string.h>
struct _GtkAccessible { GObject parent_instance; GtkWidget *widget; };
typedef struct _GtkAccessible GtkAccessible;
typedef gboolean (*OkTickCb)(GtkWidget *, GdkFrameClock *, gpointer);
GType gtk_accessible_get_type(void) { return 0x2101; }
guint gtk_widget_add_tick_callback(GtkWidget *w, OkTickCb cb, gpointer data, gpointer notify) { (void)w; (void)cb; (void)data; (void)notify; return 1; }
void gtk_widget_remove_tick_callback(GtkWidget *w, guint id) { (void)w; (void)id; }
void gtk_widget_add_mnemonic_label(GtkWidget *w, GtkWidget *label) { (void)w; (void)label; }
void gtk_widget_remove_mnemonic_label(GtkWidget *w, GtkWidget *label) { (void)w; (void)label; }
GList *gtk_widget_list_mnemonic_labels(GtkWidget *w) { (void)w; return NULL; }
GList *gtk_widget_list_accel_closures(GtkWidget *w) { (void)w; return NULL; }
gboolean gtk_widget_remove_accelerator(GtkWidget *w, GtkAccelGroup *ag, guint key, gpointer mods) { (void)w; (void)ag; (void)key; (void)mods; return FALSE; }
gboolean gtk_widget_compute_expand(GtkWidget *w, GtkOrientation o) { return w ? (o == GTK_ORIENTATION_HORIZONTAL ? w->hexpand != 0 : w->vexpand != 0) : FALSE; }
gboolean gtk_widget_draw(GtkWidget *w, cairo_t *cr) { (void)w; (void)cr; return FALSE; }
GtkAccessible *gtk_widget_get_accessible(GtkWidget *w) { static GtkAccessible a; a.widget = w; return &a; }
gpointer gtk_widget_get_action_group(GtkWidget *w, const gchar *prefix) { (void)w; (void)prefix; return NULL; }
gpointer gtk_widget_get_font_options(GtkWidget *w) { (void)w; return NULL; }
void gtk_widget_set_font_options(GtkWidget *w, gpointer options) { (void)w; (void)options; }
GtkRequisition *gtk_widget_get_requisition(GtkWidget *w) {
    static GtkRequisition r; if (!w) { memset(&r, 0, sizeof r); return &r; }
    gint mw = 0, nw = 0, mh = 0, nh = 0; gtk_widget_get_preferred_width(w, &mw, &nw); gtk_widget_get_preferred_height(w, &mh, &nh); r.width = nw; r.height = nh; return &r;
}
GtkWidget *gtk_widget_get_template_child(GtkWidget *w, GType type, const gchar *name) { (void)w; (void)type; (void)name; return NULL; }
GtkAlign gtk_widget_get_valign_with_baseline(GtkWidget *w) { return w ? w->valign : GTK_ALIGN_FILL; }
void gtk_widget_init_template(GtkWidget *w) { (void)w; }
void gtk_widget_insert_action_group(GtkWidget *w, const gchar *name, gpointer group) { (void)w; (void)name; (void)group; }
gboolean gtk_widget_is_sensitive(GtkWidget *w) { return w ? w->sensitive != 0 : FALSE; }
GList *gtk_widget_list_action_prefixes(GtkWidget *w) { (void)w; return NULL; }
void gtk_widget_path_free(GtkWidgetPath *p) { if (p) gtk_widget_path_unref(p); }
cairo_region_t *gtk_widget_region_intersect(GtkWidget *w, const cairo_region_t *region) { (void)w; (void)region; return NULL; }
void gtk_widget_set_parent(GtkWidget *w, GtkWidget *parent) { if (w) w->parent = parent; }
void gtk_widget_size_allocate_with_baseline(GtkWidget *w, const GtkAllocation *a, gint baseline) { (void)baseline; if (w && a) gtk_widget_set_allocation(w, a); }
void gtk_widget_unparent(GtkWidget *w) {
    if (!w || !w->parent) return; GtkWidget *p = w->parent;
    for (gint i = 0; i < p->n_children; i++) if (p->children[i] == w) { memmove(&p->children[i], &p->children[i+1], sizeof(*p->children) * (p->n_children - i - 1)); p->n_children--; break; }
    w->parent = NULL;
}
void gtk_widget_reparent(GtkWidget *w, GtkWidget *new_parent) {
    if (!w || !new_parent) return; if (w->parent) gtk_widget_unparent(w);
    w->parent = new_parent;
    if (new_parent->n_children == new_parent->cap_children) { new_parent->cap_children = new_parent->cap_children ? new_parent->cap_children * 2 : 4; new_parent->children = g_realloc(new_parent->children, sizeof(*new_parent->children) * new_parent->cap_children); }
    new_parent->children[new_parent->n_children++] = w;
}
void gtk_widget_class_bind_template_callback_full(gpointer klass, const gchar *name, gpointer cb) { (void)klass; (void)name; (void)cb; }
void gtk_widget_class_bind_template_child_full(gpointer klass, const gchar *name, gboolean internal, gssize struct_offset) { (void)klass; (void)name; (void)internal; (void)struct_offset; }
gpointer gtk_widget_class_find_style_property(gpointer klass, GType type, const gchar *name) { (void)klass; (void)type; (void)name; return NULL; }
const gchar *gtk_widget_class_get_css_name(gpointer klass) { (void)klass; return "widget"; }
void gtk_widget_class_install_style_property(gpointer klass, gpointer pspec) { (void)klass; (void)pspec; }
void gtk_widget_class_install_style_property_parser(gpointer klass, gpointer pspec, gpointer parser) { (void)klass; (void)pspec; (void)parser; }
gpointer gtk_widget_class_list_style_properties(gpointer klass, guint *n) { (void)klass; if (n) *n = 0; return NULL; }
void gtk_widget_class_set_accessible_role(gpointer klass, gint role) { (void)klass; (void)role; }
void gtk_widget_class_set_accessible_type(gpointer klass, GType type) { (void)klass; (void)type; }
void gtk_widget_class_set_connect_func(gpointer klass, gpointer fn, gpointer data, gpointer destroy) { (void)klass; (void)fn; (void)data; (void)destroy; }
void gtk_widget_class_set_css_name(gpointer klass, const gchar *name) { (void)klass; (void)name; }
void gtk_widget_class_set_template(gpointer klass, gpointer bytes) { (void)klass; (void)bytes; }
void gtk_widget_class_set_template_from_resource(gpointer klass, const gchar *res) { (void)klass; (void)res; }
gboolean gtk_widget_device_is_shadowed(GtkWidget *w, gpointer device) { (void)w; (void)device; return FALSE; }
