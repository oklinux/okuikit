/* Round 22: tree model, tree path, row reference, selection and column extras */
#include "gtk_internal.h"
#include <string.h>
#include <stdarg.h>

GType gtk_tree_model_get_type(void) { return 0x2210; }
GType gtk_tree_row_reference_get_type(void) { return 0x2211; }
GType gtk_tree_selection_get_type(void) { return 0x2212; }
GType gtk_tree_view_column_get_type(void) { return 0x2213; }
GtkTreeModelFlags gtk_tree_model_get_flags(GtkTreeModel *m) { (void)m; return 0; }
gboolean gtk_tree_model_get_iter_from_string(GtkTreeModel *m, GtkTreeIter *iter, const gchar *s) { GtkTreePath *p = gtk_tree_path_new_from_string(s); gboolean ok = gtk_tree_model_get_iter(m, iter, p); gtk_tree_path_free(p); return ok; }
void gtk_tree_model_get_valist(GtkTreeModel *m, GtkTreeIter *iter, va_list ap) { (void)m; (void)iter; (void)ap; }
gboolean gtk_tree_model_iter_parent(GtkTreeModel *m, GtkTreeIter *iter, GtkTreeIter *child) { if (ok_tree_store_is(m)) return ok_ts_parent(m, iter, child); (void)m; (void)iter; (void)child; return FALSE; }
void gtk_tree_model_ref_node(GtkTreeModel *m, GtkTreeIter *iter) { (void)m; (void)iter; }
void gtk_tree_model_unref_node(GtkTreeModel *m, GtkTreeIter *iter) { (void)m; (void)iter; }
void gtk_tree_model_row_changed(GtkTreeModel *m, GtkTreePath *p, GtkTreeIter *i) { (void)m; (void)p; (void)i; }
void gtk_tree_model_row_inserted(GtkTreeModel *m, GtkTreePath *p, GtkTreeIter *i) { (void)m; (void)p; (void)i; }
void gtk_tree_model_row_has_child_toggled(GtkTreeModel *m, GtkTreePath *p, GtkTreeIter *i) { (void)m; (void)p; (void)i; }
void gtk_tree_model_row_deleted(GtkTreeModel *m, GtkTreePath *p) { (void)m; (void)p; }
void gtk_tree_model_rows_reordered(GtkTreeModel *m, GtkTreePath *p, GtkTreeIter *i, gint *n) { (void)m; (void)p; (void)i; (void)n; }
void gtk_tree_model_rows_reordered_with_length(GtkTreeModel *m, GtkTreePath *p, GtkTreeIter *i, gint *n, gint len) { (void)m; (void)p; (void)i; (void)n; (void)len; }
static gboolean tm_foreach_row(GtkTreeModel *m, GtkTreePath *prefix, gpointer fn, gpointer data, GtkTreeModelForeachFunc cb) {
    GtkTreeIter it; gint row = 0;
    if (!gtk_tree_model_get_iter_first(m, &it)) return FALSE;
    do {
        GtkTreePath *p = prefix ? gtk_tree_path_copy(prefix) : gtk_tree_path_new();
        gtk_tree_path_append_index(p, row++);
        if (cb(m, p, &it, data)) { gtk_tree_path_free(p); return TRUE; }
        gtk_tree_path_free(p);
    } while (gtk_tree_model_iter_next(m, &it));
    (void)fn; return FALSE;
}
static gboolean tm_foreach_tramp(GtkTreeModel *m, GtkTreePath *p, GtkTreeIter *i, gpointer d) { (void)m; (void)p; (void)i; (void)d; return FALSE; }
void gtk_tree_model_foreach(GtkTreeModel *m, GtkTreeModelForeachFunc fn, gpointer data) { if (!m || !fn) return; tm_foreach_row(m, NULL, NULL, data, fn); (void)tm_foreach_tramp; }

struct _GtkTreeRowReference { GtkTreeModel *model; GtkTreePath *path; GtkTreePath *proxy_path; gboolean valid; };
GtkTreeRowReference *gtk_tree_row_reference_new(GtkTreeModel *m, GtkTreePath *path) {
    if (!m || !path) return NULL; GtkTreeRowReference *r = g_new0(GtkTreeRowReference, 1); r->model = m; r->path = gtk_tree_path_copy(path); r->valid = TRUE; return r;
}
GtkTreeRowReference *gtk_tree_row_reference_new_proxy(GObject *proxy, GtkTreeModel *m, GtkTreePath *path) { (void)proxy; return gtk_tree_row_reference_new(m, path); }
GtkTreeRowReference *gtk_tree_row_reference_copy(GtkTreeRowReference *r) { return r ? gtk_tree_row_reference_new(r->model, r->path) : NULL; }
void gtk_tree_row_reference_free(GtkTreeRowReference *r) { if (!r) return; if (r->path) gtk_tree_path_free(r->path); if (r->proxy_path) gtk_tree_path_free(r->proxy_path); g_free(r); }
gboolean gtk_tree_row_reference_valid(GtkTreeRowReference *r) { return r && r->valid && r->path; }
GtkTreePath *gtk_tree_row_reference_get_path(GtkTreeRowReference *r) { return gtk_tree_row_reference_valid(r) ? gtk_tree_path_copy(r->path) : NULL; }
GtkTreeModel *gtk_tree_row_reference_get_model(GtkTreeRowReference *r) { return r ? r->model : NULL; }
void gtk_tree_row_reference_inserted(GObject *proxy, GtkTreePath *path) { (void)proxy; (void)path; }
void gtk_tree_row_reference_deleted(GObject *proxy, GtkTreePath *path) { (void)proxy; (void)path; }
void gtk_tree_row_reference_reordered(GObject *proxy, GtkTreePath *path, GtkTreeIter *iter, gint *new_order) { (void)proxy; (void)path; (void)iter; (void)new_order; }

GtkTreeView *gtk_tree_selection_get_tree_view(GtkTreeSelection *s) { return s ? (GtkTreeView *)s->view : NULL; }
GtkTreeSelectionFunc gtk_tree_selection_get_select_function(GtkTreeSelection *s) { return s ? (GtkTreeSelectionFunc)s->select_func : NULL; }
void gtk_tree_selection_set_select_function(GtkTreeSelection *s, gpointer fn, gpointer data, gpointer destroy) { (void)destroy; if (s) { s->select_func = fn; s->user_data = data; } }
gpointer gtk_tree_selection_get_user_data(GtkTreeSelection *s) { return s ? s->user_data : NULL; }
gboolean gtk_tree_selection_iter_is_selected(GtkTreeSelection *s, GtkTreeIter *iter) {
    if (!s || !s->view || !iter) return FALSE; GtkWidget *v = s->view; return v->sel_row == iter->row;
}
void gtk_tree_selection_select_range(GtkTreeSelection *s, GtkTreePath *start, GtkTreePath *end) {
    (void)end; if (!s || !s->view || !start) return; gint *idx = gtk_tree_path_get_indices(start); if (idx) s->view->sel_row = idx[0];
}
void gtk_tree_selection_unselect_range(GtkTreeSelection *s, GtkTreePath *start, GtkTreePath *end) {
    (void)end; if (!s || !s->view || !start) return; gint *idx = gtk_tree_path_get_indices(start); if (idx && s->view->sel_row == idx[0]) s->view->sel_row = -1;
}
void gtk_tree_selection_selected_foreach(GtkTreeSelection *s, gpointer fn, gpointer data) {
    typedef void (*F)(GtkTreeView *, GtkTreePath *, GtkTreeViewColumn *, gpointer); (void)fn; (void)data;
    if (!s || !s->view || s->view->sel_row < 0) return; (void)sizeof(F);
}

/* column extras */
GtkTreeViewColumn *gtk_tree_view_column_new_with_area(GtkCellRenderer *area) { GtkTreeViewColumn *c = gtk_tree_view_column_new(); if (area) gtk_tree_view_column_pack_start(c, area, TRUE); return c; }
void gtk_tree_view_column_clear(GtkTreeViewColumn *c) { (void)c; }
void gtk_tree_view_column_clicked(GtkTreeViewColumn *c) { (void)c; }
void gtk_tree_view_column_focus_cell(GtkTreeViewColumn *c, GtkCellRenderer *cell) { (void)c; (void)cell; }
gfloat gtk_tree_view_column_get_alignment(GtkTreeViewColumn *c) { return c ? c->alignment : 0.0f; }
GtkWidget *gtk_tree_view_column_get_button(GtkTreeViewColumn *c) { return c ? c->widget : NULL; }
gboolean gtk_tree_view_column_get_clickable(GtkTreeViewColumn *c) { return c && c->clickable; }
gint gtk_tree_view_column_get_fixed_width(GtkTreeViewColumn *c) { return c ? c->fixed_width : 0; }
gint gtk_tree_view_column_get_max_width(GtkTreeViewColumn *c) { return c ? c->max_width : 0; }
gint gtk_tree_view_column_get_min_width(GtkTreeViewColumn *c) { return c ? c->min_width : 0; }
gboolean gtk_tree_view_column_get_reorderable(GtkTreeViewColumn *c) { return c && c->reorderable; }
gboolean gtk_tree_view_column_get_resizable(GtkTreeViewColumn *c) { return c && c->resizable; }
gint gtk_tree_view_column_get_sizing(GtkTreeViewColumn *c) { return c ? c->sizing : 0; }
gboolean gtk_tree_view_column_get_sort_indicator(GtkTreeViewColumn *c) { return c && c->sort_indicator; }
gint gtk_tree_view_column_get_sort_order(GtkTreeViewColumn *c) { return c ? c->sort_order : 0; }
gint gtk_tree_view_column_get_spacing(GtkTreeViewColumn *c) { return c ? c->spacing : 0; }
GtkTreeView *gtk_tree_view_column_get_tree_view(GtkTreeViewColumn *c) { return c ? (GtkTreeView *)c->view : NULL; }
gboolean gtk_tree_view_column_get_visible(GtkTreeViewColumn *c) { return c && c->visible; }
GtkWidget *gtk_tree_view_column_get_widget(GtkTreeViewColumn *c) { return c ? c->widget : NULL; }
gint gtk_tree_view_column_get_width(GtkTreeViewColumn *c) { return c ? (c->width ? c->width : (c->fixed_width ? c->fixed_width : 80)) : 0; }
gint gtk_tree_view_column_get_x_offset(GtkTreeViewColumn *c) { return c ? c->x_offset : 0; }
void gtk_tree_view_column_queue_resize(GtkTreeViewColumn *c) { (void)c; }
void gtk_tree_view_column_set_cell_data_func(GtkTreeViewColumn *c, GtkCellRenderer *cell, gpointer fn, gpointer data, gpointer destroy) { (void)cell; if (c) { c->cell_data_func = fn; c->cell_data_user_data = data; c->cell_data_destroy = destroy; } }
void gtk_tree_view_column_set_reorderable(GtkTreeViewColumn *c, gboolean v) { if (c) c->reorderable = v ? 1 : 0; }
void gtk_tree_view_column_set_sort_indicator(GtkTreeViewColumn *c, gboolean v) { if (c) c->sort_indicator = v ? 1 : 0; }
void gtk_tree_view_column_set_sort_order(GtkTreeViewColumn *c, gint o) { if (c) c->sort_order = o; }
void gtk_tree_view_column_set_widget(GtkTreeViewColumn *c, GtkWidget *w) { if (c) c->widget = w; }
void gtk_tree_view_column_cell_set_cell_data(GtkTreeViewColumn *c, GtkTreeModel *m, GtkTreeIter *i, gboolean exp, gboolean exp_set) { (void)c; (void)m; (void)i; (void)exp; (void)exp_set; }
gboolean gtk_tree_view_column_cell_is_visible(GtkTreeViewColumn *c) { return c && c->visible; }
void gtk_tree_view_column_cell_get_size(GtkTreeViewColumn *c, const GdkRectangle *cell_area, gint *x, gint *y, gint *w, gint *h) { (void)c; (void)cell_area; if (x) *x = 0; if (y) *y = 0; if (w) *w = 80; if (h) *h = 20; }
gboolean gtk_tree_view_column_cell_get_position(GtkTreeViewColumn *c, GtkCellRenderer *cell, gint *x, gint *w) { (void)c; (void)cell; if (x) *x = 0; if (w) *w = 80; return TRUE; }
