/* Round 43: generated compatibility stubs for remaining public GTK3 APIs */
#include "gtk_internal.h"
#include <string.h>
void gtk_accessible_connect_widget_destroyed (GtkAccessible *accessible) { }
GtkWidget *gtk_accessible_get_widget (GtkAccessible *accessible) { return NULL; }
void gtk_accessible_set_widget (GtkAccessible *accessible, GtkWidget *widget) { }
GType gtk_action_bar_get_type (void) { return 0; }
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
gboolean gtk_cairo_should_draw_window (cairo_t *cr, GdkWindow *window) { return 0; }
void gtk_cairo_transform_to_window (cairo_t *cr, GtkWidget *widget, GdkWindow *window) { }
GType gtk_check_button_get_type (void) { return 0; }
const gchar* gtk_check_version (guint required_major, guint required_minor, guint required_micro) { return NULL; }
GType gtk_color_button_get_type (void) { return 0; }
GType gtk_combo_box_text_get_type (void) { return 0; }
void gtk_device_grab_add (GtkWidget *widget, GdkDevice *device, gboolean block_others) { }
void gtk_device_grab_remove (GtkWidget *widget, GdkDevice *device) { }
void gtk_disable_setlocale (void) { }
gint gtk_distribute_natural_allocation (gint extra_space, guint n_requested_sizes, GtkRequestedSize *sizes) { return 0; }
void gtk_draw_insertion_cursor (GtkWidget *widget, cairo_t *cr, const GdkRectangle *location, gboolean is_primary, GtkTextDirection direction, gboolean draw_arrow) { }
GType gtk_drawing_area_get_type (void) { return 0; }
GType gtk_event_box_get_type (void) { return 0; }
GType gtk_event_controller_key_get_type (void) { return 0; }
gboolean gtk_false (void) { return 0; }
GType gtk_fixed_get_type (void) { return 0; }
GtkWidget *gtk_get_event_widget (GdkEvent *event) { return NULL; }
void gtk_grab_add (GtkWidget *widget) { }
GtkWidget* gtk_grab_get_current (void) { return NULL; }
void gtk_grab_remove (GtkWidget *widget) { }
void gtk_hsv_to_rgb (gdouble h, gdouble s, gdouble v, gdouble *r, gdouble *g, gdouble *b) { }
void gtk_info_bar_add_buttons (GtkInfoBar *info_bar, const gchar *first_button_text, ...) { }
GType gtk_info_bar_get_type (void) { return 0; }
void gtk_init_abi_check (int *argc, char ***argv, int num_checks, size_t sizeof_GtkWindow, size_t sizeof_GtkBox) { }
gboolean gtk_init_check_abi_check (int *argc, char ***argv, int num_checks, size_t sizeof_GtkWindow, size_t sizeof_GtkBox) { return 0; }
gboolean gtk_init_with_args (gint *argc, gchar ***argv, const gchar *parameter_string, const GOptionEntry *entries, const gchar *translation_domain, GError **error) { return 0; }
guint gtk_key_snooper_install (GtkKeySnoopFunc snooper, gpointer func_data) { return 0; }
void gtk_key_snooper_remove (guint snooper_handler_id) { }
GdkWindow* gtk_layout_get_bin_window (GtkLayout *layout) { return NULL; }
GType gtk_layout_get_type (void) { return 0; }
void gtk_layout_set_hadjustment (GtkLayout *layout, GtkAdjustment *adjustment) { }
void gtk_layout_set_vadjustment (GtkLayout *layout, GtkAdjustment *adjustment) { }
GType gtk_link_button_get_type (void) { return 0; }
void gtk_list_box_invalidate_headers (GtkListBox *box) { }
GPermission *gtk_lock_button_get_permission (GtkLockButton *button) { return NULL; }
GType gtk_lock_button_get_type (void) { return 0; }
GtkWidget *gtk_lock_button_new (GPermission *permission) { return NULL; }
void gtk_lock_button_set_permission (GtkLockButton *button, GPermission *permission) { }
void gtk_main_do_event (GdkEvent *event) { }
guint gtk_main_level (void) { return 0; }
void gtk_menu_shell_bind_model (GtkMenuShell *menu_shell, GMenuModel *model, const gchar *action_namespace, gboolean with_separators) { }
void gtk_menu_shell_deselect (GtkMenuShell *menu_shell) { }
gboolean gtk_menu_shell_get_take_focus (GtkMenuShell *menu_shell) { return 0; }
GType gtk_model_button_get_type (void) { return 0; }
GtkWidget * gtk_model_button_new (void) { return NULL; }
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
GtkPageSetup *gtk_print_run_page_setup_dialog (GtkWindow *parent, GtkPageSetup *page_setup, GtkPrintSettings *settings) { return NULL; }
void gtk_print_run_page_setup_dialog_async (GtkWindow *parent, GtkPageSetup *page_setup, GtkPrintSettings *settings, GtkPageSetupDoneFunc done_cb, gpointer data) { }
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
void gtk_rgb_to_hsv (gdouble r, gdouble g, gdouble b, gdouble *h, gdouble *s, gdouble *v) { }
GType gtk_scrollbar_get_type (void) { return 0; }
GtkWidget * gtk_scrollbar_new (GtkOrientation orientation, GtkAdjustment *adjustment) { return NULL; }
GType gtk_search_bar_get_type (void) { return 0; }
GType gtk_search_entry_get_type (void) { return 0; }
gboolean gtk_search_entry_handle_event (GtkSearchEntry *entry, GdkEvent *event) { return 0; }
GType gtk_separator_get_type (void) { return 0; }
GType gtk_separator_menu_item_get_type (void) { return 0; }
GType gtk_separator_tool_item_get_type (void) { return 0; }
void gtk_set_debug_flags (guint flags) { }
GType gtk_shortcuts_group_get_type (void) { return 0; }
GType gtk_shortcuts_section_get_type (void) { return 0; }
GType gtk_shortcuts_shortcut_get_type (void) { return 0; }
GType gtk_shortcuts_window_get_type (void) { return 0; }
void gtk_show_about_dialog (GtkWindow *parent, const gchar *first_property_name, ...) { }
gboolean gtk_show_uri (GdkScreen *screen, const gchar *uri, guint32 timestamp, GError **error) { return 0; }
gboolean gtk_show_uri_on_window (GtkWindow *parent, const char *uri, guint32 timestamp, GError **error) { return 0; }
void gtk_spin_button_set_adjustment (GtkSpinButton *spin_button, GtkAdjustment *adjustment) { }
GType gtk_spinner_get_type (void) { return 0; }
GType gtk_statusbar_get_type (void) { return 0; }
GType gtk_switch_get_type (void) { return 0; }
gint gtk_text_view_get_indent (GtkTextView *text_view) { return 0; }
gboolean gtk_true (void) { return 0; }
GType gtk_volume_button_get_type (void) { return 0; }
GdkScreen* gtk_window_get_screen (GtkWindow *window) { return NULL; }
GtkWindowType gtk_window_get_window_type (GtkWindow *window) { return 0; }
/* Final three debug/module names */
void gtk_module_init(gint *argc, gchar ***argv) { (void)argc; (void)argv; }
void gtk_module_display_init(gpointer display) { (void)display; }
