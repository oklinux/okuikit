/* Round 36: GtkTreeView helper APIs */
#include "gtk_internal.h"
#include <string.h>
static GtkWidget *tw(gpointer p) { return (GtkWidget *)p; }
GType gtk_tree_view_get_type(void) { return 0x3601; }
guint gtk_tree_view_get_n_columns(GtkTreeView *v) { GtkWidget *w = tw(v); return w ? (guint)w->n_tree_columns : 0; }
gboolean gtk_tree_view_get_headers_clickable(GtkTreeView *v) { GtkWidget *w = tw(v); return w && w->tv_headers_clickable; }
gboolean gtk_tree_view_get_hover_expand(GtkTreeView *v) { GtkWidget *w = tw(v); return w && w->tv_hover_expand; }
void gtk_tree_view_set_hover_expand(GtkTreeView *v, gboolean b) { GtkWidget *w = tw(v); if (w) w->tv_hover_expand = b ? 1 : 0; }
gboolean gtk_tree_view_get_hover_selection(GtkTreeView *v) { GtkWidget *w = tw(v); return w && w->tv_hover_selection; }
void gtk_tree_view_set_hover_selection(GtkTreeView *v, gboolean b) { GtkWidget *w = tw(v); if (w) w->tv_hover_selection = b ? 1 : 0; }
gint gtk_tree_view_get_level_indentation(GtkTreeView *v) { GtkWidget *w = tw(v); return w ? w->tv_level_indent : 0; }
void gtk_tree_view_set_level_indentation(GtkTreeView *v, gint i) { GtkWidget *w = tw(v); if (w) w->tv_level_indent = i; }
gboolean gtk_tree_view_get_reorderable(GtkTreeView *v) { GtkWidget *w = tw(v); return w && w->tv_reorderable; }
gboolean gtk_tree_view_get_rubber_banding(GtkTreeView *v) { GtkWidget *w = tw(v); return w && w->tv_rubber; }
gboolean gtk_tree_view_is_rubber_banding_active(GtkTreeView *v) { (void)v; return FALSE; }
gboolean gtk_tree_view_get_rules_hint(GtkTreeView *v) { GtkWidget *w = tw(v); return w && w->tv_rules_hint; }
void gtk_tree_view_set_rules_hint(GtkTreeView *v, gboolean b) { GtkWidget *w = tw(v); if (w) w->tv_rules_hint = b ? 1 : 0; }
gint gtk_tree_view_get_search_column(GtkTreeView *v) { GtkWidget *w = tw(v); return w ? w->tv_search_column : -1; }
GtkWidget *gtk_tree_view_get_search_entry(GtkTreeView *v) { GtkWidget *w = tw(v); return w ? w->tv_search_entry : NULL; }
void gtk_tree_view_set_search_entry(GtkTreeView *v, GtkEntry *e) { GtkWidget *w = tw(v); if (w) w->tv_search_entry = (GtkWidget *)e; }
gpointer gtk_tree_view_get_search_equal_func(GtkTreeView *v) { GtkWidget *w = tw(v); return w ? w->tv_search_equal : NULL; }
void gtk_tree_view_set_search_equal_func(GtkTreeView *v, gpointer fn, gpointer data, gpointer destroy) { (void)destroy; GtkWidget *w = tw(v); if (w) { w->tv_search_equal = fn; } (void)data; }
gpointer gtk_tree_view_get_search_position_func(GtkTreeView *v) { GtkWidget *w = tw(v); return w ? w->tv_search_pos : NULL; }
void gtk_tree_view_set_search_position_func(GtkTreeView *v, gpointer fn, gpointer data, gpointer destroy) { (void)data; (void)destroy; GtkWidget *w = tw(v); if (w) w->tv_search_pos = fn; }
gboolean gtk_tree_view_get_show_expanders(GtkTreeView *v) { GtkWidget *w = tw(v); return w ? (w->tv_show_expanders ? TRUE : FALSE) : TRUE; }
void gtk_tree_view_set_show_expanders(GtkTreeView *v, gboolean b) { GtkWidget *w = tw(v); if (w) w->tv_show_expanders = b ? 1 : 0; }
gint gtk_tree_view_get_tooltip_column(GtkTreeView *v) { GtkWidget *w = tw(v); return w ? w->tv_tooltip_column : -1; }
void gtk_tree_view_set_tooltip_column(GtkTreeView *v, gint c) { GtkWidget *w = tw(v); if (w) w->tv_tooltip_column = c; }
void gtk_tree_view_set_tooltip_cell(GtkTreeView *v, GtkTooltip *tip, GtkTreePath *p, GtkTreeViewColumn *c, GtkCellRenderer *r) { (void)v; (void)tip; (void)p; (void)c; (void)r; }
void gtk_tree_view_set_tooltip_row(GtkTreeView *v, GtkTooltip *tip, GtkTreePath *p) { (void)v; (void)tip; (void)p; }
gboolean gtk_tree_view_get_tooltip_context(GtkTreeView *v, gint *x, gint *y, gboolean keyboard, GtkTreeModel **model, GtkTreePath **path, GtkTreeIter *iter) { (void)x; (void)y; (void)keyboard; GtkWidget *w = tw(v); if (model) *model = w ? w->tree_model : NULL; if (path) *path = NULL; if (iter) memset(iter, 0, sizeof(*iter)); return FALSE; }
gboolean gtk_tree_view_get_enable_search(GtkTreeView *v) { GtkWidget *w = tw(v); return w && w->tv_search_enabled; }
gboolean gtk_tree_view_get_enable_tree_lines(GtkTreeView *v) { GtkWidget *w = tw(v); return w && w->tv_enable_tree_lines; }
void gtk_tree_view_set_enable_tree_lines(GtkTreeView *v, gboolean b) { GtkWidget *w = tw(v); if (w) w->tv_enable_tree_lines = b ? 1 : 0; }
gboolean gtk_tree_view_get_fixed_height_mode(GtkTreeView *v) { GtkWidget *w = tw(v); return w && w->tv_fixed_height; }
GtkTreeViewGridLines gtk_tree_view_get_grid_lines(GtkTreeView *v) { GtkWidget *w = tw(v); return w ? (GtkTreeViewGridLines)w->tv_grid_lines : GTK_TREE_VIEW_GRID_LINES_NONE; }
GtkAdjustment *gtk_tree_view_get_hadjustment(GtkTreeView *v) { GtkWidget *w = tw(v); return w ? w->tv_hadj : NULL; }
void gtk_tree_view_set_hadjustment(GtkTreeView *v, GtkAdjustment *a) { GtkWidget *w = tw(v); if (w) w->tv_hadj = a; }
GtkAdjustment *gtk_tree_view_get_vadjustment(GtkTreeView *v) { GtkWidget *w = tw(v); return w ? w->tv_vadj : NULL; }
void gtk_tree_view_set_vadjustment(GtkTreeView *v, GtkAdjustment *a) { GtkWidget *w = tw(v); if (w) w->tv_vadj = a; }
gpointer gtk_tree_view_get_row_separator_func(GtkTreeView *v) { GtkWidget *w = tw(v); return w ? w->tv_row_sep_func : NULL; }
void gtk_tree_view_set_row_separator_func(GtkTreeView *v, gpointer fn, gpointer data, gpointer destroy) { (void)destroy; GtkWidget *w = tw(v); if (w) { w->tv_row_sep_func = fn; w->tv_row_sep_data = data; } }
gboolean gtk_tree_view_get_activate_on_single_click(GtkTreeView *v) { GtkWidget *w = tw(v); return w ? (w->tv_single_click ? TRUE : FALSE) : TRUE; }
void gtk_tree_view_set_activate_on_single_click(GtkTreeView *v, gboolean b) { GtkWidget *w = tw(v); if (w) w->tv_single_click = b ? 1 : 0; }
GtkTreeViewColumn *gtk_tree_view_get_expander_column(GtkTreeView *v) { (void)v; return NULL; }
void gtk_tree_view_set_expander_column(GtkTreeView *v, GtkTreeViewColumn *c) { (void)v; (void)c; }
void gtk_tree_view_set_column_drag_function(GtkTreeView *v, GtkTreeViewColumnDropFunc fn, gpointer data, gpointer destroy) { (void)destroy; GtkWidget *w = tw(v); if (w) { w->tv_col_drag = fn; } (void)data; }
void gtk_tree_view_set_destroy_count_func(GtkTreeView *v, GtkTreeDestroyCountFunc fn, gpointer data, gpointer destroy) { (void)destroy; GtkWidget *w = tw(v); if (w) { w->tv_destroy_count = fn; } (void)data; }
void gtk_tree_view_get_visible_rect(GtkTreeView *v, GdkRectangle *r) { GtkWidget *w = tw(v); if (!r) return; memset(r, 0, sizeof(*r)); if (w) { r->x = w->alloc_x; r->y = w->alloc_y; r->width = w->alloc_w; r->height = w->alloc_h; } }
void gtk_tree_view_get_cell_area(GtkTreeView *v, GtkTreePath *p, GtkTreeViewColumn *c, GdkRectangle *r) { (void)v; (void)p; (void)c; if (r) memset(r, 0, sizeof(*r)); }
void gtk_tree_view_get_background_area(GtkTreeView *v, GtkTreePath *p, GtkTreeViewColumn *c, GdkRectangle *r) { gtk_tree_view_get_cell_area(v, p, c, r); }
gboolean gtk_tree_view_get_path_at_pos(GtkTreeView *v, gint x, gint y, GtkTreePath **path, GtkTreeViewColumn **col, gint *cx, gint *cy) { GtkWidget *w = tw(v); if (col) *col = NULL; if (cx) *cx = x; if (cy) *cy = y; if (path) *path = NULL; if (!w || w->sel_row < 0) return FALSE; if (path) *path = gtk_tree_path_new_from_indices(w->sel_row, -1); return TRUE; }
gboolean gtk_tree_view_is_blank_at_pos(GtkTreeView *v, gint x, gint y, GtkTreePath **p, GtkTreeViewColumn **c, gint *cx, gint *cy) { (void)x; (void)y; GtkWidget *w = tw(v); if (p) *p = NULL; if (c) *c = NULL; if (cx) *cx = 0; if (cy) *cy = 0; return !(w && w->sel_row >= 0); }
gboolean gtk_tree_view_get_visible_range(GtkTreeView *v, GtkTreePath **s, GtkTreePath **e) { (void)v; if (s) *s = NULL; if (e) *e = NULL; return FALSE; }
void gtk_tree_view_convert_widget_to_tree_coords(GtkTreeView *v, gint wx, gint wy, gint *tx, gint *ty) { (void)v; if (tx) *tx = wx; if (ty) *ty = wy; }
void gtk_tree_view_convert_tree_to_widget_coords(GtkTreeView *v, gint tx, gint ty, gint *wx, gint *wy) { (void)v; if (wx) *wx = tx; if (wy) *wy = ty; }
void gtk_tree_view_convert_widget_to_bin_window_coords(GtkTreeView *v, gint wx, gint wy, gint *bx, gint *by) { (void)v; if (bx) *bx = wx; if (by) *by = wy; }
void gtk_tree_view_convert_bin_window_to_widget_coords(GtkTreeView *v, gint bx, gint by, gint *wx, gint *wy) { (void)v; if (wx) *wx = bx; if (wy) *wy = by; }
void gtk_tree_view_convert_tree_to_bin_window_coords(GtkTreeView *v, gint tx, gint ty, gint *bx, gint *by) { (void)v; if (bx) *bx = tx; if (by) *by = ty; }
void gtk_tree_view_convert_bin_window_to_tree_coords(GtkTreeView *v, gint bx, gint by, gint *tx, gint *ty) { (void)v; if (tx) *tx = bx; if (ty) *ty = by; }
void gtk_tree_view_scroll_to_point(GtkTreeView *v, gint x, gint y) { (void)x; (void)y; GtkWidget *w = tw(v); if (w) okgtk_request_redraw(w); }
void gtk_tree_view_row_activated(GtkTreeView *v, GtkTreePath *p, GtkTreeViewColumn *c) { (void)v; (void)p; (void)c; }
static GList *tv_find_key(GList *l, const char *k) { for (; l; l = l->next) if (strcmp((char *)l->data, k) == 0) return l; return NULL; }
static char *tv_path_key(GtkTreePath *p) { char *s = p ? gtk_tree_path_to_string(p) : NULL; return s ? s : g_strdup(""); }
gboolean gtk_tree_view_expand_row(GtkTreeView *v, GtkTreePath *p, gboolean open_all) { GtkWidget *w = tw(v); if (!w || !p) return FALSE; char *k = tv_path_key(p); if (!tv_find_key(w->r55_expanded, k)) w->r55_expanded = g_list_append(w->r55_expanded, g_strdup(k)); g_free(k); (void)open_all; return TRUE; }
gboolean gtk_tree_view_collapse_row(GtkTreeView *v, GtkTreePath *p) { GtkWidget *w = tw(v); if (!w || !p) return FALSE; char *k = tv_path_key(p); if (w->r55_expanded) { GList *l = w->r55_expanded; while (l) { GList *nx = l->next; if (strcmp((char *)l->data, k) == 0) { g_free(l->data); w->r55_expanded = g_list_delete_link(w->r55_expanded, l); } l = nx; } } g_free(k); return TRUE; }
void gtk_tree_view_expand_all(GtkTreeView *v) { GtkWidget *w = tw(v); if (w) w->tv_expand_all = 1; }
void gtk_tree_view_collapse_all(GtkTreeView *v) { GtkWidget *w = tw(v); if (w) { w->tv_expand_all = 0; GList *l = w->r55_expanded; while (l) { g_free(l->data); l = l->next; } w->r55_expanded = NULL; } }
void gtk_tree_view_expand_to_path(GtkTreeView *v, GtkTreePath *p) { if (p) gtk_tree_view_expand_row(v, p, FALSE); }
gboolean gtk_tree_view_row_expanded(GtkTreeView *v, GtkTreePath *p) { GtkWidget *w = tw(v); if (!w || !p) return FALSE; char *k = tv_path_key(p); gboolean ok = w->r55_expanded && tv_find_key(w->r55_expanded, k); g_free(k); return ok; }
void gtk_tree_view_map_expanded_rows(GtkTreeView *v, GtkTreeViewMappingFunc fn, gpointer data) { GtkWidget *w = tw(v); if (!w || !fn) return; for (GList *l = w->r55_expanded; l; l = l->next) { GtkTreePath *p = gtk_tree_path_new_from_string((char *)l->data); if (p) { fn(v, p, data); gtk_tree_path_free(p); } } }
gint gtk_tree_view_insert_column_with_data_func(GtkTreeView *v, gint pos, const gchar *title, GtkCellRenderer *cell, GtkTreeCellDataFunc fn, gpointer data, gpointer notify) { (void)fn; (void)data; (void)notify; GtkTreeViewColumn *c = gtk_tree_view_column_new_with_attributes(title, cell, NULL); return gtk_tree_view_insert_column(v, c, pos); }
void gtk_tree_view_move_column_after(GtkTreeView *v, GtkTreeViewColumn *c, GtkTreeViewColumn *base) { (void)v; (void)c; (void)base; }
void gtk_tree_view_set_cursor_on_cell(GtkTreeView *v, GtkTreePath *p, GtkTreeViewColumn *c, GtkCellRenderer *r, gboolean edit) { (void)c; (void)r; (void)edit; GtkWidget *w = tw(v); if (w && p && gtk_tree_path_get_depth(p) > 0) { gint *ix = gtk_tree_path_get_indices(p); if (ix) w->sel_row = ix[0]; } }
gboolean gtk_tree_view_get_dest_row_at_pos(GtkTreeView *v, gint x, gint y, GtkTreePath **p, GtkTreeViewDropPosition *pos) { (void)v; (void)x; (void)y; if (p) *p = NULL; if (pos) *pos = 0; return FALSE; }
void gtk_tree_view_set_drag_dest_row(GtkTreeView *v, GtkTreePath *p, GtkTreeViewDropPosition pos) { GtkWidget *w = tw(v); if (!w) return; if (w->tv_drag_dest_row) gtk_tree_path_free(w->tv_drag_dest_row); w->tv_drag_dest_row = p ? gtk_tree_path_copy(p) : NULL; w->tv_drag_dest_pos = (int)pos; }
void gtk_tree_view_get_drag_dest_row(GtkTreeView *v, GtkTreePath **p, GtkTreeViewDropPosition *pos) { GtkWidget *w = tw(v); if (p) *p = (w && w->tv_drag_dest_row) ? gtk_tree_path_copy(w->tv_drag_dest_row) : NULL; if (pos) *pos = w ? (GtkTreeViewDropPosition)w->tv_drag_dest_pos : 0; }
void gtk_tree_view_unset_rows_drag_source(GtkTreeView *v) { (void)v; }
void gtk_tree_view_unset_rows_drag_dest(GtkTreeView *v) { gtk_tree_view_set_drag_dest_row(v, NULL, 0); }
void gtk_tree_view_enable_model_drag_source(GtkTreeView *v, GdkModifierType mask, const GtkTargetEntry *t, gint n, GdkDragAction a) { if (v) gtk_drag_source_set((GtkWidget *)v, mask, t, n, a); }
void gtk_tree_view_enable_model_drag_dest(GtkTreeView *v, const GtkTargetEntry *t, gint n, GdkDragAction a) { if (v) gtk_drag_dest_set((GtkWidget *)v, 0, t, n, a); }
gpointer gtk_tree_view_create_row_drag_icon(GtkTreeView *v, GtkTreePath *p) { (void)v; (void)p; return NULL; }
gpointer gtk_tree_view_get_bin_window(GtkTreeView *v) { (void)v; return NULL; }
