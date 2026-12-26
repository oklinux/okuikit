/* Round 41: property-oriented APIs for adjustment, button, range, scale, spin, grid, stack, expander */
#include "gtk_internal.h"
#include <string.h>
static GtkWidget *W(gpointer p) { return (GtkWidget *)p; }
/* Adjustment */
GType gtk_adjustment_get_type(void) { return 0x4101; }
#define ADJ(a) ((double *)(a))
gdouble gtk_adjustment_get_value(GtkAdjustment *a) { return a ? ADJ(a)[0] : 0; }
void gtk_adjustment_set_value(GtkAdjustment *a, gdouble v) { if (a) ADJ(a)[0] = v; }
gdouble gtk_adjustment_get_lower(GtkAdjustment *a) { return a ? ADJ(a)[1] : 0; }
void gtk_adjustment_set_lower(GtkAdjustment *a, gdouble v) { if (a) ADJ(a)[1] = v; }
gdouble gtk_adjustment_get_upper(GtkAdjustment *a) { return a ? ADJ(a)[2] : 0; }
void gtk_adjustment_set_upper(GtkAdjustment *a, gdouble v) { if (a) ADJ(a)[2] = v; }
gdouble gtk_adjustment_get_step_increment(GtkAdjustment *a) { return a ? ADJ(a)[3] : 0; }
void gtk_adjustment_set_step_increment(GtkAdjustment *a, gdouble v) { if (a) ADJ(a)[3] = v; }
gdouble gtk_adjustment_get_page_increment(GtkAdjustment *a) { return a ? ADJ(a)[4] : 0; }
void gtk_adjustment_set_page_increment(GtkAdjustment *a, gdouble v) { if (a) ADJ(a)[4] = v; }
gdouble gtk_adjustment_get_page_size(GtkAdjustment *a) { return a ? ADJ(a)[5] : 0; }
void gtk_adjustment_set_page_size(GtkAdjustment *a, gdouble v) { if (a) ADJ(a)[5] = v; }
gdouble gtk_adjustment_get_minimum_increment(GtkAdjustment *a) { if (!a) return 0; double s = ADJ(a)[3], p = ADJ(a)[4]; return s < p ? s : p; }
void gtk_adjustment_configure(GtkAdjustment *a, gdouble value, gdouble lower, gdouble upper, gdouble step, gdouble page, gdouble page_size) { if (a) { ADJ(a)[0] = value; ADJ(a)[1] = lower; ADJ(a)[2] = upper; ADJ(a)[3] = step; ADJ(a)[4] = page; ADJ(a)[5] = page_size; } }
void gtk_adjustment_clamp_page(GtkAdjustment *a, gdouble lower, gdouble upper) { if (!a) return; double ps = ADJ(a)[5]; if (lower < ADJ(a)[0]) ADJ(a)[0] = lower; if (upper > ADJ(a)[0] + ps) ADJ(a)[0] = upper - ps; if (ADJ(a)[0] > ADJ(a)[2] - ps && ADJ(a)[2] - ps >= ADJ(a)[1]) ADJ(a)[0] = ADJ(a)[2] - ps; if (ADJ(a)[0] < ADJ(a)[1]) ADJ(a)[0] = ADJ(a)[1]; }
void gtk_adjustment_changed(GtkAdjustment *a) { (void)a; }
void gtk_adjustment_value_changed(GtkAdjustment *a) { (void)a; }
/* Button */
GType gtk_button_get_type(void) { return 0x4102; }
void gtk_button_pressed(GtkButton *b) { (void)b; }
void gtk_button_released(GtkButton *b) { (void)b; }
void gtk_button_enter(GtkButton *b) { (void)b; }
void gtk_button_leave(GtkButton *b) { (void)b; }
void gtk_button_get_alignment(GtkButton *b, gfloat *x, gfloat *y) { GtkWidget *w = W(b); if (x) *x = w ? w->r41_btn_xalign : 0.5f; if (y) *y = w ? w->r41_btn_yalign : 0.5f; }
void gtk_button_set_alignment(GtkButton *b, gfloat x, gfloat y) { GtkWidget *w = W(b); if (w) { w->r41_btn_xalign = x; w->r41_btn_yalign = y; } }
gboolean gtk_button_get_always_show_image(GtkButton *b) { GtkWidget *w = W(b); return w && w->r41_btn_always_img; }
gpointer gtk_button_get_event_window(GtkButton *b) { (void)b; return NULL; }
gboolean gtk_button_get_focus_on_click(GtkButton *b) { GtkWidget *w = W(b); return w ? w->r41_focus_click : TRUE; }
GtkWidget *gtk_button_get_image(GtkButton *b) { GtkWidget *w = W(b); return w ? w->r41_btn_image : NULL; }
GtkPositionType gtk_button_get_image_position(GtkButton *b) { GtkWidget *w = W(b); return w ? (GtkPositionType)w->r41_btn_img_pos : GTK_POS_LEFT; }
void gtk_button_set_image_position(GtkButton *b, GtkPositionType p) { GtkWidget *w = W(b); if (w) w->r41_btn_img_pos = p; }
GtkReliefStyle gtk_button_get_relief(GtkButton *b) { (void)b; return GTK_RELIEF_NORMAL; }
gboolean gtk_button_get_use_stock(GtkButton *b) { GtkWidget *w = W(b); return w && w->r41_btn_use_stock; }
void gtk_button_set_use_stock(GtkButton *b, gboolean v) { GtkWidget *w = W(b); if (w) w->r41_btn_use_stock = v ? 1 : 0; }
gboolean gtk_button_get_use_underline(GtkButton *b) { GtkWidget *w = W(b); return w && w->r41_btn_use_underline; }
GType gtk_button_box_get_type(void) { return 0x4103; }
/* Range */
GType gtk_range_get_type(void) { return 0x4104; }
GtkAdjustment *gtk_range_get_adjustment(GtkRange *r) { GtkWidget *w = W(r); return w ? (GtkAdjustment *)w->r41_adj : NULL; }
void gtk_range_set_adjustment(GtkRange *r, GtkAdjustment *a) { GtkWidget *w = W(r); if (!w) return; w->r41_adj = a; if (a) { double *d = ADJ(a); w->range_value = d[0]; w->range_min = d[1]; w->range_max = d[2]; w->range_step = d[3] > 0 ? d[3] : 1; w->range_inited = 1; } }
void gtk_range_set_fill_level(GtkRange *r, gdouble v) { GtkWidget *w = W(r); if (w) { w->r41_fill_level = v; w->r41_fill_level_pct = 1; } }
gdouble gtk_range_get_fill_level(GtkRange *r) { GtkWidget *w = W(r); return w ? w->r41_fill_level : 0; }
gboolean gtk_range_get_restrict_to_fill_level(GtkRange *r) { GtkWidget *w = W(r); return w && w->r41_restrict_fill; }
void gtk_range_set_restrict_to_fill_level(GtkRange *r, gboolean v) { GtkWidget *w = W(r); if (w) w->r41_restrict_fill = v ? 1 : 0; }
gboolean gtk_range_get_show_fill_level(GtkRange *r) { GtkWidget *w = W(r); return w && w->r41_show_fill; }
void gtk_range_set_show_fill_level(GtkRange *r, gboolean v) { GtkWidget *w = W(r); if (w) w->r41_show_fill = v ? 1 : 0; }
gboolean gtk_range_get_flippable(GtkRange *r) { GtkWidget *w = W(r); return !w || w->r41_flippable; }
void gtk_range_set_flippable(GtkRange *r, gboolean v) { GtkWidget *w = W(r); if (w) w->r41_flippable = v ? 1 : 0; }
gboolean gtk_range_get_inverted(GtkRange *r) { GtkWidget *w = W(r); return w && w->r41_inverted; }
void gtk_range_set_inverted(GtkRange *r, gboolean v) { GtkWidget *w = W(r); if (w) w->r41_inverted = v ? 1 : 0; }
gint gtk_range_get_round_digits(GtkRange *r) { GtkWidget *w = W(r); return w ? w->r41_round_digits : -1; }
void gtk_range_set_round_digits(GtkRange *r, gint d) { GtkWidget *w = W(r); if (w) w->r41_round_digits = d; }
gboolean gtk_range_get_slider_size_fixed(GtkRange *r) { GtkWidget *w = W(r); return w && w->r41_slider_fixed; }
void gtk_range_set_slider_size_fixed(GtkRange *r, gboolean v) { GtkWidget *w = W(r); if (w) w->r41_slider_fixed = v ? 1 : 0; }
gint gtk_range_get_min_slider_size(GtkRange *r) { GtkWidget *w = W(r); return w ? w->r41_min_slider : 0; }
void gtk_range_set_min_slider_size(GtkRange *r, gint v) { GtkWidget *w = W(r); if (w) w->r41_min_slider = v; }
GtkSensitivityType gtk_range_get_lower_stepper_sensitivity(GtkRange *r) { GtkWidget *w = W(r); return w ? (GtkSensitivityType)w->r41_lower_sens : GTK_SENSITIVITY_AUTO; }
void gtk_range_set_lower_stepper_sensitivity(GtkRange *r, GtkSensitivityType s) { GtkWidget *w = W(r); if (w) w->r41_lower_sens = s; }
GtkSensitivityType gtk_range_get_upper_stepper_sensitivity(GtkRange *r) { GtkWidget *w = W(r); return w ? (GtkSensitivityType)w->r41_upper_sens : GTK_SENSITIVITY_AUTO; }
void gtk_range_set_upper_stepper_sensitivity(GtkRange *r, GtkSensitivityType s) { GtkWidget *w = W(r); if (w) w->r41_upper_sens = s; }
void gtk_range_get_range_rect(GtkRange *r, GdkRectangle *rect) { (void)r; if (rect) { rect->x = rect->y = 0; rect->width = rect->height = 0; } }
void gtk_range_get_slider_range(GtkRange *r, gint *lower, gint *upper) { (void)r; if (lower) *lower = 0; if (upper) *upper = 0; }
/* Scale */
GType gtk_scale_get_type(void) { return 0x4105; }
void gtk_scale_add_mark(GtkScale *s, gdouble v, GtkPositionType pos, const gchar *markup) { (void)pos; GtkWidget *w = W(s); if (!w) return; char buf[64]; int n = snprintf(buf, sizeof(buf), "%g", v); char *old = w->r41_scale_marks ? w->r41_scale_marks : g_strdup(""); char *nw = g_malloc(strlen(old) + (size_t)n + (markup ? strlen(markup) : 0) + 8); sprintf(nw, "%s%g:%s;", old, v, markup ? markup : ""); g_free(old); w->r41_scale_marks = nw; }
void gtk_scale_clear_marks(GtkScale *s) { GtkWidget *w = W(s); if (w) { g_free(w->r41_scale_marks); w->r41_scale_marks = NULL; } }
gint gtk_scale_get_digits(GtkScale *s) { GtkWidget *w = W(s); return w ? w->r41_scale_digits : 1; }
gboolean gtk_scale_get_draw_value(GtkScale *s) { GtkWidget *w = W(s); return w ? w->r41_scale_draw_value : 1; }
gboolean gtk_scale_get_has_origin(GtkScale *s) { GtkWidget *w = W(s); return w ? w->r41_scale_origin : 1; }
void gtk_scale_set_has_origin(GtkScale *s, gboolean v) { GtkWidget *w = W(s); if (w) w->r41_scale_origin = v ? 1 : 0; }
gpointer gtk_scale_get_layout(GtkScale *s) { (void)s; return NULL; }
void gtk_scale_get_layout_offsets(GtkScale *s, gint *x, gint *y) { (void)s; if (x) *x = 0; if (y) *y = 0; }
GtkPositionType gtk_scale_get_value_pos(GtkScale *s) { GtkWidget *w = W(s); return w ? (GtkPositionType)w->r41_scale_value_pos : GTK_POS_TOP; }
/* ScaleButton */
GType gtk_scale_button_get_type(void) { return 0x4106; }
GtkAdjustment *gtk_scale_button_get_adjustment(GtkScaleButton *b) { return gtk_range_get_adjustment((GtkRange *)b); }
void gtk_scale_button_set_adjustment(GtkScaleButton *b, GtkAdjustment *a) { gtk_range_set_adjustment((GtkRange *)b, a); }
GtkWidget *gtk_scale_button_get_minus_button(GtkScaleButton *b) { (void)b; return NULL; }
GtkWidget *gtk_scale_button_get_plus_button(GtkScaleButton *b) { (void)b; return NULL; }
GtkWidget *gtk_scale_button_get_popup(GtkScaleButton *b) { (void)b; return NULL; }
/* SpinButton */
GType gtk_spin_button_get_type(void) { return 0x4107; }
void gtk_spin_button_button_configure(GtkSpinButton *s, GtkSpinButton *unused, gdouble min, gdouble max, gdouble step) { (void)unused; (void)min; (void)max; (void)step; (void)s; }
void gtk_spin_button_configure(GtkSpinButton *s, GtkAdjustment *a, gdouble climb_rate, guint digits) { (void)climb_rate; GtkWidget *w = W(s); if (w && a) { double *d = ADJ(a); w->range_value = d[0]; w->range_min = d[1]; w->range_max = d[2]; w->range_step = d[3] > 0 ? d[3] : 1; w->digits = (int)digits; } }
GtkAdjustment *gtk_spin_button_get_adjustment(GtkSpinButton *s) { GtkWidget *w = W(s); return w ? (GtkAdjustment *)w->r41_adj : NULL; }
void gtk_spin_button_get_increments(GtkSpinButton *s, gdouble *step, gdouble *page) { GtkWidget *w = W(s); if (step) *step = w ? w->range_step : 1; if (page) *page = w ? 10 * w->range_step : 10; }
void gtk_spin_button_get_range(GtkSpinButton *s, gdouble *min, gdouble *max) { GtkWidget *w = W(s); if (min) *min = w ? w->range_min : 0; if (max) *max = w ? w->range_max : 0; }
gboolean gtk_spin_button_get_numeric(GtkSpinButton *s) { GtkWidget *w = W(s); return w && w->r41_spin_numeric; }
gboolean gtk_spin_button_get_snap_to_ticks(GtkSpinButton *s) { GtkWidget *w = W(s); return w && w->r41_spin_snap; }
void gtk_spin_button_set_snap_to_ticks(GtkSpinButton *s, gboolean v) { GtkWidget *w = W(s); if (w) w->r41_spin_snap = v ? 1 : 0; }
gboolean gtk_spin_button_get_wrap(GtkSpinButton *s) { GtkWidget *w = W(s); return w && w->r41_spin_wrap; }
void gtk_spin_button_set_wrap(GtkSpinButton *s, gboolean v) { GtkWidget *w = W(s); if (w) w->r41_spin_wrap = v ? 1 : 0; }
GtkSpinButtonUpdatePolicy gtk_spin_button_get_update_policy(GtkSpinButton *s) { GtkWidget *w = W(s); return w ? (GtkSpinButtonUpdatePolicy)w->r41_spin_policy : GTK_UPDATE_ALWAYS; }
void gtk_spin_button_set_update_policy(GtkSpinButton *s, GtkSpinButtonUpdatePolicy p) { GtkWidget *w = W(s); if (w) w->r41_spin_policy = p; }
/* Grid */
GType gtk_grid_get_type(void) { return 0x4108; }
gint gtk_grid_get_row_spacing(GtkGrid *g) { GtkWidget *w = W(g); return w ? w->r41_grid_row_spacing : 0; }
gint gtk_grid_get_column_spacing(GtkGrid *g) { GtkWidget *w = W(g); return w ? w->r41_grid_col_spacing : 0; }
gboolean gtk_grid_get_row_homogeneous(GtkGrid *g) { GtkWidget *w = W(g); return w && w->r41_grid_row_homog; }
gboolean gtk_grid_get_column_homogeneous(GtkGrid *g) { GtkWidget *w = W(g); return w && w->r41_grid_col_homog; }
gint gtk_grid_get_baseline_row(GtkGrid *g) { GtkWidget *w = W(g); return w ? w->r41_grid_baseline_row : 0; }
void gtk_grid_set_baseline_row(GtkGrid *g, gint r) { GtkWidget *w = W(g); if (w) w->r41_grid_baseline_row = r; }
GtkBaselinePosition gtk_grid_get_row_baseline_position(GtkGrid *g, gint row) { (void)row; GtkWidget *w = W(g); return w ? (GtkBaselinePosition)w->r41_grid_baseline_pos : GTK_BASELINE_POSITION_CENTER; }
void gtk_grid_set_row_baseline_position(GtkGrid *g, gint row, GtkBaselinePosition p) { (void)row; GtkWidget *w = W(g); if (w) w->r41_grid_baseline_pos = p; }
GtkWidget *gtk_grid_get_child_at(GtkGrid *g, gint left, gint top) { GtkWidget *w = W(g); if (!w) return NULL; for (int i = 0; i < w->n_grid; i++) if (w->grid[i].left == left && w->grid[i].top == top) return w->grid[i].child; return NULL; }
void gtk_grid_insert_row(GtkGrid *g, gint pos) { (void)g; (void)pos; }
void gtk_grid_remove_row(GtkGrid *g, gint pos) { (void)g; (void)pos; }
void gtk_grid_insert_column(GtkGrid *g, gint pos) { (void)g; (void)pos; }
void gtk_grid_remove_column(GtkGrid *g, gint pos) { (void)g; (void)pos; }
void gtk_grid_insert_next_to(GtkGrid *g, GtkWidget *child, GtkPositionType side) { (void)g; (void)child; (void)side; }
/* Stack */
GType gtk_stack_get_type(void) { return 0x4109; }
GtkWidget *gtk_stack_get_child_by_name(GtkStack *s, const gchar *name) { GtkWidget *w = W(s); if (!w || !name) return NULL; for (int i = 0; i < w->n_pages; i++) if (g_strcmp0(w->pages[i].id, name) == 0) return w->pages[i].child; return NULL; }
gboolean gtk_stack_get_hhomogeneous(GtkStack *s) { GtkWidget *w = W(s); return !w || w->r41_stack_hhomog; }
void gtk_stack_set_hhomogeneous(GtkStack *s, gboolean v) { GtkWidget *w = W(s); if (w) w->r41_stack_hhomog = v ? 1 : 0; }
gboolean gtk_stack_get_vhomogeneous(GtkStack *s) { GtkWidget *w = W(s); return !w || w->r41_stack_vhomog; }
void gtk_stack_set_vhomogeneous(GtkStack *s, gboolean v) { GtkWidget *w = W(s); if (w) w->r41_stack_vhomog = v ? 1 : 0; }
gboolean gtk_stack_get_homogeneous(GtkStack *s) { GtkWidget *w = W(s); return w && w->r41_stack_homog; }
void gtk_stack_set_homogeneous(GtkStack *s, gboolean v) { GtkWidget *w = W(s); if (w) w->r41_stack_homog = v ? 1 : 0; }
gboolean gtk_stack_get_interpolate_size(GtkStack *s) { GtkWidget *w = W(s); return w && w->r41_stack_interp; }
void gtk_stack_set_interpolate_size(GtkStack *s, gboolean v) { GtkWidget *w = W(s); if (w) w->r41_stack_interp = v ? 1 : 0; }
guint gtk_stack_get_transition_duration(GtkStack *s) { GtkWidget *w = W(s); return w ? (guint)w->r41_stack_dur : 0; }
gboolean gtk_stack_get_transition_running(GtkStack *s) { GtkWidget *w = W(s); return w && w->r41_stack_running; }
GtkStackTransitionType gtk_stack_get_transition_type(GtkStack *s) { GtkWidget *w = W(s); return w ? (GtkStackTransitionType)w->r41_stack_trans_type : GTK_STACK_TRANSITION_TYPE_NONE; }
void gtk_stack_set_visible_child_full(GtkStack *s, const gchar *name, GtkStackTransitionType t) { (void)t; GtkWidget *w = W(s); if (!w || !name) return; for (int i = 0; i < w->n_pages; i++) if (g_strcmp0(w->pages[i].id, name) == 0) { w->nb_current = i; break; } }
GType gtk_stack_sidebar_get_type(void) { return 0x4110; }
void gtk_stack_sidebar_set_stack(GtkStackSidebar *sb, GtkStack *s) { GtkWidget *w = W(sb); if (w) w->r41_adj = s; }
GtkStack *gtk_stack_sidebar_get_stack(GtkStackSidebar *sb) { GtkWidget *w = W(sb); return w ? (GtkStack *)w->r41_adj : NULL; }
GType gtk_stack_switcher_get_type(void) { return 0x4111; }
/* Expander */
GType gtk_expander_get_type(void) { return 0x4112; }
gboolean gtk_expander_get_label_fill(GtkExpander *e) { GtkWidget *w = W(e); return !w || w->r41_exp_label_fill; }
void gtk_expander_set_label_fill(GtkExpander *e, gboolean v) { GtkWidget *w = W(e); if (w) w->r41_exp_label_fill = v ? 1 : 0; }
GtkWidget *gtk_expander_get_label_widget(GtkExpander *e) { GtkWidget *w = W(e); return w ? w->r41_exp_label_widget : NULL; }
void gtk_expander_set_label_widget(GtkExpander *e, GtkWidget *c) { GtkWidget *w = W(e); if (w) w->r41_exp_label_widget = c; }
gboolean gtk_expander_get_resize_toplevel(GtkExpander *e) { GtkWidget *w = W(e); return w && w->r41_exp_resize_top; }
void gtk_expander_set_resize_toplevel(GtkExpander *e, gboolean v) { GtkWidget *w = W(e); if (w) w->r41_exp_resize_top = v ? 1 : 0; }
gint gtk_expander_get_spacing(GtkExpander *e) { GtkWidget *w = W(e); return w ? w->r41_exp_spacing : 0; }
void gtk_expander_set_spacing(GtkExpander *e, gint s) { GtkWidget *w = W(e); if (w) w->r41_exp_spacing = s; }
gboolean gtk_expander_get_use_markup(GtkExpander *e) { GtkWidget *w = W(e); return w && w->r41_exp_use_markup; }
void gtk_expander_set_use_markup(GtkExpander *e, gboolean v) { GtkWidget *w = W(e); if (w) w->r41_exp_use_markup = v ? 1 : 0; }
gboolean gtk_expander_get_use_underline(GtkExpander *e) { GtkWidget *w = W(e); return w && w->r41_exp_use_underline; }
void gtk_expander_set_use_underline(GtkExpander *e, gboolean v) { GtkWidget *w = W(e); if (w) w->r41_exp_use_underline = v ? 1 : 0; }
GtkWidget *gtk_button_new_from_stock(const gchar *stock_id) { return gtk_button_new_with_label(stock_id ? stock_id : ""); }
GtkWidget *gtk_stack_sidebar_new(void) { return gtk_box_new(GTK_ORIENTATION_VERTICAL, 0); }
