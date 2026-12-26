/* Auto-generated safe fallback definitions for legacy GTK1/GTK2 APIs. Do not include legacy headers here. */
#include "gtk_internal.h"
#include "gtk/gtk_legacy_types.h"
#include <stddef.h>
const gchar * gtk_about_dialog_get_name() { return NULL; }
GtkAboutDialogActivateLinkFunc gtk_about_dialog_set_email_hook() { return 0; }
void gtk_about_dialog_set_name() { return; }
GtkAboutDialogActivateLinkFunc gtk_about_dialog_set_url_hook() { return 0; }
void gtk_accel_group_add() { return; }
void gtk_accel_group_attach() { return; }
guint gtk_accel_group_create_add() { return 0; }
guint gtk_accel_group_create_remove() { return 0; }
void gtk_accel_group_detach() { return; }
GSList* gtk_accel_group_entries_from_object() { return NULL; }
GtkAccelGroup* gtk_accel_group_get_default() { return NULL; }
GtkAccelEntry* gtk_accel_group_get_entry() { return NULL; }
void gtk_accel_group_handle_add() { return; }
void gtk_accel_group_handle_remove() { return; }
void gtk_accel_group_lock_entry() { return; }
GtkAccelGroup* gtk_accel_group_ref() { return NULL; }
void gtk_accel_group_remove() { return; }
void gtk_accel_group_unlock_entry() { return; }
void gtk_accel_group_unref() { return; }
void gtk_activatable_do_set_related_action() { return; }
GtkAction * gtk_activatable_get_related_action() { return NULL; }
GType gtk_activatable_get_type() { return 0; }
gboolean gtk_activatable_get_use_action_appearance() { return FALSE; }
void gtk_activatable_set_related_action() { return; }
void gtk_activatable_set_use_action_appearance() { return; }
void gtk_activatable_sync_action_properties() { return; }
void gtk_alignment_get_padding() { return; }
GType gtk_alignment_get_type() { return 0; }
GtkWidget* gtk_alignment_new() { return NULL; }
void gtk_alignment_set() { return; }
void gtk_alignment_set_padding() { return; }
GtkArg* gtk_arg_copy() { return NULL; }
void gtk_arg_free() { return; }
gchar* gtk_arg_get_info() { return NULL; }
gint gtk_arg_info_equal() { return 0; }
guint gtk_arg_info_hash() { return 0; }
gchar* gtk_arg_name_strip_type() { return NULL; }
GtkArg* gtk_arg_new() { return NULL; }
void gtk_arg_reset() { return; }
void gtk_arg_to_valueloc() { return; }
GtkArgInfo* gtk_arg_type_new_static() { return NULL; }
gboolean gtk_arg_values_equal() { return FALSE; }
gchar* gtk_args_collect() { return NULL; }
void gtk_args_collect_cleanup() { return; }
GtkArg* gtk_args_query() { return NULL; }
GType gtk_arrow_get_type() { return 0; }
void gtk_binding_entry_clear() { return; }
guint gtk_binding_parse_binding() { return 0; }
void gtk_binding_set_add_path() { return; }
void gtk_box_pack_end_defaults() { return; }
void gtk_box_pack_start_defaults() { return; }
void gtk_calendar_display_options() { return; }
void gtk_cell_renderer_editing_canceled() { return; }
GList * gtk_cell_view_get_cell_renderers() { return NULL; }
GtkWidget* gtk_color_selection_dialog_get_color_selection() { return NULL; }
GType gtk_color_selection_dialog_get_type() { return 0; }
GtkWidget* gtk_color_selection_dialog_new() { return NULL; }
void gtk_color_selection_get_color() { return; }
guint16 gtk_color_selection_get_current_alpha() { return 0; }
void gtk_color_selection_get_current_color() { return; }
gboolean gtk_color_selection_get_has_opacity_control() { return FALSE; }
gboolean gtk_color_selection_get_has_palette() { return FALSE; }
guint16 gtk_color_selection_get_previous_alpha() { return 0; }
void gtk_color_selection_get_previous_color() { return; }
GType gtk_color_selection_get_type() { return 0; }
gboolean gtk_color_selection_is_adjusting() { return FALSE; }
GtkWidget * gtk_color_selection_new() { return NULL; }
gboolean gtk_color_selection_palette_from_string() { return FALSE; }
gchar* gtk_color_selection_palette_to_string() { return NULL; }
GtkColorSelectionChangePaletteFunc gtk_color_selection_set_change_palette_hook() { return 0; }
GtkColorSelectionChangePaletteWithScreenFunc gtk_color_selection_set_change_palette_with_screen_hook() { return 0; }
void gtk_color_selection_set_color() { return; }
void gtk_color_selection_set_current_alpha() { return; }
void gtk_color_selection_set_current_color() { return; }
void gtk_color_selection_set_has_opacity_control() { return; }
void gtk_color_selection_set_has_palette() { return; }
void gtk_color_selection_set_opacity() { return; }
void gtk_color_selection_set_previous_alpha() { return; }
void gtk_color_selection_set_previous_color() { return; }
void gtk_color_selection_set_update_policy() { return; }
void gtk_combo_box_append_text() { return; }
gint gtk_combo_box_entry_get_text_column() { return 0; }
GType gtk_combo_box_entry_get_type() { return 0; }
GtkWidget * gtk_combo_box_entry_new() { return NULL; }
GtkWidget * gtk_combo_box_entry_new_text() { return NULL; }
GtkWidget * gtk_combo_box_entry_new_with_model() { return NULL; }
void gtk_combo_box_entry_set_text_column() { return; }
gchar * gtk_combo_box_get_active_text() { return NULL; }
void gtk_combo_box_insert_text() { return; }
GtkWidget * gtk_combo_box_new_text() { return NULL; }
void gtk_combo_box_prepend_text() { return; }
void gtk_combo_box_remove_text() { return; }
void gtk_container_propagate_expose() { return; }
void gtk_ctree_collapse() { return; }
void gtk_ctree_collapse_recursive() { return; }
void gtk_ctree_collapse_to_depth() { return; }
void gtk_ctree_construct() { return; }
void gtk_ctree_expand() { return; }
void gtk_ctree_expand_recursive() { return; }
void gtk_ctree_expand_to_depth() { return; }
GNode * gtk_ctree_export_to_gnode() { return NULL; }
gboolean gtk_ctree_find() { return FALSE; }
GList * gtk_ctree_find_all_by_row_data() { return NULL; }
GList * gtk_ctree_find_all_by_row_data_custom() { return NULL; }
GtkCTreeNode * gtk_ctree_find_by_row_data() { return NULL; }
GtkCTreeNode * gtk_ctree_find_by_row_data_custom() { return NULL; }
GtkCTreeNode * gtk_ctree_find_node_ptr() { return NULL; }
gint gtk_ctree_get_node_info() { return 0; }
GtkType gtk_ctree_get_type() { return 0; }
GtkCTreeNode * gtk_ctree_insert_gnode() { return NULL; }
GtkCTreeNode * gtk_ctree_insert_node() { return NULL; }
gboolean gtk_ctree_is_ancestor() { return FALSE; }
gboolean gtk_ctree_is_hot_spot() { return FALSE; }
gboolean gtk_ctree_is_viewable() { return FALSE; }
GtkCTreeNode * gtk_ctree_last() { return NULL; }
void gtk_ctree_move() { return; }
GtkWidget * gtk_ctree_new() { return NULL; }
GtkWidget * gtk_ctree_new_with_titles() { return NULL; }
GtkStyle * gtk_ctree_node_get_cell_style() { return NULL; }
GtkCellType gtk_ctree_node_get_cell_type() { return 0; }
gint gtk_ctree_node_get_pixmap() { return 0; }
gint gtk_ctree_node_get_pixtext() { return 0; }
gpointer gtk_ctree_node_get_row_data() { return 0; }
GtkStyle * gtk_ctree_node_get_row_style() { return NULL; }
gboolean gtk_ctree_node_get_selectable() { return FALSE; }
gint gtk_ctree_node_get_text() { return 0; }
GtkVisibility gtk_ctree_node_is_visible() { return 0; }
void gtk_ctree_node_moveto() { return; }
GtkCTreeNode * gtk_ctree_node_nth() { return NULL; }
void gtk_ctree_node_set_background() { return; }
void gtk_ctree_node_set_cell_style() { return; }
void gtk_ctree_node_set_foreground() { return; }
void gtk_ctree_node_set_pixmap() { return; }
void gtk_ctree_node_set_pixtext() { return; }
void gtk_ctree_node_set_row_data() { return; }
void gtk_ctree_node_set_row_data_full() { return; }
void gtk_ctree_node_set_row_style() { return; }
void gtk_ctree_node_set_selectable() { return; }
void gtk_ctree_node_set_shift() { return; }
void gtk_ctree_node_set_text() { return; }
void gtk_ctree_post_recursive() { return; }
void gtk_ctree_post_recursive_to_depth() { return; }
void gtk_ctree_pre_recursive() { return; }
void gtk_ctree_pre_recursive_to_depth() { return; }
void gtk_ctree_real_select_recursive() { return; }
void gtk_ctree_remove_node() { return; }
void gtk_ctree_select() { return; }
void gtk_ctree_select_recursive() { return; }
void gtk_ctree_set_drag_compare_func() { return; }
void gtk_ctree_set_expander_style() { return; }
void gtk_ctree_set_indent() { return; }
void gtk_ctree_set_line_style() { return; }
void gtk_ctree_set_node_info() { return; }
void gtk_ctree_set_show_stub() { return; }
void gtk_ctree_set_spacing() { return; }
void gtk_ctree_sort_node() { return; }
void gtk_ctree_sort_recursive() { return; }
void gtk_ctree_toggle_expansion() { return; }
void gtk_ctree_toggle_expansion_recursive() { return; }
void gtk_ctree_unselect() { return; }
void gtk_ctree_unselect_recursive() { return; }
GtkType gtk_curve_get_type() { return 0; }
void gtk_curve_get_vector() { return; }
GtkWidget* gtk_curve_new() { return NULL; }
void gtk_curve_reset() { return; }
void gtk_curve_set_curve_type() { return; }
void gtk_curve_set_gamma() { return; }
void gtk_curve_set_range() { return; }
void gtk_curve_set_vector() { return; }
GtkType gtk_data_get_type() { return 0; }
gboolean gtk_dialog_get_has_separator() { return FALSE; }
void gtk_dialog_set_has_separator() { return; }
void gtk_drag_dest_handle_event() { return; }
void gtk_drag_set_default_icon() { return; }
void gtk_drag_set_icon_pixmap() { return; }
void gtk_drag_source_handle_event() { return; }
void gtk_drag_source_set_icon() { return; }
void gtk_draw_arrow() { return; }
void gtk_draw_box() { return; }
void gtk_draw_box_gap() { return; }
void gtk_draw_check() { return; }
void gtk_draw_cross() { return; }
void gtk_draw_diamond() { return; }
void gtk_draw_expander() { return; }
void gtk_draw_extension() { return; }
void gtk_draw_flat_box() { return; }
void gtk_draw_focus() { return; }
void gtk_draw_handle() { return; }
void gtk_draw_hline() { return; }
void gtk_draw_layout() { return; }
void gtk_draw_option() { return; }
void gtk_draw_oval() { return; }
void gtk_draw_polygon() { return; }
void gtk_draw_ramp() { return; }
void gtk_draw_resize_grip() { return; }
void gtk_draw_shadow() { return; }
void gtk_draw_shadow_gap() { return; }
void gtk_draw_slider() { return; }
void gtk_draw_string() { return; }
void gtk_draw_tab() { return; }
void gtk_draw_vline() { return; }
void gtk_drawing_area_size() { return; }
void gtk_editable_changed() { return; }
void gtk_editable_claim_selection() { return; }
void gtk_entry_append_text() { return; }
GdkWindow * gtk_entry_get_icon_window() { return NULL; }
GdkWindow * gtk_entry_get_text_window() { return NULL; }
GtkWidget* gtk_entry_new_with_max_length() { return NULL; }
void gtk_entry_prepend_text() { return; }
void gtk_entry_select_region() { return; }
void gtk_entry_set_position() { return; }
void gtk_exit() { return; }
GtkWidget * gtk_file_chooser_button_new_with_backend() { return NULL; }
GtkWidget * gtk_file_chooser_dialog_new_with_backend() { return NULL; }
GtkWidget * gtk_file_chooser_widget_new_with_backend() { return NULL; }
void gtk_file_selection_complete() { return; }
gchar* gtk_file_selection_get_filename() { return NULL; }
GtkType gtk_file_selection_get_type() { return 0; }
void gtk_file_selection_hide_fileop_buttons() { return; }
GtkWidget* gtk_file_selection_new() { return NULL; }
void gtk_file_selection_set_filename() { return; }
void gtk_file_selection_show_fileop_buttons() { return; }
gboolean gtk_fixed_get_has_window() { return FALSE; }
void gtk_fixed_set_has_window() { return; }
GtkWidget * gtk_font_selection_dialog_get_apply_button() { return NULL; }
GtkWidget * gtk_font_selection_dialog_get_cancel_button() { return NULL; }
GdkFont* gtk_font_selection_dialog_get_font() { return NULL; }
gchar* gtk_font_selection_dialog_get_font_name() { return NULL; }
GtkWidget * gtk_font_selection_dialog_get_font_selection() { return NULL; }
GtkWidget * gtk_font_selection_dialog_get_ok_button() { return NULL; }
gchar* gtk_font_selection_dialog_get_preview_text() { return NULL; }
GType gtk_font_selection_dialog_get_type() { return 0; }
GtkWidget * gtk_font_selection_dialog_new() { return NULL; }
void gtk_font_selection_dialog_set_filter() { return; }
gboolean gtk_font_selection_dialog_set_font_name() { return FALSE; }
void gtk_font_selection_dialog_set_preview_text() { return; }
GtkWidget * gtk_font_selection_get_face_list() { return NULL; }
GtkWidget * gtk_font_selection_get_family_list() { return NULL; }
GdkFont* gtk_font_selection_get_font() { return NULL; }
gchar* gtk_font_selection_get_font_name() { return NULL; }
GtkWidget * gtk_font_selection_get_preview_entry() { return NULL; }
const gchar* gtk_font_selection_get_preview_text() { return NULL; }
gint gtk_font_selection_get_size() { return 0; }
GtkWidget * gtk_font_selection_get_size_entry() { return NULL; }
GtkWidget * gtk_font_selection_get_size_list() { return NULL; }
GType gtk_font_selection_get_type() { return 0; }
GtkWidget * gtk_font_selection_new() { return NULL; }
void gtk_font_selection_set_filter() { return; }
gboolean gtk_font_selection_set_font_name() { return FALSE; }
void gtk_font_selection_set_preview_text() { return; }
guint gtk_gamma_curve_get_type() { return 0; }
GtkWidget* gtk_gamma_curve_new() { return NULL; }
GdkGC* gtk_gc_get() { return NULL; }
void gtk_gc_release() { return; }
gboolean gtk_handle_box_get_child_detached() { return FALSE; }
GtkPositionType gtk_handle_box_get_handle_position() { return 0; }
GtkShadowType gtk_handle_box_get_shadow_type() { return 0; }
GtkPositionType gtk_handle_box_get_snap_edge() { return 0; }
GType gtk_handle_box_get_type() { return 0; }
GtkWidget* gtk_handle_box_new() { return NULL; }
void gtk_handle_box_set_handle_position() { return; }
void gtk_handle_box_set_shadow_type() { return; }
void gtk_handle_box_set_snap_edge() { return; }
GType gtk_hbox_get_type() { return 0; }
GtkButtonBoxStyle gtk_hbutton_box_get_layout_default() { return 0; }
gint gtk_hbutton_box_get_spacing_default() { return 0; }
GType gtk_hbutton_box_get_type() { return 0; }
void gtk_hbutton_box_set_layout_default() { return; }
void gtk_hbutton_box_set_spacing_default() { return; }
GType gtk_hpaned_get_type() { return 0; }
GtkWidget * gtk_hpaned_new() { return NULL; }
GType gtk_hruler_get_type() { return 0; }
GtkWidget* gtk_hruler_new() { return NULL; }
GType gtk_hscale_get_type() { return 0; }
GtkWidget* gtk_hscale_new() { return NULL; }
GtkWidget* gtk_hscale_new_with_range() { return NULL; }
GType gtk_hscrollbar_get_type() { return 0; }
GtkWidget* gtk_hscrollbar_new() { return NULL; }
GType gtk_hseparator_get_type() { return 0; }
void gtk_hsv_get_color() { return; }
void gtk_hsv_get_metrics() { return; }
GType gtk_hsv_get_type() { return 0; }
gboolean gtk_hsv_is_adjusting() { return FALSE; }
GtkWidget* gtk_hsv_new() { return NULL; }
void gtk_hsv_set_color() { return; }
void gtk_hsv_set_metrics() { return; }
GtkOrientation gtk_icon_view_get_orientation() { return 0; }
void gtk_icon_view_set_orientation() { return; }
GType gtk_identifier_get_type() { return 0; }
guint gtk_idle_add() { return 0; }
guint gtk_idle_add_full() { return 0; }
guint gtk_idle_add_priority() { return 0; }
void gtk_idle_remove() { return; }
void gtk_idle_remove_by_data() { return; }
gboolean gtk_image_menu_item_get_always_show_image() { return FALSE; }
GtkWidget* gtk_image_menu_item_get_image() { return NULL; }
GType gtk_image_menu_item_get_type() { return 0; }
gboolean gtk_image_menu_item_get_use_stock() { return FALSE; }
void gtk_image_menu_item_set_accel_group() { return; }
void gtk_image_menu_item_set_image() { return; }
void gtk_image_menu_item_set_use_stock() { return; }
void gtk_init_add() { return; }
guint gtk_input_add_full() { return 0; }
GtkType gtk_input_dialog_get_type() { return 0; }
GtkWidget* gtk_input_dialog_new() { return NULL; }
void gtk_input_remove() { return; }
void gtk_item_factories_path_delete() { return; }
void gtk_item_factory_add_foreign() { return; }
void gtk_item_factory_construct() { return; }
void gtk_item_factory_create_item() { return; }
void gtk_item_factory_create_items() { return; }
void gtk_item_factory_create_items_ac() { return; }
void gtk_item_factory_create_menu_entries() { return; }
void gtk_item_factory_delete_entries() { return; }
void gtk_item_factory_delete_entry() { return; }
void gtk_item_factory_delete_item() { return; }
void gtk_item_factory_dump_items() { return; }
void gtk_item_factory_dump_rc() { return; }
GtkItemFactory* gtk_item_factory_from_path() { return NULL; }
GtkItemFactory* gtk_item_factory_from_widget() { return NULL; }
GtkWidget* gtk_item_factory_get_item() { return NULL; }
GtkWidget* gtk_item_factory_get_item_by_action() { return NULL; }
GtkType gtk_item_factory_get_type() { return 0; }
GtkWidget* gtk_item_factory_get_widget() { return NULL; }
GtkWidget* gtk_item_factory_get_widget_by_action() { return NULL; }
GtkItemFactory* gtk_item_factory_new() { return NULL; }
void gtk_item_factory_parse_rc() { return; }
void gtk_item_factory_parse_rc_scanner() { return; }
void gtk_item_factory_parse_rc_string() { return; }
gchar* gtk_item_factory_path_from_widget() { return NULL; }
void gtk_item_factory_popup() { return; }
gpointer gtk_item_factory_popup_data() { return 0; }
gpointer gtk_item_factory_popup_data_from_widget() { return 0; }
void gtk_item_factory_popup_with_data() { return; }
void gtk_item_factory_print_func() { return; }
void gtk_item_factory_set_translate_func() { return; }
void gtk_label_get() { return; }
guint gtk_label_parse_uline() { return 0; }
void gtk_layout_freeze() { return; }
void gtk_layout_thaw() { return; }
GtkLinkButtonUriFunc gtk_link_button_set_uri_hook() { return 0; }
void gtk_menu_factory_add_entries() { return; }
void gtk_menu_factory_add_subfactory() { return; }
void gtk_menu_factory_destroy() { return; }
GtkMenuPath* gtk_menu_factory_find() { return NULL; }
GtkMenuFactory* gtk_menu_factory_new() { return NULL; }
void gtk_menu_factory_remove_entries() { return; }
void gtk_menu_factory_remove_paths() { return; }
void gtk_menu_factory_remove_subfactory() { return; }
void gtk_menu_tool_button_set_arrow_tooltip() { return; }
void gtk_misc_get_alignment() { return; }
void gtk_misc_get_padding() { return; }
GType gtk_misc_get_type() { return 0; }
void gtk_misc_set_alignment() { return; }
void gtk_misc_set_padding() { return; }
void gtk_object_arg_get() { return; }
gchar* gtk_object_arg_get_info() { return NULL; }
void gtk_object_arg_set() { return; }
void gtk_object_constructed() { return; }
void gtk_object_default_construct() { return; }
GType gtk_object_get_type() { return 0; }
void gtk_object_weakunref() { return; }
GdkPixmap * gtk_offscreen_window_get_pixmap() { return NULL; }
GtkWidget* gtk_option_menu_get_menu() { return NULL; }
GtkType gtk_option_menu_get_type() { return 0; }
GtkWidget* gtk_option_menu_new() { return NULL; }
void gtk_option_menu_remove_menu() { return; }
void gtk_option_menu_set_history() { return; }
void gtk_option_menu_set_menu() { return; }
void gtk_packer_add() { return; }
void gtk_packer_add_defaults() { return; }
GtkType gtk_packer_get_type() { return 0; }
GtkWidget* gtk_packer_new() { return NULL; }
void gtk_packer_reorder_child() { return; }
void gtk_packer_set_child_packing() { return; }
void gtk_packer_set_default_border_width() { return; }
void gtk_packer_set_default_ipad() { return; }
void gtk_packer_set_default_pad() { return; }
void gtk_packer_set_spacing() { return; }
void gtk_paint_arrow() { return; }
void gtk_paint_box() { return; }
void gtk_paint_box_gap() { return; }
void gtk_paint_check() { return; }
void gtk_paint_cross() { return; }
void gtk_paint_diamond() { return; }
void gtk_paint_expander() { return; }
void gtk_paint_extension() { return; }
void gtk_paint_flat_box() { return; }
void gtk_paint_focus() { return; }
void gtk_paint_handle() { return; }
void gtk_paint_hline() { return; }
void gtk_paint_layout() { return; }
void gtk_paint_option() { return; }
void gtk_paint_oval() { return; }
void gtk_paint_polygon() { return; }
void gtk_paint_ramp() { return; }
void gtk_paint_resize_grip() { return; }
void gtk_paint_shadow() { return; }
void gtk_paint_shadow_gap() { return; }
void gtk_paint_slider() { return; }
void gtk_paint_spinner() { return; }
void gtk_paint_string() { return; }
void gtk_paint_tab() { return; }
void gtk_paint_vline() { return; }
void gtk_paned_compute_position() { return; }
void gtk_paned_set_gutter_size() { return; }
void gtk_paned_set_handle_size() { return; }
gboolean gtk_pattern_match() { return FALSE; }
gboolean gtk_pattern_match_simple() { return FALSE; }
gboolean gtk_pattern_match_string() { return FALSE; }
void gtk_pattern_spec_free_segs() { return; }
void gtk_pattern_spec_init() { return; }
void gtk_pixmap_get() { return; }
GtkType gtk_pixmap_get_type() { return 0; }
GtkWidget* gtk_pixmap_new() { return NULL; }
void gtk_pixmap_set() { return; }
void gtk_pixmap_set_build_insensitive() { return; }
void gtk_plug_construct() { return; }
void gtk_plug_construct_for_display() { return; }
gboolean gtk_plug_get_embedded() { return FALSE; }
GdkNativeWindow gtk_plug_get_id() { return 0; }
GdkWindow * gtk_plug_get_socket_window() { return NULL; }
GType gtk_plug_get_type() { return 0; }
GtkWidget* gtk_plug_new() { return NULL; }
GtkWidget* gtk_plug_new_for_display() { return NULL; }
void gtk_preview_draw_row() { return; }
GdkColormap* gtk_preview_get_cmap() { return NULL; }
GtkPreviewInfo* gtk_preview_get_info() { return NULL; }
GtkType gtk_preview_get_type() { return 0; }
GdkVisual* gtk_preview_get_visual() { return NULL; }
GtkWidget* gtk_preview_new() { return NULL; }
void gtk_preview_put() { return; }
void gtk_preview_reset() { return; }
void gtk_preview_set_color_cube() { return; }
void gtk_preview_set_dither() { return; }
void gtk_preview_set_expand() { return; }
void gtk_preview_set_gamma() { return; }
void gtk_preview_set_install_cmap() { return; }
void gtk_preview_set_reserved() { return; }
void gtk_preview_size() { return; }
void gtk_preview_uninit() { return; }
GtkProgressBarOrientation gtk_progress_bar_get_orientation() { return 0; }
guint gtk_quit_add() { return 0; }
void gtk_quit_add_destroy() { return; }
guint gtk_quit_add_full() { return 0; }
void gtk_quit_remove() { return; }
void gtk_quit_remove_by_data() { return; }
GSList* gtk_radio_button_group() { return NULL; }
GSList* gtk_radio_menu_item_group() { return NULL; }
void gtk_range_clear_background() { return; }
void gtk_range_default_hmotion() { return; }
void gtk_range_default_hslider_update() { return; }
gint gtk_range_default_htrough_click() { return 0; }
void gtk_range_default_vmotion() { return; }
void gtk_range_default_vslider_update() { return; }
gint gtk_range_default_vtrough_click() { return 0; }
void gtk_range_draw_background() { return; }
void gtk_range_draw_slider() { return; }
void gtk_range_draw_step_back() { return; }
void gtk_range_draw_step_forw() { return; }
void gtk_range_draw_trough() { return; }
GtkUpdateType gtk_range_get_update_policy() { return 0; }
void gtk_range_set_update_policy() { return; }
void gtk_range_slider_update() { return; }
gint gtk_range_trough_click() { return 0; }
gboolean gtk_recent_action_get_show_numbers() { return FALSE; }
GType gtk_recent_action_get_type() { return 0; }
GtkAction * gtk_recent_action_new() { return NULL; }
GtkAction * gtk_recent_action_new_for_manager() { return NULL; }
void gtk_recent_action_set_show_numbers() { return; }
gboolean gtk_recent_chooser_get_show_numbers() { return FALSE; }
void gtk_recent_chooser_set_show_numbers() { return; }
GtkRecentManager * gtk_recent_manager_get_for_screen() { return NULL; }
gint gtk_recent_manager_get_limit() { return 0; }
void gtk_recent_manager_set_limit() { return; }
void gtk_recent_manager_set_screen() { return; }
void gtk_ruler_draw_pos() { return; }
void gtk_ruler_draw_ticks() { return; }
GtkMetricType gtk_ruler_get_metric() { return 0; }
void gtk_ruler_get_range() { return; }
GType gtk_ruler_get_type() { return 0; }
void gtk_ruler_set_metric() { return; }
void gtk_ruler_set_range() { return; }
void gtk_scale_draw_value() { return; }
gint gtk_scale_get_value_width() { return 0; }
gboolean gtk_selection_clear() { return FALSE; }
gint gtk_selection_incr_event() { return 0; }
gint gtk_selection_notify() { return 0; }
gint gtk_selection_property_notify() { return 0; }
gint gtk_selection_request() { return 0; }
gchar * gtk_set_locale() { return NULL; }
void gtk_socket_add_id() { return; }
GdkNativeWindow gtk_socket_get_id() { return 0; }
GdkWindow* gtk_socket_get_plug_window() { return NULL; }
GType gtk_socket_get_type() { return 0; }
GtkWidget* gtk_socket_new() { return NULL; }
void gtk_socket_steal() { return; }
gfloat gtk_spin_button_get_value_as_float() { return 0.0; }
void gtk_spin_button_set_shadow_type() { return; }
guint gtk_table_get_col_spacing() { return 0; }
guint gtk_table_get_default_col_spacing() { return 0; }
guint gtk_table_get_default_row_spacing() { return 0; }
gboolean gtk_table_get_homogeneous() { return FALSE; }
guint gtk_table_get_row_spacing() { return 0; }
void gtk_table_get_size() { return; }
GType gtk_tearoff_menu_item_get_type() { return 0; }
GtkWidget* gtk_tearoff_menu_item_new() { return NULL; }
void gtk_text_layout_draw() { return; }
GtkThemeEngine * gtk_theme_engine_get() { return NULL; }
void gtk_theme_engine_ref() { return; }
void gtk_theme_engine_unref() { return; }
guint gtk_timeout_add() { return 0; }
guint gtk_timeout_add_full() { return 0; }
void gtk_timeout_remove() { return; }
GtkType gtk_tips_query_get_type() { return 0; }
GtkWidget* gtk_tips_query_new() { return NULL; }
void gtk_tips_query_set_caller() { return; }
void gtk_tips_query_set_labels() { return; }
void gtk_tips_query_start_query() { return; }
void gtk_tips_query_stop_query() { return; }
void gtk_tool_item_set_tooltip() { return; }
GtkOrientation gtk_toolbar_get_orientation() { return 0; }
gboolean gtk_toolbar_get_tooltips() { return FALSE; }
GtkWidget* gtk_toolbar_insert_stock() { return NULL; }
void gtk_toolbar_remove_space() { return; }
void gtk_trace_referencing() { return; }
GList * gtk_tree_view_column_get_cell_renderers() { return NULL; }
void gtk_tree_view_tree_to_widget_coords() { return; }
void gtk_tree_view_widget_to_tree_coords() { return; }
GType gtk_vbox_get_type() { return 0; }
GtkButtonBoxStyle gtk_vbutton_box_get_layout_default() { return 0; }
gint gtk_vbutton_box_get_spacing_default() { return 0; }
GType gtk_vbutton_box_get_type() { return 0; }
void gtk_vbutton_box_set_layout_default() { return; }
void gtk_vbutton_box_set_spacing_default() { return; }
GType gtk_vpaned_get_type() { return 0; }
GtkWidget * gtk_vpaned_new() { return NULL; }
GType gtk_vruler_get_type() { return 0; }
GtkWidget* gtk_vruler_new() { return NULL; }
GType gtk_vscale_get_type() { return 0; }
GtkWidget* gtk_vscale_new() { return NULL; }
GtkWidget* gtk_vscale_new_with_range() { return NULL; }
GType gtk_vscrollbar_get_type() { return 0; }
GtkWidget* gtk_vscrollbar_new() { return NULL; }
GType gtk_vseparator_get_type() { return 0; }
