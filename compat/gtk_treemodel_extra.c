/* Round 37: tree model filter/sort, sortable, tree iter and store extras */
#include "gtk_internal.h"
#include <string.h>

GType gtk_tree_iter_get_type(void) { return 0x3720; }
GtkTreeIter *gtk_tree_iter_copy(GtkTreeIter *iter) { if (!iter) return NULL; GtkTreeIter *c = g_new0(GtkTreeIter, 1); *c = *iter; return c; }
void gtk_tree_iter_free(GtkTreeIter *iter) { g_free(iter); }
GType gtk_tree_sortable_get_type(void) { return 0x3721; }
gboolean gtk_tree_sortable_get_sort_column_id(GtkTreeSortable *sortable, gint *col, GtkSortType *order) { GtkListStore *s = (GtkListStore *)sortable; if (!s) return FALSE; if (col) *col = s->sort_id; if (order) *order = GTK_SORT_ASCENDING; return s->sort_id >= 0; }
void gtk_tree_sortable_set_sort_column_id(GtkTreeSortable *sortable, gint id, GtkSortType order) { (void)order; GtkListStore *s = (GtkListStore *)sortable; if (s) s->sort_id = id; }
void gtk_tree_sortable_set_sort_func(GtkTreeSortable *sortable, gint id, gpointer fn, gpointer data, gpointer destroy) { (void)id; (void)data; (void)destroy; GtkListStore *s = (GtkListStore *)sortable; if (s) s->sort_func = fn; }
void gtk_tree_sortable_set_default_sort_func(GtkTreeSortable *sortable, gpointer fn, gpointer data, gpointer destroy) { (void)data; (void)destroy; GtkListStore *s = (GtkListStore *)sortable; if (s) s->default_sort_func = fn; }
gboolean gtk_tree_sortable_has_default_sort_func(GtkTreeSortable *sortable) { GtkListStore *s = (GtkListStore *)sortable; return s && s->default_sort_func != NULL; }
void gtk_tree_sortable_sort_column_changed(GtkTreeSortable *sortable) { (void)sortable; }

typedef struct OkTModelWrap { GtkListStore base; GtkTreeModel *child; gpointer visible_func, visible_data, modify_func; int visible_column; } OkTModelWrap;
GType gtk_tree_model_filter_get_type(void) { return 0x3722; }
GType gtk_tree_model_sort_get_type(void) { return 0x3723; }
static GtkTreeModel *wrap_new(GType type_, GtkTreeModel *child, OkTModelWrap **out) { OkTModelWrap *w = g_new0(OkTModelWrap, 1); if (child) { w->base.n_columns = gtk_tree_model_get_n_columns(child); w->base.stamp = 1; if (w->base.n_columns > 0) { w->base.types = g_new0(GType, w->base.n_columns); for (int i = 0; i < w->base.n_columns; i++) w->base.types[i] = gtk_tree_model_get_column_type(child, i); } } w->child = child; (void)type_; if (out) *out = w; return (GtkTreeModel *)w; }
GtkTreeModel *gtk_tree_model_filter_new(GtkTreeModel *child, GtkTreePath *root) { (void)root; if (!child) return NULL; return wrap_new(0x3722, child, NULL); }
GtkTreeModel *gtk_tree_model_filter_get_model(GtkTreeModelFilter *f) { return f ? ((OkTModelWrap *)f)->child : NULL; }
void gtk_tree_model_filter_set_visible_func(GtkTreeModelFilter *f, gpointer fn, gpointer data, gpointer destroy) { (void)destroy; if (f) { ((OkTModelWrap *)f)->visible_func = fn; ((OkTModelWrap *)f)->visible_data = data; } }
void gtk_tree_model_filter_set_visible_column(GtkTreeModelFilter *f, gint col) { if (f) ((OkTModelWrap *)f)->visible_column = col; }
void gtk_tree_model_filter_set_modify_func(GtkTreeModelFilter *f, gint n, GType *types, gpointer fn, gpointer data, gpointer destroy) { (void)n; (void)types; (void)destroy; if (f) { ((OkTModelWrap *)f)->modify_func = fn; ((OkTModelWrap *)f)->visible_data = data; } }
void gtk_tree_model_filter_refilter(GtkTreeModelFilter *f) { (void)f; }
void gtk_tree_model_filter_clear_cache(GtkTreeModelFilter *f) { (void)f; }
GtkTreePath *gtk_tree_model_filter_convert_child_path_to_path(GtkTreeModelFilter *f, GtkTreePath *p) { (void)f; return p ? gtk_tree_path_copy(p) : NULL; }
GtkTreePath *gtk_tree_model_filter_convert_path_to_child_path(GtkTreeModelFilter *f, GtkTreePath *p) { (void)f; return p ? gtk_tree_path_copy(p) : NULL; }
void gtk_tree_model_filter_convert_child_iter_to_iter(GtkTreeModelFilter *f, GtkTreeIter *fi, GtkTreeIter *ci) { (void)f; if (fi && ci) *fi = *ci; }
void gtk_tree_model_filter_convert_iter_to_child_iter(GtkTreeModelFilter *f, GtkTreeIter *ci, GtkTreeIter *fi) { (void)f; if (fi && ci) *ci = *fi; }
GtkTreeModel *gtk_tree_model_sort_new_with_model(GtkTreeModel *child) { if (!child) return NULL; return wrap_new(0x3723, child, NULL); }
GtkTreeModel *gtk_tree_model_sort_get_model(GtkTreeModelSort *s) { return s ? ((OkTModelWrap *)s)->child : NULL; }
void gtk_tree_model_sort_clear_cache(GtkTreeModelSort *s) { (void)s; }
gboolean gtk_tree_model_sort_iter_is_valid(GtkTreeModelSort *s, GtkTreeIter *i) { (void)s; return i != NULL; }
void gtk_tree_model_sort_reset_default_sort_func(GtkTreeModelSort *s) { (void)s; }
GtkTreePath *gtk_tree_model_sort_convert_child_path_to_path(GtkTreeModelSort *s, GtkTreePath *p) { (void)s; return p ? gtk_tree_path_copy(p) : NULL; }
GtkTreePath *gtk_tree_model_sort_convert_path_to_child_path(GtkTreeModelSort *s, GtkTreePath *p) { (void)s; return p ? gtk_tree_path_copy(p) : NULL; }
void gtk_tree_model_sort_convert_child_iter_to_iter(GtkTreeModelSort *s, GtkTreeIter *si, GtkTreeIter *ci) { (void)s; if (si && ci) *si = *ci; }
void gtk_tree_model_sort_convert_iter_to_child_iter(GtkTreeModelSort *s, GtkTreeIter *ci, GtkTreeIter *si) { (void)s; if (si && ci) *ci = *si; }

GType gtk_tree_drag_source_get_type(void) { return 0x3724; }
GType gtk_tree_drag_dest_get_type(void) { return 0x3725; }
gboolean gtk_tree_drag_source_row_draggable(GtkTreeDragSource *s, GtkTreePath *p) { (void)s; (void)p; return TRUE; }
gboolean gtk_tree_drag_source_drag_data_delete(GtkTreeDragSource *s, GtkTreePath *p) { (void)s; (void)p; return FALSE; }
gboolean gtk_tree_drag_source_drag_data_get(GtkTreeDragSource *s, GtkTreePath *p, GtkSelectionData *d) { (void)s; (void)p; (void)d; return FALSE; }
gboolean gtk_tree_drag_dest_drag_data_received(GtkTreeDragDest *d, GtkTreePath *p, GtkSelectionData *sel) { (void)d; (void)p; (void)sel; return FALSE; }
gboolean gtk_tree_drag_dest_row_drop_possible(GtkTreeDragDest *d, GtkTreePath *p, GtkSelectionData *sel) { (void)d; (void)p; (void)sel; return FALSE; }
gboolean gtk_tree_get_row_drag_data(GtkSelectionData *sel, GtkTreeModel **model, GtkTreePath **path) { (void)sel; if (model) *model = NULL; if (path) *path = NULL; return FALSE; }
gboolean gtk_tree_set_row_drag_data(GtkSelectionData *sel, GtkTreeModel *model, GtkTreePath *path) { (void)sel; (void)model; (void)path; return TRUE; }
