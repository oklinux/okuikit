/* Round 18: cell renderer and cell area families */
#include "gtk_internal.h"
#include <string.h>

typedef struct _GtkCellArea {
    GObject parent_instance;
    GtkCellRenderer **cells; gint n_cells, cap_cells, spacing;
    GtkCellRenderer *focus_cell, *edited_cell; GtkWidget *edit_widget;
    char *path; gint mode;
} GtkCellArea;
typedef struct _GtkCellAreaBox GtkCellAreaBox;
struct _GtkCellAreaContext { GObject parent_instance; GtkCellArea *area; GdkRectangle alloc; gint pw, ph; };
typedef struct _GtkCellAreaContext GtkCellAreaContext;
GType gtk_cell_area_get_type(void) { return 0x1801; }
GType gtk_cell_area_box_get_type(void) { return 0x1802; }
GType gtk_cell_area_context_get_type(void) { return 0x1803; }
GType gtk_cell_renderer_accel_get_type(void) { return 0x1811; }
GType gtk_cell_renderer_combo_get_type(void) { return 0x1812; }
GType gtk_cell_renderer_pixbuf_get_type(void) { return 0x1813; }
GType gtk_cell_renderer_progress_get_type(void) { return 0x1814; }
GType gtk_cell_renderer_spin_get_type(void) { return 0x1815; }
GType gtk_cell_renderer_spinner_get_type(void) { return 0x1816; }
GType gtk_cell_renderer_text_get_type(void) { return 0x1817; }
GType gtk_cell_renderer_toggle_get_type(void) { return 0x1818; }
GType gtk_cell_renderer_get_type(void) { return 0x1810; }
gboolean gtk_cell_renderer_get_visible(GtkCellRenderer *c) { return c ? c->visible : FALSE; }

static GtkCellRenderer *cell_alloc(int sub) { GtkCellRenderer *c = g_malloc0(sizeof(GtkCellRenderer)); okgo_object_init(&c->parent_instance, 0, NULL); c->visible = 1; c->sensitive = 1; c->subtype = sub; c->toggle_activatable = TRUE; return c; }
GtkCellRenderer *gtk_cell_renderer_accel_new(void) { return cell_alloc(1); }
GtkCellRenderer *gtk_cell_renderer_combo_new(void) { return cell_alloc(2); }
GtkCellRenderer *gtk_cell_renderer_pixbuf_new(void) { return cell_alloc(3); }
GtkCellRenderer *gtk_cell_renderer_progress_new(void) { return cell_alloc(4); }
GtkCellRenderer *gtk_cell_renderer_spin_new(void) { return cell_alloc(5); }
GtkCellRenderer *gtk_cell_renderer_spinner_new(void) { return cell_alloc(6); }
GtkCellRenderer *gtk_cell_renderer_toggle_new(void) { return cell_alloc(8); }
void gtk_cell_renderer_get_alignment(GtkCellRenderer *c, gfloat *x, gfloat *y) { if (x) *x = c ? c->xalign : 0; if (y) *y = c ? c->yalign : 0; }
void gtk_cell_renderer_get_padding(GtkCellRenderer *c, gint *x, gint *y) { if (x) *x = c ? c->xpad : 0; if (y) *y = c ? c->ypad : 0; }
void gtk_cell_renderer_set_fixed_size(GtkCellRenderer *c, gint w, gint h) { if (c) { c->fixed_w = w; c->fixed_h = h; } }
void gtk_cell_renderer_get_fixed_size(GtkCellRenderer *c, gint *w, gint *h) { if (w) *w = c ? c->fixed_w : -1; if (h) *h = c ? c->fixed_h : -1; }
GtkSizeRequestMode gtk_cell_renderer_get_request_mode(GtkCellRenderer *c) { (void)c; return GTK_SIZE_REQUEST_CONSTANT_SIZE; }
void gtk_cell_renderer_get_preferred_width(GtkCellRenderer *c, GtkWidget *w, gint *min, gint *nat) { (void)w; gint v = (c && c->fixed_w > 0) ? c->fixed_w : 16; if (min) *min = v; if (nat) *nat = v; }
void gtk_cell_renderer_get_preferred_height(GtkCellRenderer *c, GtkWidget *w, gint *min, gint *nat) { (void)w; gint v = (c && c->fixed_h > 0) ? c->fixed_h : 16; if (min) *min = v; if (nat) *nat = v; }
void gtk_cell_renderer_get_preferred_width_for_height(GtkCellRenderer *c, GtkWidget *w, gint h, gint *min, gint *nat) { gtk_cell_renderer_get_preferred_width(c, w, min, nat); }
void gtk_cell_renderer_get_preferred_height_for_width(GtkCellRenderer *c, GtkWidget *w, gint wd, gint *min, gint *nat) { gtk_cell_renderer_get_preferred_height(c, w, min, nat); }
void gtk_cell_renderer_get_preferred_size(GtkCellRenderer *c, GtkWidget *w, GtkRequisition *min, GtkRequisition *nat) {
    gint a, b; if (min) { gtk_cell_renderer_get_preferred_width(c, w, &a, &b); min->width = a; gtk_cell_renderer_get_preferred_height(c, w, &a, &b); min->height = a; }
    if (nat) { gtk_cell_renderer_get_preferred_width(c, w, &a, &b); nat->width = b; gtk_cell_renderer_get_preferred_height(c, w, &a, &b); nat->height = b; }
}
void gtk_cell_renderer_get_size(GtkCellRenderer *c, GtkWidget *w, const GdkRectangle *area, gint *xoff, gint *yoff, gint *width, gint *height) {
    gint minw = 0, natw = 0; gtk_cell_renderer_get_preferred_width(c, w, &minw, &natw);
    gint minh = 0, nath = 0; gtk_cell_renderer_get_preferred_height(c, w, &minh, &nath);
    if (xoff) *xoff = 0; if (yoff) *yoff = 0; if (width) *width = natw; if (height) *height = nath; (void)area;
}
void gtk_cell_renderer_render(GtkCellRenderer *c, cairo_t *cr, GtkWidget *w, const GdkRectangle *bg, const GdkRectangle *cell, guint flags) { (void)c; (void)cr; (void)w; (void)bg; (void)cell; (void)flags; }
gboolean gtk_cell_renderer_activate(GtkCellRenderer *c, GdkEvent *ev, GtkWidget *w, const gchar *path, const GdkRectangle *bg, const GdkRectangle *cell, guint flags) { (void)c; (void)ev; (void)w; (void)path; (void)bg; (void)cell; (void)flags; return FALSE; }
GtkCellEditable *gtk_cell_renderer_start_editing(GtkCellRenderer *c, GdkEvent *ev, GtkWidget *w, const gchar *path, const GdkRectangle *bg, const GdkRectangle *cell, guint flags) { (void)c; (void)ev; (void)w; (void)path; (void)bg; (void)cell; (void)flags; return NULL; }
void gtk_cell_renderer_stop_editing(GtkCellRenderer *c, gboolean cancelled) { (void)c; (void)cancelled; }
void gtk_cell_renderer_set_sensitive(GtkCellRenderer *c, gboolean v) { if (c) c->sensitive = v; }
gboolean gtk_cell_renderer_get_sensitive(GtkCellRenderer *c) { return c ? c->sensitive : TRUE; }
GtkStateFlags gtk_cell_renderer_get_state(GtkCellRenderer *c, GtkWidget *w, GtkCellRendererState flags) { (void)c; (void)w; (void)flags; return GTK_STATE_FLAG_NORMAL; }
gboolean gtk_cell_renderer_is_activatable(GtkCellRenderer *c) { (void)c; return FALSE; }
void gtk_cell_renderer_get_aligned_area(GtkCellRenderer *c, GtkWidget *w, GtkCellRendererState flags, const GdkRectangle *cell, GdkRectangle *aligned) { if (aligned) { if (cell) *aligned = *cell; else memset(aligned, 0, sizeof *aligned); } (void)c; (void)w; (void)flags; }
void gtk_cell_renderer_class_set_accessible_type(gpointer klass, GType type) { (void)klass; (void)type; }
gboolean gtk_cell_renderer_toggle_get_active(GtkCellRenderer *c) { return c ? c->active : FALSE; }
void gtk_cell_renderer_toggle_set_active(GtkCellRenderer *c, gboolean v) { if (c) c->active = v; }
gboolean gtk_cell_renderer_toggle_get_radio(GtkCellRenderer *c) { return c ? c->radio : FALSE; }
void gtk_cell_renderer_toggle_set_radio(GtkCellRenderer *c, gboolean v) { if (c) c->radio = v; }
gboolean gtk_cell_renderer_toggle_get_activatable(GtkCellRenderer *c) { return c ? c->toggle_activatable : TRUE; }
void gtk_cell_renderer_toggle_set_activatable(GtkCellRenderer *c, gboolean v) { if (c) c->toggle_activatable = v; }
void gtk_cell_renderer_text_set_fixed_height_from_font(gpointer r, gint n) { (void)r; (void)n; }

static GtkCellArea *area_alloc(GType t) { (void)t; GtkCellArea *a = g_malloc0(sizeof(GtkCellArea)); okgo_object_init(&a->parent_instance, 0, NULL); return a; }
GtkCellArea *gtk_cell_area_box_new(void) { return area_alloc(0); }
gint gtk_cell_area_box_get_spacing(GtkCellArea *a) { return a ? a->spacing : 0; }
void gtk_cell_area_box_set_spacing(GtkCellArea *a, gint s) { if (a) a->spacing = s; }
void gtk_cell_area_box_pack_start(GtkCellArea *a, GtkCellRenderer *c, gboolean expand, gboolean align, gboolean fixed) { (void)expand; (void)align; (void)fixed; gtk_cell_area_add(a, c); }
void gtk_cell_area_box_pack_end(GtkCellArea *a, GtkCellRenderer *c, gboolean expand, gboolean align, gboolean fixed) { (void)expand; (void)align; (void)fixed; gtk_cell_area_add(a, c); }
void gtk_cell_area_add(GtkCellArea *a, GtkCellRenderer *c) {
    if (!a || !c) return; if (a->n_cells == a->cap_cells) { a->cap_cells = a->cap_cells ? a->cap_cells * 2 : 4; a->cells = g_realloc(a->cells, sizeof(*a->cells) * a->cap_cells); }
    a->cells[a->n_cells++] = c; g_object_ref(c);
}
void gtk_cell_area_add_with_properties(GtkCellArea *a, GtkCellRenderer *c, const gchar *first, ...) { gtk_cell_area_add(a, c); (void)first; }
void gtk_cell_area_remove(GtkCellArea *a, GtkCellRenderer *c) {
    if (!a || !c) return; for (gint i = 0; i < a->n_cells; i++) if (a->cells[i] == c) { memmove(&a->cells[i], &a->cells[i+1], sizeof(*a->cells) * (a->n_cells - i - 1)); a->n_cells--; g_object_unref(c); if (a->focus_cell == c) a->focus_cell = NULL; return; }
}
void gtk_cell_area_foreach(GtkCellArea *a, gpointer fn, gpointer data) { typedef void (*F)(GtkCellRenderer *, gpointer); if (!a || !fn) return; for (gint i = 0; i < a->n_cells; i++) ((F)fn)(a->cells[i], data); }
void gtk_cell_area_foreach_alloc(GtkCellArea *a, GtkWidget *w, const GdkRectangle *bg, const GdkRectangle *cell, gpointer fn, gpointer data) { (void)w; (void)bg; (void)cell; gtk_cell_area_foreach(a, fn, data); }
gboolean gtk_cell_area_has_renderer(GtkCellArea *a, GtkCellRenderer *c) { if (!a || !c) return FALSE; for (gint i = 0; i < a->n_cells; i++) if (a->cells[i] == c) return TRUE; return FALSE; }
void gtk_cell_area_set_focus_cell(GtkCellArea *a, GtkCellRenderer *c) { if (a) a->focus_cell = c; }
GtkCellRenderer *gtk_cell_area_get_focus_cell(GtkCellArea *a) { return a ? a->focus_cell : NULL; }
void gtk_cell_area_add_focus_sibling(GtkCellArea *a, GtkCellRenderer *c, GtkCellRenderer *sib) { (void)a; (void)c; (void)sib; }
void gtk_cell_area_remove_focus_sibling(GtkCellArea *a, GtkCellRenderer *c, GtkCellRenderer *sib) { (void)a; (void)c; (void)sib; }
gboolean gtk_cell_area_is_focus_sibling(GtkCellArea *a, GtkCellRenderer *c, GtkCellRenderer *sib) { (void)a; return c == sib; }
GList *gtk_cell_area_get_focus_siblings(GtkCellArea *a, GtkCellRenderer *c) { GList *l = NULL; if (a && c) l = g_list_append(l, c); return l; }
GtkCellRenderer *gtk_cell_area_get_focus_from_sibling(GtkCellArea *a, GtkCellRenderer *c) { return a && c ? c : NULL; }
GtkCellEditable *gtk_cell_area_get_edit_widget(GtkCellArea *a) { return a ? (GtkCellEditable *)a->edit_widget : NULL; }
GtkCellRenderer *gtk_cell_area_get_edited_cell(GtkCellArea *a) { return a ? a->edited_cell : NULL; }
const gchar *gtk_cell_area_get_current_path_string(GtkCellArea *a) { return a && a->path ? a->path : ""; }
void gtk_cell_area_apply_attributes(GtkCellArea *a, GtkTreeModel *model, GtkTreeIter *iter, gboolean is_exp, gboolean is_exp_set) { (void)a; (void)model; (void)iter; (void)is_exp; (void)is_exp_set; }
void gtk_cell_area_stop_editing(GtkCellArea *a, gboolean cancelled) { (void)cancelled; if (a) { a->edited_cell = NULL; a->edit_widget = NULL; } }
void gtk_cell_area_attribute_connect(GtkCellArea *a, GtkCellRenderer *c, const gchar *attr, gint col) { (void)a; (void)c; (void)attr; (void)col; }
void gtk_cell_area_attribute_disconnect(GtkCellArea *a, GtkCellRenderer *c, const gchar *attr) { (void)a; (void)c; (void)attr; }
gint gtk_cell_area_attribute_get_column(GtkCellArea *a, GtkCellRenderer *c, const gchar *attr) { (void)a; (void)c; (void)attr; return -1; }
gboolean gtk_cell_area_activate(GtkCellArea *a, GtkWidget *w, const GdkRectangle *cell, guint flags, gboolean edit_only) { (void)a; (void)w; (void)cell; (void)flags; (void)edit_only; return FALSE; }
gboolean gtk_cell_area_activate_cell(GtkCellArea *a, GtkWidget *w, GtkCellRenderer *c, GdkEvent *ev, const GdkRectangle *cell, guint flags) { (void)a; (void)w; (void)c; (void)ev; (void)cell; (void)flags; return FALSE; }
void gtk_cell_area_cell_get_property(GtkCellArea *a, GtkCellRenderer *c, const gchar *name, GValue *v) { (void)a; (void)c; (void)name; if (v) memset(v, 0, sizeof *v); }
void gtk_cell_area_cell_get_valist(GtkCellArea *a, GtkCellRenderer *c, const gchar *first, va_list args) { (void)a; (void)c; (void)first; (void)args; }
void gtk_cell_area_cell_set_property(GtkCellArea *a, GtkCellRenderer *c, const gchar *name, const GValue *v) { (void)a; (void)c; (void)name; (void)v; }
void gtk_cell_area_cell_set_valist(GtkCellArea *a, GtkCellRenderer *c, const gchar *first, va_list args) { (void)a; (void)c; (void)first; (void)args; }
gpointer gtk_cell_area_class_find_cell_property(gpointer k, const gchar *n) { (void)k; (void)n; return NULL; }
void gtk_cell_area_class_install_cell_property(gpointer k, guint id, gpointer p) { (void)k; (void)id; (void)p; }
gpointer gtk_cell_area_class_list_cell_properties(gpointer k, guint *n) { (void)k; if (n) *n = 0; return NULL; }
GtkCellArea *gtk_cell_area_context_get_area(GtkCellAreaContext *ctx) { return ctx ? ctx->area : NULL; }
void gtk_cell_area_get_cell_allocation(GtkCellArea *a, GtkWidget *w, GtkCellRenderer *c, const GdkRectangle *cell, GdkRectangle *alloc) { (void)a; (void)w; (void)c; if (alloc) { if (cell) *alloc = *cell; else memset(alloc, 0, sizeof *alloc); } }
GtkCellRenderer *gtk_cell_area_get_cell_at_position(GtkCellArea *a, GtkWidget *w, const GdkRectangle *cell, gint x, gint y, GdkRectangle *alloc) { (void)w; (void)cell; (void)x; (void)y; if (alloc) memset(alloc, 0, sizeof *alloc); return (a && a->n_cells) ? a->cells[0] : NULL; }
GtkSizeRequestMode gtk_cell_area_get_request_mode(GtkCellArea *a) { (void)a; return GTK_SIZE_REQUEST_CONSTANT_SIZE; }
void gtk_cell_area_get_preferred_width(GtkCellArea *a, GtkWidget *w, gint *min, gint *nat) { (void)w; gint v = (a && a->n_cells) ? a->n_cells * 20 : 0; if (min) *min = v; if (nat) *nat = v; }
void gtk_cell_area_get_preferred_height(GtkCellArea *a, GtkWidget *w, gint *min, gint *nat) { (void)w; gint v = (a && a->n_cells) ? 20 : 0; if (min) *min = v; if (nat) *nat = v; }
void gtk_cell_area_get_preferred_width_for_height(GtkCellArea *a, GtkWidget *w, gint h, gint *min, gint *nat) { (void)h; gtk_cell_area_get_preferred_width(a, w, min, nat); }
void gtk_cell_area_get_preferred_height_for_width(GtkCellArea *a, GtkWidget *w, gint wd, gint *min, gint *nat) { (void)wd; gtk_cell_area_get_preferred_height(a, w, min, nat); }
gboolean gtk_cell_area_is_activatable(GtkCellArea *a) { (void)a; return FALSE; }
void gtk_cell_area_inner_cell_area(GtkCellArea *a, GtkWidget *w, const GdkRectangle *cell, GdkRectangle *inner) { (void)a; (void)w; if (inner) { if (cell) *inner = *cell; else memset(inner, 0, sizeof *inner); } }
void gtk_cell_area_render(GtkCellArea *a, GtkWidget *w, cairo_t *cr, const GdkRectangle *bg, const GdkRectangle *cell, guint flags, gboolean paint_focus) { (void)a; (void)w; (void)cr; (void)bg; (void)cell; (void)flags; (void)paint_focus; }
void gtk_cell_area_request_renderer(GtkCellArea *a, GtkCellRenderer *c, GtkOrientation o, GtkWidget *w, gint avail, GtkRequisition *req) { (void)a; (void)c; (void)w; (void)avail; GtkRequisition r; memset(&r, 0, sizeof r); r.width = 20; r.height = 20; if (req) *req = r; (void)o; }
GtkCellAreaContext *gtk_cell_area_create_context(GtkCellArea *a) { GtkCellAreaContext *c = g_malloc0(sizeof(GtkCellAreaContext)); okgo_object_init(&c->parent_instance, 0, NULL); c->area = a; return c; }
GtkCellAreaContext *gtk_cell_area_copy_context(GtkCellArea *a, GtkCellAreaContext *src) { GtkCellAreaContext *c = gtk_cell_area_create_context(a); if (c && src) { c->alloc = src->alloc; c->pw = src->pw; c->ph = src->ph; } return c; }
void gtk_cell_area_context_allocate(GtkCellAreaContext *c, gint w, gint h) { if (c) { c->alloc.width = w; c->alloc.height = h; } }
void gtk_cell_area_context_get_allocation(GtkCellAreaContext *c, gint *w, gint *h) { if (w) *w = c ? c->alloc.width : 0; if (h) *h = c ? c->alloc.height : 0; }
void gtk_cell_area_context_get_preferred_width(GtkCellAreaContext *c, gint *min, gint *nat) { gtk_cell_area_get_preferred_width(c ? c->area : NULL, NULL, min, nat); }
void gtk_cell_area_context_get_preferred_height(GtkCellAreaContext *c, gint *min, gint *nat) { gtk_cell_area_get_preferred_height(c ? c->area : NULL, NULL, min, nat); }
void gtk_cell_area_context_get_preferred_height_for_width(GtkCellAreaContext *c, gint w, gint *min, gint *nat) { (void)w; gtk_cell_area_get_preferred_height(c ? c->area : NULL, NULL, min, nat); }
void gtk_cell_area_context_push_preferred_width(GtkCellAreaContext *c, gint min, gint nat) { if (c) { if (min > c->pw) c->pw = min; (void)nat; } }
void gtk_cell_area_context_push_preferred_height(GtkCellAreaContext *c, gint min, gint nat) { if (c) { if (min > c->ph) c->ph = min; (void)nat; } }
void gtk_cell_area_context_reset(GtkCellAreaContext *c) { if (c) { c->pw = c->ph = 0; memset(&c->alloc, 0, sizeof c->alloc); } }
