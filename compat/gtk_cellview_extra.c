/* Round 33: GtkCellView, cell layout and cell editable extras */
#include "gtk_internal.h"
#include <string.h>

GType gtk_cell_view_get_type(void) { return 0x3301; }
GType gtk_cell_layout_get_type(void) { return 0x3302; }
GType gtk_cell_editable_get_type(void) { return 0x3303; }
static GtkWidget *cv_new(void) { GtkWidget *w = gtk_label_new(""); if (w) { w->cellview_fit = 0; w->cellview_draw_sensitive = 1; w->cellview_bg.red = w->cellview_bg.green = w->cellview_bg.blue = w->cellview_bg.alpha = 1.0; } return w; }
GtkWidget *gtk_cell_view_new(void) { return cv_new(); }
GtkWidget *gtk_cell_view_new_with_context(GtkCellArea *area, GtkCellAreaContext *ctx) { (void)ctx; GtkWidget *w = cv_new(); if (w) w->cell_layout_area = area; return w; }
GtkWidget *gtk_cell_view_new_with_text(const gchar *text) { GtkWidget *w = cv_new(); if (w) { g_free(w->text); w->text = g_strdup(text); } return w; }
GtkWidget *gtk_cell_view_new_with_markup(const gchar *markup) { GtkWidget *w = cv_new(); if (w) { g_free(w->subtitle); w->subtitle = g_strdup(markup); } return w; }
GtkWidget *gtk_cell_view_new_with_pixbuf(GdkPixbuf *pixbuf) { GtkWidget *w = cv_new(); if (w) w->cellview_pixbuf = pixbuf; return w; }
void gtk_cell_view_set_model(GtkCellView *cv, GtkTreeModel *model) { GtkWidget *w = (GtkWidget *)cv; if (w) w->cellview_model = model; }
GtkTreeModel *gtk_cell_view_get_model(GtkCellView *cv) { GtkWidget *w = (GtkWidget *)cv; return w ? (GtkTreeModel *)w->cellview_model : NULL; }
void gtk_cell_view_set_displayed_row(GtkCellView *cv, GtkTreePath *path) { GtkWidget *w = (GtkWidget *)cv; if (!w) return; if (w->cellview_row) gtk_tree_path_free((GtkTreePath *)w->cellview_row); w->cellview_row = path ? gtk_tree_path_copy(path) : NULL; }
GtkTreePath *gtk_cell_view_get_displayed_row(GtkCellView *cv) { GtkWidget *w = (GtkWidget *)cv; return (w && w->cellview_row) ? gtk_tree_path_copy((GtkTreePath *)w->cellview_row) : NULL; }
void gtk_cell_view_set_draw_sensitive(GtkCellView *cv, gboolean v) { GtkWidget *w = (GtkWidget *)cv; if (w) w->cellview_draw_sensitive = v ? 1 : 0; }
gboolean gtk_cell_view_get_draw_sensitive(GtkCellView *cv) { GtkWidget *w = (GtkWidget *)cv; return w && w->cellview_draw_sensitive; }
void gtk_cell_view_set_fit_model(GtkCellView *cv, gboolean v) { GtkWidget *w = (GtkWidget *)cv; if (w) w->cellview_fit = v ? 1 : 0; }
gboolean gtk_cell_view_get_fit_model(GtkCellView *cv) { GtkWidget *w = (GtkWidget *)cv; return w && w->cellview_fit; }
gboolean gtk_cell_view_get_size_of_row(GtkCellView *cv, GtkTreePath *path, GtkRequisition *req) { (void)path; GtkWidget *w = (GtkWidget *)cv; if (!w || !req) return FALSE; req->width = w->width_req > 0 ? w->width_req : 40; req->height = w->height_req > 0 ? w->height_req : 18; return TRUE; }
void gtk_cell_view_set_background_color(GtkCellView *cv, const GdkColor *color) { GtkWidget *w = (GtkWidget *)cv; if (!w || !color) return; w->cellview_bg.red = color->red / 65535.0; w->cellview_bg.green = color->green / 65535.0; w->cellview_bg.blue = color->blue / 65535.0; w->cellview_bg.alpha = 1.0; }
void gtk_cell_view_set_background_rgba(GtkCellView *cv, const GdkRGBA *rgba) { GtkWidget *w = (GtkWidget *)cv; if (w && rgba) w->cellview_bg = *rgba; }
void gtk_cell_layout_pack_start(GtkCellLayout *layout, GtkCellRenderer *cell, gboolean expand) { (void)expand; GtkWidget *w = (GtkWidget *)layout; if (w && cell) w->cell_layout_cells = g_list_append(w->cell_layout_cells, cell); }
void gtk_cell_layout_pack_end(GtkCellLayout *layout, GtkCellRenderer *cell, gboolean expand) { (void)expand; GtkWidget *w = (GtkWidget *)layout; if (w && cell) w->cell_layout_cells = g_list_append(w->cell_layout_cells, cell); }
void gtk_cell_layout_clear(GtkCellLayout *layout) { GtkWidget *w = (GtkWidget *)layout; if (w) { g_list_free(w->cell_layout_cells); w->cell_layout_cells = NULL; } }
void gtk_cell_layout_set_attributes(GtkCellLayout *layout, GtkCellRenderer *cell, const gchar *first, ...) { (void)first; GtkWidget *w = (GtkWidget *)layout; if (w && cell && !g_list_find(w->cell_layout_cells, cell)) w->cell_layout_cells = g_list_append(w->cell_layout_cells, cell); }
void gtk_cell_layout_add_attribute(GtkCellLayout *layout, GtkCellRenderer *cell, const gchar *attr, gint column) { (void)attr; (void)column; GtkWidget *w = (GtkWidget *)layout; if (w && cell && !g_list_find(w->cell_layout_cells, cell)) w->cell_layout_cells = g_list_append(w->cell_layout_cells, cell); }
void gtk_cell_layout_clear_attributes(GtkCellLayout *layout, GtkCellRenderer *cell) { (void)cell; GtkWidget *w = (GtkWidget *)layout; if (w) { g_list_free(w->cell_layout_cells); w->cell_layout_cells = NULL; } }
void gtk_cell_layout_reorder(GtkCellLayout *layout, GtkCellRenderer *cell, gint pos) { GtkWidget *w = (GtkWidget *)layout; if (!w || !cell) return; w->cell_layout_cells = g_list_remove(w->cell_layout_cells, cell); w->cell_layout_cells = g_list_insert(w->cell_layout_cells, cell, pos); }
GtkCellArea *gtk_cell_layout_get_area(GtkCellLayout *layout) { GtkWidget *w = (GtkWidget *)layout; return w ? (GtkCellArea *)w->cell_layout_area : NULL; }
GList *gtk_cell_layout_get_cells(GtkCellLayout *layout) { GtkWidget *w = (GtkWidget *)layout; return w ? g_list_copy(w->cell_layout_cells) : NULL; }
void gtk_cell_layout_set_cell_data_func(GtkCellLayout *layout, GtkCellRenderer *cell, gpointer func, gpointer data, gpointer destroy) { (void)layout; (void)cell; (void)func; (void)data; (void)destroy; }
void gtk_cell_area_cell_get(GtkCellArea *area, GtkCellRenderer *cell, const gchar *first, ...) { (void)area; (void)cell; (void)first; }
void gtk_cell_area_cell_set(GtkCellArea *area, GtkCellRenderer *cell, const gchar *first, ...) { (void)area; (void)cell; (void)first; }
void gtk_cell_area_context_get_preferred_width_for_height(GtkCellAreaContext *ctx, gint height, gint *min, gint *nat) { (void)ctx; if (min) *min = 0; if (nat) *nat = height > 0 ? height : 20; }
gboolean gtk_cell_area_event(GtkCellArea *area, GtkCellAreaContext *ctx, GdkEvent *ev, GtkWidget *w, const gchar *path, GdkRectangle *bg, GdkRectangle *ca, guint flags) { (void)area; (void)ctx; (void)ev; (void)w; (void)path; (void)bg; (void)ca; (void)flags; return FALSE; }
gboolean gtk_cell_area_focus(GtkCellArea *area, guint direction) { (void)area; (void)direction; return FALSE; }
GtkCellEditable *gtk_cell_editable_start_editing(GtkCellEditable *cell_editable, GdkEvent *event) { (void)cell_editable; (void)event; return NULL; }
void gtk_cell_editable_editing_done(GtkCellEditable *cell_editable) { (void)cell_editable; }
void gtk_cell_editable_remove_widget(GtkCellEditable *cell_editable) { (void)cell_editable; }
