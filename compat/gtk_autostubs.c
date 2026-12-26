/* Round 43: generated compatibility stubs for remaining public GTK3 APIs */
#include "gtk_internal.h"
#include <string.h>
void gtk_accessible_connect_widget_destroyed (GtkAccessible *accessible) { }
GtkWidget *gtk_accessible_get_widget (GtkAccessible *accessible) { return NULL; }
void gtk_accessible_set_widget (GtkAccessible *accessible, GtkWidget *widget) { }
GType gtk_action_bar_get_type (void) { return 0; }
const gchar * gtk_actionable_get_action_name (GtkActionable *actionable) { return NULL; }
GVariant * gtk_actionable_get_action_target_value (GtkActionable *actionable) { return NULL; }
GType gtk_actionable_get_type (void) { return 0; }
void gtk_actionable_set_action_name (GtkActionable *actionable, const gchar *action_name) { }
void gtk_actionable_set_action_target (GtkActionable *actionable, const gchar *format_string, ...) { }
void gtk_actionable_set_action_target_value (GtkActionable *actionable, GVariant *target_value) { }
void gtk_actionable_set_detailed_action_name (GtkActionable *actionable, const gchar *detailed_action_name) { }
gboolean gtk_alternative_dialog_button_order (GdkScreen *screen) { return 0; }
GType gtk_aspect_frame_get_type (void) { return 0; }
GType gtk_bin_get_type (void) { return 0; }
void gtk_binding_entry_add_signal (GtkBindingSet *binding_set, guint keyval, GdkModifierType modifiers, const gchar *signal_name, guint n_args, ...) { }
GTokenType gtk_binding_entry_add_signal_from_string (GtkBindingSet *binding_set, const gchar *signal_desc) { return 0; }
void gtk_binding_entry_add_signall (GtkBindingSet *binding_set, guint keyval, GdkModifierType modifiers, const gchar *signal_name, GSList *binding_args) { }
void gtk_binding_entry_remove (GtkBindingSet *binding_set, guint keyval, GdkModifierType modifiers) { }
void gtk_binding_entry_skip (GtkBindingSet *binding_set, guint keyval, GdkModifierType modifiers) { }
gboolean gtk_binding_set_activate (GtkBindingSet *binding_set, guint keyval, GdkModifierType modifiers, GObject *object) { return 0; }
GtkBindingSet *gtk_binding_set_by_class (gpointer object_class) { return NULL; }
GtkBindingSet *gtk_binding_set_find (const gchar *set_name) { return NULL; }
GtkBindingSet *gtk_binding_set_new (const gchar *set_name) { return NULL; }
gboolean gtk_bindings_activate (GObject *object, guint keyval, GdkModifierType modifiers) { return 0; }
gboolean gtk_bindings_activate_event (GObject *object, GdkEventKey *event) { return 0; }
GtkBaselinePosition gtk_box_get_baseline_position (GtkBox *box) { return 0; }
GtkWidget *gtk_box_get_center_widget (GtkBox *box) { return NULL; }
GType gtk_box_get_type (void) { return 0; }
void gtk_box_query_child_packing (GtkBox *box, GtkWidget *child, gboolean *expand, gboolean *fill, guint *padding, GtkPackType *pack_type) { }
void gtk_box_reorder_child (GtkBox *box, GtkWidget *child, gint position) { }
void gtk_box_set_baseline_position (GtkBox *box, GtkBaselinePosition position) { }
void gtk_box_set_center_widget (GtkBox *box, GtkWidget *widget) { }
void gtk_box_set_child_packing (GtkBox *box, GtkWidget *child, gboolean expand, gboolean fill, guint padding, GtkPackType pack_type) { }
void gtk_buildable_add_child (GtkBuildable *buildable, GtkBuilder *builder, GObject *child, const gchar *type) { }
GObject * gtk_buildable_construct_child (GtkBuildable *buildable, GtkBuilder *builder, const gchar *name) { return NULL; }
void gtk_buildable_custom_finished (GtkBuildable *buildable, GtkBuilder *builder, GObject *child, const gchar *tagname, gpointer data) { }
void gtk_buildable_custom_tag_end (GtkBuildable *buildable, GtkBuilder *builder, GObject *child, const gchar *tagname, gpointer *data) { }
gboolean gtk_buildable_custom_tag_start (GtkBuildable *buildable, GtkBuilder *builder, GObject *child, const gchar *tagname, GMarkupParser *parser, gpointer *data) { return 0; }
GObject * gtk_buildable_get_internal_child (GtkBuildable *buildable, GtkBuilder *builder, const gchar *childname) { return NULL; }
const gchar * gtk_buildable_get_name (GtkBuildable *buildable) { return NULL; }
GType gtk_buildable_get_type (void) { return 0; }
void gtk_buildable_parser_finished (GtkBuildable *buildable, GtkBuilder *builder) { }
void gtk_buildable_set_buildable_property (GtkBuildable *buildable, GtkBuilder *builder, const gchar *name, const GValue *value) { }
void gtk_buildable_set_name (GtkBuildable *buildable, const gchar *name) { }
gboolean gtk_cairo_should_draw_window (cairo_t *cr, GdkWindow *window) { return 0; }
void gtk_cairo_transform_to_window (cairo_t *cr, GtkWidget *widget, GdkWindow *window) { }
gint gtk_calendar_get_detail_height_rows (GtkCalendar *calendar) { return 0; }
gint gtk_calendar_get_detail_width_chars (GtkCalendar *calendar) { return 0; }
GType gtk_calendar_get_type (void) { return 0; }
void gtk_calendar_set_detail_height_rows (GtkCalendar *calendar, gint rows) { }
void gtk_calendar_set_detail_width_chars (GtkCalendar *calendar, gint chars) { }
GType gtk_check_button_get_type (void) { return 0; }
const gchar* gtk_check_version (guint required_major, guint required_minor, guint required_micro) { return NULL; }
GType gtk_color_button_get_type (void) { return 0; }
void gtk_color_chooser_add_palette (GtkColorChooser *chooser, GtkOrientation orientation, gint colors_per_line, gint n_colors, GdkRGBA *colors) { }
GType gtk_color_chooser_dialog_get_type (void) { return 0; }
GtkWidget * gtk_color_chooser_dialog_new (const gchar *title, GtkWindow *parent) { return NULL; }
void gtk_color_chooser_get_rgba (GtkColorChooser *chooser, GdkRGBA *color) { }
GType gtk_color_chooser_get_type (void) { return 0; }
gboolean gtk_color_chooser_get_use_alpha (GtkColorChooser *chooser) { return 0; }
void gtk_color_chooser_set_rgba (GtkColorChooser *chooser, const GdkRGBA *color) { }
void gtk_color_chooser_set_use_alpha (GtkColorChooser *chooser, gboolean use_alpha) { }
GType gtk_color_chooser_widget_get_type (void) { return 0; }
GtkWidget * gtk_color_chooser_widget_new (void) { return NULL; }
GType gtk_combo_box_text_get_type (void) { return 0; }
guint gtk_css_section_get_end_line (const GtkCssSection *section) { return 0; }
guint gtk_css_section_get_end_position (const GtkCssSection *section) { return 0; }
GFile * gtk_css_section_get_file (const GtkCssSection *section) { return NULL; }
GtkCssSection * gtk_css_section_get_parent (const GtkCssSection *section) { return NULL; }
GtkCssSectionType gtk_css_section_get_section_type (const GtkCssSection *section) { return 0; }
guint gtk_css_section_get_start_line (const GtkCssSection *section) { return 0; }
guint gtk_css_section_get_start_position (const GtkCssSection *section) { return 0; }
GType gtk_css_section_get_type (void) { return 0; }
GtkCssSection * gtk_css_section_ref (GtkCssSection *section) { return NULL; }
void gtk_css_section_unref (GtkCssSection *section) { }
void gtk_device_grab_add (GtkWidget *widget, GdkDevice *device, gboolean block_others) { }
void gtk_device_grab_remove (GtkWidget *widget, GdkDevice *device) { }
void gtk_dialog_add_buttons (GtkDialog *dialog, const gchar *first_button_text, ...) { }
GtkWidget * gtk_dialog_get_header_bar (GtkDialog *dialog) { return NULL; }
gint gtk_dialog_get_response_for_widget (GtkDialog *dialog, GtkWidget *widget) { return 0; }
GType gtk_dialog_get_type (void) { return 0; }
GtkWidget* gtk_dialog_get_widget_for_response (GtkDialog *dialog, gint response_id) { return NULL; }
void gtk_dialog_set_alternative_button_order (GtkDialog *dialog, gint first_response_id, ...) { }
void gtk_dialog_set_response_sensitive (GtkDialog *dialog, gint response_id, gboolean setting) { }
void gtk_disable_setlocale (void) { }
gint gtk_distribute_natural_allocation (gint extra_space, guint n_requested_sizes, GtkRequestedSize *sizes) { return 0; }
void gtk_draw_insertion_cursor (GtkWidget *widget, cairo_t *cr, const GdkRectangle *location, gboolean is_primary, GtkTextDirection direction, gboolean draw_arrow) { }
GType gtk_drawing_area_get_type (void) { return 0; }
GType gtk_event_box_get_type (void) { return 0; }
GtkPropagationPhase gtk_event_controller_get_propagation_phase (GtkEventController *controller) { return 0; }
GType gtk_event_controller_get_type (void) { return 0; }
GtkWidget * gtk_event_controller_get_widget (GtkEventController *controller) { return NULL; }
gboolean gtk_event_controller_handle_event (GtkEventController *controller, const GdkEvent *event) { return 0; }
gboolean gtk_event_controller_key_forward (GtkEventControllerKey *controller, GtkWidget *widget) { return 0; }
guint gtk_event_controller_key_get_group (GtkEventControllerKey *controller) { return 0; }
GtkIMContext * gtk_event_controller_key_get_im_context (GtkEventControllerKey *controller) { return NULL; }
GType gtk_event_controller_key_get_type (void) { return 0; }
GtkEventController *gtk_event_controller_key_new (GtkWidget *widget) { return NULL; }
void gtk_event_controller_key_set_im_context (GtkEventControllerKey *controller, GtkIMContext *im_context) { }
GType gtk_event_controller_motion_get_type (void) { return 0; }
GtkEventController *gtk_event_controller_motion_new (GtkWidget *widget) { return NULL; }
void gtk_event_controller_reset (GtkEventController *controller) { }
GtkEventControllerScrollFlags gtk_event_controller_scroll_get_flags (GtkEventControllerScroll *scroll) { return 0; }
GType gtk_event_controller_scroll_get_type (void) { return 0; }
GtkEventController *gtk_event_controller_scroll_new (GtkWidget *widget, GtkEventControllerScrollFlags flags) { return NULL; }
void gtk_event_controller_scroll_set_flags (GtkEventControllerScroll *scroll, GtkEventControllerScrollFlags flags) { }
void gtk_event_controller_set_propagation_phase (GtkEventController *controller, GtkPropagationPhase phase) { }
gboolean gtk_false (void) { return 0; }
GType gtk_fixed_get_type (void) { return 0; }
void gtk_flow_box_bind_model (GtkFlowBox *box, GListModel *model, GtkFlowBoxCreateWidgetFunc create_widget_func, gpointer user_data, GDestroyNotify user_data_free_func) { }
void gtk_flow_box_child_changed (GtkFlowBoxChild *child) { }
GType gtk_flow_box_child_get_type (void) { return 0; }
gboolean gtk_flow_box_child_is_selected (GtkFlowBoxChild *child) { return 0; }
gboolean gtk_flow_box_get_activate_on_single_click (GtkFlowBox *box) { return 0; }
guint gtk_flow_box_get_column_spacing (GtkFlowBox *box) { return 0; }
guint gtk_flow_box_get_max_children_per_line (GtkFlowBox *box) { return 0; }
guint gtk_flow_box_get_min_children_per_line (GtkFlowBox *box) { return 0; }
guint gtk_flow_box_get_row_spacing (GtkFlowBox *box) { return 0; }
GType gtk_flow_box_get_type (void) { return 0; }
void gtk_flow_box_selected_foreach (GtkFlowBox *box, GtkFlowBoxForeachFunc func, gpointer data) { }
void gtk_flow_box_set_activate_on_single_click (GtkFlowBox *box, gboolean single) { }
void gtk_flow_box_set_filter_func (GtkFlowBox *box, GtkFlowBoxFilterFunc filter_func, gpointer user_data, GDestroyNotify destroy) { }
void gtk_flow_box_set_hadjustment (GtkFlowBox *box, GtkAdjustment *adjustment) { }
void gtk_flow_box_set_sort_func (GtkFlowBox *box, GtkFlowBoxSortFunc sort_func, gpointer user_data, GDestroyNotify destroy) { }
void gtk_flow_box_set_vadjustment (GtkFlowBox *box, GtkAdjustment *adjustment) { }
void gtk_frame_get_label_align (GtkFrame *frame, gfloat *xalign, gfloat *yalign) { }
GtkWidget *gtk_frame_get_label_widget (GtkFrame *frame) { return NULL; }
GtkShadowType gtk_frame_get_shadow_type (GtkFrame *frame) { return 0; }
GType gtk_frame_get_type (void) { return 0; }
void gtk_frame_set_label_widget (GtkFrame *frame, GtkWidget *label_widget) { }
guint gtk_get_binary_age (void) { return 0; }
GdkEvent * gtk_get_current_event (void) { return NULL; }
GdkDevice *gtk_get_current_event_device (void) { return NULL; }
gboolean gtk_get_current_event_state (GdkModifierType *state) { return 0; }
guint32 gtk_get_current_event_time (void) { return 0; }
PangoLanguage *gtk_get_default_language (void) { return NULL; }
GtkWidget *gtk_get_event_widget (GdkEvent *event) { return NULL; }
guint gtk_get_interface_age (void) { return 0; }
GtkTextDirection gtk_get_locale_direction (void) { return 0; }
guint gtk_get_major_version (void) { return 0; }
guint gtk_get_micro_version (void) { return 0; }
guint gtk_get_minor_version (void) { return 0; }
GOptionGroup *gtk_get_option_group (gboolean open_default_display) { return NULL; }
void gtk_gl_area_attach_buffers (GtkGLArea *area) { }
gboolean gtk_gl_area_get_auto_render (GtkGLArea *area) { return 0; }
GdkGLContext * gtk_gl_area_get_context (GtkGLArea *area) { return NULL; }
GError * gtk_gl_area_get_error (GtkGLArea *area) { return NULL; }
gboolean gtk_gl_area_get_has_alpha (GtkGLArea *area) { return 0; }
gboolean gtk_gl_area_get_has_depth_buffer (GtkGLArea *area) { return 0; }
gboolean gtk_gl_area_get_has_stencil_buffer (GtkGLArea *area) { return 0; }
void gtk_gl_area_get_required_version (GtkGLArea *area, gint *major, gint *minor) { }
GType gtk_gl_area_get_type (void) { return 0; }
gboolean gtk_gl_area_get_use_es (GtkGLArea *area) { return 0; }
void gtk_gl_area_make_current (GtkGLArea *area) { }
GtkWidget * gtk_gl_area_new (void) { return NULL; }
void gtk_gl_area_queue_render (GtkGLArea *area) { }
void gtk_gl_area_set_auto_render (GtkGLArea *area, gboolean auto_render) { }
void gtk_gl_area_set_error (GtkGLArea *area, const GError *error) { }
void gtk_gl_area_set_has_alpha (GtkGLArea *area, gboolean has_alpha) { }
void gtk_gl_area_set_has_depth_buffer (GtkGLArea *area, gboolean has_depth_buffer) { }
void gtk_gl_area_set_has_stencil_buffer (GtkGLArea *area, gboolean has_stencil_buffer) { }
void gtk_gl_area_set_required_version (GtkGLArea *area, gint major, gint minor) { }
void gtk_gl_area_set_use_es (GtkGLArea *area, gboolean use_es) { }
void gtk_grab_add (GtkWidget *widget) { }
GtkWidget* gtk_grab_get_current (void) { return NULL; }
void gtk_grab_remove (GtkWidget *widget) { }
GtkWidget *gtk_header_bar_get_custom_title (GtkHeaderBar *bar) { return NULL; }
const gchar *gtk_header_bar_get_decoration_layout (GtkHeaderBar *bar) { return NULL; }
gboolean gtk_header_bar_get_has_subtitle (GtkHeaderBar *bar) { return 0; }
gboolean gtk_header_bar_get_show_close_button (GtkHeaderBar *bar) { return 0; }
GType gtk_header_bar_get_type (void) { return 0; }
void gtk_header_bar_set_has_subtitle (GtkHeaderBar *bar, gboolean setting) { }
void gtk_hsv_to_rgb (gdouble h, gdouble s, gdouble v, gdouble *r, gdouble *g, gdouble *b) { }
void gtk_image_set_from_animation (GtkImage *image, GdkPixbufAnimation *animation) { }
void gtk_image_set_from_gicon (GtkImage *image, GIcon *icon, GtkIconSize size) { }
void gtk_image_set_from_icon_set (GtkImage *image, GtkIconSet *icon_set, GtkIconSize size) { }
void gtk_image_set_from_pixbuf (GtkImage *image, GdkPixbuf *pixbuf) { }
void gtk_image_set_from_resource (GtkImage *image, const gchar *resource_path) { }
void gtk_image_set_from_stock (GtkImage *image, const gchar *stock_id, GtkIconSize size) { }
void gtk_image_set_from_surface (GtkImage *image, cairo_surface_t *surface) { }
void gtk_info_bar_add_buttons (GtkInfoBar *info_bar, const gchar *first_button_text, ...) { }
GType gtk_info_bar_get_type (void) { return 0; }
void gtk_init_abi_check (int *argc, char ***argv, int num_checks, size_t sizeof_GtkWindow, size_t sizeof_GtkBox) { }
gboolean gtk_init_check_abi_check (int *argc, char ***argv, int num_checks, size_t sizeof_GtkWindow, size_t sizeof_GtkBox) { return 0; }
gboolean gtk_init_with_args (gint *argc, gchar ***argv, const gchar *parameter_string, const GOptionEntry *entries, const gchar *translation_domain, GError **error) { return 0; }
GdkScreen* gtk_invisible_get_screen (GtkInvisible *invisible) { return NULL; }
GType gtk_invisible_get_type (void) { return 0; }
GtkWidget* gtk_invisible_new (void) { return NULL; }
GtkWidget* gtk_invisible_new_for_screen (GdkScreen *screen) { return NULL; }
void gtk_invisible_set_screen (GtkInvisible *invisible, GdkScreen *screen) { }
guint gtk_key_snooper_install (GtkKeySnoopFunc snooper, gpointer func_data) { return 0; }
void gtk_key_snooper_remove (guint snooper_handler_id) { }
GdkWindow* gtk_layout_get_bin_window (GtkLayout *layout) { return NULL; }
GType gtk_layout_get_type (void) { return 0; }
void gtk_layout_set_hadjustment (GtkLayout *layout, GtkAdjustment *adjustment) { }
void gtk_layout_set_vadjustment (GtkLayout *layout, GtkAdjustment *adjustment) { }
gboolean gtk_level_bar_get_inverted (GtkLevelBar *self) { return 0; }
GType gtk_level_bar_get_type (void) { return 0; }
void gtk_level_bar_set_inverted (GtkLevelBar *self, gboolean inverted) { }
GType gtk_link_button_get_type (void) { return 0; }
void gtk_list_box_bind_model (GtkListBox *box, GListModel *model, GtkListBoxCreateWidgetFunc create_widget_func, gpointer user_data, GDestroyNotify user_data_free_func) { }
void gtk_list_box_drag_highlight_row (GtkListBox *box, GtkListBoxRow *row) { }
void gtk_list_box_drag_unhighlight_row (GtkListBox *box) { }
GtkAdjustment *gtk_list_box_get_adjustment (GtkListBox *box) { return NULL; }
GType gtk_list_box_get_type (void) { return 0; }
void gtk_list_box_invalidate_headers (GtkListBox *box) { }
GType gtk_list_box_row_get_type (void) { return 0; }
gboolean gtk_list_box_row_is_selected (GtkListBoxRow *row) { return 0; }
void gtk_list_box_selected_foreach (GtkListBox *box, GtkListBoxForeachFunc func, gpointer data) { }
void gtk_list_box_set_adjustment (GtkListBox *box, GtkAdjustment *adjustment) { }
void gtk_list_box_set_filter_func (GtkListBox *box, GtkListBoxFilterFunc filter_func, gpointer user_data, GDestroyNotify destroy) { }
void gtk_list_box_set_header_func (GtkListBox *box, GtkListBoxUpdateHeaderFunc update_header, gpointer user_data, GDestroyNotify destroy) { }
void gtk_list_box_set_sort_func (GtkListBox *box, GtkListBoxSortFunc sort_func, gpointer user_data, GDestroyNotify destroy) { }
GType gtk_list_store_get_type (void) { return 0; }
void gtk_list_store_insert_after (GtkListStore *list_store, GtkTreeIter *iter, GtkTreeIter *sibling) { }
void gtk_list_store_insert_before (GtkListStore *list_store, GtkTreeIter *iter, GtkTreeIter *sibling) { }
void gtk_list_store_insert_with_valuesv (GtkListStore *list_store, GtkTreeIter *iter, gint position, gint *columns, GValue *values, gint n_values) { }
void gtk_list_store_move_after (GtkListStore *store, GtkTreeIter *iter, GtkTreeIter *position) { }
void gtk_list_store_move_before (GtkListStore *store, GtkTreeIter *iter, GtkTreeIter *position) { }
void gtk_list_store_reorder (GtkListStore *store, gint *new_order) { }
void gtk_list_store_set_column_types (GtkListStore *list_store, gint n_columns, GType *types) { }
void gtk_list_store_set_valist (GtkListStore *list_store, GtkTreeIter *iter, va_list var_args) { }
void gtk_list_store_set_valuesv (GtkListStore *list_store, GtkTreeIter *iter, gint *columns, GValue *values, gint n_values) { }
void gtk_list_store_swap (GtkListStore *store, GtkTreeIter *a, GtkTreeIter *b) { }
GPermission *gtk_lock_button_get_permission (GtkLockButton *button) { return NULL; }
GType gtk_lock_button_get_type (void) { return 0; }
GtkWidget *gtk_lock_button_new (GPermission *permission) { return NULL; }
void gtk_lock_button_set_permission (GtkLockButton *button, GPermission *permission) { }
void gtk_main_do_event (GdkEvent *event) { }
guint gtk_main_level (void) { return 0; }
void gtk_menu_shell_bind_model (GtkMenuShell *menu_shell, GMenuModel *model, const gchar *action_namespace, gboolean with_separators) { }
void gtk_menu_shell_deselect (GtkMenuShell *menu_shell) { }
gboolean gtk_menu_shell_get_take_focus (GtkMenuShell *menu_shell) { return 0; }
void gtk_message_dialog_format_secondary_markup (GtkMessageDialog *message_dialog, const gchar *message_format, ...) { }
GtkWidget * gtk_message_dialog_get_image (GtkMessageDialog *dialog) { return NULL; }
GtkWidget *gtk_message_dialog_get_message_area (GtkMessageDialog *message_dialog) { return NULL; }
GType gtk_message_dialog_get_type (void) { return 0; }
void gtk_message_dialog_set_image (GtkMessageDialog *dialog, GtkWidget *image) { }
GType gtk_model_button_get_type (void) { return 0; }
GtkWidget * gtk_model_button_new (void) { return NULL; }
GtkWindow * gtk_mount_operation_get_parent (GtkMountOperation *op) { return NULL; }
GdkScreen *gtk_mount_operation_get_screen (GtkMountOperation *op) { return NULL; }
GType gtk_mount_operation_get_type (void) { return 0; }
gboolean gtk_mount_operation_is_showing (GtkMountOperation *op) { return 0; }
GMountOperation *gtk_mount_operation_new (GtkWindow *parent) { return NULL; }
void gtk_mount_operation_set_parent (GtkMountOperation *op, GtkWindow *parent) { }
void gtk_mount_operation_set_screen (GtkMountOperation *op, GdkScreen *screen) { }
void gtk_native_dialog_destroy (GtkNativeDialog *self) { }
gboolean gtk_native_dialog_get_modal (GtkNativeDialog *self) { return 0; }
const char * gtk_native_dialog_get_title (GtkNativeDialog *self) { return NULL; }
GtkWindow * gtk_native_dialog_get_transient_for (GtkNativeDialog *self) { return NULL; }
gboolean gtk_native_dialog_get_visible (GtkNativeDialog *self) { return 0; }
void gtk_native_dialog_hide (GtkNativeDialog *self) { }
gint gtk_native_dialog_run (GtkNativeDialog *self) { return 0; }
void gtk_native_dialog_set_modal (GtkNativeDialog *self, gboolean modal) { }
void gtk_native_dialog_set_title (GtkNativeDialog *self, const char *title) { }
void gtk_native_dialog_set_transient_for (GtkNativeDialog *self, GtkWindow *parent) { }
void gtk_native_dialog_show (GtkNativeDialog *self) { }
GdkPixbuf *gtk_offscreen_window_get_pixbuf (GtkOffscreenWindow *offscreen) { return NULL; }
cairo_surface_t *gtk_offscreen_window_get_surface (GtkOffscreenWindow *offscreen) { return NULL; }
GType gtk_offscreen_window_get_type (void) { return 0; }
GtkWidget *gtk_offscreen_window_new (void) { return NULL; }
GtkOrientation gtk_orientable_get_orientation (GtkOrientable *orientable) { return 0; }
GType gtk_orientable_get_type (void) { return 0; }
void gtk_orientable_set_orientation (GtkOrientable *orientable, GtkOrientation orientation) { }
gboolean gtk_overlay_get_overlay_pass_through (GtkOverlay *overlay, GtkWidget *widget) { return 0; }
GType gtk_overlay_get_type (void) { return 0; }
void gtk_overlay_reorder_overlay (GtkOverlay *overlay, GtkWidget *child, int index_) { }
GType gtk_pad_controller_get_type (void) { return 0; }
GtkPadController *gtk_pad_controller_new (GtkWindow *window, GActionGroup *group, GdkDevice *pad) { return NULL; }
void gtk_pad_controller_set_action (GtkPadController *controller, GtkPadActionType type, gint index, gint mode, const gchar *label, const gchar *action_name) { }
void gtk_pad_controller_set_action_entries (GtkPadController *controller, const GtkPadActionEntry *entries, gint n_entries) { }
GdkWindow * gtk_paned_get_handle_window (GtkPaned *paned) { return NULL; }
GType gtk_paned_get_type (void) { return 0; }
gboolean gtk_parse_args (int *argc, char ***argv) { return 0; }
void gtk_popover_bind_model (GtkPopover *popover, GMenuModel *model, const gchar *action_namespace) { }
GtkWidget * gtk_popover_get_default_widget (GtkPopover *popover) { return NULL; }
gboolean gtk_popover_get_transitions_enabled (GtkPopover *popover) { return 0; }
GType gtk_popover_get_type (void) { return 0; }
GType gtk_popover_menu_get_type (void) { return 0; }
GtkWidget * gtk_popover_new_from_model (GtkWidget *relative_to, GMenuModel *model) { return NULL; }
void gtk_popover_set_default_widget (GtkPopover *popover, GtkWidget *widget) { }
GtkPageSetup *gtk_print_run_page_setup_dialog (GtkWindow *parent, GtkPageSetup *page_setup, GtkPrintSettings *settings) { return NULL; }
void gtk_print_run_page_setup_dialog_async (GtkWindow *parent, GtkPageSetup *page_setup, GtkPrintSettings *settings, GtkPageSetupDoneFunc done_cb, gpointer data) { }
PangoEllipsizeMode gtk_progress_bar_get_ellipsize (GtkProgressBar *pbar) { return 0; }
gboolean gtk_progress_bar_get_inverted (GtkProgressBar *pbar) { return 0; }
gdouble gtk_progress_bar_get_pulse_step (GtkProgressBar *pbar) { return 0; }
gboolean gtk_progress_bar_get_show_text (GtkProgressBar *pbar) { return 0; }
const gchar * gtk_progress_bar_get_text (GtkProgressBar *pbar) { return NULL; }
GType gtk_progress_bar_get_type (void) { return 0; }
void gtk_progress_bar_set_ellipsize (GtkProgressBar *pbar, PangoEllipsizeMode mode) { }
void gtk_progress_bar_set_pulse_step (GtkProgressBar *pbar, gdouble fraction) { }
void gtk_propagate_event (GtkWidget *widget, GdkEvent *event) { }
GType gtk_radio_button_get_type (void) { return 0; }
void gtk_radio_button_join_group (GtkRadioButton *radio_button, GtkRadioButton *group_source) { }
GtkWidget* gtk_radio_button_new_with_mnemonic_from_widget (GtkRadioButton *radio_group_member, const gchar *label) { return NULL; }
gboolean gtk_rc_property_parse_border (const GParamSpec *pspec, const GString *gstring, GValue *property_value) { return 0; }
gboolean gtk_rc_property_parse_color (const GParamSpec *pspec, const GString *gstring, GValue *property_value) { return 0; }
gboolean gtk_rc_property_parse_enum (const GParamSpec *pspec, const GString *gstring, GValue *property_value) { return 0; }
gboolean gtk_rc_property_parse_flags (const GParamSpec *pspec, const GString *gstring, GValue *property_value) { return 0; }
gboolean gtk_rc_property_parse_requisition (const GParamSpec *pspec, const GString *gstring, GValue *property_value) { return 0; }
void gtk_render_activity (GtkStyleContext *context, cairo_t *cr, gdouble x, gdouble y, gdouble width, gdouble height) { }
void gtk_render_arrow (GtkStyleContext *context, cairo_t *cr, gdouble angle, gdouble x, gdouble y, gdouble size) { }
void gtk_render_background (GtkStyleContext *context, cairo_t *cr, gdouble x, gdouble y, gdouble width, gdouble height) { }
void gtk_render_background_get_clip (GtkStyleContext *context, gdouble x, gdouble y, gdouble width, gdouble height, GdkRectangle *out_clip) { }
void gtk_render_check (GtkStyleContext *context, cairo_t *cr, gdouble x, gdouble y, gdouble width, gdouble height) { }
void gtk_render_expander (GtkStyleContext *context, cairo_t *cr, gdouble x, gdouble y, gdouble width, gdouble height) { }
void gtk_render_extension (GtkStyleContext *context, cairo_t *cr, gdouble x, gdouble y, gdouble width, gdouble height, GtkPositionType gap_side) { }
void gtk_render_focus (GtkStyleContext *context, cairo_t *cr, gdouble x, gdouble y, gdouble width, gdouble height) { }
void gtk_render_frame (GtkStyleContext *context, cairo_t *cr, gdouble x, gdouble y, gdouble width, gdouble height) { }
void gtk_render_frame_gap (GtkStyleContext *context, cairo_t *cr, gdouble x, gdouble y, gdouble width, gdouble height, GtkPositionType gap_side, gdouble xy0_gap, gdouble xy1_gap) { }
void gtk_render_handle (GtkStyleContext *context, cairo_t *cr, gdouble x, gdouble y, gdouble width, gdouble height) { }
void gtk_render_icon (GtkStyleContext *context, cairo_t *cr, GdkPixbuf *pixbuf, gdouble x, gdouble y) { }
GdkPixbuf * gtk_render_icon_pixbuf (GtkStyleContext *context, const GtkIconSource *source, GtkIconSize size) { return NULL; }
void gtk_render_icon_surface (GtkStyleContext *context, cairo_t *cr, cairo_surface_t *surface, gdouble x, gdouble y) { }
void gtk_render_insertion_cursor (GtkStyleContext *context, cairo_t *cr, gdouble x, gdouble y, PangoLayout *layout, int index, PangoDirection direction) { }
void gtk_render_layout (GtkStyleContext *context, cairo_t *cr, gdouble x, gdouble y, PangoLayout *layout) { }
void gtk_render_line (GtkStyleContext *context, cairo_t *cr, gdouble x0, gdouble y0, gdouble x1, gdouble y1) { }
void gtk_render_option (GtkStyleContext *context, cairo_t *cr, gdouble x, gdouble y, gdouble width, gdouble height) { }
void gtk_render_slider (GtkStyleContext *context, cairo_t *cr, gdouble x, gdouble y, gdouble width, gdouble height, GtkOrientation orientation) { }
gboolean gtk_revealer_get_child_revealed (GtkRevealer *revealer) { return 0; }
guint gtk_revealer_get_transition_duration (GtkRevealer *revealer) { return 0; }
GtkRevealerTransitionType gtk_revealer_get_transition_type (GtkRevealer *revealer) { return 0; }
GType gtk_revealer_get_type (void) { return 0; }
void gtk_rgb_to_hsv (gdouble r, gdouble g, gdouble b, gdouble *h, gdouble *s, gdouble *v) { }
gboolean gtk_scrollable_get_border (GtkScrollable *scrollable, GtkBorder *border) { return 0; }
GtkAdjustment *gtk_scrollable_get_hadjustment (GtkScrollable *scrollable) { return NULL; }
GtkScrollablePolicy gtk_scrollable_get_hscroll_policy (GtkScrollable *scrollable) { return 0; }
GType gtk_scrollable_get_type (void) { return 0; }
GtkAdjustment *gtk_scrollable_get_vadjustment (GtkScrollable *scrollable) { return NULL; }
GtkScrollablePolicy gtk_scrollable_get_vscroll_policy (GtkScrollable *scrollable) { return 0; }
void gtk_scrollable_set_hadjustment (GtkScrollable *scrollable, GtkAdjustment *hadjustment) { }
void gtk_scrollable_set_hscroll_policy (GtkScrollable *scrollable, GtkScrollablePolicy policy) { }
void gtk_scrollable_set_vadjustment (GtkScrollable *scrollable, GtkAdjustment *vadjustment) { }
void gtk_scrollable_set_vscroll_policy (GtkScrollable *scrollable, GtkScrollablePolicy policy) { }
GType gtk_scrollbar_get_type (void) { return 0; }
GtkWidget * gtk_scrollbar_new (GtkOrientation orientation, GtkAdjustment *adjustment) { return NULL; }
GType gtk_search_bar_get_type (void) { return 0; }
GType gtk_search_entry_get_type (void) { return 0; }
gboolean gtk_search_entry_handle_event (GtkSearchEntry *entry, GdkEvent *event) { return 0; }
GType gtk_separator_get_type (void) { return 0; }
GType gtk_separator_menu_item_get_type (void) { return 0; }
GType gtk_separator_tool_item_get_type (void) { return 0; }
void gtk_set_debug_flags (guint flags) { }
GtkSettings* gtk_settings_get_default (void) { return NULL; }
GtkSettings* gtk_settings_get_for_screen (GdkScreen *screen) { return NULL; }
GType gtk_settings_get_type (void) { return 0; }
void gtk_settings_install_property (GParamSpec *pspec) { }
void gtk_settings_install_property_parser (GParamSpec *pspec, GtkRcPropertyParser parser) { }
void gtk_settings_reset_property (GtkSettings *settings, const gchar *name) { }
void gtk_settings_set_double_property (GtkSettings *settings, const gchar *name, gdouble v_double, const gchar *origin) { }
void gtk_settings_set_long_property (GtkSettings *settings, const gchar *name, glong v_long, const gchar *origin) { }
void gtk_settings_set_property_value (GtkSettings *settings, const gchar *name, const GtkSettingsValue *svalue) { }
void gtk_settings_set_string_property (GtkSettings *settings, const gchar *name, const gchar *v_string, const gchar *origin) { }
const gchar *gtk_shortcut_label_get_accelerator (GtkShortcutLabel *self) { return NULL; }
const gchar *gtk_shortcut_label_get_disabled_text (GtkShortcutLabel *self) { return NULL; }
GType gtk_shortcut_label_get_type (void) { return 0; }
GtkWidget *gtk_shortcut_label_new (const gchar *accelerator) { return NULL; }
void gtk_shortcut_label_set_accelerator (GtkShortcutLabel *self, const gchar *accelerator) { }
void gtk_shortcut_label_set_disabled_text (GtkShortcutLabel *self, const gchar *disabled_text) { }
GType gtk_shortcuts_group_get_type (void) { return 0; }
GType gtk_shortcuts_section_get_type (void) { return 0; }
GType gtk_shortcuts_shortcut_get_type (void) { return 0; }
GType gtk_shortcuts_window_get_type (void) { return 0; }
void gtk_show_about_dialog (GtkWindow *parent, const gchar *first_property_name, ...) { }
gboolean gtk_show_uri (GdkScreen *screen, const gchar *uri, guint32 timestamp, GError **error) { return 0; }
gboolean gtk_show_uri_on_window (GtkWindow *parent, const char *uri, guint32 timestamp, GError **error) { return 0; }
gboolean gtk_size_group_get_ignore_hidden (GtkSizeGroup *size_group) { return 0; }
GType gtk_size_group_get_type (void) { return 0; }
void gtk_size_group_set_ignore_hidden (GtkSizeGroup *size_group, gboolean ignore_hidden) { }
void gtk_spin_button_set_adjustment (GtkSpinButton *spin_button, GtkAdjustment *adjustment) { }
GType gtk_spinner_get_type (void) { return 0; }
GType gtk_statusbar_get_type (void) { return 0; }
GtkIconFactory * gtk_style_provider_get_icon_factory (GtkStyleProvider *provider, GtkWidgetPath *path) { return NULL; }
GtkStyleProperties *gtk_style_provider_get_style (GtkStyleProvider *provider, GtkWidgetPath *path) { return NULL; }
gboolean gtk_style_provider_get_style_property (GtkStyleProvider *provider, GtkWidgetPath *path, GtkStateFlags state, GParamSpec *pspec, GValue *value) { return 0; }
GType gtk_style_provider_get_type (void) { return 0; }
GType gtk_switch_get_type (void) { return 0; }
GtkWidget* gtk_test_create_simple_window (const gchar *window_title, const gchar *dialog_text) { return NULL; }
GtkWidget* gtk_test_create_widget (GType widget_type, const gchar *first_property_name, ...) { return NULL; }
GtkWidget* gtk_test_display_button_window (const gchar *window_title, const gchar *dialog_text, ...) { return NULL; }
GtkWidget* gtk_test_find_label (GtkWidget *widget, const gchar *label_pattern) { return NULL; }
GtkWidget* gtk_test_find_sibling (GtkWidget *base_widget, GType widget_type) { return NULL; }
GtkWidget* gtk_test_find_widget (GtkWidget *widget, const gchar *label_pattern, GType widget_type) { return NULL; }
void gtk_test_init (int *argcp, char ***argvp, ...) { }
const GType* gtk_test_list_all_types (guint *n_types) { return NULL; }
void gtk_test_register_all_types (void) { }
double gtk_test_slider_get_value (GtkWidget *widget) { return 0; }
void gtk_test_slider_set_perc (GtkWidget *widget, double percentage) { }
gboolean gtk_test_spin_button_click (GtkSpinButton *spinner, guint button, gboolean upwards) { return 0; }
gchar* gtk_test_text_get (GtkWidget *widget) { return NULL; }
void gtk_test_text_set (GtkWidget *widget, const gchar *string) { }
gboolean gtk_test_widget_click (GtkWidget *widget, guint button, GdkModifierType modifiers) { return 0; }
gboolean gtk_test_widget_send_key (GtkWidget *widget, guint keyval, GdkModifierType modifiers) { return 0; }
void gtk_test_widget_wait_for_draw (GtkWidget *widget) { }
gint gtk_text_view_get_indent (GtkTextView *text_view) { return 0; }
gboolean gtk_toggle_button_get_inconsistent (GtkToggleButton *toggle_button) { return 0; }
gboolean gtk_toggle_button_get_mode (GtkToggleButton *toggle_button) { return 0; }
GType gtk_toggle_button_get_type (void) { return 0; }
void gtk_toggle_button_set_inconsistent (GtkToggleButton *toggle_button, gboolean setting) { }
gboolean gtk_true (void) { return 0; }
GdkWindow* gtk_viewport_get_bin_window (GtkViewport *viewport) { return NULL; }
GtkAdjustment* gtk_viewport_get_hadjustment (GtkViewport *viewport) { return NULL; }
GType gtk_viewport_get_type (void) { return 0; }
GtkAdjustment* gtk_viewport_get_vadjustment (GtkViewport *viewport) { return NULL; }
GdkWindow* gtk_viewport_get_view_window (GtkViewport *viewport) { return NULL; }
void gtk_viewport_set_hadjustment (GtkViewport *viewport, GtkAdjustment *adjustment) { }
void gtk_viewport_set_vadjustment (GtkViewport *viewport, GtkAdjustment *adjustment) { }
GType gtk_volume_button_get_type (void) { return 0; }
GdkScreen* gtk_window_get_screen (GtkWindow *window) { return NULL; }
GtkWindowType gtk_window_get_window_type (GtkWindow *window) { return 0; }
void gtk_window_group_add_window (GtkWindowGroup *window_group, GtkWindow *window) { }
GtkWidget * gtk_window_group_get_current_device_grab (GtkWindowGroup *window_group, GdkDevice *device) { return NULL; }
GtkWidget * gtk_window_group_get_current_grab (GtkWindowGroup *window_group) { return NULL; }
GType gtk_window_group_get_type (void) { return 0; }
GList * gtk_window_group_list_windows (GtkWindowGroup *window_group) { return NULL; }
GtkWindowGroup * gtk_window_group_new (void) { return NULL; }
void gtk_window_group_remove_window (GtkWindowGroup *window_group, GtkWindow *window) { }
/* Final three debug/module names */
guint gtk_get_debug_flags(void) { return 0; }
void gtk_module_init(gint *argc, gchar ***argv) { (void)argc; (void)argv; }
void gtk_module_display_init(gpointer display) { (void)display; }
