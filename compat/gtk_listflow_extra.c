/* Round 46: list/flow box additions and GtkListStore bulk helpers */
#include "gtk_internal.h"
#include <string.h>
#include <stdarg.h>
static GtkWidget *LW(gpointer p) { return (GtkWidget *)p; }
static void lf_add_sel(GtkWidget *w, gpointer row) { if (!row || g_list_find(w->r46_sel, row)) return; if (w->r46_sel_mode == GTK_SELECTION_SINGLE) { w->r46_sel = g_list_remove_all(w->r46_sel, NULL); w->r46_sel = NULL; } w->r46_sel = g_list_append(w->r46_sel, row); }
static int lf_sel(GtkWidget *w, gpointer row) { return w && g_list_find(w->r46_sel, row) != NULL; }
/* ListBox */
GType gtk_list_box_get_type(void) { return 0x4601; }
GType gtk_list_box_row_get_type(void) { return 0x4602; }
static void lb_row_cb(GtkListBoxRow *row, gpointer data) { (void)row; (void)data; }
void gtk_list_box_selected_foreach(GtkListBox *box, GtkListBoxForeachFunc func, gpointer data) { GtkWidget *w = LW(box); if (!w || !func) return; GList *cp = g_list_copy(w->r46_sel); for (GList *l = cp; l; l = l->next) func(box, (GtkListBoxRow *)l->data, data); g_list_free(cp); }
gboolean gtk_list_box_row_is_selected(GtkListBoxRow *row) { GtkWidget *r = LW(row); return r && r->parent && lf_sel(r->parent, row); }
void gtk_list_box_set_adjustment(GtkListBox *box, GtkAdjustment *adj) { GtkWidget *w = LW(box); if (w) w->r46_adj = adj; }
GtkAdjustment *gtk_list_box_get_adjustment(GtkListBox *box) { GtkWidget *w = LW(box); return w ? (GtkAdjustment *)w->r46_adj : NULL; }
void gtk_list_box_drag_highlight_row(GtkListBox *box, GtkListBoxRow *row) { (void)box; (void)row; }
void gtk_list_box_drag_unhighlight_row(GtkListBox *box) { (void)box; }
void gtk_list_box_set_filter_func(GtkListBox *box, GtkListBoxFilterFunc func, gpointer data, GDestroyNotify destroy) { (void)destroy; GtkWidget *w = LW(box); if (w) { w->r46_filter_func = (gpointer)func; w->r46_user_data = data; } }
void gtk_list_box_set_header_func(GtkListBox *box, GtkListBoxUpdateHeaderFunc func, gpointer data, GDestroyNotify destroy) { (void)destroy; GtkWidget *w = LW(box); if (w) { w->r46_header_func = (gpointer)func; w->r46_user_data = data; } }
void gtk_list_box_set_sort_func(GtkListBox *box, GtkListBoxSortFunc func, gpointer data, GDestroyNotify destroy) { (void)destroy; GtkWidget *w = LW(box); if (w) { w->r46_sort_func = (gpointer)func; w->r46_user_data = data; } }
void gtk_list_box_bind_model(GtkListBox *box, GListModel *model, GtkListBoxCreateWidgetFunc func, gpointer data, GDestroyNotify destroy) { (void)func; (void)data; (void)destroy; GtkWidget *w = LW(box); if (w) w->r46_model = model; }
/* FlowBox */
GType gtk_flow_box_get_type(void) { return 0x4603; }
GType gtk_flow_box_child_get_type(void) { return 0x4604; }
void gtk_flow_box_child_changed(GtkFlowBoxChild *c) { (void)c; }
gboolean gtk_flow_box_child_is_selected(GtkFlowBoxChild *c) { GtkWidget *r = LW(c); return r && r->parent && lf_sel(r->parent, c); }
void gtk_flow_box_selected_foreach(GtkFlowBox *box, GtkFlowBoxForeachFunc func, gpointer data) { GtkWidget *w = LW(box); if (!w || !func) return; GList *cp = g_list_copy(w->r46_sel); for (GList *l = cp; l; l = l->next) func(box, (GtkFlowBoxChild *)l->data, data); g_list_free(cp); }
gboolean gtk_flow_box_get_activate_on_single_click(GtkFlowBox *b) { GtkWidget *w = LW(b); return w && w->r46_single; }
void gtk_flow_box_set_activate_on_single_click(GtkFlowBox *b, gboolean v) { GtkWidget *w = LW(b); if (w) w->r46_single = v ? 1 : 0; }
guint gtk_flow_box_get_column_spacing(GtkFlowBox *b) { GtkWidget *w = LW(b); return w ? w->r46_col_sp : 0; }
guint gtk_flow_box_get_row_spacing(GtkFlowBox *b) { GtkWidget *w = LW(b); return w ? w->r46_row_sp : 0; }
guint gtk_flow_box_get_max_children_per_line(GtkFlowBox *b) { GtkWidget *w = LW(b); return w ? (guint)w->r46_max_per_line : 0; }
guint gtk_flow_box_get_min_children_per_line(GtkFlowBox *b) { GtkWidget *w = LW(b); return w ? (guint)w->r46_min_per_line : 0; }
void gtk_flow_box_set_filter_func(GtkFlowBox *box, GtkFlowBoxFilterFunc func, gpointer data, GDestroyNotify destroy) { (void)destroy; GtkWidget *w = LW(box); if (w) { w->r46_filter_func = (gpointer)func; w->r46_user_data = data; } }
void gtk_flow_box_set_sort_func(GtkFlowBox *box, GtkFlowBoxSortFunc func, gpointer data, GDestroyNotify destroy) { (void)destroy; GtkWidget *w = LW(box); if (w) { w->r46_sort_func = (gpointer)func; w->r46_user_data = data; } }
void gtk_flow_box_set_hadjustment(GtkFlowBox *box, GtkAdjustment *adj) { GtkWidget *w = LW(box); if (w) w->r46_adj = adj; }
void gtk_flow_box_set_vadjustment(GtkFlowBox *box, GtkAdjustment *adj) { GtkWidget *w = LW(box); if (w) w->r46_adj = adj; }
void gtk_flow_box_bind_model(GtkFlowBox *box, GListModel *model, GtkFlowBoxCreateWidgetFunc func, gpointer data, GDestroyNotify destroy) { (void)func; (void)data; (void)destroy; GtkWidget *w = LW(box); if (w) w->r46_model = model; }
/* ListStore */
GType gtk_list_store_get_type(void) { return 0x4610; }
void gtk_list_store_set_column_types(GtkListStore *s, gint n, GType *types) { if (!s) return; if (s->n_rows > 0) return; s->n_columns = n; s->types = types; }
void gtk_list_store_set_valuesv(GtkListStore *s, GtkTreeIter *it, gint *cols, GValue *vals, gint n) { for (int i = 0; i < n; i++) gtk_list_store_set_value(s, it, cols[i], &vals[i]); }
void gtk_list_store_set_valist(GtkListStore *s, GtkTreeIter *it, va_list ap) {
    if (!s || !it) return;
    for (;;) { int col = va_arg(ap, int); if (col < 0) break; GType t = (col >= 0 && col < s->n_columns) ? s->types[col] : G_TYPE_INT; GValue v; memset(&v, 0, sizeof(v));
        if (t == G_TYPE_STRING) { g_value_init(&v, t); g_value_set_string(&v, va_arg(ap, const char *)); }
        else if (t == G_TYPE_BOOLEAN) { g_value_init(&v, t); g_value_set_boolean(&v, va_arg(ap, int)); }
        else if (t == G_TYPE_DOUBLE) { g_value_init(&v, t); g_value_set_double(&v, va_arg(ap, double)); }
        else if (t == G_TYPE_POINTER) { g_value_init(&v, t); g_value_set_pointer(&v, va_arg(ap, gpointer)); }
        else { g_value_init(&v, t); g_value_set_int(&v, va_arg(ap, int)); }
        if (col >= 0 && col < s->n_columns) gtk_list_store_set_value(s, it, col, &v);
        g_value_unset(&v);
    }
}
void gtk_list_store_insert_with_valuesv(GtkListStore *s, GtkTreeIter *it, gint pos, gint *cols, GValue *vals, gint n) { gtk_list_store_insert(s, it, pos); gtk_list_store_set_valuesv(s, it, cols, vals, n); }
void gtk_list_store_insert_before(GtkListStore *s, GtkTreeIter *it, GtkTreeIter *sib) { gtk_list_store_insert(s, it, sib ? sib->row : -1); }
void gtk_list_store_insert_after(GtkListStore *s, GtkTreeIter *it, GtkTreeIter *sib) { gtk_list_store_insert(s, it, sib ? sib->row + 1 : -1); }
static void list_store_move_to(GtkListStore *s, GtkTreeIter *it, gint target) {
    if (!s || !it || it->row < 0 || it->row >= s->n_rows) return;
    int from = it->row;
    if (target < 0 || target > s->n_rows) target = s->n_rows;
    if (target > from) target--;
    if (target < 0) target = 0;
    if (target >= s->n_rows) target = s->n_rows - 1;
    if (target == from) return;
    OkTreeCell *cell = s->rows[from];
    if (target < from)
        memmove(&s->rows[target + 1], &s->rows[target], sizeof(OkTreeCell *) * (size_t)(from - target));
    else
        memmove(&s->rows[from], &s->rows[from + 1], sizeof(OkTreeCell *) * (size_t)(target - from));
    s->rows[target] = cell;
    it->row = target;
    it->stamp = s->stamp;
}
void gtk_list_store_move_before(GtkListStore *s, GtkTreeIter *it, GtkTreeIter *pos) { if (!s || !it) return; list_store_move_to(s, it, (pos && pos->row >= 0) ? pos->row : s->n_rows); }
void gtk_list_store_move_after(GtkListStore *s, GtkTreeIter *it, GtkTreeIter *pos) { if (!s || !it) return; list_store_move_to(s, it, (pos && pos->row >= 0) ? pos->row + 1 : s->n_rows); }
void gtk_list_store_reorder(GtkListStore *s, gint *order) { if (!s || !order || s->n_rows <= 0) return; OkTreeCell **nr = g_new0(OkTreeCell *, (gsize)s->n_rows); for (int i = 0; i < s->n_rows; i++) { int src = order[i]; if (src < 0 || src >= s->n_rows) src = i; nr[src] = s->rows[i]; } memcpy(s->rows, nr, sizeof(OkTreeCell *) * (size_t)s->n_rows); g_free(nr); }
void gtk_list_store_swap(GtkListStore *s, GtkTreeIter *a, GtkTreeIter *b) { if (!s || !a || !b || a->row < 0 || b->row < 0 || a->row >= s->n_rows || b->row >= s->n_rows) return; OkTreeCell *tmp = s->rows[a->row]; s->rows[a->row] = s->rows[b->row]; s->rows[b->row] = tmp; }
