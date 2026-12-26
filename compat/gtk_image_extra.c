/* Round 40: GtkImage getters/constructors and GtkIconView */
#include "gtk_internal.h"
#include <string.h>
static GtkWidget *w_(gpointer p) { return (GtkWidget *)p; }
GType gtk_image_get_type(void) { return 0x4001; }
GtkWidget *gtk_image_new_from_pixbuf(GdkPixbuf *pixbuf) { GtkWidget *w = gtk_image_new(); if (w) { w->img_storage = 1; w->img_pixbuf = pixbuf; } return w; }
GtkWidget *gtk_image_new_from_animation(gpointer anim) { GtkWidget *w = gtk_image_new(); if (w) { w->img_storage = 5; w->img_anim = anim; } return w; }
GtkWidget *gtk_image_new_from_icon_set(gpointer set, GtkIconSize size) { (void)size; GtkWidget *w = gtk_image_new(); if (w) { w->img_storage = 6; w->img_icon_set = set; } return w; }
GtkWidget *gtk_image_new_from_gicon(gpointer gicon, GtkIconSize size) { (void)size; GtkWidget *w = gtk_image_new(); if (w) { w->img_storage = 4; w->img_gicon = gicon; } return w; }
GtkWidget *gtk_image_new_from_resource(const gchar *path) { GtkWidget *w = path ? gtk_image_new_from_file(path) : gtk_image_new(); return w; }
GtkWidget *gtk_image_new_from_surface(gpointer surface) { GtkWidget *w = gtk_image_new(); if (w) { w->img_storage = 7; w->img_surface = surface; } return w; }
GtkImageType gtk_image_get_storage_type(GtkImage *image) { GtkWidget *w = w_(image); return w ? (GtkImageType)w->img_storage : GTK_IMAGE_EMPTY; }
GdkPixbuf *gtk_image_get_pixbuf(GtkImage *image) { GtkWidget *w = w_(image); return w && w->img_storage == 1 && w->img_pixbuf ? w->img_pixbuf : NULL; }
gpointer gtk_image_get_animation(GtkImage *image) { GtkWidget *w = w_(image); return w && w->img_storage == 5 ? w->img_anim : NULL; }
gpointer gtk_image_get_gicon(GtkImage *image) { GtkWidget *w = w_(image); return w && w->img_storage == 4 ? w->img_gicon : NULL; }
void gtk_image_get_icon_name(GtkImage *image, const gchar **name, GtkIconSize *size) { GtkWidget *w = w_(image); if (name) *name = (w && w->img_storage == 3) ? w->icon_name : NULL; if (size) *size = GTK_ICON_SIZE_DIALOG; }
void gtk_image_get_stock(GtkImage *image, gchar **id, GtkIconSize *size) { GtkWidget *w = w_(image); if (id) *id = (w && w->img_storage == 2) ? g_strdup(w->icon_name) : NULL; if (size) *size = GTK_ICON_SIZE_BUTTON; }
void gtk_image_get_icon_set(GtkImage *image, gpointer *set, GtkIconSize *size) { GtkWidget *w = w_(image); if (set) *set = (w && w->img_storage == 6) ? w->img_icon_set : NULL; if (size) *size = GTK_ICON_SIZE_BUTTON; }
gint gtk_image_get_pixel_size(GtkImage *image) { GtkWidget *w = w_(image); return w ? (w->img_pixel_size2 > 0 ? w->img_pixel_size2 : w->pixel_size) : -1; }

GType gtk_icon_view_get_type(void) { return 0x4010; }
static GtkWidget *iv_alloc(void) { GtkWidget *w = gtk_box_new(GTK_ORIENTATION_VERTICAL, 0); if (w) { w->iv_columns = -1; w->iv_spacing = 6; w->iv_row_spacing = 6; w->iv_col_spacing = 6; w->iv_margin = 6; w->iv_item_padding = 6; w->iv_text_col = w->iv_markup_col = w->iv_pixbuf_col = w->iv_tooltip_col = -1; w->iv_sel_mode = GTK_SELECTION_SINGLE; w->iv_orientation = GTK_ORIENTATION_VERTICAL; } return w; }
GtkWidget *gtk_icon_view_new(void) { return iv_alloc(); }
GtkWidget *gtk_icon_view_new_with_area(gpointer area) { (void)area; return iv_alloc(); }
GtkWidget *gtk_icon_view_new_with_model(GtkTreeModel *model) { GtkWidget *w = iv_alloc(); if (w) w->iv_model = model; return w; }
GtkTreeModel *gtk_icon_view_get_model(GtkIconView *v) { GtkWidget *w = w_(v); return w ? (GtkTreeModel *)w->iv_model : NULL; }
void gtk_icon_view_set_model(GtkIconView *v, GtkTreeModel *m) { GtkWidget *w = w_(v); if (w) { w->iv_model = m; for (GList *l = w->iv_selected; l; l = l->next) g_free(l->data); g_list_free(w->iv_selected); w->iv_selected = NULL; } }
gint gtk_icon_view_get_columns(GtkIconView *v) { GtkWidget *w = w_(v); return w ? w->iv_columns : -1; }
void gtk_icon_view_set_columns(GtkIconView *v, gint n) { GtkWidget *w = w_(v); if (w) w->iv_columns = n; }
gint gtk_icon_view_get_item_width(GtkIconView *v) { GtkWidget *w = w_(v); return w ? w->iv_item_width : -1; }
void gtk_icon_view_set_item_width(GtkIconView *v, gint n) { GtkWidget *w = w_(v); if (w) w->iv_item_width = n; }
gint gtk_icon_view_get_spacing(GtkIconView *v) { GtkWidget *w = w_(v); return w ? w->iv_spacing : 0; }
void gtk_icon_view_set_spacing(GtkIconView *v, gint n) { GtkWidget *w = w_(v); if (w) w->iv_spacing = n; }
gint gtk_icon_view_get_row_spacing(GtkIconView *v) { GtkWidget *w = w_(v); return w ? w->iv_row_spacing : 0; }
void gtk_icon_view_set_row_spacing(GtkIconView *v, gint n) { GtkWidget *w = w_(v); if (w) w->iv_row_spacing = n; }
gint gtk_icon_view_get_column_spacing(GtkIconView *v) { GtkWidget *w = w_(v); return w ? w->iv_col_spacing : 0; }
void gtk_icon_view_set_column_spacing(GtkIconView *v, gint n) { GtkWidget *w = w_(v); if (w) w->iv_col_spacing = n; }
gint gtk_icon_view_get_margin(GtkIconView *v) { GtkWidget *w = w_(v); return w ? w->iv_margin : 0; }
void gtk_icon_view_set_margin(GtkIconView *v, gint n) { GtkWidget *w = w_(v); if (w) w->iv_margin = n; }
gint gtk_icon_view_get_item_padding(GtkIconView *v) { GtkWidget *w = w_(v); return w ? w->iv_item_padding : 0; }
void gtk_icon_view_set_item_padding(GtkIconView *v, gint n) { GtkWidget *w = w_(v); if (w) w->iv_item_padding = n; }
gint gtk_icon_view_get_text_column(GtkIconView *v) { GtkWidget *w = w_(v); return w ? w->iv_text_col : -1; }
void gtk_icon_view_set_text_column(GtkIconView *v, gint c) { GtkWidget *w = w_(v); if (w) w->iv_text_col = c; }
gint gtk_icon_view_get_markup_column(GtkIconView *v) { GtkWidget *w = w_(v); return w ? w->iv_markup_col : -1; }
void gtk_icon_view_set_markup_column(GtkIconView *v, gint c) { GtkWidget *w = w_(v); if (w) w->iv_markup_col = c; }
gint gtk_icon_view_get_pixbuf_column(GtkIconView *v) { GtkWidget *w = w_(v); return w ? w->iv_pixbuf_col : -1; }
void gtk_icon_view_set_pixbuf_column(GtkIconView *v, gint c) { GtkWidget *w = w_(v); if (w) w->iv_pixbuf_col = c; }
gint gtk_icon_view_get_tooltip_column(GtkIconView *v) { GtkWidget *w = w_(v); return w ? w->iv_tooltip_col : -1; }
void gtk_icon_view_set_tooltip_column(GtkIconView *v, gint c) { GtkWidget *w = w_(v); if (w) w->iv_tooltip_col = c; }
GtkSelectionMode gtk_icon_view_get_selection_mode(GtkIconView *v) { GtkWidget *w = w_(v); return w ? (GtkSelectionMode)w->iv_sel_mode : GTK_SELECTION_SINGLE; }
void gtk_icon_view_set_selection_mode(GtkIconView *v, GtkSelectionMode m) { GtkWidget *w = w_(v); if (w) { w->iv_sel_mode = m; if (m == GTK_SELECTION_NONE) gtk_icon_view_unselect_all(v); } }
GtkOrientation gtk_icon_view_get_item_orientation(GtkIconView *v) { GtkWidget *w = w_(v); return w ? (GtkOrientation)w->iv_orientation : GTK_ORIENTATION_VERTICAL; }
void gtk_icon_view_set_item_orientation(GtkIconView *v, GtkOrientation o) { GtkWidget *w = w_(v); if (w) w->iv_orientation = o; }
gboolean gtk_icon_view_get_reorderable(GtkIconView *v) { GtkWidget *w = w_(v); return w && w->iv_reorderable; }
void gtk_icon_view_set_reorderable(GtkIconView *v, gboolean b) { GtkWidget *w = w_(v); if (w) w->iv_reorderable = b ? 1 : 0; }
gboolean gtk_icon_view_get_activate_on_single_click(GtkIconView *v) { GtkWidget *w = w_(v); return w && w->iv_single_click; }
void gtk_icon_view_set_activate_on_single_click(GtkIconView *v, gboolean b) { GtkWidget *w = w_(v); if (w) w->iv_single_click = b ? 1 : 0; }
static int iv_path_row(const GtkTreePath *p) { if (!p) return -1; const char *s = gtk_tree_path_to_string((GtkTreePath *)p); if (!s) return -1; int r = atoi(s); g_free((gpointer)s); return r; }
static int iv_has(GtkWidget *w, int row) { for (GList *l = w->iv_selected; l; l = l->next) if (*(int *)l->data == row) return 1; return 0; }
void gtk_icon_view_select_path(GtkIconView *v, GtkTreePath *p) { GtkWidget *w = w_(v); int r = iv_path_row(p); if (!w || r < 0 || w->iv_sel_mode == GTK_SELECTION_NONE) return; if (w->iv_sel_mode == GTK_SELECTION_SINGLE) gtk_icon_view_unselect_all(v); if (!iv_has(w, r)) { int *x = g_new(int, 1); *x = r; w->iv_selected = g_list_append(w->iv_selected, x); } }
void gtk_icon_view_unselect_path(GtkIconView *v, GtkTreePath *p) { GtkWidget *w = w_(v); int r = iv_path_row(p); if (!w || r < 0) return; for (GList *l = w->iv_selected; l; ) { GList *nx = l->next; if (*(int *)l->data == r) { g_free(l->data); w->iv_selected = g_list_delete_link(w->iv_selected, l); } l = nx; } }
gboolean gtk_icon_view_path_is_selected(GtkIconView *v, GtkTreePath *p) { GtkWidget *w = w_(v); int r = iv_path_row(p); return w && r >= 0 && iv_has(w, r); }
void gtk_icon_view_select_all(GtkIconView *v) { GtkWidget *w = w_(v); GtkTreeModel *m = w ? (GtkTreeModel *)w->iv_model : NULL; if (!w || !m || w->iv_sel_mode != GTK_SELECTION_MULTIPLE) return; gtk_icon_view_unselect_all(v); int n = gtk_tree_model_iter_n_children(m, NULL); for (int i = 0; i < n; i++) { int *x = g_new(int, 1); *x = i; w->iv_selected = g_list_append(w->iv_selected, x); } }
void gtk_icon_view_unselect_all(GtkIconView *v) { GtkWidget *w = w_(v); if (!w) return; for (GList *l = w->iv_selected; l; l = l->next) g_free(l->data); g_list_free(w->iv_selected); w->iv_selected = NULL; }
GList *gtk_icon_view_get_selected_items(GtkIconView *v) { GtkWidget *w = w_(v); GList *r = NULL; if (w) for (GList *l = w->iv_selected; l; l = l->next) r = g_list_append(r, gtk_tree_path_new_from_indices(*(int *)l->data, -1)); return r; }
void gtk_icon_view_selected_foreach(GtkIconView *v, GtkIconViewForeachFunc func, gpointer data) { GtkWidget *w = w_(v); if (!w || !func) return; GList *cp = g_list_copy(w->iv_selected); for (GList *l = cp; l; l = l->next) { GtkTreePath *p = gtk_tree_path_new_from_indices(*(int *)l->data, -1); func(v, p, data); gtk_tree_path_free(p); } g_list_free(cp); }
void gtk_icon_view_set_cursor(GtkIconView *v, GtkTreePath *p, gpointer cell, gboolean start) { (void)cell; (void)start; GtkWidget *w = w_(v); if (w) w->iv_cursor_row = iv_path_row(p); }
gboolean gtk_icon_view_get_cursor(GtkIconView *v, GtkTreePath **p, gpointer *cell) { GtkWidget *w = w_(v); if (cell) *cell = NULL; if (p) *p = (w && w->iv_cursor_row >= 0) ? gtk_tree_path_new_from_indices(w->iv_cursor_row, -1) : NULL; return w && w->iv_cursor_row >= 0; }
gboolean gtk_icon_view_get_item_at_pos(GtkIconView *v, gint x, gint y, GtkTreePath **p, gpointer *cell) { GtkWidget *w = w_(v); if (cell) *cell = NULL; if (!w || !w->iv_model) { if (p) *p = NULL; return FALSE; } int step = w->iv_item_width > 0 ? w->iv_item_width + w->iv_col_spacing : 64; int col = (x - w->iv_margin) / step; int row = (y - w->iv_margin) / step; if (col < 0 || row < 0) { if (p) *p = NULL; return FALSE; } int cols = w->iv_columns > 0 ? w->iv_columns : 1; int idx = row * cols + col; int n = gtk_tree_model_iter_n_children((GtkTreeModel *)w->iv_model, NULL); if (idx < 0 || idx >= n) { if (p) *p = NULL; return FALSE; } if (p) *p = gtk_tree_path_new_from_indices(idx, -1); return TRUE; }
GtkTreePath *gtk_icon_view_get_path_at_pos(GtkIconView *v, gint x, gint y) { GtkTreePath *p = NULL; gtk_icon_view_get_item_at_pos(v, x, y, &p, NULL); return p; }
gboolean gtk_icon_view_get_cell_rect(GtkIconView *v, GtkTreePath *p, gpointer cell, GdkRectangle *r) { (void)v; (void)p; (void)cell; if (r) { r->x = r->y = 0; r->width = r->height = 0; } return FALSE; }
gboolean gtk_icon_view_get_visible_range(GtkIconView *v, GtkTreePath **s, GtkTreePath **e) { (void)v; if (s) *s = NULL; if (e) *e = NULL; return FALSE; }
void gtk_icon_view_scroll_to_path(GtkIconView *v, GtkTreePath *p, gboolean a, gfloat r, gfloat c) { (void)v; (void)p; (void)a; (void)r; (void)c; }
gboolean gtk_icon_view_get_dest_item_at_pos(GtkIconView *v, gint x, gint y, GtkTreePath **p, gpointer *pos) { (void)v; (void)x; (void)y; if (p) *p = NULL; if (pos) *pos = NULL; return FALSE; }
void gtk_icon_view_set_drag_dest_item(GtkIconView *v, GtkTreePath *p, gpointer pos) { (void)pos; GtkWidget *w = w_(v); if (w) w->iv_dest_row = iv_path_row(p); }
void gtk_icon_view_get_drag_dest_item(GtkIconView *v, GtkTreePath **p, gpointer *pos) { GtkWidget *w = w_(v); if (pos) *pos = NULL; if (p) *p = (w && w->iv_dest_row >= 0) ? gtk_tree_path_new_from_indices(w->iv_dest_row, -1) : NULL; }
gpointer gtk_icon_view_create_drag_icon(GtkIconView *v, GtkTreePath *p) { (void)v; (void)p; return NULL; }
void gtk_icon_view_enable_model_drag_source(GtkIconView *v, GdkModifierType s, GtkTargetEntry *t, gint n, GdkDragAction a) { (void)v; (void)s; (void)t; (void)n; (void)a; }
void gtk_icon_view_enable_model_drag_dest(GtkIconView *v, GtkTargetEntry *t, gint n, GdkDragAction a) { (void)v; (void)t; (void)n; (void)a; }
void gtk_icon_view_unset_model_drag_source(GtkIconView *v) { (void)v; }
void gtk_icon_view_unset_model_drag_dest(GtkIconView *v) { (void)v; }
void gtk_icon_view_convert_widget_to_bin_window_coords(GtkIconView *v, gint wx, gint wy, gint *bx, gint *by) { (void)v; if (bx) *bx = wx; if (by) *by = wy; }
gint gtk_icon_view_get_item_row(GtkIconView *v, GtkTreePath *p) { GtkWidget *w = w_(v); int cols = (w && w->iv_columns > 0) ? w->iv_columns : 1; int r = iv_path_row(p); return r < 0 ? -1 : r / cols; }
gint gtk_icon_view_get_item_column(GtkIconView *v, GtkTreePath *p) { GtkWidget *w = w_(v); int cols = (w && w->iv_columns > 0) ? w->iv_columns : 1; int r = iv_path_row(p); return r < 0 ? -1 : r % cols; }
void gtk_icon_view_item_activated(GtkIconView *v, GtkTreePath *p) { (void)v; (void)p; }
gboolean gtk_icon_view_get_tooltip_context(GtkIconView *v, gint x, gint y, gboolean kbd, GtkTreeModel **m, GtkTreePath **p, GtkTreeIter *it) { (void)v; (void)x; (void)y; (void)kbd; if (m) *m = NULL; if (p) *p = NULL; (void)it; return FALSE; }
void gtk_icon_view_set_tooltip_cell(GtkIconView *v, GtkTreePath *p, gpointer c) { (void)v; (void)p; (void)c; }
gboolean gtk_icon_view_set_tooltip_item(GtkIconView *v, GtkTreePath *p, const gchar *t) { (void)v; (void)p; (void)t; return FALSE; }
