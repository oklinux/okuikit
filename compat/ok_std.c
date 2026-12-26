/* Auto-generated okuikit standard API wrappers. Do not edit by hand. */
#include "gtk_internal.h"
#include "../include/okuikit_std.h"

void ok_init(int * argc, char *** argv) {
    gtk_init((int *)(argc), (char ***)(argv));
}

int ok_init_check(int * argc, char *** argv) {
    return (int)gtk_init_check((int *)(argc), (char ***)(argv));
}

void ok_main(void) {
    gtk_main();
}

void ok_main_quit(void) {
    gtk_main_quit();
}

int ok_main_iteration(void) {
    return (int)gtk_main_iteration();
}

int ok_main_iteration_do(int blocking) {
    return (int)gtk_main_iteration_do((gboolean)(blocking));
}

int ok_events_pending(void) {
    return (int)gtk_events_pending();
}

OkApplication * ok_application_new(const char * application_id, OkGApplicationFlags flags) {
    return (OkApplication *)gtk_application_new((const gchar *)(application_id), (GApplicationFlags)(flags));
}

OkWidget * ok_window_new(OkWindowType type) {
    return (OkWidget *)gtk_window_new((GtkWindowType)(type));
}

OkWidget * ok_application_window_new(OkApplication * application) {
    return (OkWidget *)gtk_application_window_new((GtkApplication *)(application));
}

void ok_window_set_title(OkWidget * window, const char * title) {
    gtk_window_set_title((GtkWindow *)(window), (const gchar *)(title));
}

const char * ok_window_get_title(OkWidget * window) {
    return (const char *)gtk_window_get_title((GtkWindow *)(window));
}

void ok_window_set_default_size(OkWidget * window, int width, int height) {
    gtk_window_set_default_size((GtkWindow *)(window), (gint)(width), (gint)(height));
}

void ok_window_set_titlebar(OkWidget * window, OkWidget * titlebar) {
    gtk_window_set_titlebar((GtkWindow *)(window), (GtkWidget *)(titlebar));
}

OkWidget * ok_window_get_titlebar(OkWidget * window) {
    return (OkWidget *)gtk_window_get_titlebar((GtkWindow *)(window));
}

void ok_window_set_position(OkWidget * window, OkWindowPosition position) {
    gtk_window_set_position((GtkWindow *)(window), (GtkWindowPosition)(position));
}

void ok_window_set_resizable(OkWidget * window, int resizable) {
    gtk_window_set_resizable((GtkWindow *)(window), (gboolean)(resizable));
}

int ok_window_get_resizable(OkWidget * window) {
    return (int)gtk_window_get_resizable((GtkWindow *)(window));
}

void ok_window_set_decorated(OkWidget * window, int setting) {
    gtk_window_set_decorated((GtkWindow *)(window), (gboolean)(setting));
}

void ok_window_set_border_width(OkWidget * window, unsigned int border_width) {
    gtk_window_set_border_width((GtkWindow *)(window), (guint)(border_width));
}

void ok_window_set_application(OkWidget * window, OkApplication * application) {
    gtk_window_set_application((GtkWindow *)(window), (GtkApplication *)(application));
}

void ok_window_close(OkWidget * window) {
    gtk_window_close((GtkWindow *)(window));
}

void ok_window_resize(OkWidget * window, int width, int height) {
    gtk_window_resize((GtkWindow *)(window), (gint)(width), (gint)(height));
}

int ok_window_set_focus(OkWidget * window, OkWidget * focus) {
    return (int)gtk_window_set_focus((GtkWindow *)(window), (GtkWidget *)(focus));
}

OkWidget * ok_window_get_focus(OkWidget * window) {
    return (OkWidget *)gtk_window_get_focus((GtkWindow *)(window));
}

void ok_window_set_default(OkWidget * window, OkWidget * default_widget) {
    gtk_window_set_default((GtkWindow *)(window), (GtkWidget *)(default_widget));
}

void ok_window_add_accel_group(OkWidget * window, OkAccelGroup * accel_group) {
    gtk_window_add_accel_group((GtkWindow *)(window), (GtkAccelGroup *)(accel_group));
}

void ok_window_set_keep_above(OkWidget * window, int setting) {
    gtk_window_set_keep_above((GtkWindow *)(window), (gboolean)(setting));
}

void ok_window_maximize(OkWidget * window) {
    gtk_window_maximize((GtkWindow *)(window));
}

void ok_window_set_modal(OkWidget * window, int modal) {
    gtk_window_set_modal((GtkWindow *)(window), (gboolean)(modal));
}

void ok_window_set_icon_name(OkWidget * window, const char * name) {
    gtk_window_set_icon_name((GtkWindow *)(window), (const gchar *)(name));
}

void ok_widget_show(OkWidget * widget) {
    gtk_widget_show((GtkWidget *)(widget));
}

void ok_widget_show_all(OkWidget * widget) {
    gtk_widget_show_all((GtkWidget *)(widget));
}

void ok_widget_hide(OkWidget * widget) {
    gtk_widget_hide((GtkWidget *)(widget));
}

void ok_widget_set_visible(OkWidget * widget, int visible) {
    gtk_widget_set_visible((GtkWidget *)(widget), (gboolean)(visible));
}

int ok_widget_get_visible(OkWidget * widget) {
    return (int)gtk_widget_get_visible((GtkWidget *)(widget));
}

void ok_widget_set_sensitive(OkWidget * widget, int sensitive) {
    gtk_widget_set_sensitive((GtkWidget *)(widget), (gboolean)(sensitive));
}

int ok_widget_get_sensitive(OkWidget * widget) {
    return (int)gtk_widget_get_sensitive((GtkWidget *)(widget));
}

void ok_widget_set_can_focus(OkWidget * widget, int can_focus) {
    gtk_widget_set_can_focus((GtkWidget *)(widget), (gboolean)(can_focus));
}

int ok_widget_get_can_focus(OkWidget * widget) {
    return (int)gtk_widget_get_can_focus((GtkWidget *)(widget));
}

int ok_widget_grab_focus(OkWidget * widget) {
    return (int)gtk_widget_grab_focus((GtkWidget *)(widget));
}

void ok_widget_grab_default(OkWidget * widget) {
    gtk_widget_grab_default((GtkWidget *)(widget));
}

void ok_widget_destroy(OkWidget * widget) {
    gtk_widget_destroy((GtkWidget *)(widget));
}

void ok_widget_set_size_request(OkWidget * widget, int width, int height) {
    gtk_widget_set_size_request((GtkWidget *)(widget), (gint)(width), (gint)(height));
}

void ok_widget_get_size_request(OkWidget * widget, int * width, int * height) {
    gtk_widget_get_size_request((GtkWidget *)(widget), (gint *)(width), (gint *)(height));
}

void ok_widget_set_hexpand(OkWidget * widget, int expand) {
    gtk_widget_set_hexpand((GtkWidget *)(widget), (gboolean)(expand));
}

void ok_widget_set_vexpand(OkWidget * widget, int expand) {
    gtk_widget_set_vexpand((GtkWidget *)(widget), (gboolean)(expand));
}

void ok_widget_set_halign(OkWidget * widget, OkGtkAlign align) {
    gtk_widget_set_halign((GtkWidget *)(widget), (GtkAlign)(align));
}

void ok_widget_set_valign(OkWidget * widget, OkGtkAlign align) {
    gtk_widget_set_valign((GtkWidget *)(widget), (GtkAlign)(align));
}

void ok_widget_set_margin_start(OkWidget * widget, int margin) {
    gtk_widget_set_margin_start((GtkWidget *)(widget), (gint)(margin));
}

void ok_widget_set_margin_end(OkWidget * widget, int margin) {
    gtk_widget_set_margin_end((GtkWidget *)(widget), (gint)(margin));
}

void ok_widget_set_margin_top(OkWidget * widget, int margin) {
    gtk_widget_set_margin_top((GtkWidget *)(widget), (gint)(margin));
}

void ok_widget_set_margin_bottom(OkWidget * widget, int margin) {
    gtk_widget_set_margin_bottom((GtkWidget *)(widget), (gint)(margin));
}

void ok_widget_set_margin_left(OkWidget * widget, int margin) {
    gtk_widget_set_margin_left((GtkWidget *)(widget), (gint)(margin));
}

void ok_widget_set_margin_right(OkWidget * widget, int margin) {
    gtk_widget_set_margin_right((GtkWidget *)(widget), (gint)(margin));
}

void ok_widget_set_name(OkWidget * widget, const char * name) {
    gtk_widget_set_name((GtkWidget *)(widget), (const gchar *)(name));
}

OkWidget * ok_widget_get_toplevel(OkWidget * widget) {
    return (OkWidget *)gtk_widget_get_toplevel((GtkWidget *)(widget));
}

OkWidget * ok_widget_get_parent(OkWidget * widget) {
    return (OkWidget *)gtk_widget_get_parent((GtkWidget *)(widget));
}

void ok_widget_queue_draw(OkWidget * widget) {
    gtk_widget_queue_draw((GtkWidget *)(widget));
}

void ok_widget_queue_resize(OkWidget * widget) {
    gtk_widget_queue_resize((GtkWidget *)(widget));
}

void ok_widget_set_can_default(OkWidget * widget, int can_default) {
    gtk_widget_set_can_default((GtkWidget *)(widget), (gboolean)(can_default));
}

void ok_widget_show_now(OkWidget * widget) {
    gtk_widget_show_now((GtkWidget *)(widget));
}

void ok_widget_set_focus_on_click(OkWidget * widget, int focus_on_click) {
    gtk_widget_set_focus_on_click((GtkWidget *)(widget), (gboolean)(focus_on_click));
}

void ok_widget_set_tooltip_text(OkWidget * widget, const char * text) {
    gtk_widget_set_tooltip_text((GtkWidget *)(widget), (const gchar *)(text));
}

OkWidget * ok_widget_get_ancestor(OkWidget * widget, OkGType widget_type) {
    return (OkWidget *)gtk_widget_get_ancestor((GtkWidget *)(widget), (GType)(widget_type));
}

int ok_widget_is_visible(OkWidget * widget) {
    return (int)gtk_widget_is_visible((GtkWidget *)(widget));
}

void ok_widget_add_events(OkWidget * widget, int events) {
    gtk_widget_add_events((GtkWidget *)(widget), (gint)(events));
}

void ok_widget_set_events(OkWidget * widget, int events) {
    gtk_widget_set_events((GtkWidget *)(widget), (gint)(events));
}

void ok_widget_realize(OkWidget * widget) {
    gtk_widget_realize((GtkWidget *)(widget));
}

void ok_widget_set_opacity(OkWidget * widget, double opacity) {
    gtk_widget_set_opacity((GtkWidget *)(widget), (gdouble)(opacity));
}

void ok_widget_get_allocation(OkWidget * widget, void * allocation) {
    gtk_widget_get_allocation((GtkWidget *)(widget), (void *)(allocation));
}

void ok_widget_set_app_paintable(OkWidget * widget, int app_paintable) {
    gtk_widget_set_app_paintable((GtkWidget *)(widget), (gboolean)(app_paintable));
}

OkStyleContext * ok_widget_get_style_context(OkWidget * widget) {
    return (OkStyleContext *)gtk_widget_get_style_context((GtkWidget *)(widget));
}

void ok_style_context_add_class(OkStyleContext * context, const char * class_name) {
    gtk_style_context_add_class((GtkStyleContext *)(context), (const gchar *)(class_name));
}

void ok_style_context_remove_class(OkStyleContext * context, const char * class_name) {
    gtk_style_context_remove_class((GtkStyleContext *)(context), (const gchar *)(class_name));
}

void ok_style_context_set_state(OkStyleContext * context, unsigned int flags) {
    gtk_style_context_set_state((GtkStyleContext *)(context), (guint)(flags));
}

void ok_container_add(OkContainer * container, OkWidget * widget) {
    gtk_container_add((GtkContainer *)(container), (GtkWidget *)(widget));
}

void ok_container_remove(OkContainer * container, OkWidget * widget) {
    gtk_container_remove((GtkContainer *)(container), (GtkWidget *)(widget));
}

void ok_container_set_border_width(OkContainer * container, unsigned int border_width) {
    gtk_container_set_border_width((GtkContainer *)(container), (guint)(border_width));
}

unsigned int ok_container_get_border_width(OkContainer * container) {
    return (unsigned int)gtk_container_get_border_width((GtkContainer *)(container));
}

OkGList * ok_container_get_children(OkContainer * container) {
    return (OkGList *)gtk_container_get_children((GtkContainer *)(container));
}

void ok_container_foreach(OkContainer * container, OkGCallback callback, void * callback_data) {
    gtk_container_foreach((GtkContainer *)(container), (GCallback)(callback), (gpointer)(callback_data));
}

void ok_container_check_resize(OkContainer * container) {
    gtk_container_check_resize((GtkContainer *)(container));
}

OkWidget * ok_bin_get_child(OkBin * bin) {
    return (OkWidget *)gtk_bin_get_child((GtkBin *)(bin));
}

OkWidget * ok_box_new(OkOrientation orientation, int spacing) {
    return (OkWidget *)gtk_box_new((GtkOrientation)(orientation), (gint)(spacing));
}

void ok_box_pack_start(OkBox * box, OkWidget * child, int expand, int fill, unsigned int padding) {
    gtk_box_pack_start((GtkBox *)(box), (GtkWidget *)(child), (gboolean)(expand), (gboolean)(fill), (guint)(padding));
}

void ok_box_pack_end(OkBox * box, OkWidget * child, int expand, int fill, unsigned int padding) {
    gtk_box_pack_end((GtkBox *)(box), (GtkWidget *)(child), (gboolean)(expand), (gboolean)(fill), (guint)(padding));
}

void ok_box_set_spacing(OkBox * box, int spacing) {
    gtk_box_set_spacing((GtkBox *)(box), (gint)(spacing));
}

int ok_box_get_spacing(OkBox * box) {
    return (int)gtk_box_get_spacing((GtkBox *)(box));
}

void ok_box_set_homogeneous(OkBox * box, int homogeneous) {
    gtk_box_set_homogeneous((GtkBox *)(box), (gboolean)(homogeneous));
}

int ok_box_get_homogeneous(OkBox * box) {
    return (int)gtk_box_get_homogeneous((GtkBox *)(box));
}

OkWidget * ok_grid_new(void) {
    return (OkWidget *)gtk_grid_new();
}

void ok_grid_attach(OkGrid * grid, OkWidget * child, int left, int top, int width, int height) {
    gtk_grid_attach((GtkGrid *)(grid), (GtkWidget *)(child), (gint)(left), (gint)(top), (gint)(width), (gint)(height));
}

void ok_grid_attach_next_to(OkGrid * grid, OkWidget * child, OkWidget * sibling, OkPositionType side, int width, int height) {
    gtk_grid_attach_next_to((GtkGrid *)(grid), (GtkWidget *)(child), (GtkWidget *)(sibling), (GtkPositionType)(side), (gint)(width), (gint)(height));
}

void ok_grid_set_row_spacing(OkGrid * grid, unsigned int spacing) {
    gtk_grid_set_row_spacing((GtkGrid *)(grid), (guint)(spacing));
}

void ok_grid_set_column_spacing(OkGrid * grid, unsigned int spacing) {
    gtk_grid_set_column_spacing((GtkGrid *)(grid), (guint)(spacing));
}

void ok_grid_set_row_homogeneous(OkGrid * grid, int homogeneous) {
    gtk_grid_set_row_homogeneous((GtkGrid *)(grid), (gboolean)(homogeneous));
}

void ok_grid_set_column_homogeneous(OkGrid * grid, int homogeneous) {
    gtk_grid_set_column_homogeneous((GtkGrid *)(grid), (gboolean)(homogeneous));
}

OkWidget * ok_fixed_new(void) {
    return (OkWidget *)gtk_fixed_new();
}

void ok_fixed_put(OkFixed * fixed, OkWidget * widget, int x, int y) {
    gtk_fixed_put((GtkFixed *)(fixed), (GtkWidget *)(widget), (gint)(x), (gint)(y));
}

void ok_fixed_move(OkFixed * fixed, OkWidget * widget, int x, int y) {
    gtk_fixed_move((GtkFixed *)(fixed), (GtkWidget *)(widget), (gint)(x), (gint)(y));
}

OkWidget * ok_overlay_new(void) {
    return (OkWidget *)gtk_overlay_new();
}

void ok_overlay_add_overlay(OkOverlay * overlay, OkWidget * widget) {
    gtk_overlay_add_overlay((GtkOverlay *)(overlay), (GtkWidget *)(widget));
}

void ok_overlay_set_overlay_pass_through(OkOverlay * overlay, OkWidget * widget, int pass_through) {
    gtk_overlay_set_overlay_pass_through((GtkOverlay *)(overlay), (GtkWidget *)(widget), (gboolean)(pass_through));
}

OkWidget * ok_scrolled_window_new(OkAdjustment * hadjustment, OkAdjustment * vadjustment) {
    return (OkWidget *)gtk_scrolled_window_new((GtkAdjustment *)(hadjustment), (GtkAdjustment *)(vadjustment));
}

void ok_scrolled_window_set_policy(OkScrolledWindow * scrolled_window, OkPolicyType hscrollbar_policy, OkPolicyType vscrollbar_policy) {
    gtk_scrolled_window_set_policy((GtkScrolledWindow *)(scrolled_window), (GtkPolicyType)(hscrollbar_policy), (GtkPolicyType)(vscrollbar_policy));
}

void ok_scrolled_window_set_shadow_type(OkScrolledWindow * scrolled_window, OkShadowType type) {
    gtk_scrolled_window_set_shadow_type((GtkScrolledWindow *)(scrolled_window), (GtkShadowType)(type));
}

void ok_scrolled_window_set_min_content_height(OkScrolledWindow * scrolled_window, int height) {
    gtk_scrolled_window_set_min_content_height((GtkScrolledWindow *)(scrolled_window), (gint)(height));
}

void ok_scrolled_window_set_min_content_width(OkScrolledWindow * scrolled_window, int width) {
    gtk_scrolled_window_set_min_content_width((GtkScrolledWindow *)(scrolled_window), (gint)(width));
}

OkWidget * ok_frame_new(const char * label) {
    return (OkWidget *)gtk_frame_new((const gchar *)(label));
}

void ok_frame_set_label(OkFrame * frame, const char * label) {
    gtk_frame_set_label((GtkFrame *)(frame), (const gchar *)(label));
}

const char * ok_frame_get_label(OkFrame * frame) {
    return (const char *)gtk_frame_get_label((GtkFrame *)(frame));
}

void ok_frame_set_shadow_type(OkFrame * frame, OkShadowType type) {
    gtk_frame_set_shadow_type((GtkFrame *)(frame), (GtkShadowType)(type));
}

void ok_frame_set_label_align(OkFrame * frame, float xalign, float yalign) {
    gtk_frame_set_label_align((GtkFrame *)(frame), (gfloat)(xalign), (gfloat)(yalign));
}

OkWidget * ok_label_new(const char * str) {
    return (OkWidget *)gtk_label_new((const gchar *)(str));
}

void ok_label_set_text(OkLabel * label, const char * str) {
    gtk_label_set_text((GtkLabel *)(label), (const gchar *)(str));
}

const char * ok_label_get_text(OkLabel * label) {
    return (const char *)gtk_label_get_text((GtkLabel *)(label));
}

void ok_label_set_markup(OkLabel * label, const char * str) {
    gtk_label_set_markup((GtkLabel *)(label), (const gchar *)(str));
}

void ok_label_set_mnemonic_widget(OkLabel * label, OkWidget * widget) {
    gtk_label_set_mnemonic_widget((GtkLabel *)(label), (GtkWidget *)(widget));
}

void ok_label_set_xalign(OkLabel * label, float xalign) {
    gtk_label_set_xalign((GtkLabel *)(label), (gfloat)(xalign));
}

void ok_label_set_yalign(OkLabel * label, float yalign) {
    gtk_label_set_yalign((GtkLabel *)(label), (gfloat)(yalign));
}

void ok_label_set_justify(OkLabel * label, OkJustification jtype) {
    gtk_label_set_justify((GtkLabel *)(label), (GtkJustification)(jtype));
}

void ok_label_set_line_wrap(OkLabel * label, int wrap) {
    gtk_label_set_line_wrap((GtkLabel *)(label), (gboolean)(wrap));
}

void ok_label_set_selectable(OkLabel * label, int setting) {
    gtk_label_set_selectable((GtkLabel *)(label), (gboolean)(setting));
}

void ok_label_set_ellipsize(OkLabel * label, int mode) {
    gtk_label_set_ellipsize((GtkLabel *)(label), (gint)(mode));
}

void ok_label_set_max_width_chars(OkLabel * label, int n_chars) {
    gtk_label_set_max_width_chars((GtkLabel *)(label), (gint)(n_chars));
}

void ok_label_set_width_chars(OkLabel * label, int n_chars) {
    gtk_label_set_width_chars((GtkLabel *)(label), (gint)(n_chars));
}

OkWidget * ok_button_new(void) {
    return (OkWidget *)gtk_button_new();
}

OkWidget * ok_button_new_with_label(const char * label) {
    return (OkWidget *)gtk_button_new_with_label((const gchar *)(label));
}

OkWidget * ok_button_new_with_mnemonic(const char * label) {
    return (OkWidget *)gtk_button_new_with_mnemonic((const gchar *)(label));
}

OkWidget * ok_button_new_from_icon_name(const char * icon_name, OkIconSize size) {
    return (OkWidget *)gtk_button_new_from_icon_name((const gchar *)(icon_name), (GtkIconSize)(size));
}

void ok_button_set_label(OkButton * button, const char * label) {
    gtk_button_set_label((GtkButton *)(button), (const gchar *)(label));
}

const char * ok_button_get_label(OkButton * button) {
    return (const char *)gtk_button_get_label((GtkButton *)(button));
}

void ok_button_clicked(OkButton * button) {
    gtk_button_clicked((GtkButton *)(button));
}

void ok_button_set_relief(OkButton * button, OkReliefStyle relief) {
    gtk_button_set_relief((GtkButton *)(button), (GtkReliefStyle)(relief));
}

void ok_button_set_use_underline(OkButton * button, int use_underline) {
    gtk_button_set_use_underline((GtkButton *)(button), (gboolean)(use_underline));
}

void ok_button_set_image(OkButton * button, OkWidget * image) {
    gtk_button_set_image((GtkButton *)(button), (GtkWidget *)(image));
}

void ok_button_set_always_show_image(OkButton * button, int always_show) {
    gtk_button_set_always_show_image((GtkButton *)(button), (gboolean)(always_show));
}

void ok_button_set_focus_on_click(OkButton * button, int focus_on_click) {
    gtk_button_set_focus_on_click((GtkButton *)(button), (gboolean)(focus_on_click));
}

OkWidget * ok_toggle_button_new(void) {
    return (OkWidget *)gtk_toggle_button_new();
}

OkWidget * ok_toggle_button_new_with_label(const char * label) {
    return (OkWidget *)gtk_toggle_button_new_with_label((const gchar *)(label));
}

OkWidget * ok_toggle_button_new_with_mnemonic(const char * label) {
    return (OkWidget *)gtk_toggle_button_new_with_mnemonic((const gchar *)(label));
}

void ok_toggle_button_set_active(OkToggleButton * toggle_button, int is_active) {
    gtk_toggle_button_set_active((GtkToggleButton *)(toggle_button), (gboolean)(is_active));
}

int ok_toggle_button_get_active(OkToggleButton * toggle_button) {
    return (int)gtk_toggle_button_get_active((GtkToggleButton *)(toggle_button));
}

void ok_toggle_button_toggled(OkToggleButton * toggle_button) {
    gtk_toggle_button_toggled((GtkToggleButton *)(toggle_button));
}

void ok_toggle_button_set_mode(OkToggleButton * toggle_button, int draw_indicator) {
    gtk_toggle_button_set_mode((GtkToggleButton *)(toggle_button), (gboolean)(draw_indicator));
}

OkWidget * ok_check_button_new(void) {
    return (OkWidget *)gtk_check_button_new();
}

OkWidget * ok_check_button_new_with_label(const char * label) {
    return (OkWidget *)gtk_check_button_new_with_label((const gchar *)(label));
}

OkWidget * ok_check_button_new_with_mnemonic(const char * label) {
    return (OkWidget *)gtk_check_button_new_with_mnemonic((const gchar *)(label));
}

OkWidget * ok_radio_button_new(OkGSList * group) {
    return (OkWidget *)gtk_radio_button_new((GSList *)(group));
}

OkWidget * ok_radio_button_new_with_label(OkGSList * group, const char * label) {
    return (OkWidget *)gtk_radio_button_new_with_label((GSList *)(group), (const gchar *)(label));
}

OkWidget * ok_radio_button_new_with_mnemonic(OkGSList * group, const char * label) {
    return (OkWidget *)gtk_radio_button_new_with_mnemonic((GSList *)(group), (const gchar *)(label));
}

OkWidget * ok_radio_button_new_from_widget(OkRadioButton * radio_group_member) {
    return (OkWidget *)gtk_radio_button_new_from_widget((GtkRadioButton *)(radio_group_member));
}

OkWidget * ok_radio_button_new_with_label_from_widget(OkRadioButton * radio_group_member, const char * label) {
    return (OkWidget *)gtk_radio_button_new_with_label_from_widget((GtkRadioButton *)(radio_group_member), (const gchar *)(label));
}

void ok_radio_button_set_group(OkRadioButton * radio_button, OkGSList * group) {
    gtk_radio_button_set_group((GtkRadioButton *)(radio_button), (GSList *)(group));
}

OkGSList * ok_radio_button_get_group(OkRadioButton * radio_button) {
    return (OkGSList *)gtk_radio_button_get_group((GtkRadioButton *)(radio_button));
}

OkWidget * ok_entry_new(void) {
    return (OkWidget *)gtk_entry_new();
}

void ok_entry_set_text(OkEntry * entry, const char * text) {
    gtk_entry_set_text((GtkEntry *)(entry), (const gchar *)(text));
}

const char * ok_entry_get_text(OkEntry * entry) {
    return (const char *)gtk_entry_get_text((GtkEntry *)(entry));
}

void ok_entry_set_placeholder_text(OkEntry * entry, const char * text) {
    gtk_entry_set_placeholder_text((GtkEntry *)(entry), (const gchar *)(text));
}

void ok_entry_set_width_chars(OkEntry * entry, int n_chars) {
    gtk_entry_set_width_chars((GtkEntry *)(entry), (gint)(n_chars));
}

void ok_entry_set_max_width_chars(OkEntry * entry, int n_chars) {
    gtk_entry_set_max_width_chars((GtkEntry *)(entry), (gint)(n_chars));
}

void ok_entry_set_max_length(OkEntry * entry, int max) {
    gtk_entry_set_max_length((GtkEntry *)(entry), (gint)(max));
}

int ok_entry_get_max_length(OkEntry * entry) {
    return (int)gtk_entry_get_max_length((GtkEntry *)(entry));
}

void ok_entry_set_visibility(OkEntry * entry, int visible) {
    gtk_entry_set_visibility((GtkEntry *)(entry), (gboolean)(visible));
}

void ok_entry_set_invisible_char(OkEntry * entry, uint32_t ch) {
    gtk_entry_set_invisible_char((GtkEntry *)(entry), (gunichar)(ch));
}

void ok_entry_set_activates_default(OkEntry * entry, int setting) {
    gtk_entry_set_activates_default((GtkEntry *)(entry), (gboolean)(setting));
}

void ok_entry_set_alignment(OkEntry * entry, float xalign) {
    gtk_entry_set_alignment((GtkEntry *)(entry), (gfloat)(xalign));
}

void ok_entry_set_editable(OkEntry * entry, int editable) {
    gtk_entry_set_editable((GtkEntry *)(entry), (gboolean)(editable));
}

void ok_editable_set_editable(OkEditable * editable, int is_editable) {
    gtk_editable_set_editable((GtkEditable *)(editable), (gboolean)(is_editable));
}

OkWidget * ok_switch_new(void) {
    return (OkWidget *)gtk_switch_new();
}

void ok_switch_set_active(OkSwitch * sw, int is_active) {
    gtk_switch_set_active((GtkSwitch *)(sw), (gboolean)(is_active));
}

int ok_switch_get_active(OkSwitch * sw) {
    return (int)gtk_switch_get_active((GtkSwitch *)(sw));
}

void ok_switch_set_state(OkSwitch * sw, int state) {
    gtk_switch_set_state((GtkSwitch *)(sw), (gboolean)(state));
}

int ok_switch_get_state(OkSwitch * sw) {
    return (int)gtk_switch_get_state((GtkSwitch *)(sw));
}

OkWidget * ok_progress_bar_new(void) {
    return (OkWidget *)gtk_progress_bar_new();
}

void ok_progress_bar_set_fraction(OkProgressBar * pbar, double fraction) {
    gtk_progress_bar_set_fraction((GtkProgressBar *)(pbar), (gdouble)(fraction));
}

double ok_progress_bar_get_fraction(OkProgressBar * pbar) {
    return (double)gtk_progress_bar_get_fraction((GtkProgressBar *)(pbar));
}

void ok_progress_bar_set_text(OkProgressBar * pbar, const char * text) {
    gtk_progress_bar_set_text((GtkProgressBar *)(pbar), (const gchar *)(text));
}

void ok_progress_bar_set_show_text(OkProgressBar * pbar, int show_text) {
    gtk_progress_bar_set_show_text((GtkProgressBar *)(pbar), (gboolean)(show_text));
}

void ok_progress_bar_set_inverted(OkProgressBar * pbar, int inverted) {
    gtk_progress_bar_set_inverted((GtkProgressBar *)(pbar), (gboolean)(inverted));
}

void ok_progress_bar_pulse(OkProgressBar * pbar) {
    gtk_progress_bar_pulse((GtkProgressBar *)(pbar));
}

OkWidget * ok_scale_new(OkOrientation orientation, OkAdjustment * adjustment) {
    return (OkWidget *)gtk_scale_new((GtkOrientation)(orientation), (GtkAdjustment *)(adjustment));
}

OkWidget * ok_scale_new_with_range(OkOrientation orientation, double min, double max, double step) {
    return (OkWidget *)gtk_scale_new_with_range((GtkOrientation)(orientation), (gdouble)(min), (gdouble)(max), (gdouble)(step));
}

void ok_range_set_value(OkRange * range, double value) {
    gtk_range_set_value((GtkRange *)(range), (gdouble)(value));
}

double ok_range_get_value(OkRange * range) {
    return (double)gtk_range_get_value((GtkRange *)(range));
}

void ok_range_set_range(OkRange * range, double min, double max) {
    gtk_range_set_range((GtkRange *)(range), (gdouble)(min), (gdouble)(max));
}

void ok_range_set_increments(OkRange * range, double step, double page) {
    gtk_range_set_increments((GtkRange *)(range), (gdouble)(step), (gdouble)(page));
}

void ok_scale_set_digits(OkScale * scale, int digits) {
    gtk_scale_set_digits((GtkScale *)(scale), (gint)(digits));
}

void ok_scale_set_draw_value(OkScale * scale, int draw_value) {
    gtk_scale_set_draw_value((GtkScale *)(scale), (gboolean)(draw_value));
}

void ok_scale_set_value_pos(OkScale * scale, OkPositionType pos) {
    gtk_scale_set_value_pos((GtkScale *)(scale), (GtkPositionType)(pos));
}

OkAdjustment * ok_adjustment_new(double value, double lower, double upper, double step_increment, double page_increment, double page_size) {
    return (OkAdjustment *)gtk_adjustment_new((gdouble)(value), (gdouble)(lower), (gdouble)(upper), (gdouble)(step_increment), (gdouble)(page_increment), (gdouble)(page_size));
}

OkWidget * ok_separator_new(OkOrientation orientation) {
    return (OkWidget *)gtk_separator_new((GtkOrientation)(orientation));
}

OkWidget * ok_notebook_new(void) {
    return (OkWidget *)gtk_notebook_new();
}

int ok_notebook_append_page(OkNotebook * notebook, OkWidget * child, OkWidget * tab_label) {
    return (int)gtk_notebook_append_page((GtkNotebook *)(notebook), (GtkWidget *)(child), (GtkWidget *)(tab_label));
}

int ok_notebook_append_page_with_id(OkNotebook * notebook, OkWidget * child, OkWidget * tab_label, const char * id) {
    return (int)gtk_notebook_append_page_with_id((GtkNotebook *)(notebook), (GtkWidget *)(child), (GtkWidget *)(tab_label), (const gchar *)(id));
}

int ok_notebook_prepend_page(OkNotebook * notebook, OkWidget * child, OkWidget * tab_label) {
    return (int)gtk_notebook_prepend_page((GtkNotebook *)(notebook), (GtkWidget *)(child), (GtkWidget *)(tab_label));
}

void ok_notebook_remove_page(OkNotebook * notebook, int page_num) {
    gtk_notebook_remove_page((GtkNotebook *)(notebook), (gint)(page_num));
}

void ok_notebook_set_current_page(OkNotebook * notebook, int page_num) {
    gtk_notebook_set_current_page((GtkNotebook *)(notebook), (gint)(page_num));
}

int ok_notebook_get_current_page(OkNotebook * notebook) {
    return (int)gtk_notebook_get_current_page((GtkNotebook *)(notebook));
}

int ok_notebook_get_n_pages(OkNotebook * notebook) {
    return (int)gtk_notebook_get_n_pages((GtkNotebook *)(notebook));
}

OkWidget * ok_notebook_get_nth_page(OkNotebook * notebook, int page_num) {
    return (OkWidget *)gtk_notebook_get_nth_page((GtkNotebook *)(notebook), (gint)(page_num));
}

int ok_notebook_page_num(OkNotebook * notebook, OkWidget * child) {
    return (int)gtk_notebook_page_num((GtkNotebook *)(notebook), (GtkWidget *)(child));
}

void ok_notebook_set_show_tabs(OkNotebook * notebook, int show_tabs) {
    gtk_notebook_set_show_tabs((GtkNotebook *)(notebook), (gboolean)(show_tabs));
}

void ok_notebook_set_tab_pos(OkNotebook * notebook, OkPositionType pos) {
    gtk_notebook_set_tab_pos((GtkNotebook *)(notebook), (GtkPositionType)(pos));
}

void ok_notebook_set_scrollable(OkNotebook * notebook, int scrollable) {
    gtk_notebook_set_scrollable((GtkNotebook *)(notebook), (gboolean)(scrollable));
}

void ok_notebook_set_show_border(OkNotebook * notebook, int show_border) {
    gtk_notebook_set_show_border((GtkNotebook *)(notebook), (gboolean)(show_border));
}

void ok_notebook_set_tab_label_text(OkNotebook * notebook, OkWidget * child, const char * tab_text) {
    gtk_notebook_set_tab_label_text((GtkNotebook *)(notebook), (GtkWidget *)(child), (const gchar *)(tab_text));
}

void ok_notebook_next_page(OkNotebook * notebook) {
    gtk_notebook_next_page((GtkNotebook *)(notebook));
}

void ok_notebook_prev_page(OkNotebook * notebook) {
    gtk_notebook_prev_page((GtkNotebook *)(notebook));
}

OkWidget * ok_combo_box_text_new(void) {
    return (OkWidget *)gtk_combo_box_text_new();
}

OkWidget * ok_combo_box_text_new_with_entry(void) {
    return (OkWidget *)gtk_combo_box_text_new_with_entry();
}

void ok_combo_box_text_append(OkComboBoxText * combo_box, const char * id, const char * text) {
    gtk_combo_box_text_append((GtkComboBoxText *)(combo_box), (const gchar *)(id), (const gchar *)(text));
}

void ok_combo_box_text_append_text(OkComboBoxText * combo_box, const char * text) {
    gtk_combo_box_text_append_text((GtkComboBoxText *)(combo_box), (const gchar *)(text));
}

void ok_combo_box_text_prepend(OkComboBoxText * combo_box, const char * id, const char * text) {
    gtk_combo_box_text_prepend((GtkComboBoxText *)(combo_box), (const gchar *)(id), (const gchar *)(text));
}

void ok_combo_box_text_prepend_text(OkComboBoxText * combo_box, const char * text) {
    gtk_combo_box_text_prepend_text((GtkComboBoxText *)(combo_box), (const gchar *)(text));
}

void ok_combo_box_text_insert(OkComboBoxText * combo_box, int position, const char * id, const char * text) {
    gtk_combo_box_text_insert((GtkComboBoxText *)(combo_box), (gint)(position), (const gchar *)(id), (const gchar *)(text));
}

void ok_combo_box_text_insert_text(OkComboBoxText * combo_box, int position, const char * text) {
    gtk_combo_box_text_insert_text((GtkComboBoxText *)(combo_box), (gint)(position), (const gchar *)(text));
}

void ok_combo_box_text_remove(OkComboBoxText * combo_box, int position) {
    gtk_combo_box_text_remove((GtkComboBoxText *)(combo_box), (gint)(position));
}

void ok_combo_box_text_remove_all(OkComboBoxText * combo_box) {
    gtk_combo_box_text_remove_all((GtkComboBoxText *)(combo_box));
}

char * ok_combo_box_text_get_active_text(OkComboBoxText * combo_box) {
    return (char *)gtk_combo_box_text_get_active_text((GtkComboBoxText *)(combo_box));
}

char * ok_combo_box_get_active_id(OkComboBox * combo_box) {
    return (char *)gtk_combo_box_get_active_id((GtkComboBox *)(combo_box));
}

int ok_combo_box_set_active_id(OkComboBox * combo_box, const char * active_id) {
    return (int)gtk_combo_box_set_active_id((GtkComboBox *)(combo_box), (const gchar *)(active_id));
}

int ok_combo_box_get_active(OkComboBox * combo_box) {
    return (int)gtk_combo_box_get_active((GtkComboBox *)(combo_box));
}

void ok_combo_box_set_active(OkComboBox * combo_box, int index_) {
    gtk_combo_box_set_active((GtkComboBox *)(combo_box), (gint)(index_));
}

void ok_combo_box_set_entry_text_column(OkComboBox * combo_box, int text_column) {
    gtk_combo_box_set_entry_text_column((GtkComboBox *)(combo_box), (gint)(text_column));
}

OkWidget * ok_image_new(void) {
    return (OkWidget *)gtk_image_new();
}

OkWidget * ok_image_new_from_icon_name(const char * icon_name, OkIconSize size) {
    return (OkWidget *)gtk_image_new_from_icon_name((const gchar *)(icon_name), (GtkIconSize)(size));
}

OkWidget * ok_image_new_from_file(const char * filename) {
    return (OkWidget *)gtk_image_new_from_file((const gchar *)(filename));
}

OkWidget * ok_image_new_from_stock(const char * stock_id, OkIconSize size) {
    return (OkWidget *)gtk_image_new_from_stock((const gchar *)(stock_id), (GtkIconSize)(size));
}

void ok_image_set_from_icon_name(OkImage * image, const char * icon_name, OkIconSize size) {
    gtk_image_set_from_icon_name((GtkImage *)(image), (const gchar *)(icon_name), (GtkIconSize)(size));
}

void ok_image_set_from_file(OkImage * image, const char * filename) {
    gtk_image_set_from_file((GtkImage *)(image), (const gchar *)(filename));
}

void ok_image_clear(OkImage * image) {
    gtk_image_clear((GtkImage *)(image));
}

void ok_image_set_pixel_size(OkImage * image, int pixel_size) {
    gtk_image_set_pixel_size((GtkImage *)(image), (gint)(pixel_size));
}

OkWidget * ok_expander_new(const char * label) {
    return (OkWidget *)gtk_expander_new((const gchar *)(label));
}

OkWidget * ok_expander_new_with_mnemonic(const char * label) {
    return (OkWidget *)gtk_expander_new_with_mnemonic((const gchar *)(label));
}

void ok_expander_set_expanded(OkExpander * expander, int expanded) {
    gtk_expander_set_expanded((GtkExpander *)(expander), (gboolean)(expanded));
}

int ok_expander_get_expanded(OkExpander * expander) {
    return (int)gtk_expander_get_expanded((GtkExpander *)(expander));
}

void ok_expander_set_label(OkExpander * expander, const char * label) {
    gtk_expander_set_label((GtkExpander *)(expander), (const gchar *)(label));
}

const char * ok_expander_get_label(OkExpander * expander) {
    return (const char *)gtk_expander_get_label((GtkExpander *)(expander));
}

OkWidget * ok_revealer_new(void) {
    return (OkWidget *)gtk_revealer_new();
}

void ok_revealer_set_reveal_child(OkRevealer * revealer, int reveal_child) {
    gtk_revealer_set_reveal_child((GtkRevealer *)(revealer), (gboolean)(reveal_child));
}

int ok_revealer_get_reveal_child(OkRevealer * revealer) {
    return (int)gtk_revealer_get_reveal_child((GtkRevealer *)(revealer));
}

void ok_revealer_set_transition_type(OkRevealer * revealer, int transition) {
    gtk_revealer_set_transition_type((GtkRevealer *)(revealer), (gint)(transition));
}

void ok_revealer_set_transition_duration(OkRevealer * revealer, unsigned int duration) {
    gtk_revealer_set_transition_duration((GtkRevealer *)(revealer), (guint)(duration));
}

OkWidget * ok_stack_new(void) {
    return (OkWidget *)gtk_stack_new();
}

void ok_stack_add_named(OkStack * stack, OkWidget * child, const char * name) {
    gtk_stack_add_named((GtkStack *)(stack), (GtkWidget *)(child), (const gchar *)(name));
}

void ok_stack_add_titled(OkStack * stack, OkWidget * child, const char * name, const char * title) {
    gtk_stack_add_titled((GtkStack *)(stack), (GtkWidget *)(child), (const gchar *)(name), (const gchar *)(title));
}

void ok_stack_set_visible_child_name(OkStack * stack, const char * name) {
    gtk_stack_set_visible_child_name((GtkStack *)(stack), (const gchar *)(name));
}

const char * ok_stack_get_visible_child_name(OkStack * stack) {
    return (const char *)gtk_stack_get_visible_child_name((GtkStack *)(stack));
}

void ok_stack_set_visible_child(OkStack * stack, OkWidget * child) {
    gtk_stack_set_visible_child((GtkStack *)(stack), (GtkWidget *)(child));
}

OkWidget * ok_stack_get_visible_child(OkStack * stack) {
    return (OkWidget *)gtk_stack_get_visible_child((GtkStack *)(stack));
}

void ok_stack_set_transition_type(OkStack * stack, int transition) {
    gtk_stack_set_transition_type((GtkStack *)(stack), (gint)(transition));
}

void ok_stack_set_transition_duration(OkStack * stack, unsigned int duration) {
    gtk_stack_set_transition_duration((GtkStack *)(stack), (guint)(duration));
}

OkWidget * ok_stack_switcher_new(void) {
    return (OkWidget *)gtk_stack_switcher_new();
}

void ok_stack_switcher_set_stack(OkStackSwitcher * switcher, OkStack * stack) {
    gtk_stack_switcher_set_stack((GtkStackSwitcher *)(switcher), (GtkStack *)(stack));
}

OkStack * ok_stack_switcher_get_stack(OkStackSwitcher * switcher) {
    return (OkStack *)gtk_stack_switcher_get_stack((GtkStackSwitcher *)(switcher));
}

OkWidget * ok_header_bar_new(void) {
    return (OkWidget *)gtk_header_bar_new();
}

void ok_header_bar_set_title(OkHeaderBar * bar, const char * title) {
    gtk_header_bar_set_title((GtkHeaderBar *)(bar), (const gchar *)(title));
}

const char * ok_header_bar_get_title(OkHeaderBar * bar) {
    return (const char *)gtk_header_bar_get_title((GtkHeaderBar *)(bar));
}

void ok_header_bar_set_subtitle(OkHeaderBar * bar, const char * subtitle) {
    gtk_header_bar_set_subtitle((GtkHeaderBar *)(bar), (const gchar *)(subtitle));
}

const char * ok_header_bar_get_subtitle(OkHeaderBar * bar) {
    return (const char *)gtk_header_bar_get_subtitle((GtkHeaderBar *)(bar));
}

void ok_header_bar_set_show_close_button(OkHeaderBar * bar, int setting) {
    gtk_header_bar_set_show_close_button((GtkHeaderBar *)(bar), (gboolean)(setting));
}

void ok_header_bar_pack_start(OkHeaderBar * bar, OkWidget * child) {
    gtk_header_bar_pack_start((GtkHeaderBar *)(bar), (GtkWidget *)(child));
}

void ok_header_bar_pack_end(OkHeaderBar * bar, OkWidget * child) {
    gtk_header_bar_pack_end((GtkHeaderBar *)(bar), (GtkWidget *)(child));
}

void ok_header_bar_set_decoration_layout(OkHeaderBar * bar, const char * layout) {
    gtk_header_bar_set_decoration_layout((GtkHeaderBar *)(bar), (const gchar *)(layout));
}

void ok_header_bar_set_custom_title(OkHeaderBar * bar, OkWidget * title_widget) {
    gtk_header_bar_set_custom_title((GtkHeaderBar *)(bar), (GtkWidget *)(title_widget));
}

OkWidget * ok_spin_button_new(OkAdjustment * adjustment, double climb_rate, unsigned int digits) {
    return (OkWidget *)gtk_spin_button_new((GtkAdjustment *)(adjustment), (gdouble)(climb_rate), (guint)(digits));
}

OkWidget * ok_spin_button_new_with_range(double min, double max, double step) {
    return (OkWidget *)gtk_spin_button_new_with_range((gdouble)(min), (gdouble)(max), (gdouble)(step));
}

void ok_spin_button_set_range(OkSpinButton * spin_button, double min, double max) {
    gtk_spin_button_set_range((GtkSpinButton *)(spin_button), (gdouble)(min), (gdouble)(max));
}

void ok_spin_button_set_increments(OkSpinButton * spin_button, double step, double page) {
    gtk_spin_button_set_increments((GtkSpinButton *)(spin_button), (gdouble)(step), (gdouble)(page));
}

void ok_spin_button_set_value(OkSpinButton * spin_button, double value) {
    gtk_spin_button_set_value((GtkSpinButton *)(spin_button), (gdouble)(value));
}

double ok_spin_button_get_value(OkSpinButton * spin_button) {
    return (double)gtk_spin_button_get_value((GtkSpinButton *)(spin_button));
}

int ok_spin_button_get_value_as_int(OkSpinButton * spin_button) {
    return (int)gtk_spin_button_get_value_as_int((GtkSpinButton *)(spin_button));
}

void ok_spin_button_set_digits(OkSpinButton * spin_button, unsigned int digits) {
    gtk_spin_button_set_digits((GtkSpinButton *)(spin_button), (guint)(digits));
}

unsigned int ok_spin_button_get_digits(OkSpinButton * spin_button) {
    return (unsigned int)gtk_spin_button_get_digits((GtkSpinButton *)(spin_button));
}

void ok_spin_button_set_numeric(OkSpinButton * spin_button, int numeric) {
    gtk_spin_button_set_numeric((GtkSpinButton *)(spin_button), (gboolean)(numeric));
}

void ok_spin_button_spin(OkSpinButton * spin_button, int direction, double increment) {
    gtk_spin_button_spin((GtkSpinButton *)(spin_button), (gint)(direction), (gdouble)(increment));
}

void ok_spin_button_update(OkSpinButton * spin_button) {
    gtk_spin_button_update((GtkSpinButton *)(spin_button));
}

void ok_spin_button_set_width_chars(OkSpinButton * spin_button, int n_chars) {
    gtk_spin_button_set_width_chars((GtkSpinButton *)(spin_button), (gint)(n_chars));
}

void ok_spin_button_set_alignment(OkSpinButton * spin_button, float xalign, float yalign) {
    gtk_spin_button_set_alignment((GtkSpinButton *)(spin_button), (gfloat)(xalign), (gfloat)(yalign));
}

OkListStore * ok_list_store_newv(int n_columns, OkGType * types) {
    return (OkListStore *)gtk_list_store_newv((gint)(n_columns), (GType *)(types));
}

void ok_list_store_append(OkListStore * list_store, OkTreeIter * iter) {
    gtk_list_store_append((GtkListStore *)(list_store), (GtkTreeIter *)(iter));
}

void ok_list_store_prepend(OkListStore * list_store, OkTreeIter * iter) {
    gtk_list_store_prepend((GtkListStore *)(list_store), (GtkTreeIter *)(iter));
}

void ok_list_store_insert(OkListStore * list_store, OkTreeIter * iter, int position) {
    gtk_list_store_insert((GtkListStore *)(list_store), (GtkTreeIter *)(iter), (gint)(position));
}

void ok_list_store_set_value(OkListStore * list_store, OkTreeIter * iter, int column, OkGValue * value) {
    gtk_list_store_set_value((GtkListStore *)(list_store), (GtkTreeIter *)(iter), (gint)(column), (GValue *)(value));
}

int ok_list_store_remove(OkListStore * list_store, OkTreeIter * iter) {
    return (int)gtk_list_store_remove((GtkListStore *)(list_store), (GtkTreeIter *)(iter));
}

void ok_list_store_clear(OkListStore * list_store) {
    gtk_list_store_clear((GtkListStore *)(list_store));
}

int ok_list_store_get_iter(OkListStore * list_store, OkTreeIter * iter, OkTreePath * path) {
    return (int)gtk_list_store_get_iter((GtkListStore *)(list_store), (GtkTreeIter *)(iter), (GtkTreePath *)(path));
}

int ok_list_store_iter_is_valid(OkListStore * list_store, OkTreeIter * iter) {
    return (int)gtk_list_store_iter_is_valid((GtkListStore *)(list_store), (GtkTreeIter *)(iter));
}

OkTreePath * ok_list_store_get_path(OkListStore * list_store, OkTreeIter * iter) {
    return (OkTreePath *)gtk_list_store_get_path((GtkListStore *)(list_store), (GtkTreeIter *)(iter));
}

int ok_list_store_get_value(OkListStore * list_store, OkTreeIter * iter, int column, OkGValue * value) {
    return (int)gtk_list_store_get_value((GtkListStore *)(list_store), (GtkTreeIter *)(iter), (gint)(column), (GValue *)(value));
}

OkGType ok_tree_model_get_column_type(OkTreeModel * tree_model, int index_) {
    return (OkGType)gtk_tree_model_get_column_type((GtkTreeModel *)(tree_model), (gint)(index_));
}

int ok_tree_model_get_n_columns(OkTreeModel * tree_model) {
    return (int)gtk_tree_model_get_n_columns((GtkTreeModel *)(tree_model));
}

int ok_tree_model_get_iter_first(OkTreeModel * tree_model, OkTreeIter * iter) {
    return (int)gtk_tree_model_get_iter_first((GtkTreeModel *)(tree_model), (GtkTreeIter *)(iter));
}

int ok_tree_model_iter_next(OkTreeModel * tree_model, OkTreeIter * iter) {
    return (int)gtk_tree_model_iter_next((GtkTreeModel *)(tree_model), (GtkTreeIter *)(iter));
}

int ok_tree_model_iter_previous(OkTreeModel * tree_model, OkTreeIter * iter) {
    return (int)gtk_tree_model_iter_previous((GtkTreeModel *)(tree_model), (GtkTreeIter *)(iter));
}

int ok_tree_model_iter_nth_child(OkTreeModel * tree_model, OkTreeIter * iter, OkTreeIter * parent, int n) {
    return (int)gtk_tree_model_iter_nth_child((GtkTreeModel *)(tree_model), (GtkTreeIter *)(iter), (GtkTreeIter *)(parent), (gint)(n));
}

int ok_tree_model_iter_children(OkTreeModel * tree_model, OkTreeIter * iter, OkTreeIter * parent) {
    return (int)gtk_tree_model_iter_children((GtkTreeModel *)(tree_model), (GtkTreeIter *)(iter), (GtkTreeIter *)(parent));
}

int ok_tree_model_iter_n_children(OkTreeModel * tree_model, OkTreeIter * iter) {
    return (int)gtk_tree_model_iter_n_children((GtkTreeModel *)(tree_model), (GtkTreeIter *)(iter));
}

int ok_tree_model_iter_has_child(OkTreeModel * tree_model, OkTreeIter * iter) {
    return (int)gtk_tree_model_iter_has_child((GtkTreeModel *)(tree_model), (GtkTreeIter *)(iter));
}

void ok_tree_model_get_value(OkTreeModel * tree_model, OkTreeIter * iter, int column, OkGValue * value) {
    gtk_tree_model_get_value((GtkTreeModel *)(tree_model), (GtkTreeIter *)(iter), (gint)(column), (GValue *)(value));
}

OkTreePath * ok_tree_model_get_path(OkTreeModel * tree_model, OkTreeIter * iter) {
    return (OkTreePath *)gtk_tree_model_get_path((GtkTreeModel *)(tree_model), (GtkTreeIter *)(iter));
}

char * ok_tree_model_get_string_from_iter(OkTreeModel * tree_model, OkTreeIter * iter) {
    return (char *)gtk_tree_model_get_string_from_iter((GtkTreeModel *)(tree_model), (GtkTreeIter *)(iter));
}

int ok_tree_model_get_iter(OkTreeModel * tree_model, OkTreeIter * iter, OkTreePath * path) {
    return (int)gtk_tree_model_get_iter((GtkTreeModel *)(tree_model), (GtkTreeIter *)(iter), (GtkTreePath *)(path));
}

OkTreePath * ok_tree_path_new(void) {
    return (OkTreePath *)gtk_tree_path_new();
}

OkTreePath * ok_tree_path_new_from_string(const char * path) {
    return (OkTreePath *)gtk_tree_path_new_from_string((const gchar *)(path));
}

OkTreePath * ok_tree_path_copy(const OkTreePath * path) {
    return (OkTreePath *)gtk_tree_path_copy((const GtkTreePath *)(path));
}

void ok_tree_path_free(OkTreePath * path) {
    gtk_tree_path_free((GtkTreePath *)(path));
}

int ok_tree_path_get_depth(OkTreePath * path) {
    return (int)gtk_tree_path_get_depth((GtkTreePath *)(path));
}

int * ok_tree_path_get_indices(OkTreePath * path) {
    return (int *)gtk_tree_path_get_indices((GtkTreePath *)(path));
}

int * ok_tree_path_get_indices_with_depth(OkTreePath * path, int * depth) {
    return (int *)gtk_tree_path_get_indices_with_depth((GtkTreePath *)(path), (gint *)(depth));
}

char * ok_tree_path_to_string(OkTreePath * path) {
    return (char *)gtk_tree_path_to_string((GtkTreePath *)(path));
}

int ok_tree_path_compare(const OkTreePath * a, const OkTreePath * b) {
    return (int)gtk_tree_path_compare((const GtkTreePath *)(a), (const GtkTreePath *)(b));
}

void ok_tree_path_next(OkTreePath * path) {
    gtk_tree_path_next((GtkTreePath *)(path));
}

int ok_tree_path_prev(OkTreePath * path) {
    return (int)gtk_tree_path_prev((GtkTreePath *)(path));
}

OkWidget * ok_tree_view_new(void) {
    return (OkWidget *)gtk_tree_view_new();
}

OkWidget * ok_tree_view_new_with_model(OkTreeModel * model) {
    return (OkWidget *)gtk_tree_view_new_with_model((GtkTreeModel *)(model));
}

OkTreeModel * ok_tree_view_get_model(OkTreeView * tree_view) {
    return (OkTreeModel *)gtk_tree_view_get_model((GtkTreeView *)(tree_view));
}

void ok_tree_view_set_model(OkTreeView * tree_view, OkTreeModel * model) {
    gtk_tree_view_set_model((GtkTreeView *)(tree_view), (GtkTreeModel *)(model));
}

OkTreeSelection * ok_tree_view_get_selection(OkTreeView * tree_view) {
    return (OkTreeSelection *)gtk_tree_view_get_selection((GtkTreeView *)(tree_view));
}

int ok_tree_view_append_column(OkTreeView * tree_view, OkTreeViewColumn * column) {
    return (int)gtk_tree_view_append_column((GtkTreeView *)(tree_view), (GtkTreeViewColumn *)(column));
}

int ok_tree_view_insert_column(OkTreeView * tree_view, OkTreeViewColumn * column, int position) {
    return (int)gtk_tree_view_insert_column((GtkTreeView *)(tree_view), (GtkTreeViewColumn *)(column), (gint)(position));
}

int ok_tree_view_remove_column(OkTreeView * tree_view, OkTreeViewColumn * column) {
    return (int)gtk_tree_view_remove_column((GtkTreeView *)(tree_view), (GtkTreeViewColumn *)(column));
}

OkTreeViewColumn * ok_tree_view_get_column(OkTreeView * tree_view, int n) {
    return (OkTreeViewColumn *)gtk_tree_view_get_column((GtkTreeView *)(tree_view), (gint)(n));
}

OkGList * ok_tree_view_get_columns(OkTreeView * tree_view) {
    return (OkGList *)gtk_tree_view_get_columns((GtkTreeView *)(tree_view));
}

void ok_tree_view_set_headers_visible(OkTreeView * tree_view, int headers_visible) {
    gtk_tree_view_set_headers_visible((GtkTreeView *)(tree_view), (gboolean)(headers_visible));
}

int ok_tree_view_get_headers_visible(OkTreeView * tree_view) {
    return (int)gtk_tree_view_get_headers_visible((GtkTreeView *)(tree_view));
}

void ok_tree_view_set_headers_clickable(OkTreeView * tree_view, int setting) {
    gtk_tree_view_set_headers_clickable((GtkTreeView *)(tree_view), (gboolean)(setting));
}

void ok_tree_view_set_reorderable(OkTreeView * tree_view, int reorderable) {
    gtk_tree_view_set_reorderable((GtkTreeView *)(tree_view), (gboolean)(reorderable));
}

void ok_tree_view_set_enable_search(OkTreeView * tree_view, int enable_search) {
    gtk_tree_view_set_enable_search((GtkTreeView *)(tree_view), (gboolean)(enable_search));
}

void ok_tree_view_set_search_column(OkTreeView * tree_view, int column) {
    gtk_tree_view_set_search_column((GtkTreeView *)(tree_view), (gint)(column));
}

void ok_tree_view_set_rubber_banding(OkTreeView * tree_view, int enable) {
    gtk_tree_view_set_rubber_banding((GtkTreeView *)(tree_view), (gboolean)(enable));
}

void ok_tree_view_set_fixed_height_mode(OkTreeView * tree_view, int enable) {
    gtk_tree_view_set_fixed_height_mode((GtkTreeView *)(tree_view), (gboolean)(enable));
}

void ok_tree_view_set_cursor(OkTreeView * tree_view, OkTreePath * path, OkTreeViewColumn * focus_column, int start_editing) {
    gtk_tree_view_set_cursor((GtkTreeView *)(tree_view), (GtkTreePath *)(path), (GtkTreeViewColumn *)(focus_column), (gboolean)(start_editing));
}

int ok_tree_view_get_cursor(OkTreeView * tree_view, OkTreePath ** path, OkTreeViewColumn ** focus_column) {
    return (int)gtk_tree_view_get_cursor((GtkTreeView *)(tree_view), (GtkTreePath **)(path), (GtkTreeViewColumn **)(focus_column));
}

void ok_tree_view_scroll_to_cell(OkTreeView * tree_view, OkTreePath * path, OkTreeViewColumn * column, int use_align, float row_align, float col_align) {
    gtk_tree_view_scroll_to_cell((GtkTreeView *)(tree_view), (GtkTreePath *)(path), (GtkTreeViewColumn *)(column), (gboolean)(use_align), (gfloat)(row_align), (gfloat)(col_align));
}

void ok_tree_view_columns_autosize(OkTreeView * tree_view) {
    gtk_tree_view_columns_autosize((GtkTreeView *)(tree_view));
}

OkTreeViewColumn * ok_tree_view_column_new(void) {
    return (OkTreeViewColumn *)gtk_tree_view_column_new();
}

void ok_tree_view_column_set_title(OkTreeViewColumn * tree_column, const char * title) {
    gtk_tree_view_column_set_title((GtkTreeViewColumn *)(tree_column), (const gchar *)(title));
}

const char * ok_tree_view_column_get_title(OkTreeViewColumn * tree_column) {
    return (const char *)gtk_tree_view_column_get_title((GtkTreeViewColumn *)(tree_column));
}

void ok_tree_view_column_pack_start(OkTreeViewColumn * tree_column, OkCellRenderer * cell, int expand) {
    gtk_tree_view_column_pack_start((GtkTreeViewColumn *)(tree_column), (GtkCellRenderer *)(cell), (gboolean)(expand));
}

void ok_tree_view_column_pack_end(OkTreeViewColumn * tree_column, OkCellRenderer * cell, int expand) {
    gtk_tree_view_column_pack_end((GtkTreeViewColumn *)(tree_column), (GtkCellRenderer *)(cell), (gboolean)(expand));
}

void ok_tree_view_column_add_attribute(OkTreeViewColumn * tree_column, OkCellRenderer * cell, const char * attribute, int column) {
    gtk_tree_view_column_add_attribute((GtkTreeViewColumn *)(tree_column), (GtkCellRenderer *)(cell), (const gchar *)(attribute), (gint)(column));
}

void ok_tree_view_column_clear_attributes(OkTreeViewColumn * tree_column, OkCellRenderer * cell) {
    gtk_tree_view_column_clear_attributes((GtkTreeViewColumn *)(tree_column), (GtkCellRenderer *)(cell));
}

void ok_tree_view_column_set_expand(OkTreeViewColumn * tree_column, int expand) {
    gtk_tree_view_column_set_expand((GtkTreeViewColumn *)(tree_column), (gboolean)(expand));
}

int ok_tree_view_column_get_expand(OkTreeViewColumn * tree_column) {
    return (int)gtk_tree_view_column_get_expand((GtkTreeViewColumn *)(tree_column));
}

void ok_tree_view_column_set_resizable(OkTreeViewColumn * tree_column, int resizable) {
    gtk_tree_view_column_set_resizable((GtkTreeViewColumn *)(tree_column), (gboolean)(resizable));
}

void ok_tree_view_column_set_clickable(OkTreeViewColumn * tree_column, int clickable) {
    gtk_tree_view_column_set_clickable((GtkTreeViewColumn *)(tree_column), (gboolean)(clickable));
}

void ok_tree_view_column_set_visible(OkTreeViewColumn * tree_column, int visible) {
    gtk_tree_view_column_set_visible((GtkTreeViewColumn *)(tree_column), (gboolean)(visible));
}

void ok_tree_view_column_set_min_width(OkTreeViewColumn * tree_column, int min_width) {
    gtk_tree_view_column_set_min_width((GtkTreeViewColumn *)(tree_column), (gint)(min_width));
}

void ok_tree_view_column_set_max_width(OkTreeViewColumn * tree_column, int max_width) {
    gtk_tree_view_column_set_max_width((GtkTreeViewColumn *)(tree_column), (gint)(max_width));
}

void ok_tree_view_column_set_fixed_width(OkTreeViewColumn * tree_column, int fixed_width) {
    gtk_tree_view_column_set_fixed_width((GtkTreeViewColumn *)(tree_column), (gint)(fixed_width));
}

void ok_tree_view_column_set_sizing(OkTreeViewColumn * tree_column, OkTreeViewColumnSizing type) {
    gtk_tree_view_column_set_sizing((GtkTreeViewColumn *)(tree_column), (GtkTreeViewColumnSizing)(type));
}

void ok_tree_view_column_set_sort_column_id(OkTreeViewColumn * tree_column, int sort_column_id) {
    gtk_tree_view_column_set_sort_column_id((GtkTreeViewColumn *)(tree_column), (gint)(sort_column_id));
}

int ok_tree_view_column_get_sort_column_id(OkTreeViewColumn * tree_column) {
    return (int)gtk_tree_view_column_get_sort_column_id((GtkTreeViewColumn *)(tree_column));
}

void ok_tree_view_column_set_spacing(OkTreeViewColumn * tree_column, int spacing) {
    gtk_tree_view_column_set_spacing((GtkTreeViewColumn *)(tree_column), (gint)(spacing));
}

void ok_tree_view_column_set_alignment(OkTreeViewColumn * tree_column, float xalign) {
    gtk_tree_view_column_set_alignment((GtkTreeViewColumn *)(tree_column), (gfloat)(xalign));
}

OkCellRenderer * ok_cell_renderer_text_new(void) {
    return (OkCellRenderer *)gtk_cell_renderer_text_new();
}

void ok_cell_renderer_set_alignment(OkCellRenderer * cell, float xalign, float yalign) {
    gtk_cell_renderer_set_alignment((GtkCellRenderer *)(cell), (gfloat)(xalign), (gfloat)(yalign));
}

void ok_cell_renderer_set_padding(OkCellRenderer * cell, int xpad, int ypad) {
    gtk_cell_renderer_set_padding((GtkCellRenderer *)(cell), (gint)(xpad), (gint)(ypad));
}

void ok_cell_renderer_set_visible(OkCellRenderer * cell, int visible) {
    gtk_cell_renderer_set_visible((GtkCellRenderer *)(cell), (gboolean)(visible));
}

OkTreeSelection * ok_tree_selection_new(OkTreeView * tree_view) {
    return (OkTreeSelection *)gtk_tree_selection_new((GtkTreeView *)(tree_view));
}

void ok_tree_selection_set_mode(OkTreeSelection * selection, OkSelectionMode type) {
    gtk_tree_selection_set_mode((GtkTreeSelection *)(selection), (GtkSelectionMode)(type));
}

OkSelectionMode ok_tree_selection_get_mode(OkTreeSelection * selection) {
    return (OkSelectionMode)gtk_tree_selection_get_mode((GtkTreeSelection *)(selection));
}

int ok_tree_selection_get_selected(OkTreeSelection * selection, OkTreeModel ** model, OkTreeIter * iter) {
    return (int)gtk_tree_selection_get_selected((GtkTreeSelection *)(selection), (GtkTreeModel **)(model), (GtkTreeIter *)(iter));
}

void ok_tree_selection_select_iter(OkTreeSelection * selection, OkTreeIter * iter) {
    gtk_tree_selection_select_iter((GtkTreeSelection *)(selection), (GtkTreeIter *)(iter));
}

void ok_tree_selection_unselect_iter(OkTreeSelection * selection, OkTreeIter * iter) {
    gtk_tree_selection_unselect_iter((GtkTreeSelection *)(selection), (GtkTreeIter *)(iter));
}

void ok_tree_selection_select_path(OkTreeSelection * selection, OkTreePath * path) {
    gtk_tree_selection_select_path((GtkTreeSelection *)(selection), (GtkTreePath *)(path));
}

void ok_tree_selection_unselect_path(OkTreeSelection * selection, OkTreePath * path) {
    gtk_tree_selection_unselect_path((GtkTreeSelection *)(selection), (GtkTreePath *)(path));
}

int ok_tree_selection_path_is_selected(OkTreeSelection * selection, OkTreePath * path) {
    return (int)gtk_tree_selection_path_is_selected((GtkTreeSelection *)(selection), (GtkTreePath *)(path));
}

void ok_tree_selection_select_all(OkTreeSelection * selection) {
    gtk_tree_selection_select_all((GtkTreeSelection *)(selection));
}

void ok_tree_selection_unselect_all(OkTreeSelection * selection) {
    gtk_tree_selection_unselect_all((GtkTreeSelection *)(selection));
}

int ok_tree_selection_count_selected_rows(OkTreeSelection * selection) {
    return (int)gtk_tree_selection_count_selected_rows((GtkTreeSelection *)(selection));
}

OkGList * ok_tree_selection_get_selected_rows(OkTreeSelection * selection, OkTreeModel ** model) {
    return (OkGList *)gtk_tree_selection_get_selected_rows((GtkTreeSelection *)(selection), (GtkTreeModel **)(model));
}

OkTextTagTable * ok_text_tag_table_new(void) {
    return (OkTextTagTable *)gtk_text_tag_table_new();
}

OkTextBuffer * ok_text_buffer_new(OkTextTagTable * table) {
    return (OkTextBuffer *)gtk_text_buffer_new((GtkTextTagTable *)(table));
}

void ok_text_buffer_set_text(OkTextBuffer * buffer, const char * text, int len) {
    gtk_text_buffer_set_text((GtkTextBuffer *)(buffer), (const gchar *)(text), (gint)(len));
}

void ok_text_buffer_insert(OkTextBuffer * buffer, OkTextIter * iter, const char * text, int len) {
    gtk_text_buffer_insert((GtkTextBuffer *)(buffer), (GtkTextIter *)(iter), (const gchar *)(text), (gint)(len));
}

void ok_text_buffer_insert_at_cursor(OkTextBuffer * buffer, const char * text, int len) {
    gtk_text_buffer_insert_at_cursor((GtkTextBuffer *)(buffer), (const gchar *)(text), (gint)(len));
}

void ok_text_buffer_insert_markup(OkTextBuffer * buffer, OkTextIter * iter, const char * markup, int len) {
    gtk_text_buffer_insert_markup((GtkTextBuffer *)(buffer), (GtkTextIter *)(iter), (const gchar *)(markup), (gint)(len));
}

void ok_text_buffer_delete(OkTextBuffer * buffer, OkTextIter * start, OkTextIter * end) {
    gtk_text_buffer_delete((GtkTextBuffer *)(buffer), (GtkTextIter *)(start), (GtkTextIter *)(end));
}

int ok_text_buffer_delete_selection(OkTextBuffer * buffer, int interactive, int default_editable) {
    return (int)gtk_text_buffer_delete_selection((GtkTextBuffer *)(buffer), (gboolean)(interactive), (gboolean)(default_editable));
}

int ok_text_buffer_backspace(OkTextBuffer * buffer, OkTextIter * iter, int interactive, int default_editable) {
    return (int)gtk_text_buffer_backspace((GtkTextBuffer *)(buffer), (GtkTextIter *)(iter), (gboolean)(interactive), (gboolean)(default_editable));
}

char * ok_text_buffer_get_text(OkTextBuffer * buffer, const OkTextIter * start, const OkTextIter * end, int include_hidden_chars) {
    return (char *)gtk_text_buffer_get_text((GtkTextBuffer *)(buffer), (const GtkTextIter *)(start), (const GtkTextIter *)(end), (gboolean)(include_hidden_chars));
}

int ok_text_buffer_get_char_count(OkTextBuffer * buffer) {
    return (int)gtk_text_buffer_get_char_count((GtkTextBuffer *)(buffer));
}

int ok_text_buffer_get_line_count(OkTextBuffer * buffer) {
    return (int)gtk_text_buffer_get_line_count((GtkTextBuffer *)(buffer));
}

void ok_text_buffer_get_bounds(OkTextBuffer * buffer, OkTextIter * start, OkTextIter * end) {
    gtk_text_buffer_get_bounds((GtkTextBuffer *)(buffer), (GtkTextIter *)(start), (GtkTextIter *)(end));
}

void ok_text_buffer_get_start_iter(OkTextBuffer * buffer, OkTextIter * iter) {
    gtk_text_buffer_get_start_iter((GtkTextBuffer *)(buffer), (GtkTextIter *)(iter));
}

void ok_text_buffer_get_end_iter(OkTextBuffer * buffer, OkTextIter * iter) {
    gtk_text_buffer_get_end_iter((GtkTextBuffer *)(buffer), (GtkTextIter *)(iter));
}

void ok_text_buffer_get_iter_at_offset(OkTextBuffer * buffer, OkTextIter * iter, int char_offset) {
    gtk_text_buffer_get_iter_at_offset((GtkTextBuffer *)(buffer), (GtkTextIter *)(iter), (gint)(char_offset));
}

void ok_text_buffer_get_iter_at_line(OkTextBuffer * buffer, OkTextIter * iter, int line_number) {
    gtk_text_buffer_get_iter_at_line((GtkTextBuffer *)(buffer), (GtkTextIter *)(iter), (gint)(line_number));
}

void ok_text_buffer_get_iter_at_line_offset(OkTextBuffer * buffer, OkTextIter * iter, int line_number, int char_offset) {
    gtk_text_buffer_get_iter_at_line_offset((GtkTextBuffer *)(buffer), (GtkTextIter *)(iter), (gint)(line_number), (gint)(char_offset));
}

void ok_text_buffer_get_iter_at_line_index(OkTextBuffer * buffer, OkTextIter * iter, int line_number, int byte_index) {
    gtk_text_buffer_get_iter_at_line_index((GtkTextBuffer *)(buffer), (GtkTextIter *)(iter), (gint)(line_number), (gint)(byte_index));
}

OkTextMark * ok_text_buffer_get_insert(OkTextBuffer * buffer) {
    return (OkTextMark *)gtk_text_buffer_get_insert((GtkTextBuffer *)(buffer));
}

OkTextMark * ok_text_buffer_get_selection_bound(OkTextBuffer * buffer) {
    return (OkTextMark *)gtk_text_buffer_get_selection_bound((GtkTextBuffer *)(buffer));
}

OkTextMark * ok_text_buffer_create_mark(OkTextBuffer * buffer, const char * mark_name, const OkTextIter * where, int left_gravity) {
    return (OkTextMark *)gtk_text_buffer_create_mark((GtkTextBuffer *)(buffer), (const gchar *)(mark_name), (const GtkTextIter *)(where), (gboolean)(left_gravity));
}

OkTextMark * ok_text_buffer_get_mark(OkTextBuffer * buffer, const char * name) {
    return (OkTextMark *)gtk_text_buffer_get_mark((GtkTextBuffer *)(buffer), (const gchar *)(name));
}

void ok_text_buffer_move_mark(OkTextBuffer * buffer, OkTextMark * mark, const OkTextIter * where) {
    gtk_text_buffer_move_mark((GtkTextBuffer *)(buffer), (GtkTextMark *)(mark), (const GtkTextIter *)(where));
}

void ok_text_buffer_place_cursor(OkTextBuffer * buffer, const OkTextIter * where) {
    gtk_text_buffer_place_cursor((GtkTextBuffer *)(buffer), (const GtkTextIter *)(where));
}

void ok_text_buffer_get_iter_at_mark(OkTextBuffer * buffer, OkTextIter * iter, OkTextMark * mark) {
    gtk_text_buffer_get_iter_at_mark((GtkTextBuffer *)(buffer), (GtkTextIter *)(iter), (GtkTextMark *)(mark));
}

int ok_text_buffer_get_selection_bounds(OkTextBuffer * buffer, OkTextIter * start, OkTextIter * end) {
    return (int)gtk_text_buffer_get_selection_bounds((GtkTextBuffer *)(buffer), (GtkTextIter *)(start), (GtkTextIter *)(end));
}

int ok_text_mark_get_deleted(OkTextMark * mark) {
    return (int)gtk_text_mark_get_deleted((GtkTextMark *)(mark));
}

void ok_text_mark_set_visible(OkTextMark * mark, int setting) {
    gtk_text_mark_set_visible((GtkTextMark *)(mark), (gboolean)(setting));
}

int ok_text_mark_get_visible(OkTextMark * mark) {
    return (int)gtk_text_mark_get_visible((GtkTextMark *)(mark));
}

int ok_text_iter_get_offset(const OkTextIter * iter) {
    return (int)gtk_text_iter_get_offset((const GtkTextIter *)(iter));
}

int ok_text_iter_get_line(const OkTextIter * iter) {
    return (int)gtk_text_iter_get_line((const GtkTextIter *)(iter));
}

int ok_text_iter_get_line_offset(const OkTextIter * iter) {
    return (int)gtk_text_iter_get_line_offset((const GtkTextIter *)(iter));
}

int ok_text_iter_get_line_index(const OkTextIter * iter) {
    return (int)gtk_text_iter_get_line_index((const GtkTextIter *)(iter));
}

uint32_t ok_text_iter_get_char(const OkTextIter * iter) {
    return (uint32_t)gtk_text_iter_get_char((const GtkTextIter *)(iter));
}

void ok_text_iter_set_offset(OkTextIter * iter, int offset) {
    gtk_text_iter_set_offset((GtkTextIter *)(iter), (gint)(offset));
}

void ok_text_iter_set_line(OkTextIter * iter, int line_number) {
    gtk_text_iter_set_line((GtkTextIter *)(iter), (gint)(line_number));
}

void ok_text_iter_set_line_offset(OkTextIter * iter, int char_on_line) {
    gtk_text_iter_set_line_offset((GtkTextIter *)(iter), (gint)(char_on_line));
}

int ok_text_iter_forward_char(OkTextIter * iter) {
    return (int)gtk_text_iter_forward_char((GtkTextIter *)(iter));
}

int ok_text_iter_backward_char(OkTextIter * iter) {
    return (int)gtk_text_iter_backward_char((GtkTextIter *)(iter));
}

int ok_text_iter_forward_line(OkTextIter * iter) {
    return (int)gtk_text_iter_forward_line((GtkTextIter *)(iter));
}

int ok_text_iter_backward_line(OkTextIter * iter) {
    return (int)gtk_text_iter_backward_line((GtkTextIter *)(iter));
}

int ok_text_iter_forward_to_end(OkTextIter * iter) {
    return (int)gtk_text_iter_forward_to_end((GtkTextIter *)(iter));
}

int ok_text_iter_equal(const OkTextIter * lhs, const OkTextIter * rhs) {
    return (int)gtk_text_iter_equal((const GtkTextIter *)(lhs), (const GtkTextIter *)(rhs));
}

int ok_text_iter_compare(const OkTextIter * lhs, const OkTextIter * rhs) {
    return (int)gtk_text_iter_compare((const GtkTextIter *)(lhs), (const GtkTextIter *)(rhs));
}

OkWidget * ok_text_view_new(void) {
    return (OkWidget *)gtk_text_view_new();
}

OkWidget * ok_text_view_new_with_buffer(OkTextBuffer * buffer) {
    return (OkWidget *)gtk_text_view_new_with_buffer((GtkTextBuffer *)(buffer));
}

OkTextBuffer * ok_text_view_get_buffer(OkTextView * text_view) {
    return (OkTextBuffer *)gtk_text_view_get_buffer((GtkTextView *)(text_view));
}

void ok_text_view_set_buffer(OkTextView * text_view, OkTextBuffer * buffer) {
    gtk_text_view_set_buffer((GtkTextView *)(text_view), (GtkTextBuffer *)(buffer));
}

void ok_text_view_set_editable(OkTextView * text_view, int setting) {
    gtk_text_view_set_editable((GtkTextView *)(text_view), (gboolean)(setting));
}

int ok_text_view_get_editable(OkTextView * text_view) {
    return (int)gtk_text_view_get_editable((GtkTextView *)(text_view));
}

void ok_text_view_set_cursor_visible(OkTextView * text_view, int setting) {
    gtk_text_view_set_cursor_visible((GtkTextView *)(text_view), (gboolean)(setting));
}

int ok_text_view_get_cursor_visible(OkTextView * text_view) {
    return (int)gtk_text_view_get_cursor_visible((GtkTextView *)(text_view));
}

void ok_text_view_set_wrap_mode(OkTextView * text_view, OkWrapMode wrap_mode) {
    gtk_text_view_set_wrap_mode((GtkTextView *)(text_view), (GtkWrapMode)(wrap_mode));
}

OkWrapMode ok_text_view_get_wrap_mode(OkTextView * text_view) {
    return (OkWrapMode)gtk_text_view_get_wrap_mode((GtkTextView *)(text_view));
}

void ok_text_view_set_left_margin(OkTextView * text_view, int left_margin) {
    gtk_text_view_set_left_margin((GtkTextView *)(text_view), (gint)(left_margin));
}

int ok_text_view_get_left_margin(OkTextView * text_view) {
    return (int)gtk_text_view_get_left_margin((GtkTextView *)(text_view));
}

void ok_text_view_set_right_margin(OkTextView * text_view, int right_margin) {
    gtk_text_view_set_right_margin((GtkTextView *)(text_view), (gint)(right_margin));
}

int ok_text_view_get_right_margin(OkTextView * text_view) {
    return (int)gtk_text_view_get_right_margin((GtkTextView *)(text_view));
}

void ok_text_view_set_top_margin(OkTextView * text_view, int top_margin) {
    gtk_text_view_set_top_margin((GtkTextView *)(text_view), (gint)(top_margin));
}

int ok_text_view_get_top_margin(OkTextView * text_view) {
    return (int)gtk_text_view_get_top_margin((GtkTextView *)(text_view));
}

void ok_text_view_set_bottom_margin(OkTextView * text_view, int bottom_margin) {
    gtk_text_view_set_bottom_margin((GtkTextView *)(text_view), (gint)(bottom_margin));
}

int ok_text_view_get_bottom_margin(OkTextView * text_view) {
    return (int)gtk_text_view_get_bottom_margin((GtkTextView *)(text_view));
}

void ok_text_view_set_indent(OkTextView * text_view, int indent) {
    gtk_text_view_set_indent((GtkTextView *)(text_view), (gint)(indent));
}

void ok_text_view_set_monospace(OkTextView * text_view, int monospace) {
    gtk_text_view_set_monospace((GtkTextView *)(text_view), (gboolean)(monospace));
}

int ok_text_view_get_monospace(OkTextView * text_view) {
    return (int)gtk_text_view_get_monospace((GtkTextView *)(text_view));
}

void ok_text_view_set_accepts_tab(OkTextView * text_view, int accepts_tab) {
    gtk_text_view_set_accepts_tab((GtkTextView *)(text_view), (gboolean)(accepts_tab));
}

int ok_text_view_get_accepts_tab(OkTextView * text_view) {
    return (int)gtk_text_view_get_accepts_tab((GtkTextView *)(text_view));
}

void ok_text_view_set_pixels_above_lines(OkTextView * text_view, int pixels_above_lines) {
    gtk_text_view_set_pixels_above_lines((GtkTextView *)(text_view), (gint)(pixels_above_lines));
}

void ok_text_view_set_pixels_below_lines(OkTextView * text_view, int pixels_below_lines) {
    gtk_text_view_set_pixels_below_lines((GtkTextView *)(text_view), (gint)(pixels_below_lines));
}

void ok_text_view_scroll_to_mark(OkTextView * text_view, OkTextMark * mark, double within_margin, int use_align, double xalign, double yalign) {
    gtk_text_view_scroll_to_mark((GtkTextView *)(text_view), (GtkTextMark *)(mark), (gdouble)(within_margin), (gboolean)(use_align), (gdouble)(xalign), (gdouble)(yalign));
}

void ok_text_view_scroll_to_iter(OkTextView * text_view, OkTextIter * iter, double within_margin, int use_align, double xalign, double yalign) {
    gtk_text_view_scroll_to_iter((GtkTextView *)(text_view), (GtkTextIter *)(iter), (gdouble)(within_margin), (gboolean)(use_align), (gdouble)(xalign), (gdouble)(yalign));
}

void ok_text_view_scroll_mark_onscreen(OkTextView * text_view, OkTextMark * mark) {
    gtk_text_view_scroll_mark_onscreen((GtkTextView *)(text_view), (GtkTextMark *)(mark));
}

void ok_text_view_scroll_to_point(OkTextView * text_view, int x, int y) {
    gtk_text_view_scroll_to_point((GtkTextView *)(text_view), (gint)(x), (gint)(y));
}

void ok_text_view_get_iter_location(OkTextView * text_view, const OkTextIter * iter, OkGdkRectangle * location) {
    gtk_text_view_get_iter_location((GtkTextView *)(text_view), (const GtkTextIter *)(iter), (GdkRectangle *)(location));
}

void ok_text_view_get_line_yrange(OkTextView * text_view, const OkTextIter * iter, int * y, int * height) {
    gtk_text_view_get_line_yrange((GtkTextView *)(text_view), (const GtkTextIter *)(iter), (gint *)(y), (gint *)(height));
}

void ok_text_view_get_line_at_y(OkTextView * text_view, OkTextIter * target_iter, int y, int * line_top) {
    gtk_text_view_get_line_at_y((GtkTextView *)(text_view), (GtkTextIter *)(target_iter), (gint)(y), (gint *)(line_top));
}

OkWidget * ok_dialog_new(void) {
    return (OkWidget *)gtk_dialog_new();
}

void ok_dialog_add_button(OkDialog * dialog, const char * button_text, int response_id) {
    gtk_dialog_add_button((GtkDialog *)(dialog), (const gchar *)(button_text), (gint)(response_id));
}

void ok_dialog_add_action_widget(OkDialog * dialog, OkWidget * child, int response_id) {
    gtk_dialog_add_action_widget((GtkDialog *)(dialog), (GtkWidget *)(child), (gint)(response_id));
}

OkWidget * ok_dialog_get_content_area(OkDialog * dialog) {
    return (OkWidget *)gtk_dialog_get_content_area((GtkDialog *)(dialog));
}

OkWidget * ok_dialog_get_action_area(OkDialog * dialog) {
    return (OkWidget *)gtk_dialog_get_action_area((GtkDialog *)(dialog));
}

int ok_dialog_run(OkDialog * dialog) {
    return (int)gtk_dialog_run((GtkDialog *)(dialog));
}

void ok_dialog_response(OkDialog * dialog, int response_id) {
    gtk_dialog_response((GtkDialog *)(dialog), (gint)(response_id));
}

void ok_dialog_set_default_response(OkDialog * dialog, int response_id) {
    gtk_dialog_set_default_response((GtkDialog *)(dialog), (gint)(response_id));
}

void ok_dialog_set_alternative_button_order_from_array(OkDialog * dialog, int n_params, int * new_order) {
    gtk_dialog_set_alternative_button_order_from_array((GtkDialog *)(dialog), (gint)(n_params), (gint *)(new_order));
}

void ok_message_dialog_set_markup(OkMessageDialog * message_dialog, const char * str) {
    gtk_message_dialog_set_markup((GtkMessageDialog *)(message_dialog), (const gchar *)(str));
}

OkWidget * ok_paned_new(OkOrientation orientation) {
    return (OkWidget *)gtk_paned_new((GtkOrientation)(orientation));
}

void ok_paned_add1(OkPaned * paned, OkWidget * child) {
    gtk_paned_add1((GtkPaned *)(paned), (GtkWidget *)(child));
}

void ok_paned_add2(OkPaned * paned, OkWidget * child) {
    gtk_paned_add2((GtkPaned *)(paned), (GtkWidget *)(child));
}

void ok_paned_pack1(OkPaned * paned, OkWidget * child, int resize, int shrink) {
    gtk_paned_pack1((GtkPaned *)(paned), (GtkWidget *)(child), (gboolean)(resize), (gboolean)(shrink));
}

void ok_paned_pack2(OkPaned * paned, OkWidget * child, int resize, int shrink) {
    gtk_paned_pack2((GtkPaned *)(paned), (GtkWidget *)(child), (gboolean)(resize), (gboolean)(shrink));
}

void ok_paned_set_position(OkPaned * paned, int position) {
    gtk_paned_set_position((GtkPaned *)(paned), (gint)(position));
}

int ok_paned_get_position(OkPaned * paned) {
    return (int)gtk_paned_get_position((GtkPaned *)(paned));
}

void ok_paned_set_wide_handle(OkPaned * paned, int wide) {
    gtk_paned_set_wide_handle((GtkPaned *)(paned), (gboolean)(wide));
}

int ok_paned_get_wide_handle(OkPaned * paned) {
    return (int)gtk_paned_get_wide_handle((GtkPaned *)(paned));
}

OkWidget * ok_paned_get_child1(OkPaned * paned) {
    return (OkWidget *)gtk_paned_get_child1((GtkPaned *)(paned));
}

OkWidget * ok_paned_get_child2(OkPaned * paned) {
    return (OkWidget *)gtk_paned_get_child2((GtkPaned *)(paned));
}

OkWidget * ok_list_box_new(void) {
    return (OkWidget *)gtk_list_box_new();
}

OkWidget * ok_list_box_row_new(void) {
    return (OkWidget *)gtk_list_box_row_new();
}

void ok_list_box_row_set_child(OkListBoxRow * row, OkWidget * child) {
    gtk_list_box_row_set_child((GtkListBoxRow *)(row), (GtkWidget *)(child));
}

OkWidget * ok_list_box_row_get_child(OkListBoxRow * row) {
    return (OkWidget *)gtk_list_box_row_get_child((GtkListBoxRow *)(row));
}

int ok_list_box_row_get_index(OkListBoxRow * row) {
    return (int)gtk_list_box_row_get_index((GtkListBoxRow *)(row));
}

void ok_list_box_row_set_activatable(OkListBoxRow * row, int setting) {
    gtk_list_box_row_set_activatable((GtkListBoxRow *)(row), (gboolean)(setting));
}

int ok_list_box_row_get_activatable(OkListBoxRow * row) {
    return (int)gtk_list_box_row_get_activatable((GtkListBoxRow *)(row));
}

void ok_list_box_row_set_selectable(OkListBoxRow * row, int setting) {
    gtk_list_box_row_set_selectable((GtkListBoxRow *)(row), (gboolean)(setting));
}

int ok_list_box_row_get_selectable(OkListBoxRow * row) {
    return (int)gtk_list_box_row_get_selectable((GtkListBoxRow *)(row));
}

void ok_list_box_row_changed(OkListBoxRow * row) {
    gtk_list_box_row_changed((GtkListBoxRow *)(row));
}

void ok_list_box_append(OkListBox * box, OkWidget * child) {
    gtk_list_box_append((GtkListBox *)(box), (GtkWidget *)(child));
}

void ok_list_box_prepend(OkListBox * box, OkWidget * child) {
    gtk_list_box_prepend((GtkListBox *)(box), (GtkWidget *)(child));
}

void ok_list_box_insert(OkListBox * box, OkWidget * child, int position) {
    gtk_list_box_insert((GtkListBox *)(box), (GtkWidget *)(child), (gint)(position));
}

void ok_list_box_remove(OkListBox * box, OkWidget * child) {
    gtk_list_box_remove((GtkListBox *)(box), (GtkWidget *)(child));
}

OkListBoxRow * ok_list_box_get_row_at_index(OkListBox * box, int index_) {
    return (OkListBoxRow *)gtk_list_box_get_row_at_index((GtkListBox *)(box), (gint)(index_));
}

OkListBoxRow * ok_list_box_get_row_at_y(OkListBox * box, int y) {
    return (OkListBoxRow *)gtk_list_box_get_row_at_y((GtkListBox *)(box), (gint)(y));
}

OkListBoxRow * ok_list_box_get_selected_row(OkListBox * box) {
    return (OkListBoxRow *)gtk_list_box_get_selected_row((GtkListBox *)(box));
}

OkListBoxRow * ok_list_box_get_active_row(OkListBox * box) {
    return (OkListBoxRow *)gtk_list_box_get_active_row((GtkListBox *)(box));
}

void ok_list_box_select_row(OkListBox * box, OkListBoxRow * row) {
    gtk_list_box_select_row((GtkListBox *)(box), (GtkListBoxRow *)(row));
}

void ok_list_box_select_all(OkListBox * box) {
    gtk_list_box_select_all((GtkListBox *)(box));
}

void ok_list_box_unselect_all(OkListBox * box) {
    gtk_list_box_unselect_all((GtkListBox *)(box));
}

void ok_list_box_unselect_row(OkListBox * box, OkListBoxRow * row) {
    gtk_list_box_unselect_row((GtkListBox *)(box), (GtkListBoxRow *)(row));
}

void ok_list_box_set_selection_mode(OkListBox * box, OkSelectionMode mode) {
    gtk_list_box_set_selection_mode((GtkListBox *)(box), (GtkSelectionMode)(mode));
}

OkSelectionMode ok_list_box_get_selection_mode(OkListBox * box) {
    return (OkSelectionMode)gtk_list_box_get_selection_mode((GtkListBox *)(box));
}

void ok_list_box_set_activate_on_single_click(OkListBox * box, int single) {
    gtk_list_box_set_activate_on_single_click((GtkListBox *)(box), (gboolean)(single));
}

int ok_list_box_get_activate_on_single_click(OkListBox * box) {
    return (int)gtk_list_box_get_activate_on_single_click((GtkListBox *)(box));
}

void ok_list_box_set_placeholder(OkListBox * box, OkWidget * placeholder) {
    gtk_list_box_set_placeholder((GtkListBox *)(box), (GtkWidget *)(placeholder));
}

OkGList * ok_list_box_get_selected_rows(OkListBox * box) {
    return (OkGList *)gtk_list_box_get_selected_rows((GtkListBox *)(box));
}

void ok_list_box_invalidate_filter(OkListBox * box) {
    gtk_list_box_invalidate_filter((GtkListBox *)(box));
}

void ok_list_box_invalidate_sort(OkListBox * box) {
    gtk_list_box_invalidate_sort((GtkListBox *)(box));
}

void ok_list_box_row_set_header(OkListBoxRow * row, OkWidget * header) {
    gtk_list_box_row_set_header((GtkListBoxRow *)(row), (GtkWidget *)(header));
}

OkWidget * ok_list_box_row_get_header(OkListBoxRow * row) {
    return (OkWidget *)gtk_list_box_row_get_header((GtkListBoxRow *)(row));
}

OkWidget * ok_flow_box_new(void) {
    return (OkWidget *)gtk_flow_box_new();
}

OkWidget * ok_flow_box_child_new(void) {
    return (OkWidget *)gtk_flow_box_child_new();
}

void ok_flow_box_child_set_child(OkFlowBoxChild * child, OkWidget * widget) {
    gtk_flow_box_child_set_child((GtkFlowBoxChild *)(child), (GtkWidget *)(widget));
}

OkWidget * ok_flow_box_child_get_child(OkFlowBoxChild * child) {
    return (OkWidget *)gtk_flow_box_child_get_child((GtkFlowBoxChild *)(child));
}

int ok_flow_box_child_get_index(OkFlowBoxChild * child) {
    return (int)gtk_flow_box_child_get_index((GtkFlowBoxChild *)(child));
}

void ok_flow_box_append(OkFlowBox * box, OkWidget * child) {
    gtk_flow_box_append((GtkFlowBox *)(box), (GtkWidget *)(child));
}

void ok_flow_box_prepend(OkFlowBox * box, OkWidget * child) {
    gtk_flow_box_prepend((GtkFlowBox *)(box), (GtkWidget *)(child));
}

void ok_flow_box_insert(OkFlowBox * box, OkWidget * child, int position) {
    gtk_flow_box_insert((GtkFlowBox *)(box), (GtkWidget *)(child), (gint)(position));
}

void ok_flow_box_remove(OkFlowBox * box, OkWidget * child) {
    gtk_flow_box_remove((GtkFlowBox *)(box), (GtkWidget *)(child));
}

void ok_flow_box_set_selection_mode(OkFlowBox * box, OkSelectionMode mode) {
    gtk_flow_box_set_selection_mode((GtkFlowBox *)(box), (GtkSelectionMode)(mode));
}

OkSelectionMode ok_flow_box_get_selection_mode(OkFlowBox * box) {
    return (OkSelectionMode)gtk_flow_box_get_selection_mode((GtkFlowBox *)(box));
}

void ok_flow_box_set_homogeneous(OkFlowBox * box, int homogeneous) {
    gtk_flow_box_set_homogeneous((GtkFlowBox *)(box), (gboolean)(homogeneous));
}

int ok_flow_box_get_homogeneous(OkFlowBox * box) {
    return (int)gtk_flow_box_get_homogeneous((GtkFlowBox *)(box));
}

void ok_flow_box_set_min_children_per_line(OkFlowBox * box, unsigned int n_children) {
    gtk_flow_box_set_min_children_per_line((GtkFlowBox *)(box), (guint)(n_children));
}

void ok_flow_box_set_max_children_per_line(OkFlowBox * box, unsigned int n_children) {
    gtk_flow_box_set_max_children_per_line((GtkFlowBox *)(box), (guint)(n_children));
}

void ok_flow_box_set_column_spacing(OkFlowBox * box, unsigned int spacing) {
    gtk_flow_box_set_column_spacing((GtkFlowBox *)(box), (guint)(spacing));
}

void ok_flow_box_set_row_spacing(OkFlowBox * box, unsigned int spacing) {
    gtk_flow_box_set_row_spacing((GtkFlowBox *)(box), (guint)(spacing));
}

void ok_flow_box_select_child(OkFlowBox * box, OkFlowBoxChild * child) {
    gtk_flow_box_select_child((GtkFlowBox *)(box), (GtkFlowBoxChild *)(child));
}

void ok_flow_box_unselect_child(OkFlowBox * box, OkFlowBoxChild * child) {
    gtk_flow_box_unselect_child((GtkFlowBox *)(box), (GtkFlowBoxChild *)(child));
}

void ok_flow_box_select_all(OkFlowBox * box) {
    gtk_flow_box_select_all((GtkFlowBox *)(box));
}

void ok_flow_box_unselect_all(OkFlowBox * box) {
    gtk_flow_box_unselect_all((GtkFlowBox *)(box));
}

OkFlowBoxChild * ok_flow_box_get_child_at_index(OkFlowBox * box, int idx) {
    return (OkFlowBoxChild *)gtk_flow_box_get_child_at_index((GtkFlowBox *)(box), (gint)(idx));
}

OkFlowBoxChild * ok_flow_box_get_child_at_pos(OkFlowBox * box, int x, int y) {
    return (OkFlowBoxChild *)gtk_flow_box_get_child_at_pos((GtkFlowBox *)(box), (gint)(x), (gint)(y));
}

OkGList * ok_flow_box_get_selected_children(OkFlowBox * box) {
    return (OkGList *)gtk_flow_box_get_selected_children((GtkFlowBox *)(box));
}

void ok_flow_box_invalidate_filter(OkFlowBox * box) {
    gtk_flow_box_invalidate_filter((GtkFlowBox *)(box));
}

void ok_flow_box_invalidate_sort(OkFlowBox * box) {
    gtk_flow_box_invalidate_sort((GtkFlowBox *)(box));
}

OkWidget * ok_action_bar_new(void) {
    return (OkWidget *)gtk_action_bar_new();
}

void ok_action_bar_pack_start(OkActionBar * bar, OkWidget * child) {
    gtk_action_bar_pack_start((GtkActionBar *)(bar), (GtkWidget *)(child));
}

void ok_action_bar_pack_end(OkActionBar * bar, OkWidget * child) {
    gtk_action_bar_pack_end((GtkActionBar *)(bar), (GtkWidget *)(child));
}

void ok_action_bar_set_center_widget(OkActionBar * bar, OkWidget * center_widget) {
    gtk_action_bar_set_center_widget((GtkActionBar *)(bar), (GtkWidget *)(center_widget));
}

OkWidget * ok_action_bar_get_center_widget(OkActionBar * bar) {
    return (OkWidget *)gtk_action_bar_get_center_widget((GtkActionBar *)(bar));
}

OkWidget * ok_info_bar_new(void) {
    return (OkWidget *)gtk_info_bar_new();
}

OkWidget * ok_info_bar_get_content_area(OkInfoBar * info_bar) {
    return (OkWidget *)gtk_info_bar_get_content_area((GtkInfoBar *)(info_bar));
}

OkWidget * ok_info_bar_get_action_area(OkInfoBar * info_bar) {
    return (OkWidget *)gtk_info_bar_get_action_area((GtkInfoBar *)(info_bar));
}

void ok_info_bar_add_button(OkInfoBar * info_bar, const char * button_text, int response_id) {
    gtk_info_bar_add_button((GtkInfoBar *)(info_bar), (const gchar *)(button_text), (gint)(response_id));
}

void ok_info_bar_add_action_widget(OkInfoBar * info_bar, OkWidget * child, int response_id) {
    gtk_info_bar_add_action_widget((GtkInfoBar *)(info_bar), (GtkWidget *)(child), (gint)(response_id));
}

void ok_info_bar_set_response_sensitive(OkInfoBar * info_bar, int response_id, int setting) {
    gtk_info_bar_set_response_sensitive((GtkInfoBar *)(info_bar), (gint)(response_id), (gboolean)(setting));
}

void ok_info_bar_set_default_response(OkInfoBar * info_bar, int response_id) {
    gtk_info_bar_set_default_response((GtkInfoBar *)(info_bar), (gint)(response_id));
}

void ok_info_bar_response(OkInfoBar * info_bar, int response_id) {
    gtk_info_bar_response((GtkInfoBar *)(info_bar), (gint)(response_id));
}

void ok_info_bar_set_message_type(OkInfoBar * info_bar, OkMessageType message_type) {
    gtk_info_bar_set_message_type((GtkInfoBar *)(info_bar), (GtkMessageType)(message_type));
}

OkMessageType ok_info_bar_get_message_type(OkInfoBar * info_bar) {
    return (OkMessageType)gtk_info_bar_get_message_type((GtkInfoBar *)(info_bar));
}

void ok_info_bar_set_show_close_button(OkInfoBar * info_bar, int setting) {
    gtk_info_bar_set_show_close_button((GtkInfoBar *)(info_bar), (gboolean)(setting));
}

int ok_info_bar_get_show_close_button(OkInfoBar * info_bar) {
    return (int)gtk_info_bar_get_show_close_button((GtkInfoBar *)(info_bar));
}

void ok_info_bar_set_revealed(OkInfoBar * info_bar, int revealed) {
    gtk_info_bar_set_revealed((GtkInfoBar *)(info_bar), (gboolean)(revealed));
}

int ok_info_bar_get_revealed(OkInfoBar * info_bar) {
    return (int)gtk_info_bar_get_revealed((GtkInfoBar *)(info_bar));
}

OkWidget * ok_search_bar_new(void) {
    return (OkWidget *)gtk_search_bar_new();
}

void ok_search_bar_connect_entry(OkSearchBar * bar, OkEntry * entry) {
    gtk_search_bar_connect_entry((GtkSearchBar *)(bar), (GtkEntry *)(entry));
}

OkEntry * ok_search_bar_get_entry(OkSearchBar * bar) {
    return (OkEntry *)gtk_search_bar_get_entry((GtkSearchBar *)(bar));
}

void ok_search_bar_set_search_mode(OkSearchBar * bar, int search_mode) {
    gtk_search_bar_set_search_mode((GtkSearchBar *)(bar), (gboolean)(search_mode));
}

int ok_search_bar_get_search_mode(OkSearchBar * bar) {
    return (int)gtk_search_bar_get_search_mode((GtkSearchBar *)(bar));
}

void ok_search_bar_set_show_close_button(OkSearchBar * bar, int visible) {
    gtk_search_bar_set_show_close_button((GtkSearchBar *)(bar), (gboolean)(visible));
}

int ok_search_bar_get_show_close_button(OkSearchBar * bar) {
    return (int)gtk_search_bar_get_show_close_button((GtkSearchBar *)(bar));
}

int ok_search_bar_handle_event(OkSearchBar * bar, OkGdkEvent * event) {
    return (int)gtk_search_bar_handle_event((GtkSearchBar *)(bar), (GdkEvent *)(event));
}

OkWidget * ok_search_entry_new(void) {
    return (OkWidget *)gtk_search_entry_new();
}

void ok_search_entry_set_placeholder_text(OkSearchEntry * entry, const char * text) {
    gtk_search_entry_set_placeholder_text((GtkSearchEntry *)(entry), (const gchar *)(text));
}

OkWidget * ok_spinner_new(void) {
    return (OkWidget *)gtk_spinner_new();
}

void ok_spinner_start(OkSpinner * spinner) {
    gtk_spinner_start((GtkSpinner *)(spinner));
}

void ok_spinner_stop(OkSpinner * spinner) {
    gtk_spinner_stop((GtkSpinner *)(spinner));
}

int ok_spinner_get_spinning(OkSpinner * spinner) {
    return (int)gtk_spinner_get_spinning((GtkSpinner *)(spinner));
}

void ok_spinner_set_spinning(OkSpinner * spinner, int spinning) {
    gtk_spinner_set_spinning((GtkSpinner *)(spinner), (gboolean)(spinning));
}

OkWidget * ok_level_bar_new(void) {
    return (OkWidget *)gtk_level_bar_new();
}

OkWidget * ok_level_bar_new_for_interval(double min_value, double max_value) {
    return (OkWidget *)gtk_level_bar_new_for_interval((gdouble)(min_value), (gdouble)(max_value));
}

void ok_level_bar_set_value(OkLevelBar * bar, double value) {
    gtk_level_bar_set_value((GtkLevelBar *)(bar), (gdouble)(value));
}

double ok_level_bar_get_value(OkLevelBar * bar) {
    return (double)gtk_level_bar_get_value((GtkLevelBar *)(bar));
}

void ok_level_bar_set_min_value(OkLevelBar * bar, double value) {
    gtk_level_bar_set_min_value((GtkLevelBar *)(bar), (gdouble)(value));
}

double ok_level_bar_get_min_value(OkLevelBar * bar) {
    return (double)gtk_level_bar_get_min_value((GtkLevelBar *)(bar));
}

void ok_level_bar_set_max_value(OkLevelBar * bar, double value) {
    gtk_level_bar_set_max_value((GtkLevelBar *)(bar), (gdouble)(value));
}

double ok_level_bar_get_max_value(OkLevelBar * bar) {
    return (double)gtk_level_bar_get_max_value((GtkLevelBar *)(bar));
}

void ok_level_bar_set_mode(OkLevelBar * bar, OkLevelBarMode mode) {
    gtk_level_bar_set_mode((GtkLevelBar *)(bar), (GtkLevelBarMode)(mode));
}

OkLevelBarMode ok_level_bar_get_mode(OkLevelBar * bar) {
    return (OkLevelBarMode)gtk_level_bar_get_mode((GtkLevelBar *)(bar));
}

void ok_level_bar_add_offset_value(OkLevelBar * bar, const char * name, double value) {
    gtk_level_bar_add_offset_value((GtkLevelBar *)(bar), (const gchar *)(name), (gdouble)(value));
}

void ok_level_bar_remove_offset_value(OkLevelBar * bar, const char * name) {
    gtk_level_bar_remove_offset_value((GtkLevelBar *)(bar), (const gchar *)(name));
}

int ok_level_bar_get_offset_value(OkLevelBar * bar, const char * name, double * value) {
    return (int)gtk_level_bar_get_offset_value((GtkLevelBar *)(bar), (const gchar *)(name), (gdouble *)(value));
}

OkWidget * ok_statusbar_new(void) {
    return (OkWidget *)gtk_statusbar_new();
}

unsigned int ok_statusbar_get_context_id(OkStatusbar * statusbar, const char * context_description) {
    return (unsigned int)gtk_statusbar_get_context_id((GtkStatusbar *)(statusbar), (const gchar *)(context_description));
}

unsigned int ok_statusbar_push(OkStatusbar * statusbar, unsigned int context_id, const char * text) {
    return (unsigned int)gtk_statusbar_push((GtkStatusbar *)(statusbar), (guint)(context_id), (const gchar *)(text));
}

void ok_statusbar_pop(OkStatusbar * statusbar, unsigned int context_id) {
    gtk_statusbar_pop((GtkStatusbar *)(statusbar), (guint)(context_id));
}

void ok_statusbar_remove(OkStatusbar * statusbar, unsigned int context_id, unsigned int message_id) {
    gtk_statusbar_remove((GtkStatusbar *)(statusbar), (guint)(context_id), (guint)(message_id));
}

void ok_statusbar_remove_all(OkStatusbar * statusbar, unsigned int context_id) {
    gtk_statusbar_remove_all((GtkStatusbar *)(statusbar), (guint)(context_id));
}

OkWidget * ok_statusbar_get_message_area(OkStatusbar * statusbar) {
    return (OkWidget *)gtk_statusbar_get_message_area((GtkStatusbar *)(statusbar));
}

OkWidget * ok_popover_new(OkWidget * relative_to) {
    return (OkWidget *)gtk_popover_new((GtkWidget *)(relative_to));
}

void ok_popover_set_relative_to(OkPopover * popover, OkWidget * relative_to) {
    gtk_popover_set_relative_to((GtkPopover *)(popover), (GtkWidget *)(relative_to));
}

OkWidget * ok_popover_get_relative_to(OkPopover * popover) {
    return (OkWidget *)gtk_popover_get_relative_to((GtkPopover *)(popover));
}

void ok_popover_set_position(OkPopover * popover, OkPositionType position) {
    gtk_popover_set_position((GtkPopover *)(popover), (GtkPositionType)(position));
}

OkPositionType ok_popover_get_position(OkPopover * popover) {
    return (OkPositionType)gtk_popover_get_position((GtkPopover *)(popover));
}

void ok_popover_set_modal(OkPopover * popover, int modal) {
    gtk_popover_set_modal((GtkPopover *)(popover), (gboolean)(modal));
}

int ok_popover_get_modal(OkPopover * popover) {
    return (int)gtk_popover_get_modal((GtkPopover *)(popover));
}

void ok_popover_set_constrain_to(OkPopover * popover, int constraint) {
    gtk_popover_set_constrain_to((GtkPopover *)(popover), (gint)(constraint));
}

int ok_popover_get_constrain_to(OkPopover * popover) {
    return (int)gtk_popover_get_constrain_to((GtkPopover *)(popover));
}

void ok_popover_set_pointing_to(OkPopover * popover, const OkGdkRectangle * rect) {
    gtk_popover_set_pointing_to((GtkPopover *)(popover), (const GdkRectangle *)(rect));
}

int ok_popover_get_pointing_to(OkPopover * popover, OkGdkRectangle * rect) {
    return (int)gtk_popover_get_pointing_to((GtkPopover *)(popover), (GdkRectangle *)(rect));
}

void ok_popover_set_transitions_enabled(OkPopover * popover, int transitions_enabled) {
    gtk_popover_set_transitions_enabled((GtkPopover *)(popover), (gboolean)(transitions_enabled));
}

void ok_popover_popup(OkPopover * popover) {
    gtk_popover_popup((GtkPopover *)(popover));
}

void ok_popover_popdown(OkPopover * popover) {
    gtk_popover_popdown((GtkPopover *)(popover));
}

int ok_popover_get_visible(OkPopover * popover) {
    return (int)gtk_popover_get_visible((GtkPopover *)(popover));
}

OkWidget * ok_calendar_new(void) {
    return (OkWidget *)gtk_calendar_new();
}

void ok_calendar_select_month(OkCalendar * calendar, unsigned int month, unsigned int year) {
    gtk_calendar_select_month((GtkCalendar *)(calendar), (guint)(month), (guint)(year));
}

void ok_calendar_select_day(OkCalendar * calendar, unsigned int day) {
    gtk_calendar_select_day((GtkCalendar *)(calendar), (guint)(day));
}

void ok_calendar_mark_day(OkCalendar * calendar, unsigned int day) {
    gtk_calendar_mark_day((GtkCalendar *)(calendar), (guint)(day));
}

void ok_calendar_unmark_day(OkCalendar * calendar, unsigned int day) {
    gtk_calendar_unmark_day((GtkCalendar *)(calendar), (guint)(day));
}

void ok_calendar_clear_marks(OkCalendar * calendar) {
    gtk_calendar_clear_marks((GtkCalendar *)(calendar));
}

int ok_calendar_get_day_is_marked(OkCalendar * calendar, unsigned int day) {
    return (int)gtk_calendar_get_day_is_marked((GtkCalendar *)(calendar), (guint)(day));
}

void ok_calendar_get_date(OkCalendar * calendar, unsigned int * year, unsigned int * month, unsigned int * day) {
    gtk_calendar_get_date((GtkCalendar *)(calendar), (guint *)(year), (guint *)(month), (guint *)(day));
}

void ok_calendar_set_display_options(OkCalendar * calendar, OkCalendarDisplayOptions flags) {
    gtk_calendar_set_display_options((GtkCalendar *)(calendar), (GtkCalendarDisplayOptions)(flags));
}

OkCalendarDisplayOptions ok_calendar_get_display_options(OkCalendar * calendar) {
    return (OkCalendarDisplayOptions)gtk_calendar_get_display_options((GtkCalendar *)(calendar));
}

void ok_calendar_set_detail_func(OkCalendar * calendar, void * func, void * data, OkGDestroyNotify destroy) {
    gtk_calendar_set_detail_func((GtkCalendar *)(calendar), (gpointer)(func), (gpointer)(data), (GDestroyNotify)(destroy));
}

void ok_calendar_freeze(OkCalendar * calendar) {
    gtk_calendar_freeze((GtkCalendar *)(calendar));
}

void ok_calendar_thaw(OkCalendar * calendar) {
    gtk_calendar_thaw((GtkCalendar *)(calendar));
}

OkWidget * ok_button_box_new(OkOrientation orientation) {
    return (OkWidget *)gtk_button_box_new((GtkOrientation)(orientation));
}

OkWidget * ok_hbutton_box_new(void) {
    return (OkWidget *)gtk_hbutton_box_new();
}

OkWidget * ok_vbutton_box_new(void) {
    return (OkWidget *)gtk_vbutton_box_new();
}

void ok_button_box_set_layout(OkButtonBox * widget, OkButtonBoxStyle layout_style) {
    gtk_button_box_set_layout((GtkButtonBox *)(widget), (GtkButtonBoxStyle)(layout_style));
}

OkButtonBoxStyle ok_button_box_get_layout(OkButtonBox * widget) {
    return (OkButtonBoxStyle)gtk_button_box_get_layout((GtkButtonBox *)(widget));
}

void ok_button_box_set_child_secondary(OkButtonBox * widget, OkWidget * child, int is_secondary) {
    gtk_button_box_set_child_secondary((GtkButtonBox *)(widget), (GtkWidget *)(child), (gboolean)(is_secondary));
}

int ok_button_box_get_child_secondary(OkButtonBox * widget, OkWidget * child) {
    return (int)gtk_button_box_get_child_secondary((GtkButtonBox *)(widget), (GtkWidget *)(child));
}

void ok_button_box_set_child_non_homogeneous(OkButtonBox * widget, OkWidget * child, int non_homogeneous) {
    gtk_button_box_set_child_non_homogeneous((GtkButtonBox *)(widget), (GtkWidget *)(child), (gboolean)(non_homogeneous));
}

int ok_button_box_get_child_non_homogeneous(OkButtonBox * widget, OkWidget * child) {
    return (int)gtk_button_box_get_child_non_homogeneous((GtkButtonBox *)(widget), (GtkWidget *)(child));
}

OkWidget * ok_aspect_frame_new(const char * label, float xalign, float yalign, float ratio, int obey_child) {
    return (OkWidget *)gtk_aspect_frame_new((const gchar *)(label), (gfloat)(xalign), (gfloat)(yalign), (gfloat)(ratio), (gboolean)(obey_child));
}

void ok_aspect_frame_set(OkAspectFrame * aspect_frame, float xalign, float yalign, float ratio, int obey_child) {
    gtk_aspect_frame_set((GtkAspectFrame *)(aspect_frame), (gfloat)(xalign), (gfloat)(yalign), (gfloat)(ratio), (gboolean)(obey_child));
}

OkWidget * ok_hbox_new(int homogeneous, int spacing) {
    return (OkWidget *)gtk_hbox_new((gboolean)(homogeneous), (gint)(spacing));
}

OkWidget * ok_vbox_new(int homogeneous, int spacing) {
    return (OkWidget *)gtk_vbox_new((gboolean)(homogeneous), (gint)(spacing));
}

OkWidget * ok_hseparator_new(void) {
    return (OkWidget *)gtk_hseparator_new();
}

OkWidget * ok_vseparator_new(void) {
    return (OkWidget *)gtk_vseparator_new();
}

OkWidget * ok_color_button_new(void) {
    return (OkWidget *)gtk_color_button_new();
}

OkWidget * ok_color_button_new_with_rgba(const OkGdkRGBA * rgba) {
    return (OkWidget *)gtk_color_button_new_with_rgba((const GdkRGBA *)(rgba));
}

OkWidget * ok_color_button_new_with_color(const OkGdkColor * color) {
    return (OkWidget *)gtk_color_button_new_with_color((const GdkColor *)(color));
}

void ok_color_button_set_rgba(OkColorButton * button, const OkGdkRGBA * color) {
    gtk_color_button_set_rgba((GtkColorButton *)(button), (const GdkRGBA *)(color));
}

void ok_color_button_get_rgba(OkColorButton * button, OkGdkRGBA * color) {
    gtk_color_button_get_rgba((GtkColorButton *)(button), (GdkRGBA *)(color));
}

void ok_color_button_set_color(OkColorButton * button, const OkGdkColor * color) {
    gtk_color_button_set_color((GtkColorButton *)(button), (const GdkColor *)(color));
}

void ok_color_button_get_color(OkColorButton * button, OkGdkColor * color) {
    gtk_color_button_get_color((GtkColorButton *)(button), (GdkColor *)(color));
}

void ok_color_button_set_alpha(OkColorButton * button, unsigned short alpha) {
    gtk_color_button_set_alpha((GtkColorButton *)(button), (guint16)(alpha));
}

unsigned short ok_color_button_get_alpha(OkColorButton * button) {
    return (unsigned short)gtk_color_button_get_alpha((GtkColorButton *)(button));
}

void ok_color_button_set_use_alpha(OkColorButton * button, int use_alpha) {
    gtk_color_button_set_use_alpha((GtkColorButton *)(button), (gboolean)(use_alpha));
}

int ok_color_button_get_use_alpha(OkColorButton * button) {
    return (int)gtk_color_button_get_use_alpha((GtkColorButton *)(button));
}

void ok_color_button_set_title(OkColorButton * button, const char * title) {
    gtk_color_button_set_title((GtkColorButton *)(button), (const gchar *)(title));
}

const char * ok_color_button_get_title(OkColorButton * button) {
    return (const char *)gtk_color_button_get_title((GtkColorButton *)(button));
}

OkWidget * ok_font_button_new(void) {
    return (OkWidget *)gtk_font_button_new();
}

OkWidget * ok_font_button_new_with_font(const char * fontname) {
    return (OkWidget *)gtk_font_button_new_with_font((const gchar *)(fontname));
}

int ok_font_button_set_font_name(OkFontButton * button, const char * fontname) {
    return (int)gtk_font_button_set_font_name((GtkFontButton *)(button), (const gchar *)(fontname));
}

const char * ok_font_button_get_font_name(OkFontButton * button) {
    return (const char *)gtk_font_button_get_font_name((GtkFontButton *)(button));
}

void ok_font_button_set_use_font(OkFontButton * button, int use_font) {
    gtk_font_button_set_use_font((GtkFontButton *)(button), (gboolean)(use_font));
}

int ok_font_button_get_use_font(OkFontButton * button) {
    return (int)gtk_font_button_get_use_font((GtkFontButton *)(button));
}

void ok_font_button_set_use_size(OkFontButton * button, int use_size) {
    gtk_font_button_set_use_size((GtkFontButton *)(button), (gboolean)(use_size));
}

int ok_font_button_get_use_size(OkFontButton * button) {
    return (int)gtk_font_button_get_use_size((GtkFontButton *)(button));
}

void ok_font_button_set_show_style(OkFontButton * button, int show_style) {
    gtk_font_button_set_show_style((GtkFontButton *)(button), (gboolean)(show_style));
}

int ok_font_button_get_show_style(OkFontButton * button) {
    return (int)gtk_font_button_get_show_style((GtkFontButton *)(button));
}

void ok_font_button_set_show_size(OkFontButton * button, int show_size) {
    gtk_font_button_set_show_size((GtkFontButton *)(button), (gboolean)(show_size));
}

int ok_font_button_get_show_size(OkFontButton * button) {
    return (int)gtk_font_button_get_show_size((GtkFontButton *)(button));
}

void ok_font_button_set_title(OkFontButton * button, const char * title) {
    gtk_font_button_set_title((GtkFontButton *)(button), (const gchar *)(title));
}

const char * ok_font_button_get_title(OkFontButton * button) {
    return (const char *)gtk_font_button_get_title((GtkFontButton *)(button));
}

OkWidget * ok_link_button_new(const char * uri) {
    return (OkWidget *)gtk_link_button_new((const gchar *)(uri));
}

OkWidget * ok_link_button_new_with_label(const char * uri, const char * label) {
    return (OkWidget *)gtk_link_button_new_with_label((const gchar *)(uri), (const gchar *)(label));
}

void ok_link_button_set_uri(OkLinkButton * link_button, const char * uri) {
    gtk_link_button_set_uri((GtkLinkButton *)(link_button), (const gchar *)(uri));
}

const char * ok_link_button_get_uri(OkLinkButton * link_button) {
    return (const char *)gtk_link_button_get_uri((GtkLinkButton *)(link_button));
}

void ok_link_button_set_visited(OkLinkButton * link_button, int visited) {
    gtk_link_button_set_visited((GtkLinkButton *)(link_button), (gboolean)(visited));
}

int ok_link_button_get_visited(OkLinkButton * link_button) {
    return (int)gtk_link_button_get_visited((GtkLinkButton *)(link_button));
}

OkWidget * ok_event_box_new(void) {
    return (OkWidget *)gtk_event_box_new();
}

void ok_event_box_set_visible_window(OkEventBox * event_box, int visible_window) {
    gtk_event_box_set_visible_window((GtkEventBox *)(event_box), (gboolean)(visible_window));
}

int ok_event_box_get_visible_window(OkEventBox * event_box) {
    return (int)gtk_event_box_get_visible_window((GtkEventBox *)(event_box));
}

void ok_event_box_set_above_child(OkEventBox * event_box, int above_child) {
    gtk_event_box_set_above_child((GtkEventBox *)(event_box), (gboolean)(above_child));
}

int ok_event_box_get_above_child(OkEventBox * event_box) {
    return (int)gtk_event_box_get_above_child((GtkEventBox *)(event_box));
}

OkWidget * ok_viewport_new(OkAdjustment * hadjustment, OkAdjustment * vadjustment) {
    return (OkWidget *)gtk_viewport_new((GtkAdjustment *)(hadjustment), (GtkAdjustment *)(vadjustment));
}

void ok_viewport_set_shadow_type(OkViewport * viewport, OkShadowType type) {
    gtk_viewport_set_shadow_type((GtkViewport *)(viewport), (GtkShadowType)(type));
}

OkShadowType ok_viewport_get_shadow_type(OkViewport * viewport) {
    return (OkShadowType)gtk_viewport_get_shadow_type((GtkViewport *)(viewport));
}

OkWidget * ok_arrow_new(OkArrowType arrow_type, OkShadowType shadow_type) {
    return (OkWidget *)gtk_arrow_new((GtkArrowType)(arrow_type), (GtkShadowType)(shadow_type));
}

void ok_arrow_set(OkArrow * arrow, OkArrowType arrow_type, OkShadowType shadow_type) {
    gtk_arrow_set((GtkArrow *)(arrow), (GtkArrowType)(arrow_type), (GtkShadowType)(shadow_type));
}

OkSizeGroup * ok_size_group_new(OkSizeGroupMode mode) {
    return (OkSizeGroup *)gtk_size_group_new((GtkSizeGroupMode)(mode));
}

void ok_size_group_add_widget(OkSizeGroup * size_group, OkWidget * widget) {
    gtk_size_group_add_widget((GtkSizeGroup *)(size_group), (GtkWidget *)(widget));
}

void ok_size_group_remove_widget(OkSizeGroup * size_group, OkWidget * widget) {
    gtk_size_group_remove_widget((GtkSizeGroup *)(size_group), (GtkWidget *)(widget));
}

OkGList * ok_size_group_get_widgets(OkSizeGroup * size_group) {
    return (OkGList *)gtk_size_group_get_widgets((GtkSizeGroup *)(size_group));
}

void ok_size_group_set_mode(OkSizeGroup * size_group, OkSizeGroupMode mode) {
    gtk_size_group_set_mode((GtkSizeGroup *)(size_group), (GtkSizeGroupMode)(mode));
}

OkSizeGroupMode ok_size_group_get_mode(OkSizeGroup * size_group) {
    return (OkSizeGroupMode)gtk_size_group_get_mode((GtkSizeGroup *)(size_group));
}

OkEntryCompletion * ok_entry_completion_new(void) {
    return (OkEntryCompletion *)gtk_entry_completion_new();
}

void ok_entry_completion_set_model(OkEntryCompletion * completion, OkTreeModel * model) {
    gtk_entry_completion_set_model((GtkEntryCompletion *)(completion), (GtkTreeModel *)(model));
}

OkTreeModel * ok_entry_completion_get_model(OkEntryCompletion * completion) {
    return (OkTreeModel *)gtk_entry_completion_get_model((GtkEntryCompletion *)(completion));
}

void ok_entry_completion_set_text_column(OkEntryCompletion * completion, int column) {
    gtk_entry_completion_set_text_column((GtkEntryCompletion *)(completion), (gint)(column));
}

int ok_entry_completion_get_text_column(OkEntryCompletion * completion) {
    return (int)gtk_entry_completion_get_text_column((GtkEntryCompletion *)(completion));
}

void ok_entry_completion_set_minimum_key_length(OkEntryCompletion * completion, int length) {
    gtk_entry_completion_set_minimum_key_length((GtkEntryCompletion *)(completion), (gint)(length));
}

int ok_entry_completion_get_minimum_key_length(OkEntryCompletion * completion) {
    return (int)gtk_entry_completion_get_minimum_key_length((GtkEntryCompletion *)(completion));
}

void ok_entry_completion_set_popup_completion(OkEntryCompletion * completion, int popup_completion) {
    gtk_entry_completion_set_popup_completion((GtkEntryCompletion *)(completion), (gboolean)(popup_completion));
}

int ok_entry_completion_get_popup_completion(OkEntryCompletion * completion) {
    return (int)gtk_entry_completion_get_popup_completion((GtkEntryCompletion *)(completion));
}

void ok_entry_completion_set_inline_completion(OkEntryCompletion * completion, int inline_completion) {
    gtk_entry_completion_set_inline_completion((GtkEntryCompletion *)(completion), (gboolean)(inline_completion));
}

int ok_entry_completion_get_inline_completion(OkEntryCompletion * completion) {
    return (int)gtk_entry_completion_get_inline_completion((GtkEntryCompletion *)(completion));
}

void ok_entry_completion_set_popup_set_width(OkEntryCompletion * completion, int popup_set_width) {
    gtk_entry_completion_set_popup_set_width((GtkEntryCompletion *)(completion), (gboolean)(popup_set_width));
}

int ok_entry_completion_get_popup_set_width(OkEntryCompletion * completion) {
    return (int)gtk_entry_completion_get_popup_set_width((GtkEntryCompletion *)(completion));
}

OkWidget * ok_scale_button_new(OkIconSize size, double min, double max, double step, const char ** icons) {
    return (OkWidget *)gtk_scale_button_new((GtkIconSize)(size), (gdouble)(min), (gdouble)(max), (gdouble)(step), (const gchar **)(icons));
}

void ok_scale_button_set_value(OkScaleButton * button, double value) {
    gtk_scale_button_set_value((GtkScaleButton *)(button), (gdouble)(value));
}

double ok_scale_button_get_value(OkScaleButton * button) {
    return (double)gtk_scale_button_get_value((GtkScaleButton *)(button));
}

void ok_scale_button_set_icons(OkScaleButton * button, const char ** icons) {
    gtk_scale_button_set_icons((GtkScaleButton *)(button), (const gchar **)(icons));
}

const char ** ok_scale_button_get_icons(OkScaleButton * button) {
    return (const char **)gtk_scale_button_get_icons((GtkScaleButton *)(button));
}

void ok_scale_button_set_orientation(OkScaleButton * button, OkOrientation orientation) {
    gtk_scale_button_set_orientation((GtkScaleButton *)(button), (GtkOrientation)(orientation));
}

OkOrientation ok_scale_button_get_orientation(OkScaleButton * button) {
    return (OkOrientation)gtk_scale_button_get_orientation((GtkScaleButton *)(button));
}

OkWidget * ok_volume_button_new(void) {
    return (OkWidget *)gtk_volume_button_new();
}

void ok_volume_button_set_icon_name(OkVolumeButton * button, const char * icon_name) {
    gtk_volume_button_set_icon_name((GtkVolumeButton *)(button), (const gchar *)(icon_name));
}

OkWidget * ok_radio_tool_button_new(OkGSList * group) {
    return (OkWidget *)gtk_radio_tool_button_new((GSList *)(group));
}

OkWidget * ok_radio_tool_button_new_with_label(OkGSList * group, const char * label) {
    return (OkWidget *)gtk_radio_tool_button_new_with_label((GSList *)(group), (const gchar *)(label));
}

OkWidget * ok_radio_tool_button_new_from_widget(OkRadioToolButton * group) {
    return (OkWidget *)gtk_radio_tool_button_new_from_widget((GtkRadioToolButton *)(group));
}

OkWidget * ok_radio_tool_button_new_with_label_from_widget(OkRadioToolButton * group, const char * label) {
    return (OkWidget *)gtk_radio_tool_button_new_with_label_from_widget((GtkRadioToolButton *)(group), (const gchar *)(label));
}

void ok_radio_tool_button_set_group(OkRadioToolButton * button, OkGSList * group) {
    gtk_radio_tool_button_set_group((GtkRadioToolButton *)(button), (GSList *)(group));
}

OkGSList * ok_radio_tool_button_get_group(OkRadioToolButton * button) {
    return (OkGSList *)gtk_radio_tool_button_get_group((GtkRadioToolButton *)(button));
}

OkWidget * ok_popover_menu_new(void) {
    return (OkWidget *)gtk_popover_menu_new();
}

int ok_popover_menu_add_child(OkPopoverMenu * popover, OkWidget * child, const char * id) {
    return (int)gtk_popover_menu_add_child((GtkPopoverMenu *)(popover), (GtkWidget *)(child), (const gchar *)(id));
}

int ok_popover_menu_open_submenu(OkPopoverMenu * popover, const char * name) {
    return (int)gtk_popover_menu_open_submenu((GtkPopoverMenu *)(popover), (const gchar *)(name));
}

void ok_menu_button_set_popover(OkMenuButton * menu_button, OkWidget * popover) {
    gtk_menu_button_set_popover((GtkMenuButton *)(menu_button), (GtkWidget *)(popover));
}

OkWidget * ok_menu_button_get_popover(OkMenuButton * menu_button) {
    return (OkWidget *)gtk_menu_button_get_popover((GtkMenuButton *)(menu_button));
}

OkWidget * ok_about_dialog_new(void) {
    return (OkWidget *)gtk_about_dialog_new();
}

void ok_about_dialog_set_program_name(OkAboutDialog * about, const char * name) {
    gtk_about_dialog_set_program_name((GtkAboutDialog *)(about), (const gchar *)(name));
}

const char * ok_about_dialog_get_program_name(OkAboutDialog * about) {
    return (const char *)gtk_about_dialog_get_program_name((GtkAboutDialog *)(about));
}

void ok_about_dialog_set_version(OkAboutDialog * about, const char * version) {
    gtk_about_dialog_set_version((GtkAboutDialog *)(about), (const gchar *)(version));
}

const char * ok_about_dialog_get_version(OkAboutDialog * about) {
    return (const char *)gtk_about_dialog_get_version((GtkAboutDialog *)(about));
}

void ok_about_dialog_set_comments(OkAboutDialog * about, const char * comments) {
    gtk_about_dialog_set_comments((GtkAboutDialog *)(about), (const gchar *)(comments));
}

const char * ok_about_dialog_get_comments(OkAboutDialog * about) {
    return (const char *)gtk_about_dialog_get_comments((GtkAboutDialog *)(about));
}

void ok_about_dialog_set_copyright(OkAboutDialog * about, const char * copyright) {
    gtk_about_dialog_set_copyright((GtkAboutDialog *)(about), (const gchar *)(copyright));
}

const char * ok_about_dialog_get_copyright(OkAboutDialog * about) {
    return (const char *)gtk_about_dialog_get_copyright((GtkAboutDialog *)(about));
}

void ok_about_dialog_set_website(OkAboutDialog * about, const char * website) {
    gtk_about_dialog_set_website((GtkAboutDialog *)(about), (const gchar *)(website));
}

const char * ok_about_dialog_get_website(OkAboutDialog * about) {
    return (const char *)gtk_about_dialog_get_website((GtkAboutDialog *)(about));
}

void ok_about_dialog_set_website_label(OkAboutDialog * about, const char * website_label) {
    gtk_about_dialog_set_website_label((GtkAboutDialog *)(about), (const gchar *)(website_label));
}

const char * ok_about_dialog_get_website_label(OkAboutDialog * about) {
    return (const char *)gtk_about_dialog_get_website_label((GtkAboutDialog *)(about));
}

void ok_about_dialog_set_authors(OkAboutDialog * about, const char ** authors) {
    gtk_about_dialog_set_authors((GtkAboutDialog *)(about), (const gchar **)(authors));
}

void ok_about_dialog_set_license(OkAboutDialog * about, const char * license) {
    gtk_about_dialog_set_license((GtkAboutDialog *)(about), (const gchar *)(license));
}

const char * ok_about_dialog_get_license(OkAboutDialog * about) {
    return (const char *)gtk_about_dialog_get_license((GtkAboutDialog *)(about));
}

void ok_about_dialog_set_logo_icon_name(OkAboutDialog * about, const char * icon_name) {
    gtk_about_dialog_set_logo_icon_name((GtkAboutDialog *)(about), (const gchar *)(icon_name));
}

void ok_about_dialog_set_wrap_license(OkAboutDialog * about, int wrap_license) {
    gtk_about_dialog_set_wrap_license((GtkAboutDialog *)(about), (gboolean)(wrap_license));
}

int ok_about_dialog_get_wrap_license(OkAboutDialog * about) {
    return (int)gtk_about_dialog_get_wrap_license((GtkAboutDialog *)(about));
}

OkWidget * ok_layout_new(OkAdjustment * hadjustment, OkAdjustment * vadjustment) {
    return (OkWidget *)gtk_layout_new((GtkAdjustment *)(hadjustment), (GtkAdjustment *)(vadjustment));
}

void ok_layout_put(OkLayout * layout, OkWidget * child_widget, int x, int y) {
    gtk_layout_put((GtkLayout *)(layout), (GtkWidget *)(child_widget), (gint)(x), (gint)(y));
}

void ok_layout_move(OkLayout * layout, OkWidget * child_widget, int x, int y) {
    gtk_layout_move((GtkLayout *)(layout), (GtkWidget *)(child_widget), (gint)(x), (gint)(y));
}

void ok_layout_set_size(OkLayout * layout, unsigned int width, unsigned int height) {
    gtk_layout_set_size((GtkLayout *)(layout), (guint)(width), (guint)(height));
}

void ok_layout_get_size(OkLayout * layout, unsigned int * width, unsigned int * height) {
    gtk_layout_get_size((GtkLayout *)(layout), (guint *)(width), (guint *)(height));
}

OkAdjustment * ok_layout_get_hadjustment(OkLayout * layout) {
    return (OkAdjustment *)gtk_layout_get_hadjustment((GtkLayout *)(layout));
}

OkAdjustment * ok_layout_get_vadjustment(OkLayout * layout) {
    return (OkAdjustment *)gtk_layout_get_vadjustment((GtkLayout *)(layout));
}

void ok_file_chooser_set_current_folder(OkFileChooser * chooser, const char * filename) {
    gtk_file_chooser_set_current_folder((GtkFileChooser *)(chooser), (const gchar *)(filename));
}

char * ok_file_chooser_get_current_folder(OkFileChooser * chooser) {
    return (char *)gtk_file_chooser_get_current_folder((GtkFileChooser *)(chooser));
}

void ok_file_chooser_set_filename(OkFileChooser * chooser, const char * filename) {
    gtk_file_chooser_set_filename((GtkFileChooser *)(chooser), (const gchar *)(filename));
}

char * ok_file_chooser_get_filename(OkFileChooser * chooser) {
    return (char *)gtk_file_chooser_get_filename((GtkFileChooser *)(chooser));
}

void ok_file_chooser_set_current_name(OkFileChooser * chooser, const char * name) {
    gtk_file_chooser_set_current_name((GtkFileChooser *)(chooser), (const gchar *)(name));
}

char * ok_file_chooser_get_current_name(OkFileChooser * chooser) {
    return (char *)gtk_file_chooser_get_current_name((GtkFileChooser *)(chooser));
}

void ok_file_chooser_set_select_multiple(OkFileChooser * chooser, int select_multiple) {
    gtk_file_chooser_set_select_multiple((GtkFileChooser *)(chooser), (gboolean)(select_multiple));
}

int ok_file_chooser_get_select_multiple(OkFileChooser * chooser) {
    return (int)gtk_file_chooser_get_select_multiple((GtkFileChooser *)(chooser));
}

OkGSList * ok_file_chooser_get_filenames(OkFileChooser * chooser) {
    return (OkGSList *)gtk_file_chooser_get_filenames((GtkFileChooser *)(chooser));
}

void ok_file_chooser_set_local_only(OkFileChooser * chooser, int local_only) {
    gtk_file_chooser_set_local_only((GtkFileChooser *)(chooser), (gboolean)(local_only));
}

int ok_file_chooser_get_local_only(OkFileChooser * chooser) {
    return (int)gtk_file_chooser_get_local_only((GtkFileChooser *)(chooser));
}

void ok_file_chooser_add_filter(OkFileChooser * chooser, OkFileFilter * filter) {
    gtk_file_chooser_add_filter((GtkFileChooser *)(chooser), (GtkFileFilter *)(filter));
}

void ok_file_chooser_set_filter(OkFileChooser * chooser, OkFileFilter * filter) {
    gtk_file_chooser_set_filter((GtkFileChooser *)(chooser), (GtkFileFilter *)(filter));
}

OkFileFilter * ok_file_chooser_get_filter(OkFileChooser * chooser) {
    return (OkFileFilter *)gtk_file_chooser_get_filter((GtkFileChooser *)(chooser));
}

OkFileFilter * ok_file_filter_new(void) {
    return (OkFileFilter *)gtk_file_filter_new();
}

void ok_file_filter_set_name(OkFileFilter * filter, const char * name) {
    gtk_file_filter_set_name((GtkFileFilter *)(filter), (const gchar *)(name));
}

const char * ok_file_filter_get_name(OkFileFilter * filter) {
    return (const char *)gtk_file_filter_get_name((GtkFileFilter *)(filter));
}

void ok_file_filter_add_pattern(OkFileFilter * filter, const char * pattern) {
    gtk_file_filter_add_pattern((GtkFileFilter *)(filter), (const gchar *)(pattern));
}

OkWidget * ok_file_chooser_button_new(const char * title, OkFileChooserAction action) {
    return (OkWidget *)gtk_file_chooser_button_new((const gchar *)(title), (GtkFileChooserAction)(action));
}

OkWidget * ok_file_chooser_button_new_with_dialog(OkWidget * dialog) {
    return (OkWidget *)gtk_file_chooser_button_new_with_dialog((GtkWidget *)(dialog));
}

void ok_file_chooser_button_set_title(OkFileChooserButton * button, const char * title) {
    gtk_file_chooser_button_set_title((GtkFileChooserButton *)(button), (const gchar *)(title));
}

const char * ok_file_chooser_button_get_title(OkFileChooserButton * button) {
    return (const char *)gtk_file_chooser_button_get_title((GtkFileChooserButton *)(button));
}

int ok_file_chooser_button_get_width_chars(OkFileChooserButton * button) {
    return (int)gtk_file_chooser_button_get_width_chars((GtkFileChooserButton *)(button));
}

void ok_file_chooser_button_set_width_chars(OkFileChooserButton * button, int n_chars) {
    gtk_file_chooser_button_set_width_chars((GtkFileChooserButton *)(button), (gint)(n_chars));
}

void ok_entry_set_completion(OkEntry * entry, OkEntryCompletion * completion) {
    gtk_entry_set_completion((GtkEntry *)(entry), (GtkEntryCompletion *)(completion));
}

OkEntryCompletion * ok_entry_get_completion(OkEntry * entry) {
    return (OkEntryCompletion *)gtk_entry_get_completion((GtkEntry *)(entry));
}

void ok_entry_set_icon_from_icon_name(OkEntry * entry, OkEntryIconPosition icon_pos, const char * icon_name) {
    gtk_entry_set_icon_from_icon_name((GtkEntry *)(entry), (GtkEntryIconPosition)(icon_pos), (const gchar *)(icon_name));
}

void ok_entry_set_icon_from_pixbuf(OkEntry * entry, OkEntryIconPosition icon_pos, void * pixbuf) {
    gtk_entry_set_icon_from_pixbuf((GtkEntry *)(entry), (GtkEntryIconPosition)(icon_pos), (gpointer)(pixbuf));
}

void ok_entry_set_icon_tooltip_text(OkEntry * entry, OkEntryIconPosition icon_pos, const char * tooltip) {
    gtk_entry_set_icon_tooltip_text((GtkEntry *)(entry), (GtkEntryIconPosition)(icon_pos), (const gchar *)(tooltip));
}

char * ok_entry_get_icon_name(OkEntry * entry, OkEntryIconPosition icon_pos) {
    return (char *)gtk_entry_get_icon_name((GtkEntry *)(entry), (GtkEntryIconPosition)(icon_pos));
}

OkImageType ok_entry_get_icon_storage_type(OkEntry * entry, OkEntryIconPosition icon_pos) {
    return (OkImageType)gtk_entry_get_icon_storage_type((GtkEntry *)(entry), (GtkEntryIconPosition)(icon_pos));
}

int ok_entry_get_icon_activatable(OkEntry * entry, OkEntryIconPosition icon_pos) {
    return (int)gtk_entry_get_icon_activatable((GtkEntry *)(entry), (GtkEntryIconPosition)(icon_pos));
}

void ok_entry_set_icon_activatable(OkEntry * entry, OkEntryIconPosition icon_pos, int activatable) {
    gtk_entry_set_icon_activatable((GtkEntry *)(entry), (GtkEntryIconPosition)(icon_pos), (gboolean)(activatable));
}

void ok_window_set_transient_for(OkWidget * window, OkWidget * parent) {
    gtk_window_set_transient_for((GtkWindow *)(window), (GtkWindow *)(parent));
}

OkWidget * ok_window_get_transient_for(OkWidget * window) {
    return (OkWidget *)gtk_window_get_transient_for((GtkWindow *)(window));
}

int ok_window_get_modal(OkWidget * window) {
    return (int)gtk_window_get_modal((GtkWindow *)(window));
}

int ok_window_get_decorated(OkWidget * window) {
    return (int)gtk_window_get_decorated((GtkWindow *)(window));
}

void ok_window_get_default_size(OkWidget * window, int * width, int * height) {
    gtk_window_get_default_size((GtkWindow *)(window), (gint *)(width), (gint *)(height));
}

void ok_window_set_role(OkWidget * window, const char * role) {
    gtk_window_set_role((GtkWindow *)(window), (const gchar *)(role));
}

const char * ok_window_get_role(OkWidget * window) {
    return (const char *)gtk_window_get_role((GtkWindow *)(window));
}

void ok_window_set_skip_pager_hint(OkWidget * window, int setting) {
    gtk_window_set_skip_pager_hint((GtkWindow *)(window), (gboolean)(setting));
}

void ok_window_set_accept_focus(OkWidget * window, int setting) {
    gtk_window_set_accept_focus((GtkWindow *)(window), (gboolean)(setting));
}

void ok_window_set_focus_on_map(OkWidget * window, int setting) {
    gtk_window_set_focus_on_map((GtkWindow *)(window), (gboolean)(setting));
}

void ok_window_set_urgency_hint(OkWidget * window, int setting) {
    gtk_window_set_urgency_hint((GtkWindow *)(window), (gboolean)(setting));
}

void ok_window_set_gravity(OkWidget * window, int gravity) {
    gtk_window_set_gravity((GtkWindow *)(window), (gint)(gravity));
}

void ok_window_set_icon_from_file(OkWidget * window, const char * filename, OkGError ** err) {
    gtk_window_set_icon_from_file((GtkWindow *)(window), (const gchar *)(filename), (GError **)(err));
}

void ok_window_set_default_icon_name(const char * name) {
    gtk_window_set_default_icon_name((const gchar *)(name));
}

void ok_window_set_auto_startup_notification(int setting) {
    gtk_window_set_auto_startup_notification((gboolean)(setting));
}

OkWidget * ok_drawing_area_new(void) {
    return (OkWidget *)gtk_drawing_area_new();
}

int ok_widget_get_allocated_width(OkWidget * widget) {
    return (int)gtk_widget_get_allocated_width((GtkWidget *)(widget));
}

int ok_widget_get_allocated_height(OkWidget * widget) {
    return (int)gtk_widget_get_allocated_height((GtkWidget *)(widget));
}

OkGdkWindow * ok_widget_get_window(OkWidget * widget) {
    return (OkGdkWindow *)gtk_widget_get_window((GtkWidget *)(widget));
}

OkWidget * ok_menu_bar_new(void) {
    return (OkWidget *)gtk_menu_bar_new();
}

OkWidget * ok_menu_bar_new_from_model(void * model) {
    return (OkWidget *)gtk_menu_bar_new_from_model((gpointer)(model));
}

void ok_menu_bar_set_pack_direction(OkMenuBar * menubar, int direction) {
    gtk_menu_bar_set_pack_direction((GtkMenuBar *)(menubar), (gint)(direction));
}

void ok_menu_bar_set_child_pack_direction(OkMenuBar * menubar, int direction) {
    gtk_menu_bar_set_child_pack_direction((GtkMenuBar *)(menubar), (gint)(direction));
}

OkWidget * ok_menu_new(void) {
    return (OkWidget *)gtk_menu_new();
}

OkWidget * ok_menu_new_from_model(void * model) {
    return (OkWidget *)gtk_menu_new_from_model((gpointer)(model));
}

OkWidget * ok_menu_shell_get_parent_shell(OkMenuShell * menu_shell) {
    return (OkWidget *)gtk_menu_shell_get_parent_shell((GtkMenuShell *)(menu_shell));
}

void ok_menu_shell_append(OkMenuShell * menu_shell, OkWidget * child) {
    gtk_menu_shell_append((GtkMenuShell *)(menu_shell), (GtkWidget *)(child));
}

void ok_menu_shell_prepend(OkMenuShell * menu_shell, OkWidget * child) {
    gtk_menu_shell_prepend((GtkMenuShell *)(menu_shell), (GtkWidget *)(child));
}

void ok_menu_shell_insert(OkMenuShell * menu_shell, OkWidget * child, int position) {
    gtk_menu_shell_insert((GtkMenuShell *)(menu_shell), (GtkWidget *)(child), (gint)(position));
}

void ok_menu_shell_remove(OkMenuShell * menu_shell, OkWidget * child) {
    gtk_menu_shell_remove((GtkMenuShell *)(menu_shell), (GtkWidget *)(child));
}

void ok_menu_shell_set_take_focus(OkMenuShell * menu_shell, int take_focus) {
    gtk_menu_shell_set_take_focus((GtkMenuShell *)(menu_shell), (gboolean)(take_focus));
}

void ok_menu_shell_select_first(OkMenuShell * menu_shell, int search_sensitive) {
    gtk_menu_shell_select_first((GtkMenuShell *)(menu_shell), (gboolean)(search_sensitive));
}

void ok_menu_shell_select_item(OkMenuShell * menu_shell, OkWidget * menu_item) {
    gtk_menu_shell_select_item((GtkMenuShell *)(menu_shell), (GtkWidget *)(menu_item));
}

OkWidget * ok_menu_shell_get_selected_item(OkMenuShell * menu_shell) {
    return (OkWidget *)gtk_menu_shell_get_selected_item((GtkMenuShell *)(menu_shell));
}

void ok_menu_shell_cancel(OkMenuShell * menu_shell) {
    gtk_menu_shell_cancel((GtkMenuShell *)(menu_shell));
}

void ok_menu_shell_deactivate(OkMenuShell * menu_shell) {
    gtk_menu_shell_deactivate((GtkMenuShell *)(menu_shell));
}

void ok_menu_shell_activate_item(OkMenuShell * menu_shell, OkWidget * menu_item, int force_deactivate) {
    gtk_menu_shell_activate_item((GtkMenuShell *)(menu_shell), (GtkWidget *)(menu_item), (gboolean)(force_deactivate));
}

void ok_menu_set_active(OkMenu * menu, unsigned int index) {
    gtk_menu_set_active((GtkMenu *)(menu), (guint)(index));
}

void ok_menu_set_accel_group(OkMenu * menu, OkAccelGroup * accel_group) {
    gtk_menu_set_accel_group((GtkMenu *)(menu), (GtkAccelGroup *)(accel_group));
}

void ok_menu_reorder_child(OkMenu * menu, OkWidget * child, int position) {
    gtk_menu_reorder_child((GtkMenu *)(menu), (GtkWidget *)(child), (gint)(position));
}

void ok_menu_popup(OkMenu * menu, OkWidget * parent_menu_shell, OkWidget * parent_menu_item, OkGdkEventButton * trigger_event, OkWidget * attach_widget, void * position_func, void * data) {
    gtk_menu_popup((GtkMenu *)(menu), (GtkWidget *)(parent_menu_shell), (GtkWidget *)(parent_menu_item), (GdkEventButton *)(trigger_event), (GtkWidget *)(attach_widget), (gpointer)(position_func), (gpointer)(data));
}

void ok_menu_popup_at_widget(OkMenu * menu, OkWidget * widget, int gdk_gravity, int gdk_anchor_hints, void * trigger_event) {
    gtk_menu_popup_at_widget((GtkMenu *)(menu), (GtkWidget *)(widget), (gint)(gdk_gravity), (gint)(gdk_anchor_hints), (gpointer)(trigger_event));
}

void ok_menu_popup_at_pointer(OkMenu * menu, void * trigger_event) {
    gtk_menu_popup_at_pointer((GtkMenu *)(menu), (gpointer)(trigger_event));
}

void ok_menu_popdown(OkMenu * menu) {
    gtk_menu_popdown((GtkMenu *)(menu));
}

OkWidget * ok_menu_get_attach_widget(OkMenu * menu) {
    return (OkWidget *)gtk_menu_get_attach_widget((GtkMenu *)(menu));
}

OkWidget * ok_menu_item_new(void) {
    return (OkWidget *)gtk_menu_item_new();
}

OkWidget * ok_menu_item_new_with_label(const char * label) {
    return (OkWidget *)gtk_menu_item_new_with_label((const gchar *)(label));
}

OkWidget * ok_menu_item_new_with_mnemonic(const char * label) {
    return (OkWidget *)gtk_menu_item_new_with_mnemonic((const gchar *)(label));
}

void ok_menu_item_set_label(OkMenuItem * menu_item, const char * label) {
    gtk_menu_item_set_label((GtkMenuItem *)(menu_item), (const gchar *)(label));
}

const char * ok_menu_item_get_label(OkMenuItem * menu_item) {
    return (const char *)gtk_menu_item_get_label((GtkMenuItem *)(menu_item));
}

void ok_menu_item_set_use_underline(OkMenuItem * menu_item, int setting) {
    gtk_menu_item_set_use_underline((GtkMenuItem *)(menu_item), (gboolean)(setting));
}

void ok_menu_item_set_submenu(OkMenuItem * menu_item, OkWidget * submenu) {
    gtk_menu_item_set_submenu((GtkMenuItem *)(menu_item), (GtkWidget *)(submenu));
}

OkWidget * ok_menu_item_get_submenu(OkMenuItem * menu_item) {
    return (OkWidget *)gtk_menu_item_get_submenu((GtkMenuItem *)(menu_item));
}

void ok_menu_item_set_right_justified(OkMenuItem * menu_item, int right_justified) {
    gtk_menu_item_set_right_justified((GtkMenuItem *)(menu_item), (gboolean)(right_justified));
}

void ok_menu_item_set_accel_label(OkMenuItem * menu_item, OkWidget * accel_label) {
    gtk_menu_item_set_accel_label((GtkMenuItem *)(menu_item), (GtkWidget *)(accel_label));
}

void ok_menu_item_set_reserve_indicator(OkMenuItem * menu_item, int reserve) {
    gtk_menu_item_set_reserve_indicator((GtkMenuItem *)(menu_item), (gboolean)(reserve));
}

void ok_menu_item_activate(OkMenuItem * menu_item) {
    gtk_menu_item_activate((GtkMenuItem *)(menu_item));
}

void ok_menu_item_select(OkMenuItem * menu_item) {
    gtk_menu_item_select((GtkMenuItem *)(menu_item));
}

void ok_menu_item_deselect(OkMenuItem * menu_item) {
    gtk_menu_item_deselect((GtkMenuItem *)(menu_item));
}

OkWidget * ok_check_menu_item_new(void) {
    return (OkWidget *)gtk_check_menu_item_new();
}

OkWidget * ok_check_menu_item_new_with_label(const char * label) {
    return (OkWidget *)gtk_check_menu_item_new_with_label((const gchar *)(label));
}

OkWidget * ok_check_menu_item_new_with_mnemonic(const char * label) {
    return (OkWidget *)gtk_check_menu_item_new_with_mnemonic((const gchar *)(label));
}

void ok_check_menu_item_set_active(OkCheckMenuItem * check_menu_item, int is_active) {
    gtk_check_menu_item_set_active((GtkCheckMenuItem *)(check_menu_item), (gboolean)(is_active));
}

int ok_check_menu_item_get_active(OkCheckMenuItem * check_menu_item) {
    return (int)gtk_check_menu_item_get_active((GtkCheckMenuItem *)(check_menu_item));
}

void ok_check_menu_item_toggled(OkCheckMenuItem * check_menu_item) {
    gtk_check_menu_item_toggled((GtkCheckMenuItem *)(check_menu_item));
}

void ok_check_menu_item_set_draw_as_radio(OkCheckMenuItem * check_menu_item, int draw_as_radio) {
    gtk_check_menu_item_set_draw_as_radio((GtkCheckMenuItem *)(check_menu_item), (gboolean)(draw_as_radio));
}

int ok_check_menu_item_get_draw_as_radio(OkCheckMenuItem * check_menu_item) {
    return (int)gtk_check_menu_item_get_draw_as_radio((GtkCheckMenuItem *)(check_menu_item));
}

void ok_check_menu_item_set_show_toggle(OkCheckMenuItem * menu_item, int always) {
    gtk_check_menu_item_set_show_toggle((GtkCheckMenuItem *)(menu_item), (gboolean)(always));
}

void ok_check_menu_item_set_inconsistent(OkCheckMenuItem * check_menu_item, int setting) {
    gtk_check_menu_item_set_inconsistent((GtkCheckMenuItem *)(check_menu_item), (gboolean)(setting));
}

OkWidget * ok_radio_menu_item_new(OkGSList * group) {
    return (OkWidget *)gtk_radio_menu_item_new((GSList *)(group));
}

OkWidget * ok_radio_menu_item_new_with_label(OkGSList * group, const char * label) {
    return (OkWidget *)gtk_radio_menu_item_new_with_label((GSList *)(group), (const gchar *)(label));
}

OkWidget * ok_radio_menu_item_new_with_mnemonic(OkGSList * group, const char * label) {
    return (OkWidget *)gtk_radio_menu_item_new_with_mnemonic((GSList *)(group), (const gchar *)(label));
}

OkWidget * ok_radio_menu_item_new_from_widget(OkRadioMenuItem * group) {
    return (OkWidget *)gtk_radio_menu_item_new_from_widget((GtkRadioMenuItem *)(group));
}

OkWidget * ok_radio_menu_item_new_with_label_from_widget(OkRadioMenuItem * group, const char * label) {
    return (OkWidget *)gtk_radio_menu_item_new_with_label_from_widget((GtkRadioMenuItem *)(group), (const gchar *)(label));
}

OkWidget * ok_radio_menu_item_new_with_mnemonic_from_widget(OkRadioMenuItem * group, const char * label) {
    return (OkWidget *)gtk_radio_menu_item_new_with_mnemonic_from_widget((GtkRadioMenuItem *)(group), (const gchar *)(label));
}

OkGSList * ok_radio_menu_item_get_group(OkRadioMenuItem * radio_menu_item) {
    return (OkGSList *)gtk_radio_menu_item_get_group((GtkRadioMenuItem *)(radio_menu_item));
}

void ok_radio_menu_item_set_group(OkRadioMenuItem * radio_menu_item, OkGSList * group) {
    gtk_radio_menu_item_set_group((GtkRadioMenuItem *)(radio_menu_item), (GSList *)(group));
}

void ok_radio_menu_item_set_active(OkRadioMenuItem * radio_menu_item, int is_active) {
    gtk_radio_menu_item_set_active((GtkRadioMenuItem *)(radio_menu_item), (gboolean)(is_active));
}

int ok_radio_menu_item_get_active(OkRadioMenuItem * radio_menu_item) {
    return (int)gtk_radio_menu_item_get_active((GtkRadioMenuItem *)(radio_menu_item));
}

OkWidget * ok_separator_menu_item_new(void) {
    return (OkWidget *)gtk_separator_menu_item_new();
}

OkWidget * ok_image_menu_item_new(void) {
    return (OkWidget *)gtk_image_menu_item_new();
}

OkWidget * ok_image_menu_item_new_with_label(const char * label) {
    return (OkWidget *)gtk_image_menu_item_new_with_label((const gchar *)(label));
}

OkWidget * ok_image_menu_item_new_with_mnemonic(const char * label) {
    return (OkWidget *)gtk_image_menu_item_new_with_mnemonic((const gchar *)(label));
}

OkWidget * ok_image_menu_item_new_from_stock(const char * stock_id, OkAccelGroup * accel_group) {
    return (OkWidget *)gtk_image_menu_item_new_from_stock((const gchar *)(stock_id), (GtkAccelGroup *)(accel_group));
}

void ok_image_menu_item_set_always_show_image(OkImageMenuItem * image_menu_item, int always_show) {
    gtk_image_menu_item_set_always_show_image((GtkImageMenuItem *)(image_menu_item), (gboolean)(always_show));
}

OkWidget * ok_menu_button_new(void) {
    return (OkWidget *)gtk_menu_button_new();
}

void ok_menu_button_set_popup(OkMenuButton * menu_button, OkWidget * menu) {
    gtk_menu_button_set_popup((GtkMenuButton *)(menu_button), (GtkWidget *)(menu));
}

OkWidget * ok_menu_button_get_popup(OkMenuButton * menu_button) {
    return (OkWidget *)gtk_menu_button_get_popup((GtkMenuButton *)(menu_button));
}

void ok_menu_button_set_menu_model(OkMenuButton * menu_button, void * menu_model) {
    gtk_menu_button_set_menu_model((GtkMenuButton *)(menu_button), (gpointer)(menu_model));
}

void ok_menu_button_set_label(OkMenuButton * menu_button, const char * label) {
    gtk_menu_button_set_label((GtkMenuButton *)(menu_button), (const gchar *)(label));
}

const char * ok_menu_button_get_label(OkMenuButton * menu_button) {
    return (const char *)gtk_menu_button_get_label((GtkMenuButton *)(menu_button));
}

void ok_menu_button_set_use_popover(OkMenuButton * menu_button, int use_popover) {
    gtk_menu_button_set_use_popover((GtkMenuButton *)(menu_button), (gboolean)(use_popover));
}

void ok_menu_button_set_direction(OkMenuButton * menu_button, int direction) {
    gtk_menu_button_set_direction((GtkMenuButton *)(menu_button), (gint)(direction));
}

void ok_menu_button_set_arrow_type(OkMenuButton * menu_button, int arrow_type) {
    gtk_menu_button_set_arrow_type((GtkMenuButton *)(menu_button), (gint)(arrow_type));
}

void ok_menu_button_popup(OkMenuButton * menu_button) {
    gtk_menu_button_popup((GtkMenuButton *)(menu_button));
}

void ok_menu_button_popdown(OkMenuButton * menu_button) {
    gtk_menu_button_popdown((GtkMenuButton *)(menu_button));
}

OkWidget * ok_toolbar_new(void) {
    return (OkWidget *)gtk_toolbar_new();
}

void ok_toolbar_insert(OkToolbar * toolbar, OkToolItem * item, int pos) {
    gtk_toolbar_insert((GtkToolbar *)(toolbar), (GtkToolItem *)(item), (gint)(pos));
}

OkToolItem * ok_toolbar_get_nth_item(OkToolbar * toolbar, int n) {
    return (OkToolItem *)gtk_toolbar_get_nth_item((GtkToolbar *)(toolbar), (gint)(n));
}

int ok_toolbar_get_n_items(OkToolbar * toolbar) {
    return (int)gtk_toolbar_get_n_items((GtkToolbar *)(toolbar));
}

void ok_toolbar_set_style(OkToolbar * toolbar, OkToolbarStyle style) {
    gtk_toolbar_set_style((GtkToolbar *)(toolbar), (GtkToolbarStyle)(style));
}

OkToolbarStyle ok_toolbar_get_style(OkToolbar * toolbar) {
    return (OkToolbarStyle)gtk_toolbar_get_style((GtkToolbar *)(toolbar));
}

void ok_toolbar_set_show_arrow(OkToolbar * toolbar, int show_arrow) {
    gtk_toolbar_set_show_arrow((GtkToolbar *)(toolbar), (gboolean)(show_arrow));
}

int ok_toolbar_get_show_arrow(OkToolbar * toolbar) {
    return (int)gtk_toolbar_get_show_arrow((GtkToolbar *)(toolbar));
}

void ok_toolbar_set_icon_size(OkToolbar * toolbar, int icon_size) {
    gtk_toolbar_set_icon_size((GtkToolbar *)(toolbar), (gint)(icon_size));
}

void ok_toolbar_set_orientation(OkToolbar * toolbar, OkOrientation orientation) {
    gtk_toolbar_set_orientation((GtkToolbar *)(toolbar), (GtkOrientation)(orientation));
}

void ok_toolbar_unset_style(OkToolbar * toolbar) {
    gtk_toolbar_unset_style((GtkToolbar *)(toolbar));
}

OkWidget * ok_tool_item_new(void) {
    return (OkWidget *)gtk_tool_item_new();
}

void ok_tool_item_set_expand(OkToolItem * tool_item, int expand) {
    gtk_tool_item_set_expand((GtkToolItem *)(tool_item), (gboolean)(expand));
}

int ok_tool_item_get_expand(OkToolItem * tool_item) {
    return (int)gtk_tool_item_get_expand((GtkToolItem *)(tool_item));
}

void ok_tool_item_set_homogeneous(OkToolItem * tool_item, int homogeneous) {
    gtk_tool_item_set_homogeneous((GtkToolItem *)(tool_item), (gboolean)(homogeneous));
}

int ok_tool_item_get_homogeneous(OkToolItem * tool_item) {
    return (int)gtk_tool_item_get_homogeneous((GtkToolItem *)(tool_item));
}

void ok_tool_item_set_is_important(OkToolItem * tool_item, int is_important) {
    gtk_tool_item_set_is_important((GtkToolItem *)(tool_item), (gboolean)(is_important));
}

int ok_tool_item_get_is_important(OkToolItem * tool_item) {
    return (int)gtk_tool_item_get_is_important((GtkToolItem *)(tool_item));
}

void ok_tool_item_set_tooltip_text(OkToolItem * tool_item, const char * text) {
    gtk_tool_item_set_tooltip_text((GtkToolItem *)(tool_item), (const gchar *)(text));
}

void ok_tool_item_set_tooltip_markup(OkToolItem * tool_item, const char * markup) {
    gtk_tool_item_set_tooltip_markup((GtkToolItem *)(tool_item), (const gchar *)(markup));
}

void ok_tool_item_set_visible_horizontal(OkToolItem * tool_item, int visible_horizontal) {
    gtk_tool_item_set_visible_horizontal((GtkToolItem *)(tool_item), (gboolean)(visible_horizontal));
}

void ok_tool_item_set_visible_vertical(OkToolItem * tool_item, int visible_vertical) {
    gtk_tool_item_set_visible_vertical((GtkToolItem *)(tool_item), (gboolean)(visible_vertical));
}

OkWidget * ok_tool_button_new(OkWidget * icon_widget, const char * label) {
    return (OkWidget *)gtk_tool_button_new((GtkWidget *)(icon_widget), (const gchar *)(label));
}

OkWidget * ok_tool_button_new_from_stock(const char * stock_id) {
    return (OkWidget *)gtk_tool_button_new_from_stock((const gchar *)(stock_id));
}

void ok_tool_button_set_label(OkToolButton * button, const char * label) {
    gtk_tool_button_set_label((GtkToolButton *)(button), (const gchar *)(label));
}

const char * ok_tool_button_get_label(OkToolButton * button) {
    return (const char *)gtk_tool_button_get_label((GtkToolButton *)(button));
}

void ok_tool_button_set_icon_name(OkToolButton * button, const char * icon_name) {
    gtk_tool_button_set_icon_name((GtkToolButton *)(button), (const gchar *)(icon_name));
}

const char * ok_tool_button_get_icon_name(OkToolButton * button) {
    return (const char *)gtk_tool_button_get_icon_name((GtkToolButton *)(button));
}

void ok_tool_button_set_icon_widget(OkToolButton * button, OkWidget * icon_widget) {
    gtk_tool_button_set_icon_widget((GtkToolButton *)(button), (GtkWidget *)(icon_widget));
}

void ok_tool_button_set_use_underline(OkToolButton * button, int use_underline) {
    gtk_tool_button_set_use_underline((GtkToolButton *)(button), (gboolean)(use_underline));
}

void ok_tool_button_set_stock_id(OkToolButton * button, const char * stock_id) {
    gtk_tool_button_set_stock_id((GtkToolButton *)(button), (const gchar *)(stock_id));
}

const char * ok_tool_button_get_stock_id(OkToolButton * button) {
    return (const char *)gtk_tool_button_get_stock_id((GtkToolButton *)(button));
}

OkWidget * ok_toggle_tool_button_new(void) {
    return (OkWidget *)gtk_toggle_tool_button_new();
}

OkWidget * ok_toggle_tool_button_new_from_stock(const char * stock_id) {
    return (OkWidget *)gtk_toggle_tool_button_new_from_stock((const gchar *)(stock_id));
}

void ok_toggle_tool_button_set_active(OkToggleToolButton * button, int is_active) {
    gtk_toggle_tool_button_set_active((GtkToggleToolButton *)(button), (gboolean)(is_active));
}

int ok_toggle_tool_button_get_active(OkToggleToolButton * button) {
    return (int)gtk_toggle_tool_button_get_active((GtkToggleToolButton *)(button));
}

OkWidget * ok_menu_tool_button_new(OkWidget * icon_widget, const char * label) {
    return (OkWidget *)gtk_menu_tool_button_new((GtkWidget *)(icon_widget), (const gchar *)(label));
}

OkWidget * ok_menu_tool_button_new_from_stock(const char * stock_id) {
    return (OkWidget *)gtk_menu_tool_button_new_from_stock((const gchar *)(stock_id));
}

void ok_menu_tool_button_set_menu(OkMenuToolButton * button, OkWidget * menu) {
    gtk_menu_tool_button_set_menu((GtkMenuToolButton *)(button), (GtkWidget *)(menu));
}

OkWidget * ok_menu_tool_button_get_menu(OkMenuToolButton * button) {
    return (OkWidget *)gtk_menu_tool_button_get_menu((GtkMenuToolButton *)(button));
}

void ok_menu_tool_button_set_arrow_tooltip_text(OkMenuToolButton * button, const char * text) {
    gtk_menu_tool_button_set_arrow_tooltip_text((GtkMenuToolButton *)(button), (const gchar *)(text));
}

OkWidget * ok_separator_tool_item_new(void) {
    return (OkWidget *)gtk_separator_tool_item_new();
}

void ok_separator_tool_item_set_draw(OkSeparatorToolItem * item, int draw) {
    gtk_separator_tool_item_set_draw((GtkSeparatorToolItem *)(item), (gboolean)(draw));
}

int ok_separator_tool_item_get_draw(OkSeparatorToolItem * item) {
    return (int)gtk_separator_tool_item_get_draw((GtkSeparatorToolItem *)(item));
}

OkAccelGroup * ok_accel_group_new(void) {
    return (OkAccelGroup *)gtk_accel_group_new();
}

void ok_widget_add_accelerator(OkWidget * widget, const char * accel_signal, OkAccelGroup * accel_group, unsigned int accel_key, unsigned int accel_mods, unsigned int accel_flags) {
    gtk_widget_add_accelerator((GtkWidget *)(widget), (const gchar *)(accel_signal), (GtkAccelGroup *)(accel_group), (guint)(accel_key), (guint)(accel_mods), (guint)(accel_flags));
}

void ok_widget_set_no_show_all(OkWidget * widget, int no_show_all) {
    gtk_widget_set_no_show_all((GtkWidget *)(widget), (gboolean)(no_show_all));
}

void ok_widget_set_has_window(OkWidget * widget, int has_window) {
    gtk_widget_set_has_window((GtkWidget *)(widget), (gboolean)(has_window));
}

void ok_widget_set_realized(OkWidget * widget, int realized) {
    gtk_widget_set_realized((GtkWidget *)(widget), (gboolean)(realized));
}

void ok_widget_set_parent_window(OkWidget * widget, void * parent_window) {
    gtk_widget_set_parent_window((GtkWidget *)(widget), (gpointer)(parent_window));
}

void ok_widget_set_double_buffered(OkWidget * widget, int double_buffered) {
    gtk_widget_set_double_buffered((GtkWidget *)(widget), (gboolean)(double_buffered));
}

void ok_window_set_type_hint(OkWidget * window, int hint) {
    gtk_window_set_type_hint((GtkWindow *)(window), (gint)(hint));
}

void ok_window_set_skip_taskbar_hint(OkWidget * window, int setting) {
    gtk_window_set_skip_taskbar_hint((GtkWindow *)(window), (gboolean)(setting));
}

void ok_window_set_visual(OkWidget * window, void * visual) {
    gtk_window_set_visual((GtkWindow *)(window), (gpointer)(visual));
}

void ok_window_set_screen(OkWidget * window, void * screen) {
    gtk_window_set_screen((GtkWindow *)(window), (gpointer)(screen));
}

void ok_widget_override_background_color(OkWidget * widget, unsigned int state, const OkGdkRGBA * color) {
    gtk_widget_override_background_color((GtkWidget *)(widget), (guint)(state), (const GdkRGBA *)(color));
}

void ok_widget_override_color(OkWidget * widget, unsigned int state, const OkGdkRGBA * color) {
    gtk_widget_override_color((GtkWidget *)(widget), (guint)(state), (const GdkRGBA *)(color));
}

void ok_widget_override_font(OkWidget * widget, const OkPangoFontDescription * font_desc) {
    gtk_widget_override_font((GtkWidget *)(widget), (const PangoFontDescription *)(font_desc));
}

void ok_widget_hide_on_delete(OkWidget * widget) {
    gtk_widget_hide_on_delete((GtkWidget *)(widget));
}

void ok_widget_set_direction(OkWidget * widget, int dir) {
    gtk_widget_set_direction((GtkWidget *)(widget), (gint)(dir));
}

void ok_widget_get_preferred_width(OkWidget * widget, int * minimal_width, int * natural_width) {
    gtk_widget_get_preferred_width((GtkWidget *)(widget), (gint *)(minimal_width), (gint *)(natural_width));
}

void ok_widget_get_preferred_height(OkWidget * widget, int * minimal_height, int * natural_height) {
    gtk_widget_get_preferred_height((GtkWidget *)(widget), (gint *)(minimal_height), (gint *)(natural_height));
}

void ok_widget_size_allocate(OkWidget * widget, void * allocation) {
    gtk_widget_size_allocate((GtkWidget *)(widget), (void *)(allocation));
}

OkGQuark ok_builder_error_quark(void) {
    return (OkGQuark)gtk_builder_error_quark();
}

OkGType ok_builder_get_type(void) {
    return (OkGType)gtk_builder_get_type();
}

OkBuilder * ok_builder_new(void) {
    return (OkBuilder *)gtk_builder_new();
}

unsigned int ok_builder_add_from_file(OkBuilder * builder, const char * filename, OkGError ** error) {
    return (unsigned int)gtk_builder_add_from_file((GtkBuilder *)(builder), (const gchar *)(filename), (GError **)(error));
}

unsigned int ok_builder_add_from_resource(OkBuilder * builder, const char * resource_path, OkGError ** error) {
    return (unsigned int)gtk_builder_add_from_resource((GtkBuilder *)(builder), (const gchar *)(resource_path), (GError **)(error));
}

unsigned int ok_builder_add_from_string(OkBuilder * builder, const char * buffer, ssize_t length, OkGError ** error) {
    return (unsigned int)gtk_builder_add_from_string((GtkBuilder *)(builder), (const gchar *)(buffer), (gssize)(length), (GError **)(error));
}

unsigned int ok_builder_add_objects_from_file(OkBuilder * builder, const char * filename, const char ** object_ids, OkGError ** error) {
    return (unsigned int)gtk_builder_add_objects_from_file((GtkBuilder *)(builder), (const gchar *)(filename), (const gchar **)(object_ids), (GError **)(error));
}

unsigned int ok_builder_add_objects_from_resource(OkBuilder * builder, const char * resource_path, const char ** object_ids, OkGError ** error) {
    return (unsigned int)gtk_builder_add_objects_from_resource((GtkBuilder *)(builder), (const gchar *)(resource_path), (const gchar **)(object_ids), (GError **)(error));
}

unsigned int ok_builder_add_objects_from_string(OkBuilder * builder, const char * buffer, ssize_t length, const char ** object_ids, OkGError ** error) {
    return (unsigned int)gtk_builder_add_objects_from_string((GtkBuilder *)(builder), (const gchar *)(buffer), (gssize)(length), (const gchar **)(object_ids), (GError **)(error));
}

OkGObject * ok_builder_get_object(OkBuilder * builder, const char * name) {
    return (OkGObject *)gtk_builder_get_object((GtkBuilder *)(builder), (const gchar *)(name));
}

OkGSList * ok_builder_get_objects(OkBuilder * builder) {
    return (OkGSList *)gtk_builder_get_objects((GtkBuilder *)(builder));
}

void ok_builder_expose_object(OkBuilder * builder, const char * name, OkGObject * object) {
    gtk_builder_expose_object((GtkBuilder *)(builder), (const gchar *)(name), (GObject *)(object));
}

void ok_builder_connect_signals(OkBuilder * builder, void * user_data) {
    gtk_builder_connect_signals((GtkBuilder *)(builder), (gpointer)(user_data));
}

void ok_builder_connect_signals_full(OkBuilder * builder, OkBuilderConnectFunc func, void * user_data) {
    gtk_builder_connect_signals_full((GtkBuilder *)(builder), (GtkBuilderConnectFunc)(func), (gpointer)(user_data));
}

void ok_builder_set_translation_domain(OkBuilder * builder, const char * domain) {
    gtk_builder_set_translation_domain((GtkBuilder *)(builder), (const gchar *)(domain));
}

const char * ok_builder_get_translation_domain(OkBuilder * builder) {
    return (const char *)gtk_builder_get_translation_domain((GtkBuilder *)(builder));
}

OkGType ok_builder_get_type_from_name(OkBuilder * builder, const char * type_name) {
    return (OkGType)gtk_builder_get_type_from_name((GtkBuilder *)(builder), (const char *)(type_name));
}

int ok_builder_value_from_string(OkBuilder * builder, OkGParamSpec * pspec, const char * string, OkGValue * value, OkGError ** error) {
    return (int)gtk_builder_value_from_string((GtkBuilder *)(builder), (GParamSpec *)(pspec), (const gchar *)(string), (GValue *)(value), (GError **)(error));
}

int ok_builder_value_from_string_type(OkBuilder * builder, OkGType type, const char * string, OkGValue * value, OkGError ** error) {
    return (int)gtk_builder_value_from_string_type((GtkBuilder *)(builder), (GType)(type), (const gchar *)(string), (GValue *)(value), (GError **)(error));
}

OkBuilder * ok_builder_new_from_file(const char * filename) {
    return (OkBuilder *)gtk_builder_new_from_file((const gchar *)(filename));
}

OkBuilder * ok_builder_new_from_resource(const char * resource_path) {
    return (OkBuilder *)gtk_builder_new_from_resource((const gchar *)(resource_path));
}

OkBuilder * ok_builder_new_from_string(const char * string, ssize_t length) {
    return (OkBuilder *)gtk_builder_new_from_string((const gchar *)(string), (gssize)(length));
}

void ok_builder_add_callback_symbol(OkBuilder * builder, const char * callback_name, OkGCallback callback_symbol) {
    gtk_builder_add_callback_symbol((GtkBuilder *)(builder), (const gchar *)(callback_name), (GCallback)(callback_symbol));
}

OkGCallback ok_builder_lookup_callback_symbol(OkBuilder * builder, const char * callback_name) {
    return (OkGCallback)gtk_builder_lookup_callback_symbol((GtkBuilder *)(builder), (const gchar *)(callback_name));
}

void ok_builder_set_application(OkBuilder * builder, OkApplication * application) {
    gtk_builder_set_application((GtkBuilder *)(builder), (GtkApplication *)(application));
}

OkApplication * ok_builder_get_application(OkBuilder * builder) {
    return (OkApplication *)gtk_builder_get_application((GtkBuilder *)(builder));
}

unsigned int ok_builder_extend_with_template(OkBuilder * builder, OkWidget * widget, OkGType template_type, const char * buffer, ssize_t length, OkGError ** error) {
    return (unsigned int)gtk_builder_extend_with_template((GtkBuilder *)(builder), (GtkWidget *)(widget), (GType)(template_type), (const gchar *)(buffer), (gssize)(length), (GError **)(error));
}

OkGType ok_clipboard_get_type(void) {
    return (OkGType)gtk_clipboard_get_type();
}

OkGType ok_target_list_get_type(void) {
    return (OkGType)gtk_target_list_get_type();
}

OkGType ok_selection_data_get_type(void) {
    return (OkGType)gtk_selection_data_get_type();
}

OkGType ok_target_entry_get_type(void) {
    return (OkGType)gtk_target_entry_get_type();
}

OkClipboard * ok_clipboard_get(OkGdkAtom selection) {
    return (OkClipboard *)gtk_clipboard_get((GdkAtom)(selection));
}

OkClipboard * ok_clipboard_get_for_display(OkGdkDisplay * display, OkGdkAtom selection) {
    return (OkClipboard *)gtk_clipboard_get_for_display((GdkDisplay *)(display), (GdkAtom)(selection));
}

OkClipboard * ok_clipboard_get_default(OkGdkDisplay * display) {
    return (OkClipboard *)gtk_clipboard_get_default((GdkDisplay *)(display));
}

OkGdkDisplay * ok_clipboard_get_display(OkClipboard * clipboard) {
    return (OkGdkDisplay *)gtk_clipboard_get_display((GtkClipboard *)(clipboard));
}

OkGdkAtom ok_clipboard_get_selection(OkClipboard * clipboard) {
    return (OkGdkAtom)gtk_clipboard_get_selection((GtkClipboard *)(clipboard));
}

int ok_clipboard_set_with_data(OkClipboard * clipboard, const OkTargetEntry * targets, unsigned int n_targets, OkClipboardGetFunc get_func, OkClipboardClearFunc clear_func, void * user_data) {
    return (int)gtk_clipboard_set_with_data((GtkClipboard *)(clipboard), (const GtkTargetEntry *)(targets), (guint)(n_targets), (GtkClipboardGetFunc)(get_func), (GtkClipboardClearFunc)(clear_func), (gpointer)(user_data));
}

int ok_clipboard_set_with_owner(OkClipboard * clipboard, const OkTargetEntry * targets, unsigned int n_targets, OkClipboardGetFunc get_func, OkClipboardClearFunc clear_func, OkGObject * owner) {
    return (int)gtk_clipboard_set_with_owner((GtkClipboard *)(clipboard), (const GtkTargetEntry *)(targets), (guint)(n_targets), (GtkClipboardGetFunc)(get_func), (GtkClipboardClearFunc)(clear_func), (GObject *)(owner));
}

OkGObject * ok_clipboard_get_owner(OkClipboard * clipboard) {
    return (OkGObject *)gtk_clipboard_get_owner((GtkClipboard *)(clipboard));
}

void ok_clipboard_clear(OkClipboard * clipboard) {
    gtk_clipboard_clear((GtkClipboard *)(clipboard));
}

void ok_clipboard_set_text(OkClipboard * clipboard, const char * text, int len) {
    gtk_clipboard_set_text((GtkClipboard *)(clipboard), (const gchar *)(text), (gint)(len));
}

void ok_clipboard_set_image(OkClipboard * clipboard, OkGdkPixbuf * pixbuf) {
    gtk_clipboard_set_image((GtkClipboard *)(clipboard), (GdkPixbuf *)(pixbuf));
}

void ok_clipboard_request_contents(OkClipboard * clipboard, OkGdkAtom target, OkClipboardReceivedFunc callback, void * user_data) {
    gtk_clipboard_request_contents((GtkClipboard *)(clipboard), (GdkAtom)(target), (GtkClipboardReceivedFunc)(callback), (gpointer)(user_data));
}

void ok_clipboard_request_text(OkClipboard * clipboard, OkClipboardTextReceivedFunc callback, void * user_data) {
    gtk_clipboard_request_text((GtkClipboard *)(clipboard), (GtkClipboardTextReceivedFunc)(callback), (gpointer)(user_data));
}

void ok_clipboard_request_rich_text(OkClipboard * clipboard, OkTextBuffer * buffer, OkClipboardRichTextReceivedFunc callback, void * user_data) {
    gtk_clipboard_request_rich_text((GtkClipboard *)(clipboard), (GtkTextBuffer *)(buffer), (GtkClipboardRichTextReceivedFunc)(callback), (gpointer)(user_data));
}

void ok_clipboard_request_image(OkClipboard * clipboard, OkClipboardImageReceivedFunc callback, void * user_data) {
    gtk_clipboard_request_image((GtkClipboard *)(clipboard), (GtkClipboardImageReceivedFunc)(callback), (gpointer)(user_data));
}

void ok_clipboard_request_uris(OkClipboard * clipboard, OkClipboardURIReceivedFunc callback, void * user_data) {
    gtk_clipboard_request_uris((GtkClipboard *)(clipboard), (GtkClipboardURIReceivedFunc)(callback), (gpointer)(user_data));
}

void ok_clipboard_request_targets(OkClipboard * clipboard, OkClipboardTargetsReceivedFunc callback, void * user_data) {
    gtk_clipboard_request_targets((GtkClipboard *)(clipboard), (GtkClipboardTargetsReceivedFunc)(callback), (gpointer)(user_data));
}

OkSelectionData * ok_clipboard_wait_for_contents(OkClipboard * clipboard, OkGdkAtom target) {
    return (OkSelectionData *)gtk_clipboard_wait_for_contents((GtkClipboard *)(clipboard), (GdkAtom)(target));
}

char * ok_clipboard_wait_for_text(OkClipboard * clipboard) {
    return (char *)gtk_clipboard_wait_for_text((GtkClipboard *)(clipboard));
}

unsigned char * ok_clipboard_wait_for_rich_text(OkClipboard * clipboard, OkTextBuffer * buffer, OkGdkAtom * format, size_t * length) {
    return (unsigned char *)gtk_clipboard_wait_for_rich_text((GtkClipboard *)(clipboard), (GtkTextBuffer *)(buffer), (GdkAtom *)(format), (gsize *)(length));
}

OkGdkPixbuf * ok_clipboard_wait_for_image(OkClipboard * clipboard) {
    return (OkGdkPixbuf *)gtk_clipboard_wait_for_image((GtkClipboard *)(clipboard));
}

char ** ok_clipboard_wait_for_uris(OkClipboard * clipboard) {
    return (char **)gtk_clipboard_wait_for_uris((GtkClipboard *)(clipboard));
}

int ok_clipboard_wait_for_targets(OkClipboard * clipboard, OkGdkAtom ** targets, int * n_targets) {
    return (int)gtk_clipboard_wait_for_targets((GtkClipboard *)(clipboard), (GdkAtom **)(targets), (gint *)(n_targets));
}

int ok_clipboard_wait_is_text_available(OkClipboard * clipboard) {
    return (int)gtk_clipboard_wait_is_text_available((GtkClipboard *)(clipboard));
}

int ok_clipboard_wait_is_rich_text_available(OkClipboard * clipboard, OkTextBuffer * buffer) {
    return (int)gtk_clipboard_wait_is_rich_text_available((GtkClipboard *)(clipboard), (GtkTextBuffer *)(buffer));
}

int ok_clipboard_wait_is_image_available(OkClipboard * clipboard) {
    return (int)gtk_clipboard_wait_is_image_available((GtkClipboard *)(clipboard));
}

int ok_clipboard_wait_is_uris_available(OkClipboard * clipboard) {
    return (int)gtk_clipboard_wait_is_uris_available((GtkClipboard *)(clipboard));
}

int ok_clipboard_wait_is_target_available(OkClipboard * clipboard, OkGdkAtom target) {
    return (int)gtk_clipboard_wait_is_target_available((GtkClipboard *)(clipboard), (GdkAtom)(target));
}

void ok_clipboard_set_can_store(OkClipboard * clipboard, const OkTargetEntry * targets, int n_targets) {
    gtk_clipboard_set_can_store((GtkClipboard *)(clipboard), (const GtkTargetEntry *)(targets), (gint)(n_targets));
}

void ok_clipboard_store(OkClipboard * clipboard) {
    gtk_clipboard_store((GtkClipboard *)(clipboard));
}

OkTargetList * ok_target_list_new(const OkTargetEntry * targets, unsigned int ntargets) {
    return (OkTargetList *)gtk_target_list_new((const GtkTargetEntry *)(targets), (guint)(ntargets));
}

OkTargetList * ok_target_list_ref(OkTargetList * list) {
    return (OkTargetList *)gtk_target_list_ref((GtkTargetList *)(list));
}

void ok_target_list_unref(OkTargetList * list) {
    gtk_target_list_unref((GtkTargetList *)(list));
}

void ok_target_list_add(OkTargetList * list, OkGdkAtom target, unsigned int flags, unsigned int info) {
    gtk_target_list_add((GtkTargetList *)(list), (GdkAtom)(target), (guint)(flags), (guint)(info));
}

void ok_target_list_add_text_targets(OkTargetList * list, unsigned int info) {
    gtk_target_list_add_text_targets((GtkTargetList *)(list), (guint)(info));
}

void ok_target_list_add_rich_text_targets(OkTargetList * list, unsigned int info, int deserializable, OkTextBuffer * buffer) {
    gtk_target_list_add_rich_text_targets((GtkTargetList *)(list), (guint)(info), (gboolean)(deserializable), (GtkTextBuffer *)(buffer));
}

void ok_target_list_add_image_targets(OkTargetList * list, unsigned int info, int writable) {
    gtk_target_list_add_image_targets((GtkTargetList *)(list), (guint)(info), (gboolean)(writable));
}

void ok_target_list_add_uri_targets(OkTargetList * list, unsigned int info) {
    gtk_target_list_add_uri_targets((GtkTargetList *)(list), (guint)(info));
}

void ok_target_list_add_table(OkTargetList * list, const OkTargetEntry * targets, unsigned int ntargets) {
    gtk_target_list_add_table((GtkTargetList *)(list), (const GtkTargetEntry *)(targets), (guint)(ntargets));
}

void ok_target_list_remove(OkTargetList * list, OkGdkAtom target) {
    gtk_target_list_remove((GtkTargetList *)(list), (GdkAtom)(target));
}

int ok_target_list_find(OkTargetList * list, OkGdkAtom target, unsigned int * info) {
    return (int)gtk_target_list_find((GtkTargetList *)(list), (GdkAtom)(target), (guint *)(info));
}

OkTargetEntry * ok_target_table_new_from_list(OkTargetList * list, int * n_targets) {
    return (OkTargetEntry *)gtk_target_table_new_from_list((GtkTargetList *)(list), (gint *)(n_targets));
}

void ok_target_table_free(OkTargetEntry * targets, int n_targets) {
    gtk_target_table_free((GtkTargetEntry *)(targets), (gint)(n_targets));
}

OkTargetEntry * ok_target_entry_new(const char * target, unsigned int flags, unsigned int info) {
    return (OkTargetEntry *)gtk_target_entry_new((const gchar *)(target), (guint)(flags), (guint)(info));
}

OkTargetEntry * ok_target_entry_copy(OkTargetEntry * data) {
    return (OkTargetEntry *)gtk_target_entry_copy((GtkTargetEntry *)(data));
}

void ok_target_entry_free(OkTargetEntry * data) {
    gtk_target_entry_free((GtkTargetEntry *)(data));
}

int ok_targets_include_text(OkGdkAtom * targets, int n_targets) {
    return (int)gtk_targets_include_text((GdkAtom *)(targets), (gint)(n_targets));
}

int ok_targets_include_rich_text(OkGdkAtom * targets, int n_targets, OkTextBuffer * buffer) {
    return (int)gtk_targets_include_rich_text((GdkAtom *)(targets), (gint)(n_targets), (GtkTextBuffer *)(buffer));
}

int ok_targets_include_image(OkGdkAtom * targets, int n_targets, int writable) {
    return (int)gtk_targets_include_image((GdkAtom *)(targets), (gint)(n_targets), (gboolean)(writable));
}

int ok_targets_include_uri(OkGdkAtom * targets, int n_targets) {
    return (int)gtk_targets_include_uri((GdkAtom *)(targets), (gint)(n_targets));
}

int ok_selection_owner_set(OkWidget * widget, OkGdkAtom selection, unsigned int time_) {
    return (int)gtk_selection_owner_set((GtkWidget *)(widget), (GdkAtom)(selection), (guint32)(time_));
}

int ok_selection_owner_set_for_display(OkGdkDisplay * display, OkWidget * widget, OkGdkAtom selection, unsigned int time_) {
    return (int)gtk_selection_owner_set_for_display((GdkDisplay *)(display), (GtkWidget *)(widget), (GdkAtom)(selection), (guint32)(time_));
}

void ok_selection_add_target(OkWidget * widget, OkGdkAtom selection, OkGdkAtom target, unsigned int info) {
    gtk_selection_add_target((GtkWidget *)(widget), (GdkAtom)(selection), (GdkAtom)(target), (guint)(info));
}

void ok_selection_add_targets(OkWidget * widget, OkGdkAtom selection, const OkTargetEntry * targets, unsigned int ntargets) {
    gtk_selection_add_targets((GtkWidget *)(widget), (GdkAtom)(selection), (const GtkTargetEntry *)(targets), (guint)(ntargets));
}

void ok_selection_clear_targets(OkWidget * widget, OkGdkAtom selection) {
    gtk_selection_clear_targets((GtkWidget *)(widget), (GdkAtom)(selection));
}

int ok_selection_convert(OkWidget * widget, OkGdkAtom selection, OkGdkAtom target, unsigned int time_) {
    return (int)gtk_selection_convert((GtkWidget *)(widget), (GdkAtom)(selection), (GdkAtom)(target), (guint32)(time_));
}

void ok_selection_remove_all(OkWidget * widget) {
    gtk_selection_remove_all((GtkWidget *)(widget));
}

OkGdkAtom ok_selection_data_get_selection(const OkSelectionData * selection_data) {
    return (OkGdkAtom)gtk_selection_data_get_selection((const GtkSelectionData *)(selection_data));
}

OkGdkAtom ok_selection_data_get_target(const OkSelectionData * selection_data) {
    return (OkGdkAtom)gtk_selection_data_get_target((const GtkSelectionData *)(selection_data));
}

OkGdkAtom ok_selection_data_get_data_type(const OkSelectionData * selection_data) {
    return (OkGdkAtom)gtk_selection_data_get_data_type((const GtkSelectionData *)(selection_data));
}

int ok_selection_data_get_format(const OkSelectionData * selection_data) {
    return (int)gtk_selection_data_get_format((const GtkSelectionData *)(selection_data));
}

const unsigned char * ok_selection_data_get_data(const OkSelectionData * selection_data) {
    return (const unsigned char *)gtk_selection_data_get_data((const GtkSelectionData *)(selection_data));
}

int ok_selection_data_get_length(const OkSelectionData * selection_data) {
    return (int)gtk_selection_data_get_length((const GtkSelectionData *)(selection_data));
}

const unsigned char * ok_selection_data_get_data_with_length(const OkSelectionData * selection_data, int * length) {
    return (const unsigned char *)gtk_selection_data_get_data_with_length((const GtkSelectionData *)(selection_data), (gint *)(length));
}

OkGdkDisplay * ok_selection_data_get_display(const OkSelectionData * selection_data) {
    return (OkGdkDisplay *)gtk_selection_data_get_display((const GtkSelectionData *)(selection_data));
}

void ok_selection_data_set(OkSelectionData * selection_data, OkGdkAtom type, int format, const unsigned char * data, int length) {
    gtk_selection_data_set((GtkSelectionData *)(selection_data), (GdkAtom)(type), (gint)(format), (const guchar *)(data), (gint)(length));
}

int ok_selection_data_set_text(OkSelectionData * selection_data, const char * str, int len) {
    return (int)gtk_selection_data_set_text((GtkSelectionData *)(selection_data), (const gchar *)(str), (gint)(len));
}

unsigned char * ok_selection_data_get_text(const OkSelectionData * selection_data) {
    return (unsigned char *)gtk_selection_data_get_text((const GtkSelectionData *)(selection_data));
}

int ok_selection_data_set_pixbuf(OkSelectionData * selection_data, OkGdkPixbuf * pixbuf) {
    return (int)gtk_selection_data_set_pixbuf((GtkSelectionData *)(selection_data), (GdkPixbuf *)(pixbuf));
}

OkGdkPixbuf * ok_selection_data_get_pixbuf(const OkSelectionData * selection_data) {
    return (OkGdkPixbuf *)gtk_selection_data_get_pixbuf((const GtkSelectionData *)(selection_data));
}

int ok_selection_data_set_uris(OkSelectionData * selection_data, char ** uris) {
    return (int)gtk_selection_data_set_uris((GtkSelectionData *)(selection_data), (gchar **)(uris));
}

char ** ok_selection_data_get_uris(const OkSelectionData * selection_data) {
    return (char **)gtk_selection_data_get_uris((const GtkSelectionData *)(selection_data));
}

int ok_selection_data_get_targets(const OkSelectionData * selection_data, OkGdkAtom ** targets, int * n_atoms) {
    return (int)gtk_selection_data_get_targets((const GtkSelectionData *)(selection_data), (GdkAtom **)(targets), (gint *)(n_atoms));
}

int ok_selection_data_targets_include_text(const OkSelectionData * selection_data) {
    return (int)gtk_selection_data_targets_include_text((const GtkSelectionData *)(selection_data));
}

int ok_selection_data_targets_include_rich_text(const OkSelectionData * selection_data, OkTextBuffer * buffer) {
    return (int)gtk_selection_data_targets_include_rich_text((const GtkSelectionData *)(selection_data), (GtkTextBuffer *)(buffer));
}

int ok_selection_data_targets_include_image(const OkSelectionData * selection_data, int writable) {
    return (int)gtk_selection_data_targets_include_image((const GtkSelectionData *)(selection_data), (gboolean)(writable));
}

int ok_selection_data_targets_include_uri(const OkSelectionData * selection_data) {
    return (int)gtk_selection_data_targets_include_uri((const GtkSelectionData *)(selection_data));
}

OkSelectionData * ok_selection_data_copy(const OkSelectionData * data) {
    return (OkSelectionData *)gtk_selection_data_copy((const GtkSelectionData *)(data));
}

void ok_selection_data_free(OkSelectionData * data) {
    gtk_selection_data_free((GtkSelectionData *)(data));
}

OkGType ok_widget_get_type(void) {
    return (OkGType)gtk_widget_get_type();
}

OkGType ok_requisition_get_type(void) {
    return (OkGType)gtk_requisition_get_type();
}

OkRequisition * ok_requisition_new(void) {
    return (OkRequisition *)gtk_requisition_new();
}

OkRequisition * ok_requisition_copy(const OkRequisition * requisition) {
    return (OkRequisition *)gtk_requisition_copy((const GtkRequisition *)(requisition));
}

void ok_requisition_free(OkRequisition * requisition) {
    gtk_requisition_free((GtkRequisition *)(requisition));
}

OkGtkAlign ok_widget_get_halign(OkWidget * widget) {
    return (OkGtkAlign)gtk_widget_get_halign((GtkWidget *)(widget));
}

OkGtkAlign ok_widget_get_valign(OkWidget * widget) {
    return (OkGtkAlign)gtk_widget_get_valign((GtkWidget *)(widget));
}

int ok_widget_get_hexpand(OkWidget * widget) {
    return (int)gtk_widget_get_hexpand((GtkWidget *)(widget));
}

int ok_widget_get_vexpand(OkWidget * widget) {
    return (int)gtk_widget_get_vexpand((GtkWidget *)(widget));
}

int ok_widget_get_hexpand_set(OkWidget * widget) {
    return (int)gtk_widget_get_hexpand_set((GtkWidget *)(widget));
}

int ok_widget_get_vexpand_set(OkWidget * widget) {
    return (int)gtk_widget_get_vexpand_set((GtkWidget *)(widget));
}

void ok_widget_set_hexpand_set(OkWidget * widget, int set) {
    gtk_widget_set_hexpand_set((GtkWidget *)(widget), (gboolean)(set));
}

void ok_widget_set_vexpand_set(OkWidget * widget, int set) {
    gtk_widget_set_vexpand_set((GtkWidget *)(widget), (gboolean)(set));
}

int ok_widget_get_margin_start(OkWidget * widget) {
    return (int)gtk_widget_get_margin_start((GtkWidget *)(widget));
}

int ok_widget_get_margin_end(OkWidget * widget) {
    return (int)gtk_widget_get_margin_end((GtkWidget *)(widget));
}

int ok_widget_get_margin_top(OkWidget * widget) {
    return (int)gtk_widget_get_margin_top((GtkWidget *)(widget));
}

int ok_widget_get_margin_bottom(OkWidget * widget) {
    return (int)gtk_widget_get_margin_bottom((GtkWidget *)(widget));
}

int ok_widget_get_margin_left(OkWidget * widget) {
    return (int)gtk_widget_get_margin_left((GtkWidget *)(widget));
}

int ok_widget_get_margin_right(OkWidget * widget) {
    return (int)gtk_widget_get_margin_right((GtkWidget *)(widget));
}

double ok_widget_get_opacity(OkWidget * widget) {
    return (double)gtk_widget_get_opacity((GtkWidget *)(widget));
}

const char * ok_widget_get_name(OkWidget * widget) {
    return (const char *)gtk_widget_get_name((GtkWidget *)(widget));
}

void ok_widget_set_tooltip_markup(OkWidget * widget, const char * markup) {
    gtk_widget_set_tooltip_markup((GtkWidget *)(widget), (const gchar *)(markup));
}

const char * ok_widget_get_tooltip_text(OkWidget * widget) {
    return (const char *)gtk_widget_get_tooltip_text((GtkWidget *)(widget));
}

const char * ok_widget_get_tooltip_markup(OkWidget * widget) {
    return (const char *)gtk_widget_get_tooltip_markup((GtkWidget *)(widget));
}

int ok_widget_get_has_tooltip(OkWidget * widget) {
    return (int)gtk_widget_get_has_tooltip((GtkWidget *)(widget));
}

void ok_widget_set_has_tooltip(OkWidget * widget, int has_tooltip) {
    gtk_widget_set_has_tooltip((GtkWidget *)(widget), (gboolean)(has_tooltip));
}

OkWidget * ok_widget_get_tooltip_window(OkWidget * widget) {
    return (OkWidget *)gtk_widget_get_tooltip_window((GtkWidget *)(widget));
}

void ok_widget_set_tooltip_window(OkWidget * widget, OkWidget * custom_window) {
    gtk_widget_set_tooltip_window((GtkWidget *)(widget), (GtkWindow *)(custom_window));
}

void ok_widget_trigger_tooltip_query(OkWidget * widget) {
    gtk_widget_trigger_tooltip_query((GtkWidget *)(widget));
}

int ok_widget_get_child_visible(OkWidget * widget) {
    return (int)gtk_widget_get_child_visible((GtkWidget *)(widget));
}

void ok_widget_set_child_visible(OkWidget * widget, int is_visible) {
    gtk_widget_set_child_visible((GtkWidget *)(widget), (gboolean)(is_visible));
}

int ok_widget_get_no_show_all(OkWidget * widget) {
    return (int)gtk_widget_get_no_show_all((GtkWidget *)(widget));
}

int ok_widget_get_can_default(OkWidget * widget) {
    return (int)gtk_widget_get_can_default((GtkWidget *)(widget));
}

int ok_widget_get_receives_default(OkWidget * widget) {
    return (int)gtk_widget_get_receives_default((GtkWidget *)(widget));
}

void ok_widget_set_receives_default(OkWidget * widget, int receives_default) {
    gtk_widget_set_receives_default((GtkWidget *)(widget), (gboolean)(receives_default));
}

int ok_widget_has_default(OkWidget * widget) {
    return (int)gtk_widget_has_default((GtkWidget *)(widget));
}

int ok_widget_get_app_paintable(OkWidget * widget) {
    return (int)gtk_widget_get_app_paintable((GtkWidget *)(widget));
}

int ok_widget_get_focus_on_click(OkWidget * widget) {
    return (int)gtk_widget_get_focus_on_click((GtkWidget *)(widget));
}

OkTextDirection ok_widget_get_default_direction(void) {
    return (OkTextDirection)gtk_widget_get_default_direction();
}

void ok_widget_set_default_direction(OkTextDirection dir) {
    gtk_widget_set_default_direction((GtkTextDirection)(dir));
}

OkTextDirection ok_widget_get_direction(OkWidget * widget) {
    return (OkTextDirection)gtk_widget_get_direction((GtkWidget *)(widget));
}

OkStateFlags ok_widget_get_state_flags(OkWidget * widget) {
    return (OkStateFlags)gtk_widget_get_state_flags((GtkWidget *)(widget));
}

void ok_widget_set_state_flags(OkWidget * widget, OkStateFlags flags, int clear) {
    gtk_widget_set_state_flags((GtkWidget *)(widget), (GtkStateFlags)(flags), (gboolean)(clear));
}

void ok_widget_unset_state_flags(OkWidget * widget, OkStateFlags flags) {
    gtk_widget_unset_state_flags((GtkWidget *)(widget), (GtkStateFlags)(flags));
}

OkStateType ok_widget_get_state(OkWidget * widget) {
    return (OkStateType)gtk_widget_get_state((GtkWidget *)(widget));
}

void ok_widget_set_state(OkWidget * widget, OkStateType state) {
    gtk_widget_set_state((GtkWidget *)(widget), (GtkStateType)(state));
}

int ok_widget_get_events(OkWidget * widget) {
    return (int)gtk_widget_get_events((GtkWidget *)(widget));
}

OkGdkEventMask ok_widget_get_device_events(OkWidget * widget, OkGdkDevice * device) {
    return (OkGdkEventMask)gtk_widget_get_device_events((GtkWidget *)(widget), (GdkDevice *)(device));
}

void ok_widget_set_device_events(OkWidget * widget, OkGdkDevice * device, OkGdkEventMask events) {
    gtk_widget_set_device_events((GtkWidget *)(widget), (GdkDevice *)(device), (GdkEventMask)(events));
}

void ok_widget_add_device_events(OkWidget * widget, OkGdkDevice * device, OkGdkEventMask events) {
    gtk_widget_add_device_events((GtkWidget *)(widget), (GdkDevice *)(device), (GdkEventMask)(events));
}

int ok_widget_get_device_enabled(OkWidget * widget, OkGdkDevice * device) {
    return (int)gtk_widget_get_device_enabled((GtkWidget *)(widget), (GdkDevice *)(device));
}

void ok_widget_set_device_enabled(OkWidget * widget, OkGdkDevice * device, int enabled) {
    gtk_widget_set_device_enabled((GtkWidget *)(widget), (GdkDevice *)(device), (gboolean)(enabled));
}

int ok_widget_get_realized(OkWidget * widget) {
    return (int)gtk_widget_get_realized((GtkWidget *)(widget));
}

int ok_widget_get_mapped(OkWidget * widget) {
    return (int)gtk_widget_get_mapped((GtkWidget *)(widget));
}

void ok_widget_set_mapped(OkWidget * widget, int mapped) {
    gtk_widget_set_mapped((GtkWidget *)(widget), (gboolean)(mapped));
}

int ok_widget_is_drawable(OkWidget * widget) {
    return (int)gtk_widget_is_drawable((GtkWidget *)(widget));
}

int ok_widget_is_toplevel(OkWidget * widget) {
    return (int)gtk_widget_is_toplevel((GtkWidget *)(widget));
}

int ok_widget_is_composited(OkWidget * widget) {
    return (int)gtk_widget_is_composited((GtkWidget *)(widget));
}

int ok_widget_in_destruction(OkWidget * widget) {
    return (int)gtk_widget_in_destruction((GtkWidget *)(widget));
}

int ok_widget_get_support_multidevice(OkWidget * widget) {
    return (int)gtk_widget_get_support_multidevice((GtkWidget *)(widget));
}

void ok_widget_set_support_multidevice(OkWidget * widget, int support_multidevice) {
    gtk_widget_set_support_multidevice((GtkWidget *)(widget), (gboolean)(support_multidevice));
}

int ok_widget_get_double_buffered(OkWidget * widget) {
    return (int)gtk_widget_get_double_buffered((GtkWidget *)(widget));
}

int ok_widget_get_has_window(OkWidget * widget) {
    return (int)gtk_widget_get_has_window((GtkWidget *)(widget));
}

int ok_widget_get_redraw_on_allocate(OkWidget * widget) {
    return (int)gtk_widget_get_redraw_on_allocate((GtkWidget *)(widget));
}

void ok_widget_set_redraw_on_allocate(OkWidget * widget, int redraw) {
    gtk_widget_set_redraw_on_allocate((GtkWidget *)(widget), (gboolean)(redraw));
}

void ok_widget_map(OkWidget * widget) {
    gtk_widget_map((GtkWidget *)(widget));
}

void ok_widget_unmap(OkWidget * widget) {
    gtk_widget_unmap((GtkWidget *)(widget));
}

void ok_widget_unrealize(OkWidget * widget) {
    gtk_widget_unrealize((GtkWidget *)(widget));
}

int ok_widget_get_scale_factor(OkWidget * widget) {
    return (int)gtk_widget_get_scale_factor((GtkWidget *)(widget));
}

OkGdkDisplay * ok_widget_get_display(OkWidget * widget) {
    return (OkGdkDisplay *)gtk_widget_get_display((GtkWidget *)(widget));
}

OkGdkScreen * ok_widget_get_screen(OkWidget * widget) {
    return (OkGdkScreen *)gtk_widget_get_screen((GtkWidget *)(widget));
}

OkSettings * ok_widget_get_settings(OkWidget * widget) {
    return (OkSettings *)gtk_widget_get_settings((GtkWidget *)(widget));
}

OkGdkVisual * ok_widget_get_visual(OkWidget * widget) {
    return (OkGdkVisual *)gtk_widget_get_visual((GtkWidget *)(widget));
}

void ok_widget_set_visual(OkWidget * widget, OkGdkVisual * visual) {
    gtk_widget_set_visual((GtkWidget *)(widget), (GdkVisual *)(visual));
}

int ok_widget_has_screen(OkWidget * widget) {
    return (int)gtk_widget_has_screen((GtkWidget *)(widget));
}

OkGdkWindow * ok_widget_get_parent_window(OkWidget * widget) {
    return (OkGdkWindow *)gtk_widget_get_parent_window((GtkWidget *)(widget));
}

OkGdkWindow * ok_widget_get_root_window(OkWidget * widget) {
    return (OkGdkWindow *)gtk_widget_get_root_window((GtkWidget *)(widget));
}

void ok_widget_set_window(OkWidget * widget, OkGdkWindow * window) {
    gtk_widget_set_window((GtkWidget *)(widget), (GdkWindow *)(window));
}

OkClipboard * ok_widget_get_clipboard(OkWidget * widget, OkGdkAtom selection) {
    return (OkClipboard *)gtk_widget_get_clipboard((GtkWidget *)(widget), (GdkAtom)(selection));
}

OkGdkFrameClock * ok_widget_get_frame_clock(OkWidget * widget) {
    return (OkGdkFrameClock *)gtk_widget_get_frame_clock((GtkWidget *)(widget));
}

OkGdkModifierType ok_widget_get_modifier_mask(OkWidget * widget, OkGdkModifierTypeIntent intent) {
    return (OkGdkModifierType)gtk_widget_get_modifier_mask((GtkWidget *)(widget), (GdkModifierTypeIntent)(intent));
}

void ok_widget_get_pointer(OkWidget * widget, int * x, int * y) {
    gtk_widget_get_pointer((GtkWidget *)(widget), (gint *)(x), (gint *)(y));
}

int ok_widget_get_preferred_size(OkWidget * widget, OkRequisition * minimum_size, OkRequisition * natural_size) {
    return (int)gtk_widget_get_preferred_size((GtkWidget *)(widget), (GtkRequisition *)(minimum_size), (GtkRequisition *)(natural_size));
}

void ok_widget_get_preferred_width_for_height(OkWidget * widget, int height, int * minimum_width, int * natural_width) {
    gtk_widget_get_preferred_width_for_height((GtkWidget *)(widget), (gint)(height), (gint *)(minimum_width), (gint *)(natural_width));
}

void ok_widget_get_preferred_height_for_width(OkWidget * widget, int width, int * minimum_height, int * natural_height) {
    gtk_widget_get_preferred_height_for_width((GtkWidget *)(widget), (gint)(width), (gint *)(minimum_height), (gint *)(natural_height));
}

void ok_widget_get_preferred_height_and_baseline_for_width(OkWidget * widget, int width, int * minimum_height, int * natural_height, int * minimum_baseline, int * natural_baseline) {
    gtk_widget_get_preferred_height_and_baseline_for_width((GtkWidget *)(widget), (gint)(width), (gint *)(minimum_height), (gint *)(natural_height), (gint *)(minimum_baseline), (gint *)(natural_baseline));
}

OkSizeRequestMode ok_widget_get_request_mode(OkWidget * widget) {
    return (OkSizeRequestMode)gtk_widget_get_request_mode((GtkWidget *)(widget));
}

void ok_widget_get_child_requisition(OkWidget * widget, OkRequisition * requisition) {
    gtk_widget_get_child_requisition((GtkWidget *)(widget), (GtkRequisition *)(requisition));
}

void ok_widget_size_request(OkWidget * widget, OkRequisition * requisition) {
    gtk_widget_size_request((GtkWidget *)(widget), (GtkRequisition *)(requisition));
}

int ok_widget_get_allocated_baseline(OkWidget * widget) {
    return (int)gtk_widget_get_allocated_baseline((GtkWidget *)(widget));
}

void ok_widget_get_allocated_size(OkWidget * widget, OkAllocation * allocation, int * baseline) {
    gtk_widget_get_allocated_size((GtkWidget *)(widget), (GtkAllocation *)(allocation), (gint *)(baseline));
}

void ok_widget_set_allocation(OkWidget * widget, const OkAllocation * allocation) {
    gtk_widget_set_allocation((GtkWidget *)(widget), (const GtkAllocation *)(allocation));
}

void ok_widget_get_clip(OkWidget * widget, OkGdkRectangle * clip) {
    gtk_widget_get_clip((GtkWidget *)(widget), (GdkRectangle *)(clip));
}

void ok_widget_set_clip(OkWidget * widget, const OkGdkRectangle * clip) {
    gtk_widget_set_clip((GtkWidget *)(widget), (const GdkRectangle *)(clip));
}

int ok_widget_intersect(OkWidget * widget, const OkGdkRectangle * area, OkGdkRectangle * intersection) {
    return (int)gtk_widget_intersect((GtkWidget *)(widget), (const GdkRectangle *)(area), (GdkRectangle *)(intersection));
}

int ok_widget_translate_coordinates(OkWidget * src_widget, OkWidget * dest_widget, double src_x, double src_y, double * dest_x, double * dest_y) {
    return (int)gtk_widget_translate_coordinates((GtkWidget *)(src_widget), (GtkWidget *)(dest_widget), (gdouble)(src_x), (gdouble)(src_y), (gdouble *)(dest_x), (gdouble *)(dest_y));
}

int ok_widget_is_ancestor(OkWidget * widget, OkWidget * ancestor) {
    return (int)gtk_widget_is_ancestor((GtkWidget *)(widget), (GtkWidget *)(ancestor));
}

void ok_widget_queue_draw_area(OkWidget * widget, int x, int y, int width, int height) {
    gtk_widget_queue_draw_area((GtkWidget *)(widget), (gint)(x), (gint)(y), (gint)(width), (gint)(height));
}

void ok_widget_queue_draw_region(OkWidget * widget, const OkCairoRegion * region) {
    gtk_widget_queue_draw_region((GtkWidget *)(widget), (const cairo_region_t *)(region));
}

void ok_widget_queue_allocate(OkWidget * widget) {
    gtk_widget_queue_allocate((GtkWidget *)(widget));
}

void ok_widget_queue_resize_no_redraw(OkWidget * widget) {
    gtk_widget_queue_resize_no_redraw((GtkWidget *)(widget));
}

void ok_widget_queue_compute_expand(OkWidget * widget) {
    gtk_widget_queue_compute_expand((GtkWidget *)(widget));
}

void ok_widget_freeze_child_notify(OkWidget * widget) {
    gtk_widget_freeze_child_notify((GtkWidget *)(widget));
}

void ok_widget_thaw_child_notify(OkWidget * widget) {
    gtk_widget_thaw_child_notify((GtkWidget *)(widget));
}

void ok_widget_child_notify(OkWidget * widget, const char * child_property) {
    gtk_widget_child_notify((GtkWidget *)(widget), (const gchar *)(child_property));
}

int ok_widget_activate(OkWidget * widget) {
    return (int)gtk_widget_activate((GtkWidget *)(widget));
}

int ok_widget_can_activate_accel(OkWidget * widget, unsigned int signal_id) {
    return (int)gtk_widget_can_activate_accel((GtkWidget *)(widget), (guint)(signal_id));
}

int ok_widget_child_focus(OkWidget * widget, OkDirectionType direction) {
    return (int)gtk_widget_child_focus((GtkWidget *)(widget), (GtkDirectionType)(direction));
}

int ok_widget_keynav_failed(OkWidget * widget, OkDirectionType direction) {
    return (int)gtk_widget_keynav_failed((GtkWidget *)(widget), (GtkDirectionType)(direction));
}

int ok_widget_mnemonic_activate(OkWidget * widget, int group_cycling) {
    return (int)gtk_widget_mnemonic_activate((GtkWidget *)(widget), (gboolean)(group_cycling));
}

void ok_widget_error_bell(OkWidget * widget) {
    gtk_widget_error_bell((GtkWidget *)(widget));
}

int ok_widget_has_focus(OkWidget * widget) {
    return (int)gtk_widget_has_focus((GtkWidget *)(widget));
}

int ok_widget_is_focus(OkWidget * widget) {
    return (int)gtk_widget_is_focus((GtkWidget *)(widget));
}

int ok_widget_has_grab(OkWidget * widget) {
    return (int)gtk_widget_has_grab((GtkWidget *)(widget));
}

int ok_widget_has_visible_focus(OkWidget * widget) {
    return (int)gtk_widget_has_visible_focus((GtkWidget *)(widget));
}

int ok_widget_event(OkWidget * widget, OkGdkEvent * event) {
    return (int)gtk_widget_event((GtkWidget *)(widget), (GdkEvent *)(event));
}

int ok_widget_send_expose(OkWidget * widget, OkGdkEvent * event) {
    return (int)gtk_widget_send_expose((GtkWidget *)(widget), (GdkEvent *)(event));
}

int ok_widget_send_focus_change(OkWidget * widget, OkGdkEvent * event) {
    return (int)gtk_widget_send_focus_change((GtkWidget *)(widget), (GdkEvent *)(event));
}

void ok_widget_destroyed(OkWidget * widget, OkWidget ** widget_pointer) {
    gtk_widget_destroyed((GtkWidget *)(widget), (GtkWidget **)(widget_pointer));
}

OkPangoContext * ok_widget_create_pango_context(OkWidget * widget) {
    return (OkPangoContext *)gtk_widget_create_pango_context((GtkWidget *)(widget));
}

OkPangoLayout * ok_widget_create_pango_layout(OkWidget * widget, const char * text) {
    return (OkPangoLayout *)gtk_widget_create_pango_layout((GtkWidget *)(widget), (const gchar *)(text));
}

OkPangoContext * ok_widget_get_pango_context(OkWidget * widget) {
    return (OkPangoContext *)gtk_widget_get_pango_context((GtkWidget *)(widget));
}

OkPangoFontMap * ok_widget_get_font_map(OkWidget * widget) {
    return (OkPangoFontMap *)gtk_widget_get_font_map((GtkWidget *)(widget));
}

void ok_widget_set_font_map(OkWidget * widget, OkPangoFontMap * font_map) {
    gtk_widget_set_font_map((GtkWidget *)(widget), (PangoFontMap *)(font_map));
}

OkWidgetPath * ok_widget_get_path(OkWidget * widget) {
    return (OkWidgetPath *)gtk_widget_get_path((GtkWidget *)(widget));
}

void ok_widget_reset_style(OkWidget * widget) {
    gtk_widget_reset_style((GtkWidget *)(widget));
}

void ok_widget_style_get_property(OkWidget * widget, const char * property, OkGValue * value) {
    gtk_widget_style_get_property((GtkWidget *)(widget), (const gchar *)(property), (GValue *)(value));
}

void ok_widget_override_cursor(OkWidget * widget, OkGdkCursor * cursor, OkGdkCursor * secondary_cursor) {
    gtk_widget_override_cursor((GtkWidget *)(widget), (GdkCursor *)(cursor), (GdkCursor *)(secondary_cursor));
}

void ok_widget_override_symbolic_color(OkWidget * widget, const char * name, const OkGdkRGBA * color) {
    gtk_widget_override_symbolic_color((GtkWidget *)(widget), (const gchar *)(name), (const GdkRGBA *)(color));
}

void ok_widget_set_accel_path(OkWidget * widget, const char * accel_path, OkAccelGroup * accel_group) {
    gtk_widget_set_accel_path((GtkWidget *)(widget), (const gchar *)(accel_path), (GtkAccelGroup *)(accel_group));
}

void ok_widget_register_window(OkWidget * widget, OkGdkWindow * window) {
    gtk_widget_register_window((GtkWidget *)(widget), (GdkWindow *)(window));
}

void ok_widget_unregister_window(OkWidget * widget, OkGdkWindow * window) {
    gtk_widget_unregister_window((GtkWidget *)(widget), (GdkWindow *)(window));
}

void ok_widget_input_shape_combine_region(OkWidget * widget, const OkCairoRegion * region) {
    gtk_widget_input_shape_combine_region((GtkWidget *)(widget), (const cairo_region_t *)(region));
}

void ok_widget_shape_combine_region(OkWidget * widget, const OkCairoRegion * region) {
    gtk_widget_shape_combine_region((GtkWidget *)(widget), (const cairo_region_t *)(region));
}

OkWidget * ok_widget_render_icon_pixbuf(OkWidget * widget, const char * stock_id, OkIconSize size) {
    return (OkWidget *)gtk_widget_render_icon_pixbuf((GtkWidget *)(widget), (const gchar *)(stock_id), (GtkIconSize)(size));
}

void ok_widget_push_composite_child(void) {
    gtk_widget_push_composite_child();
}

void ok_widget_pop_composite_child(void) {
    gtk_widget_pop_composite_child();
}

char * ok_widget_get_composite_name(OkWidget * widget) {
    return (char *)gtk_widget_get_composite_name((GtkWidget *)(widget));
}

void ok_widget_set_composite_name(OkWidget * widget, const char * name) {
    gtk_widget_set_composite_name((GtkWidget *)(widget), (const gchar *)(name));
}

OkGType ok_border_get_type(void) {
    return (OkGType)gtk_border_get_type();
}

OkBorder * ok_border_new(void) {
    return (OkBorder *)gtk_border_new();
}

OkBorder * ok_border_copy(const OkBorder * border_) {
    return (OkBorder *)gtk_border_copy((const GtkBorder *)(border_));
}

void ok_border_free(OkBorder * border_) {
    gtk_border_free((GtkBorder *)(border_));
}

OkGType ok_widget_path_get_type(void) {
    return (OkGType)gtk_widget_path_get_type();
}

OkWidgetPath * ok_widget_path_new(void) {
    return (OkWidgetPath *)gtk_widget_path_new();
}

OkWidgetPath * ok_widget_path_ref(OkWidgetPath * path) {
    return (OkWidgetPath *)gtk_widget_path_ref((GtkWidgetPath *)(path));
}

void ok_widget_path_unref(OkWidgetPath * path) {
    gtk_widget_path_unref((GtkWidgetPath *)(path));
}

OkWidgetPath * ok_widget_path_copy(const OkWidgetPath * path) {
    return (OkWidgetPath *)gtk_widget_path_copy((const GtkWidgetPath *)(path));
}

int ok_widget_path_length(const OkWidgetPath * path) {
    return (int)gtk_widget_path_length((const GtkWidgetPath *)(path));
}

void ok_widget_path_prepend_type(OkWidgetPath * path, OkGType type) {
    gtk_widget_path_prepend_type((GtkWidgetPath *)(path), (GType)(type));
}

int ok_widget_path_append_type(OkWidgetPath * path, OkGType type) {
    return (int)gtk_widget_path_append_type((GtkWidgetPath *)(path), (GType)(type));
}

int ok_widget_path_append_for_widget(OkWidgetPath * path, OkWidget * widget) {
    return (int)gtk_widget_path_append_for_widget((GtkWidgetPath *)(path), (GtkWidget *)(widget));
}

int ok_widget_path_append_with_siblings(OkWidgetPath * path, OkWidgetPath * siblings, unsigned int sibling_index) {
    return (int)gtk_widget_path_append_with_siblings((GtkWidgetPath *)(path), (GtkWidgetPath *)(siblings), (guint)(sibling_index));
}

int ok_widget_path_has_parent(const OkWidgetPath * path, OkGType type) {
    return (int)gtk_widget_path_has_parent((const GtkWidgetPath *)(path), (GType)(type));
}

int ok_widget_path_is_type(const OkWidgetPath * path, OkGType type) {
    return (int)gtk_widget_path_is_type((const GtkWidgetPath *)(path), (GType)(type));
}

OkGType ok_widget_path_get_object_type(const OkWidgetPath * path) {
    return (OkGType)gtk_widget_path_get_object_type((const GtkWidgetPath *)(path));
}

char * ok_widget_path_to_string(const OkWidgetPath * path) {
    return (char *)gtk_widget_path_to_string((const GtkWidgetPath *)(path));
}

int ok_widget_path_iter_has_name(const OkWidgetPath * path, int pos, const char * name) {
    return (int)gtk_widget_path_iter_has_name((const GtkWidgetPath *)(path), (gint)(pos), (const gchar *)(name));
}

int ok_widget_path_iter_has_qname(const OkWidgetPath * path, int pos, OkGQuark qname) {
    return (int)gtk_widget_path_iter_has_qname((const GtkWidgetPath *)(path), (gint)(pos), (GQuark)(qname));
}

int ok_widget_path_iter_has_class(const OkWidgetPath * path, int pos, const char * name) {
    return (int)gtk_widget_path_iter_has_class((const GtkWidgetPath *)(path), (gint)(pos), (const gchar *)(name));
}

int ok_widget_path_iter_has_qclass(const OkWidgetPath * path, int pos, OkGQuark qname) {
    return (int)gtk_widget_path_iter_has_qclass((const GtkWidgetPath *)(path), (gint)(pos), (GQuark)(qname));
}

int ok_widget_path_iter_has_region(const OkWidgetPath * path, int pos, const char * name, OkRegionFlags * flags) {
    return (int)gtk_widget_path_iter_has_region((const GtkWidgetPath *)(path), (gint)(pos), (const gchar *)(name), (GtkRegionFlags *)(flags));
}

int ok_widget_path_iter_has_qregion(const OkWidgetPath * path, int pos, OkGQuark qname, OkRegionFlags * flags) {
    return (int)gtk_widget_path_iter_has_qregion((const GtkWidgetPath *)(path), (gint)(pos), (GQuark)(qname), (GtkRegionFlags *)(flags));
}

OkGType ok_widget_path_iter_get_object_type(const OkWidgetPath * path, int pos) {
    return (OkGType)gtk_widget_path_iter_get_object_type((const GtkWidgetPath *)(path), (gint)(pos));
}

void ok_widget_path_iter_set_object_type(OkWidgetPath * path, int pos, OkGType type) {
    gtk_widget_path_iter_set_object_type((GtkWidgetPath *)(path), (gint)(pos), (GType)(type));
}

const char * ok_widget_path_iter_get_object_name(const OkWidgetPath * path, int pos) {
    return (const char *)gtk_widget_path_iter_get_object_name((const GtkWidgetPath *)(path), (gint)(pos));
}

void ok_widget_path_iter_set_object_name(OkWidgetPath * path, int pos, const char * name) {
    gtk_widget_path_iter_set_object_name((GtkWidgetPath *)(path), (gint)(pos), (const gchar *)(name));
}

const char * ok_widget_path_iter_get_name(const OkWidgetPath * path, int pos) {
    return (const char *)gtk_widget_path_iter_get_name((const GtkWidgetPath *)(path), (gint)(pos));
}

void ok_widget_path_iter_set_name(OkWidgetPath * path, int pos, const char * name) {
    gtk_widget_path_iter_set_name((GtkWidgetPath *)(path), (gint)(pos), (const gchar *)(name));
}

OkStateFlags ok_widget_path_iter_get_state(const OkWidgetPath * path, int pos) {
    return (OkStateFlags)gtk_widget_path_iter_get_state((const GtkWidgetPath *)(path), (gint)(pos));
}

void ok_widget_path_iter_set_state(OkWidgetPath * path, int pos, OkStateFlags state) {
    gtk_widget_path_iter_set_state((GtkWidgetPath *)(path), (gint)(pos), (GtkStateFlags)(state));
}

unsigned int ok_widget_path_iter_get_sibling_index(const OkWidgetPath * path, int pos) {
    return (unsigned int)gtk_widget_path_iter_get_sibling_index((const GtkWidgetPath *)(path), (gint)(pos));
}

const OkWidgetPath * ok_widget_path_iter_get_siblings(const OkWidgetPath * path, int pos) {
    return (const OkWidgetPath *)gtk_widget_path_iter_get_siblings((const GtkWidgetPath *)(path), (gint)(pos));
}

void ok_widget_path_iter_add_class(OkWidgetPath * path, int pos, const char * name) {
    gtk_widget_path_iter_add_class((GtkWidgetPath *)(path), (gint)(pos), (const gchar *)(name));
}

void ok_widget_path_iter_remove_class(OkWidgetPath * path, int pos, const char * name) {
    gtk_widget_path_iter_remove_class((GtkWidgetPath *)(path), (gint)(pos), (const gchar *)(name));
}

void ok_widget_path_iter_clear_classes(OkWidgetPath * path, int pos) {
    gtk_widget_path_iter_clear_classes((GtkWidgetPath *)(path), (gint)(pos));
}

OkGList * ok_widget_path_iter_list_classes(const OkWidgetPath * path, int pos) {
    return (OkGList *)gtk_widget_path_iter_list_classes((const GtkWidgetPath *)(path), (gint)(pos));
}

void ok_widget_path_iter_add_region(OkWidgetPath * path, int pos, const char * name, OkRegionFlags flags) {
    gtk_widget_path_iter_add_region((GtkWidgetPath *)(path), (gint)(pos), (const gchar *)(name), (GtkRegionFlags)(flags));
}

void ok_widget_path_iter_remove_region(OkWidgetPath * path, int pos, const char * name) {
    gtk_widget_path_iter_remove_region((GtkWidgetPath *)(path), (gint)(pos), (const gchar *)(name));
}

void ok_widget_path_iter_clear_regions(OkWidgetPath * path, int pos) {
    gtk_widget_path_iter_clear_regions((GtkWidgetPath *)(path), (gint)(pos));
}

OkGList * ok_widget_path_iter_list_regions(const OkWidgetPath * path, int pos) {
    return (OkGList *)gtk_widget_path_iter_list_regions((const GtkWidgetPath *)(path), (gint)(pos));
}

OkGType ok_style_context_get_type(void) {
    return (OkGType)gtk_style_context_get_type();
}

OkStyleContext * ok_style_context_new(void) {
    return (OkStyleContext *)gtk_style_context_new();
}

void ok_style_context_add_provider_for_screen(OkGdkScreen * screen, OkStyleProvider * provider, unsigned int priority) {
    gtk_style_context_add_provider_for_screen((GdkScreen *)(screen), (GtkStyleProvider *)(provider), (guint)(priority));
}

void ok_style_context_remove_provider_for_screen(OkGdkScreen * screen, OkStyleProvider * provider) {
    gtk_style_context_remove_provider_for_screen((GdkScreen *)(screen), (GtkStyleProvider *)(provider));
}

void ok_style_context_add_provider(OkStyleContext * context, OkStyleProvider * provider, unsigned int priority) {
    gtk_style_context_add_provider((GtkStyleContext *)(context), (GtkStyleProvider *)(provider), (guint)(priority));
}

void ok_style_context_remove_provider(OkStyleContext * context, OkStyleProvider * provider) {
    gtk_style_context_remove_provider((GtkStyleContext *)(context), (GtkStyleProvider *)(provider));
}

void ok_style_context_save(OkStyleContext * context) {
    gtk_style_context_save((GtkStyleContext *)(context));
}

void ok_style_context_restore(OkStyleContext * context) {
    gtk_style_context_restore((GtkStyleContext *)(context));
}

OkCssSection * ok_style_context_get_section(OkStyleContext * context, const char * property) {
    return (OkCssSection *)gtk_style_context_get_section((GtkStyleContext *)(context), (const gchar *)(property));
}

void ok_style_context_get_property(OkStyleContext * context, const char * property, OkStateFlags state, OkGValue * value) {
    gtk_style_context_get_property((GtkStyleContext *)(context), (const gchar *)(property), (GtkStateFlags)(state), (GValue *)(value));
}

OkStateFlags ok_style_context_get_state(OkStyleContext * context) {
    return (OkStateFlags)gtk_style_context_get_state((GtkStyleContext *)(context));
}

void ok_style_context_set_scale(OkStyleContext * context, int scale) {
    gtk_style_context_set_scale((GtkStyleContext *)(context), (gint)(scale));
}

int ok_style_context_get_scale(OkStyleContext * context) {
    return (int)gtk_style_context_get_scale((GtkStyleContext *)(context));
}

int ok_style_context_state_is_running(OkStyleContext * context, OkStateType state, double * progress) {
    return (int)gtk_style_context_state_is_running((GtkStyleContext *)(context), (GtkStateType)(state), (gdouble *)(progress));
}

void ok_style_context_set_path(OkStyleContext * context, OkWidgetPath * path) {
    gtk_style_context_set_path((GtkStyleContext *)(context), (GtkWidgetPath *)(path));
}

const OkWidgetPath * ok_style_context_get_path(OkStyleContext * context) {
    return (const OkWidgetPath *)gtk_style_context_get_path((GtkStyleContext *)(context));
}

void ok_style_context_set_parent(OkStyleContext * context, OkStyleContext * parent) {
    gtk_style_context_set_parent((GtkStyleContext *)(context), (GtkStyleContext *)(parent));
}

OkStyleContext * ok_style_context_get_parent(OkStyleContext * context) {
    return (OkStyleContext *)gtk_style_context_get_parent((GtkStyleContext *)(context));
}

OkGList * ok_style_context_list_classes(OkStyleContext * context) {
    return (OkGList *)gtk_style_context_list_classes((GtkStyleContext *)(context));
}

int ok_style_context_has_class(OkStyleContext * context, const char * class_name) {
    return (int)gtk_style_context_has_class((GtkStyleContext *)(context), (const gchar *)(class_name));
}

OkGList * ok_style_context_list_regions(OkStyleContext * context) {
    return (OkGList *)gtk_style_context_list_regions((GtkStyleContext *)(context));
}

void ok_style_context_add_region(OkStyleContext * context, const char * region_name, OkRegionFlags flags) {
    gtk_style_context_add_region((GtkStyleContext *)(context), (const gchar *)(region_name), (GtkRegionFlags)(flags));
}

void ok_style_context_remove_region(OkStyleContext * context, const char * region_name) {
    gtk_style_context_remove_region((GtkStyleContext *)(context), (const gchar *)(region_name));
}

int ok_style_context_has_region(OkStyleContext * context, const char * region_name, OkRegionFlags * flags_return) {
    return (int)gtk_style_context_has_region((GtkStyleContext *)(context), (const gchar *)(region_name), (GtkRegionFlags *)(flags_return));
}

void ok_style_context_get_style_property(OkStyleContext * context, const char * property_name, OkGValue * value) {
    gtk_style_context_get_style_property((GtkStyleContext *)(context), (const gchar *)(property_name), (GValue *)(value));
}

OkIconSet * ok_style_context_lookup_icon_set(OkStyleContext * context, const char * stock_id) {
    return (OkIconSet *)gtk_style_context_lookup_icon_set((GtkStyleContext *)(context), (const gchar *)(stock_id));
}

void ok_style_context_set_screen(OkStyleContext * context, OkGdkScreen * screen) {
    gtk_style_context_set_screen((GtkStyleContext *)(context), (GdkScreen *)(screen));
}

OkGdkScreen * ok_style_context_get_screen(OkStyleContext * context) {
    return (OkGdkScreen *)gtk_style_context_get_screen((GtkStyleContext *)(context));
}

void ok_style_context_set_frame_clock(OkStyleContext * context, OkGdkFrameClock * frame_clock) {
    gtk_style_context_set_frame_clock((GtkStyleContext *)(context), (GdkFrameClock *)(frame_clock));
}

OkGdkFrameClock * ok_style_context_get_frame_clock(OkStyleContext * context) {
    return (OkGdkFrameClock *)gtk_style_context_get_frame_clock((GtkStyleContext *)(context));
}

void ok_style_context_set_direction(OkStyleContext * context, OkTextDirection direction) {
    gtk_style_context_set_direction((GtkStyleContext *)(context), (GtkTextDirection)(direction));
}

OkTextDirection ok_style_context_get_direction(OkStyleContext * context) {
    return (OkTextDirection)gtk_style_context_get_direction((GtkStyleContext *)(context));
}

void ok_style_context_set_junction_sides(OkStyleContext * context, OkJunctionSides sides) {
    gtk_style_context_set_junction_sides((GtkStyleContext *)(context), (GtkJunctionSides)(sides));
}

OkJunctionSides ok_style_context_get_junction_sides(OkStyleContext * context) {
    return (OkJunctionSides)gtk_style_context_get_junction_sides((GtkStyleContext *)(context));
}

int ok_style_context_lookup_color(OkStyleContext * context, const char * color_name, OkGdkRGBA * color) {
    return (int)gtk_style_context_lookup_color((GtkStyleContext *)(context), (const gchar *)(color_name), (GdkRGBA *)(color));
}

void ok_style_context_notify_state_change(OkStyleContext * context, OkGdkWindow * window, void * region_id, OkStateType state, int state_value) {
    gtk_style_context_notify_state_change((GtkStyleContext *)(context), (GdkWindow *)(window), (gpointer)(region_id), (GtkStateType)(state), (gboolean)(state_value));
}

void ok_style_context_cancel_animations(OkStyleContext * context, void * region_id) {
    gtk_style_context_cancel_animations((GtkStyleContext *)(context), (gpointer)(region_id));
}

void ok_style_context_scroll_animations(OkStyleContext * context, OkGdkWindow * window, int dx, int dy) {
    gtk_style_context_scroll_animations((GtkStyleContext *)(context), (GdkWindow *)(window), (gint)(dx), (gint)(dy));
}

void ok_style_context_push_animatable_region(OkStyleContext * context, void * region_id) {
    gtk_style_context_push_animatable_region((GtkStyleContext *)(context), (gpointer)(region_id));
}

void ok_style_context_pop_animatable_region(OkStyleContext * context) {
    gtk_style_context_pop_animatable_region((GtkStyleContext *)(context));
}

void ok_style_context_get_color(OkStyleContext * context, OkStateFlags state, OkGdkRGBA * color) {
    gtk_style_context_get_color((GtkStyleContext *)(context), (GtkStateFlags)(state), (GdkRGBA *)(color));
}

void ok_style_context_get_background_color(OkStyleContext * context, OkStateFlags state, OkGdkRGBA * color) {
    gtk_style_context_get_background_color((GtkStyleContext *)(context), (GtkStateFlags)(state), (GdkRGBA *)(color));
}

void ok_style_context_get_border_color(OkStyleContext * context, OkStateFlags state, OkGdkRGBA * color) {
    gtk_style_context_get_border_color((GtkStyleContext *)(context), (GtkStateFlags)(state), (GdkRGBA *)(color));
}

OkPangoFontDescription * ok_style_context_get_font(OkStyleContext * context, OkStateFlags state) {
    return (OkPangoFontDescription *)gtk_style_context_get_font((GtkStyleContext *)(context), (GtkStateFlags)(state));
}

void ok_style_context_get_border(OkStyleContext * context, OkStateFlags state, OkBorder * border_) {
    gtk_style_context_get_border((GtkStyleContext *)(context), (GtkStateFlags)(state), (GtkBorder *)(border_));
}

void ok_style_context_get_padding(OkStyleContext * context, OkStateFlags state, OkBorder * padding) {
    gtk_style_context_get_padding((GtkStyleContext *)(context), (GtkStateFlags)(state), (GtkBorder *)(padding));
}

void ok_style_context_get_margin(OkStyleContext * context, OkStateFlags state, OkBorder * margin) {
    gtk_style_context_get_margin((GtkStyleContext *)(context), (GtkStateFlags)(state), (GtkBorder *)(margin));
}

void ok_style_context_invalidate(OkStyleContext * context) {
    gtk_style_context_invalidate((GtkStyleContext *)(context));
}

void ok_style_context_reset_widgets(OkGdkScreen * screen) {
    gtk_style_context_reset_widgets((GdkScreen *)(screen));
}

void ok_style_context_set_background(OkStyleContext * context, OkGdkWindow * window) {
    gtk_style_context_set_background((GtkStyleContext *)(context), (GdkWindow *)(window));
}

char * ok_style_context_to_string(OkStyleContext * context, OkStyleContextPrintFlags flags) {
    return (char *)gtk_style_context_to_string((GtkStyleContext *)(context), (GtkStyleContextPrintFlags)(flags));
}

OkGQuark ok_css_provider_error_quark(void) {
    return (OkGQuark)gtk_css_provider_error_quark();
}

OkGType ok_css_provider_get_type(void) {
    return (OkGType)gtk_css_provider_get_type();
}

OkCssProvider * ok_css_provider_new(void) {
    return (OkCssProvider *)gtk_css_provider_new();
}

char * ok_css_provider_to_string(OkCssProvider * provider) {
    return (char *)gtk_css_provider_to_string((GtkCssProvider *)(provider));
}

int ok_css_provider_load_from_data(OkCssProvider * css_provider, const char * data, ssize_t length, OkGError ** error) {
    return (int)gtk_css_provider_load_from_data((GtkCssProvider *)(css_provider), (const gchar *)(data), (gssize)(length), (GError **)(error));
}

int ok_css_provider_load_from_file(OkCssProvider * css_provider, OkGFile * file, OkGError ** error) {
    return (int)gtk_css_provider_load_from_file((GtkCssProvider *)(css_provider), (GFile *)(file), (GError **)(error));
}

int ok_css_provider_load_from_path(OkCssProvider * css_provider, const char * path, OkGError ** error) {
    return (int)gtk_css_provider_load_from_path((GtkCssProvider *)(css_provider), (const gchar *)(path), (GError **)(error));
}

void ok_css_provider_load_from_resource(OkCssProvider * css_provider, const char * resource_path) {
    gtk_css_provider_load_from_resource((GtkCssProvider *)(css_provider), (const gchar *)(resource_path));
}

OkCssProvider * ok_css_provider_get_default(void) {
    return (OkCssProvider *)gtk_css_provider_get_default();
}

OkCssProvider * ok_css_provider_get_named(const char * name, const char * variant) {
    return (OkCssProvider *)gtk_css_provider_get_named((const gchar *)(name), (const gchar *)(variant));
}

OkGType ok_label_get_type(void) {
    return (OkGType)gtk_label_get_type();
}

OkWidget * ok_label_new_with_mnemonic(const char * str) {
    return (OkWidget *)gtk_label_new_with_mnemonic((const gchar *)(str));
}

const char * ok_label_get_label(OkLabel * label) {
    return (const char *)gtk_label_get_label((GtkLabel *)(label));
}

void ok_label_set_label(OkLabel * label, const char * str) {
    gtk_label_set_label((GtkLabel *)(label), (const gchar *)(str));
}

void ok_label_set_markup_with_mnemonic(OkLabel * label, const char * str) {
    gtk_label_set_markup_with_mnemonic((GtkLabel *)(label), (const gchar *)(str));
}

void ok_label_set_text_with_mnemonic(OkLabel * label, const char * str) {
    gtk_label_set_text_with_mnemonic((GtkLabel *)(label), (const gchar *)(str));
}

void ok_label_set_pattern(OkLabel * label, const char * pattern) {
    gtk_label_set_pattern((GtkLabel *)(label), (const gchar *)(pattern));
}

float ok_label_get_angle(OkLabel * label) {
    return (float)gtk_label_get_angle((GtkLabel *)(label));
}

void ok_label_set_angle(OkLabel * label, float angle) {
    gtk_label_set_angle((GtkLabel *)(label), (gfloat)(angle));
}

int ok_label_get_use_markup(OkLabel * label) {
    return (int)gtk_label_get_use_markup((GtkLabel *)(label));
}

void ok_label_set_use_markup(OkLabel * label, int setting) {
    gtk_label_set_use_markup((GtkLabel *)(label), (gboolean)(setting));
}

int ok_label_get_use_underline(OkLabel * label) {
    return (int)gtk_label_get_use_underline((GtkLabel *)(label));
}

void ok_label_set_use_underline(OkLabel * label, int setting) {
    gtk_label_set_use_underline((GtkLabel *)(label), (gboolean)(setting));
}

int ok_label_get_ellipsize(OkLabel * label) {
    return (int)gtk_label_get_ellipsize((GtkLabel *)(label));
}

int ok_label_get_justify(OkLabel * label) {
    return (int)gtk_label_get_justify((GtkLabel *)(label));
}

int ok_label_get_line_wrap(OkLabel * label) {
    return (int)gtk_label_get_line_wrap((GtkLabel *)(label));
}

OkWrapMode ok_label_get_line_wrap_mode(OkLabel * label) {
    return (OkWrapMode)gtk_label_get_line_wrap_mode((GtkLabel *)(label));
}

void ok_label_set_line_wrap_mode(OkLabel * label, OkWrapMode wrap_mode) {
    gtk_label_set_line_wrap_mode((GtkLabel *)(label), (GtkWrapMode)(wrap_mode));
}

int ok_label_get_lines(OkLabel * label) {
    return (int)gtk_label_get_lines((GtkLabel *)(label));
}

void ok_label_set_lines(OkLabel * label, int lines) {
    gtk_label_set_lines((GtkLabel *)(label), (gint)(lines));
}

int ok_label_get_max_width_chars(OkLabel * label) {
    return (int)gtk_label_get_max_width_chars((GtkLabel *)(label));
}

int ok_label_get_width_chars(OkLabel * label) {
    return (int)gtk_label_get_width_chars((GtkLabel *)(label));
}

float ok_label_get_xalign(OkLabel * label) {
    return (float)gtk_label_get_xalign((GtkLabel *)(label));
}

float ok_label_get_yalign(OkLabel * label) {
    return (float)gtk_label_get_yalign((GtkLabel *)(label));
}

unsigned int ok_label_get_mnemonic_keyval(OkLabel * label) {
    return (unsigned int)gtk_label_get_mnemonic_keyval((GtkLabel *)(label));
}

OkWidget * ok_label_get_mnemonic_widget(OkLabel * label) {
    return (OkWidget *)gtk_label_get_mnemonic_widget((GtkLabel *)(label));
}

int ok_label_get_selectable(OkLabel * label) {
    return (int)gtk_label_get_selectable((GtkLabel *)(label));
}

void ok_label_select_region(OkLabel * label, int start_offset, int end_offset) {
    gtk_label_select_region((GtkLabel *)(label), (gint)(start_offset), (gint)(end_offset));
}

int ok_label_get_selection_bounds(OkLabel * label, int * start, int * end) {
    return (int)gtk_label_get_selection_bounds((GtkLabel *)(label), (gint *)(start), (gint *)(end));
}

int ok_label_get_single_line_mode(OkLabel * label) {
    return (int)gtk_label_get_single_line_mode((GtkLabel *)(label));
}

void ok_label_set_single_line_mode(OkLabel * label, int single_line_mode) {
    gtk_label_set_single_line_mode((GtkLabel *)(label), (gboolean)(single_line_mode));
}

int ok_label_get_track_visited_links(OkLabel * label) {
    return (int)gtk_label_get_track_visited_links((GtkLabel *)(label));
}

void ok_label_set_track_visited_links(OkLabel * label, int track_links) {
    gtk_label_set_track_visited_links((GtkLabel *)(label), (gboolean)(track_links));
}

void * ok_label_get_attributes(OkLabel * label) {
    return (void *)gtk_label_get_attributes((GtkLabel *)(label));
}

void ok_label_set_attributes(OkLabel * label, void * attrs) {
    gtk_label_set_attributes((GtkLabel *)(label), (gpointer)(attrs));
}

void * ok_label_get_layout(OkLabel * label) {
    return (void *)gtk_label_get_layout((GtkLabel *)(label));
}

void ok_label_get_layout_offsets(OkLabel * label, int * x, int * y) {
    gtk_label_get_layout_offsets((GtkLabel *)(label), (gint *)(x), (gint *)(y));
}

const char * ok_label_get_current_uri(OkLabel * label) {
    return (const char *)gtk_label_get_current_uri((GtkLabel *)(label));
}

OkGType ok_entry_get_type(void) {
    return (OkGType)gtk_entry_get_type();
}

OkWidget * ok_entry_new_with_buffer(OkEntryBuffer * buffer) {
    return (OkWidget *)gtk_entry_new_with_buffer((GtkEntryBuffer *)(buffer));
}

OkEntryBuffer * ok_entry_get_buffer(OkEntry * entry) {
    return (OkEntryBuffer *)gtk_entry_get_buffer((GtkEntry *)(entry));
}

void ok_entry_set_buffer(OkEntry * entry, OkEntryBuffer * buffer) {
    gtk_entry_set_buffer((GtkEntry *)(entry), (GtkEntryBuffer *)(buffer));
}

int ok_entry_get_text_length(OkEntry * entry) {
    return (int)gtk_entry_get_text_length((GtkEntry *)(entry));
}

float ok_entry_get_alignment(OkEntry * entry) {
    return (float)gtk_entry_get_alignment((GtkEntry *)(entry));
}

int ok_entry_get_activates_default(OkEntry * entry) {
    return (int)gtk_entry_get_activates_default((GtkEntry *)(entry));
}

void ok_entry_set_has_frame(OkEntry * entry, int setting) {
    gtk_entry_set_has_frame((GtkEntry *)(entry), (gboolean)(setting));
}

int ok_entry_get_has_frame(OkEntry * entry) {
    return (int)gtk_entry_get_has_frame((GtkEntry *)(entry));
}

int ok_entry_get_max_width_chars(OkEntry * entry) {
    return (int)gtk_entry_get_max_width_chars((GtkEntry *)(entry));
}

int ok_entry_get_visibility(OkEntry * entry) {
    return (int)gtk_entry_get_visibility((GtkEntry *)(entry));
}

uint32_t ok_entry_get_invisible_char(OkEntry * entry) {
    return (uint32_t)gtk_entry_get_invisible_char((GtkEntry *)(entry));
}

void ok_entry_unset_invisible_char(OkEntry * entry) {
    gtk_entry_unset_invisible_char((GtkEntry *)(entry));
}

void ok_entry_set_overwrite_mode(OkEntry * entry, int overwrite) {
    gtk_entry_set_overwrite_mode((GtkEntry *)(entry), (gboolean)(overwrite));
}

int ok_entry_get_overwrite_mode(OkEntry * entry) {
    return (int)gtk_entry_get_overwrite_mode((GtkEntry *)(entry));
}

void ok_entry_set_progress_fraction(OkEntry * entry, double fraction) {
    gtk_entry_set_progress_fraction((GtkEntry *)(entry), (gdouble)(fraction));
}

double ok_entry_get_progress_fraction(OkEntry * entry) {
    return (double)gtk_entry_get_progress_fraction((GtkEntry *)(entry));
}

void ok_entry_set_progress_pulse_step(OkEntry * entry, double fraction) {
    gtk_entry_set_progress_pulse_step((GtkEntry *)(entry), (gdouble)(fraction));
}

double ok_entry_get_progress_pulse_step(OkEntry * entry) {
    return (double)gtk_entry_get_progress_pulse_step((GtkEntry *)(entry));
}

void ok_entry_progress_pulse(OkEntry * entry) {
    gtk_entry_progress_pulse((GtkEntry *)(entry));
}

const char * ok_entry_get_placeholder_text(OkEntry * entry) {
    return (const char *)gtk_entry_get_placeholder_text((GtkEntry *)(entry));
}

const char * ok_entry_get_icon_stock(OkEntry * entry, OkEntryIconPosition icon_pos) {
    return (const char *)gtk_entry_get_icon_stock((GtkEntry *)(entry), (GtkEntryIconPosition)(icon_pos));
}

void * ok_entry_get_icon_gicon(OkEntry * entry, OkEntryIconPosition icon_pos) {
    return (void *)gtk_entry_get_icon_gicon((GtkEntry *)(entry), (GtkEntryIconPosition)(icon_pos));
}

void * ok_entry_get_icon_pixbuf(OkEntry * entry, OkEntryIconPosition icon_pos) {
    return (void *)gtk_entry_get_icon_pixbuf((GtkEntry *)(entry), (GtkEntryIconPosition)(icon_pos));
}

const char * ok_entry_get_icon_tooltip_text(OkEntry * entry, OkEntryIconPosition icon_pos) {
    return (const char *)gtk_entry_get_icon_tooltip_text((GtkEntry *)(entry), (GtkEntryIconPosition)(icon_pos));
}

const char * ok_entry_get_icon_tooltip_markup(OkEntry * entry, OkEntryIconPosition icon_pos) {
    return (const char *)gtk_entry_get_icon_tooltip_markup((GtkEntry *)(entry), (GtkEntryIconPosition)(icon_pos));
}

int ok_entry_get_icon_sensitive(OkEntry * entry, OkEntryIconPosition icon_pos) {
    return (int)gtk_entry_get_icon_sensitive((GtkEntry *)(entry), (GtkEntryIconPosition)(icon_pos));
}

void ok_entry_set_icon_sensitive(OkEntry * entry, OkEntryIconPosition icon_pos, int sensitive) {
    gtk_entry_set_icon_sensitive((GtkEntry *)(entry), (GtkEntryIconPosition)(icon_pos), (gboolean)(sensitive));
}

void ok_entry_set_icon_from_gicon(OkEntry * entry, OkEntryIconPosition icon_pos, void * icon) {
    gtk_entry_set_icon_from_gicon((GtkEntry *)(entry), (GtkEntryIconPosition)(icon_pos), (gpointer)(icon));
}

void ok_entry_set_icon_from_stock(OkEntry * entry, OkEntryIconPosition icon_pos, const char * stock_id) {
    gtk_entry_set_icon_from_stock((GtkEntry *)(entry), (GtkEntryIconPosition)(icon_pos), (const gchar *)(stock_id));
}

void ok_entry_set_icon_drag_source(OkEntry * entry, OkEntryIconPosition icon_pos, void * target_list, int actions) {
    gtk_entry_set_icon_drag_source((GtkEntry *)(entry), (GtkEntryIconPosition)(icon_pos), (gpointer)(target_list), (gint)(actions));
}

int ok_entry_get_current_icon_drag_source(OkEntry * entry) {
    return (int)gtk_entry_get_current_icon_drag_source((GtkEntry *)(entry));
}

int ok_entry_get_icon_at_pos(OkEntry * entry, int x, int y) {
    return (int)gtk_entry_get_icon_at_pos((GtkEntry *)(entry), (gint)(x), (gint)(y));
}

void ok_entry_get_icon_area(OkEntry * entry, OkEntryIconPosition icon_pos, OkGdkRectangle * icon_area) {
    gtk_entry_get_icon_area((GtkEntry *)(entry), (GtkEntryIconPosition)(icon_pos), (GdkRectangle *)(icon_area));
}

void ok_entry_get_text_area(OkEntry * entry, OkGdkRectangle * text_area) {
    gtk_entry_get_text_area((GtkEntry *)(entry), (GdkRectangle *)(text_area));
}

void ok_entry_set_inner_border(OkEntry * entry, void * border_) {
    gtk_entry_set_inner_border((GtkEntry *)(entry), (gpointer)(border_));
}

void * ok_entry_get_inner_border(OkEntry * entry) {
    return (void *)gtk_entry_get_inner_border((GtkEntry *)(entry));
}

void ok_entry_set_tabs(OkEntry * entry, void * tabs) {
    gtk_entry_set_tabs((GtkEntry *)(entry), (gpointer)(tabs));
}

void * ok_entry_get_tabs(OkEntry * entry) {
    return (void *)gtk_entry_get_tabs((GtkEntry *)(entry));
}

void * ok_entry_get_layout(OkEntry * entry) {
    return (void *)gtk_entry_get_layout((GtkEntry *)(entry));
}

void ok_entry_get_layout_offsets(OkEntry * entry, int * x, int * y) {
    gtk_entry_get_layout_offsets((GtkEntry *)(entry), (gint *)(x), (gint *)(y));
}

int ok_entry_layout_index_to_text_index(OkEntry * entry, int layout_index) {
    return (int)gtk_entry_layout_index_to_text_index((GtkEntry *)(entry), (gint)(layout_index));
}

int ok_entry_text_index_to_layout_index(OkEntry * entry, int text_index) {
    return (int)gtk_entry_text_index_to_layout_index((GtkEntry *)(entry), (gint)(text_index));
}

int ok_entry_get_width_chars(OkEntry * entry) {
    return (int)gtk_entry_get_width_chars((GtkEntry *)(entry));
}

void ok_entry_set_cursor_hadjustment(OkEntry * entry, void * adjustment) {
    gtk_entry_set_cursor_hadjustment((GtkEntry *)(entry), (gpointer)(adjustment));
}

void * ok_entry_get_cursor_hadjustment(OkEntry * entry) {
    return (void *)gtk_entry_get_cursor_hadjustment((GtkEntry *)(entry));
}

void ok_entry_set_input_hints(OkEntry * entry, int hints) {
    gtk_entry_set_input_hints((GtkEntry *)(entry), (gint)(hints));
}

int ok_entry_get_input_hints(OkEntry * entry) {
    return (int)gtk_entry_get_input_hints((GtkEntry *)(entry));
}

void ok_entry_set_input_purpose(OkEntry * entry, int purpose) {
    gtk_entry_set_input_purpose((GtkEntry *)(entry), (gint)(purpose));
}

int ok_entry_get_input_purpose(OkEntry * entry) {
    return (int)gtk_entry_get_input_purpose((GtkEntry *)(entry));
}

void ok_entry_set_attributes(OkEntry * entry, void * attrs) {
    gtk_entry_set_attributes((GtkEntry *)(entry), (gpointer)(attrs));
}

void * ok_entry_get_attributes(OkEntry * entry) {
    return (void *)gtk_entry_get_attributes((GtkEntry *)(entry));
}

int ok_entry_grab_focus_without_selecting(OkEntry * entry) {
    return (int)gtk_entry_grab_focus_without_selecting((GtkEntry *)(entry));
}

int ok_entry_im_context_filter_keypress(OkEntry * entry, void * event) {
    return (int)gtk_entry_im_context_filter_keypress((GtkEntry *)(entry), (gpointer)(event));
}

void ok_entry_reset_im_context(OkEntry * entry) {
    gtk_entry_reset_im_context((GtkEntry *)(entry));
}

OkGType ok_combo_box_get_type(void) {
    return (OkGType)gtk_combo_box_get_type();
}

OkWidget * ok_combo_box_new(void) {
    return (OkWidget *)gtk_combo_box_new();
}

OkWidget * ok_combo_box_new_with_entry(void) {
    return (OkWidget *)gtk_combo_box_new_with_entry();
}

OkWidget * ok_combo_box_new_with_area(void * area) {
    return (OkWidget *)gtk_combo_box_new_with_area((gpointer)(area));
}

OkWidget * ok_combo_box_new_with_area_and_entry(void * area) {
    return (OkWidget *)gtk_combo_box_new_with_area_and_entry((gpointer)(area));
}

OkWidget * ok_combo_box_new_with_model(OkTreeModel * model) {
    return (OkWidget *)gtk_combo_box_new_with_model((GtkTreeModel *)(model));
}

OkWidget * ok_combo_box_new_with_model_and_entry(OkTreeModel * model) {
    return (OkWidget *)gtk_combo_box_new_with_model_and_entry((GtkTreeModel *)(model));
}

int ok_combo_box_get_has_entry(OkComboBox * combo_box) {
    return (int)gtk_combo_box_get_has_entry((GtkComboBox *)(combo_box));
}

int ok_combo_box_get_active_iter(OkComboBox * combo_box, OkTreeIter * iter) {
    return (int)gtk_combo_box_get_active_iter((GtkComboBox *)(combo_box), (GtkTreeIter *)(iter));
}

void ok_combo_box_set_active_iter(OkComboBox * combo_box, OkTreeIter * iter) {
    gtk_combo_box_set_active_iter((GtkComboBox *)(combo_box), (GtkTreeIter *)(iter));
}

OkTreeModel * ok_combo_box_get_model(OkComboBox * combo_box) {
    return (OkTreeModel *)gtk_combo_box_get_model((GtkComboBox *)(combo_box));
}

void ok_combo_box_set_model(OkComboBox * combo_box, OkTreeModel * model) {
    gtk_combo_box_set_model((GtkComboBox *)(combo_box), (GtkTreeModel *)(model));
}

int ok_combo_box_get_wrap_width(OkComboBox * combo_box) {
    return (int)gtk_combo_box_get_wrap_width((GtkComboBox *)(combo_box));
}

void ok_combo_box_set_wrap_width(OkComboBox * combo_box, int width) {
    gtk_combo_box_set_wrap_width((GtkComboBox *)(combo_box), (gint)(width));
}

int ok_combo_box_get_row_span_column(OkComboBox * combo_box) {
    return (int)gtk_combo_box_get_row_span_column((GtkComboBox *)(combo_box));
}

void ok_combo_box_set_row_span_column(OkComboBox * combo_box, int row_span) {
    gtk_combo_box_set_row_span_column((GtkComboBox *)(combo_box), (gint)(row_span));
}

int ok_combo_box_get_column_span_column(OkComboBox * combo_box) {
    return (int)gtk_combo_box_get_column_span_column((GtkComboBox *)(combo_box));
}

void ok_combo_box_set_column_span_column(OkComboBox * combo_box, int column_span) {
    gtk_combo_box_set_column_span_column((GtkComboBox *)(combo_box), (gint)(column_span));
}

int ok_combo_box_get_add_tearoffs(OkComboBox * combo_box) {
    return (int)gtk_combo_box_get_add_tearoffs((GtkComboBox *)(combo_box));
}

void ok_combo_box_set_add_tearoffs(OkComboBox * combo_box, int add_tearoffs) {
    gtk_combo_box_set_add_tearoffs((GtkComboBox *)(combo_box), (gboolean)(add_tearoffs));
}

int ok_combo_box_get_focus_on_click(OkComboBox * combo_box) {
    return (int)gtk_combo_box_get_focus_on_click((GtkComboBox *)(combo_box));
}

void ok_combo_box_set_focus_on_click(OkComboBox * combo_box, int focus_on_click) {
    gtk_combo_box_set_focus_on_click((GtkComboBox *)(combo_box), (gboolean)(focus_on_click));
}

int ok_combo_box_get_button_sensitivity(OkComboBox * combo_box) {
    return (int)gtk_combo_box_get_button_sensitivity((GtkComboBox *)(combo_box));
}

void ok_combo_box_set_button_sensitivity(OkComboBox * combo_box, int sensitivity) {
    gtk_combo_box_set_button_sensitivity((GtkComboBox *)(combo_box), (gint)(sensitivity));
}

int ok_combo_box_get_popup_fixed_width(OkComboBox * combo_box) {
    return (int)gtk_combo_box_get_popup_fixed_width((GtkComboBox *)(combo_box));
}

void ok_combo_box_set_popup_fixed_width(OkComboBox * combo_box, int fixed_width) {
    gtk_combo_box_set_popup_fixed_width((GtkComboBox *)(combo_box), (gboolean)(fixed_width));
}

int ok_combo_box_get_id_column(OkComboBox * combo_box) {
    return (int)gtk_combo_box_get_id_column((GtkComboBox *)(combo_box));
}

void ok_combo_box_set_id_column(OkComboBox * combo_box, int id_column) {
    gtk_combo_box_set_id_column((GtkComboBox *)(combo_box), (gint)(id_column));
}

int ok_combo_box_get_entry_text_column(OkComboBox * combo_box) {
    return (int)gtk_combo_box_get_entry_text_column((GtkComboBox *)(combo_box));
}

const char * ok_combo_box_get_title(OkComboBox * combo_box) {
    return (const char *)gtk_combo_box_get_title((GtkComboBox *)(combo_box));
}

void ok_combo_box_set_title(OkComboBox * combo_box, const char * title) {
    gtk_combo_box_set_title((GtkComboBox *)(combo_box), (const gchar *)(title));
}

void * ok_combo_box_get_row_separator_func(OkComboBox * combo_box) {
    return (void *)gtk_combo_box_get_row_separator_func((GtkComboBox *)(combo_box));
}

void ok_combo_box_set_row_separator_func(OkComboBox * combo_box, void * func, void * data, void * destroy) {
    gtk_combo_box_set_row_separator_func((GtkComboBox *)(combo_box), (gpointer)(func), (gpointer)(data), (gpointer)(destroy));
}

void * ok_combo_box_get_popup_accessible(OkComboBox * combo_box) {
    return (void *)gtk_combo_box_get_popup_accessible((GtkComboBox *)(combo_box));
}

void ok_combo_box_popup(OkComboBox * combo_box) {
    gtk_combo_box_popup((GtkComboBox *)(combo_box));
}

void ok_combo_box_popup_for_device(OkComboBox * combo_box, void * device) {
    gtk_combo_box_popup_for_device((GtkComboBox *)(combo_box), (gpointer)(device));
}

void ok_combo_box_popdown(OkComboBox * combo_box) {
    gtk_combo_box_popdown((GtkComboBox *)(combo_box));
}

OkGType ok_window_get_type(void) {
    return (OkGType)gtk_window_get_type();
}

int ok_window_activate_default(OkWidget * window) {
    return (int)gtk_window_activate_default((GtkWindow *)(window));
}

int ok_window_activate_focus(OkWidget * window) {
    return (int)gtk_window_activate_focus((GtkWindow *)(window));
}

int ok_window_activate_key(OkWidget * window, void * event) {
    return (int)gtk_window_activate_key((GtkWindow *)(window), (gpointer)(event));
}

void ok_window_add_mnemonic(OkWidget * window, unsigned int keyval, OkWidget * target) {
    gtk_window_add_mnemonic((GtkWindow *)(window), (guint)(keyval), (GtkWidget *)(target));
}

void ok_window_remove_mnemonic(OkWidget * window, unsigned int keyval, OkWidget * target) {
    gtk_window_remove_mnemonic((GtkWindow *)(window), (guint)(keyval), (GtkWidget *)(target));
}

int ok_window_mnemonic_activate(OkWidget * window, unsigned int keyval, void * modifier) {
    return (int)gtk_window_mnemonic_activate((GtkWindow *)(window), (guint)(keyval), (gpointer)(modifier));
}

void ok_window_begin_move_drag(OkWidget * window, int button, int root_x, int root_y, unsigned int timestamp) {
    gtk_window_begin_move_drag((GtkWindow *)(window), (gint)(button), (gint)(root_x), (gint)(root_y), (guint32)(timestamp));
}

void ok_window_begin_resize_drag(OkWidget * window, int edge, int button, int root_x, int root_y, unsigned int timestamp) {
    gtk_window_begin_resize_drag((GtkWindow *)(window), (gint)(edge), (gint)(button), (gint)(root_x), (gint)(root_y), (guint32)(timestamp));
}

void ok_window_deiconify(OkWidget * window) {
    gtk_window_deiconify((GtkWindow *)(window));
}

void ok_window_iconify(OkWidget * window) {
    gtk_window_iconify((GtkWindow *)(window));
}

void ok_window_fullscreen(OkWidget * window) {
    gtk_window_fullscreen((GtkWindow *)(window));
}

void ok_window_fullscreen_on_monitor(OkWidget * window, void * screen, int monitor) {
    gtk_window_fullscreen_on_monitor((GtkWindow *)(window), (gpointer)(screen), (gint)(monitor));
}

void ok_window_unfullscreen(OkWidget * window) {
    gtk_window_unfullscreen((GtkWindow *)(window));
}

void ok_window_unmaximize(OkWidget * window) {
    gtk_window_unmaximize((GtkWindow *)(window));
}

void ok_window_stick(OkWidget * window) {
    gtk_window_stick((GtkWindow *)(window));
}

void ok_window_unstick(OkWidget * window) {
    gtk_window_unstick((GtkWindow *)(window));
}

int ok_window_is_active(OkWidget * window) {
    return (int)gtk_window_is_active((GtkWindow *)(window));
}

int ok_window_is_maximized(OkWidget * window) {
    return (int)gtk_window_is_maximized((GtkWindow *)(window));
}

int ok_window_has_toplevel_focus(OkWidget * window) {
    return (int)gtk_window_has_toplevel_focus((GtkWindow *)(window));
}

int ok_window_get_accept_focus(OkWidget * window) {
    return (int)gtk_window_get_accept_focus((GtkWindow *)(window));
}

int ok_window_get_deletable(OkWidget * window) {
    return (int)gtk_window_get_deletable((GtkWindow *)(window));
}

void ok_window_set_deletable(OkWidget * window, int setting) {
    gtk_window_set_deletable((GtkWindow *)(window), (gboolean)(setting));
}

int ok_window_get_destroy_with_parent(OkWidget * window) {
    return (int)gtk_window_get_destroy_with_parent((GtkWindow *)(window));
}

void ok_window_set_destroy_with_parent(OkWidget * window, int setting) {
    gtk_window_set_destroy_with_parent((GtkWindow *)(window), (gboolean)(setting));
}

int ok_window_get_focus_on_map(OkWidget * window) {
    return (int)gtk_window_get_focus_on_map((GtkWindow *)(window));
}

int ok_window_get_focus_visible(OkWidget * window) {
    return (int)gtk_window_get_focus_visible((GtkWindow *)(window));
}

void ok_window_set_focus_visible(OkWidget * window, int setting) {
    gtk_window_set_focus_visible((GtkWindow *)(window), (gboolean)(setting));
}

OkWidget * ok_window_get_default_widget(OkWidget * window) {
    return (OkWidget *)gtk_window_get_default_widget((GtkWindow *)(window));
}

int ok_window_get_gravity(OkWidget * window) {
    return (int)gtk_window_get_gravity((GtkWindow *)(window));
}

int ok_window_get_type_hint(OkWidget * window) {
    return (int)gtk_window_get_type_hint((GtkWindow *)(window));
}

int ok_window_get_skip_pager_hint(OkWidget * window) {
    return (int)gtk_window_get_skip_pager_hint((GtkWindow *)(window));
}

int ok_window_get_skip_taskbar_hint(OkWidget * window) {
    return (int)gtk_window_get_skip_taskbar_hint((GtkWindow *)(window));
}

int ok_window_get_urgency_hint(OkWidget * window) {
    return (int)gtk_window_get_urgency_hint((GtkWindow *)(window));
}

int ok_window_get_mnemonics_visible(OkWidget * window) {
    return (int)gtk_window_get_mnemonics_visible((GtkWindow *)(window));
}

void ok_window_set_mnemonics_visible(OkWidget * window, int setting) {
    gtk_window_set_mnemonics_visible((GtkWindow *)(window), (gboolean)(setting));
}

int ok_window_get_mnemonic_modifier(OkWidget * window) {
    return (int)gtk_window_get_mnemonic_modifier((GtkWindow *)(window));
}

void ok_window_set_mnemonic_modifier(OkWidget * window, int modifier) {
    gtk_window_set_mnemonic_modifier((GtkWindow *)(window), (gint)(modifier));
}

int ok_window_get_has_resize_grip(OkWidget * window) {
    return (int)gtk_window_get_has_resize_grip((GtkWindow *)(window));
}

void ok_window_set_has_resize_grip(OkWidget * window, int setting) {
    gtk_window_set_has_resize_grip((GtkWindow *)(window), (gboolean)(setting));
}

int ok_window_get_hide_titlebar_when_maximized(OkWidget * window) {
    return (int)gtk_window_get_hide_titlebar_when_maximized((GtkWindow *)(window));
}

void ok_window_set_hide_titlebar_when_maximized(OkWidget * window, int setting) {
    gtk_window_set_hide_titlebar_when_maximized((GtkWindow *)(window), (gboolean)(setting));
}

int ok_window_resize_grip_is_visible(OkWidget * window) {
    return (int)gtk_window_resize_grip_is_visible((GtkWindow *)(window));
}

void ok_window_get_resize_grip_area(OkWidget * window, OkGdkRectangle * rect) {
    gtk_window_get_resize_grip_area((GtkWindow *)(window), (GdkRectangle *)(rect));
}

void ok_window_set_keep_below(OkWidget * window, int setting) {
    gtk_window_set_keep_below((GtkWindow *)(window), (gboolean)(setting));
}

void ok_window_set_opacity(OkWidget * window, double opacity) {
    gtk_window_set_opacity((GtkWindow *)(window), (gdouble)(opacity));
}

double ok_window_get_opacity(OkWidget * window) {
    return (double)gtk_window_get_opacity((GtkWindow *)(window));
}

void ok_window_get_position(OkWidget * window, int * root_x, int * root_y) {
    gtk_window_get_position((GtkWindow *)(window), (gint *)(root_x), (gint *)(root_y));
}

void ok_window_get_size(OkWidget * window, int * width, int * height) {
    gtk_window_get_size((GtkWindow *)(window), (gint *)(width), (gint *)(height));
}

void ok_window_set_default_geometry(OkWidget * window, int width, int height) {
    gtk_window_set_default_geometry((GtkWindow *)(window), (gint)(width), (gint)(height));
}

void ok_window_resize_to_geometry(OkWidget * window, int width, int height) {
    gtk_window_resize_to_geometry((GtkWindow *)(window), (gint)(width), (gint)(height));
}

int ok_window_parse_geometry(OkWidget * window, const char * geometry) {
    return (int)gtk_window_parse_geometry((GtkWindow *)(window), (const gchar *)(geometry));
}

void ok_window_set_geometry_hints(OkWidget * window, OkWidget * geometry_widget, void * geometry, int geom_mask) {
    gtk_window_set_geometry_hints((GtkWindow *)(window), (GtkWidget *)(geometry_widget), (gpointer)(geometry), (gint)(geom_mask));
}

void ok_window_set_wmclass(OkWidget * window, const char * wmclass_name, const char * wmclass_class) {
    gtk_window_set_wmclass((GtkWindow *)(window), (const gchar *)(wmclass_name), (const gchar *)(wmclass_class));
}

void ok_window_set_startup_id(OkWidget * window, const char * startup_id) {
    gtk_window_set_startup_id((GtkWindow *)(window), (const gchar *)(startup_id));
}

void ok_window_present_with_time(OkWidget * window, unsigned int timestamp) {
    gtk_window_present_with_time((GtkWindow *)(window), (guint32)(timestamp));
}

void ok_window_set_attached_to(OkWidget * window, OkWidget * attach_widget) {
    gtk_window_set_attached_to((GtkWindow *)(window), (GtkWidget *)(attach_widget));
}

OkWidget * ok_window_get_attached_to(OkWidget * window) {
    return (OkWidget *)gtk_window_get_attached_to((GtkWindow *)(window));
}

OkApplication * ok_window_get_application(OkWidget * window) {
    return (OkApplication *)gtk_window_get_application((GtkWindow *)(window));
}

OkWidget * ok_window_get_default_icon_list(void) {
    return (OkWidget *)gtk_window_get_default_icon_list();
}

void ok_window_set_default_icon_list(OkGList * list) {
    gtk_window_set_default_icon_list((GList *)(list));
}

void ok_window_set_default_icon(void * icon) {
    gtk_window_set_default_icon((gpointer)(icon));
}

int ok_window_set_default_icon_from_file(const char * filename, OkGError ** err) {
    return (int)gtk_window_set_default_icon_from_file((const gchar *)(filename), (GError **)(err));
}

const char * ok_window_get_default_icon_name(void) {
    return (const char *)gtk_window_get_default_icon_name();
}

void * ok_window_get_icon(OkWidget * window) {
    return (void *)gtk_window_get_icon((GtkWindow *)(window));
}

void ok_window_set_icon(OkWidget * window, void * icon) {
    gtk_window_set_icon((GtkWindow *)(window), (gpointer)(icon));
}

OkGList * ok_window_get_icon_list(OkWidget * window) {
    return (OkGList *)gtk_window_get_icon_list((GtkWindow *)(window));
}

void ok_window_set_icon_list(OkWidget * window, OkGList * list) {
    gtk_window_set_icon_list((GtkWindow *)(window), (GList *)(list));
}

const char * ok_window_get_icon_name(OkWidget * window) {
    return (const char *)gtk_window_get_icon_name((GtkWindow *)(window));
}

void ok_window_set_has_user_ref_count(OkWidget * window, int setting) {
    gtk_window_set_has_user_ref_count((GtkWindow *)(window), (gboolean)(setting));
}

void ok_window_reshow_with_initial_size(OkWidget * window) {
    gtk_window_reshow_with_initial_size((GtkWindow *)(window));
}

void ok_window_remove_accel_group(OkWidget * window, OkAccelGroup * accel_group) {
    gtk_window_remove_accel_group((GtkWindow *)(window), (GtkAccelGroup *)(accel_group));
}

int ok_window_propagate_key_event(OkWidget * window, void * event) {
    return (int)gtk_window_propagate_key_event((GtkWindow *)(window), (gpointer)(event));
}

OkWidget * ok_window_get_group(OkWidget * window) {
    return (OkWidget *)gtk_window_get_group((GtkWindow *)(window));
}

int ok_window_has_group(OkWidget * window) {
    return (int)gtk_window_has_group((GtkWindow *)(window));
}

OkGList * ok_window_list_toplevels(void) {
    return (OkGList *)gtk_window_list_toplevels();
}

void ok_window_set_interactive_debugging(int enable) {
    gtk_window_set_interactive_debugging((gboolean)(enable));
}

OkGType ok_text_iter_get_type(void) {
    return (OkGType)gtk_text_iter_get_type();
}

OkTextIter * ok_text_iter_copy(const OkTextIter * iter) {
    return (OkTextIter *)gtk_text_iter_copy((const GtkTextIter *)(iter));
}

void ok_text_iter_free(OkTextIter * iter) {
    gtk_text_iter_free((GtkTextIter *)(iter));
}

void ok_text_iter_assign(OkTextIter * iter, const OkTextIter * other) {
    gtk_text_iter_assign((GtkTextIter *)(iter), (const GtkTextIter *)(other));
}

OkTextBuffer * ok_text_iter_get_buffer(const OkTextIter * iter) {
    return (OkTextBuffer *)gtk_text_iter_get_buffer((const GtkTextIter *)(iter));
}

int ok_text_iter_is_start(const OkTextIter * iter) {
    return (int)gtk_text_iter_is_start((const GtkTextIter *)(iter));
}

int ok_text_iter_is_end(const OkTextIter * iter) {
    return (int)gtk_text_iter_is_end((const GtkTextIter *)(iter));
}

int ok_text_iter_in_range(const OkTextIter * iter, const OkTextIter * start, const OkTextIter * end) {
    return (int)gtk_text_iter_in_range((const GtkTextIter *)(iter), (const GtkTextIter *)(start), (const GtkTextIter *)(end));
}

void ok_text_iter_order(OkTextIter * first, OkTextIter * second) {
    gtk_text_iter_order((GtkTextIter *)(first), (GtkTextIter *)(second));
}

int ok_text_iter_forward_chars(OkTextIter * iter, int count) {
    return (int)gtk_text_iter_forward_chars((GtkTextIter *)(iter), (gint)(count));
}

int ok_text_iter_backward_chars(OkTextIter * iter, int count) {
    return (int)gtk_text_iter_backward_chars((GtkTextIter *)(iter), (gint)(count));
}

int ok_text_iter_forward_lines(OkTextIter * iter, int count) {
    return (int)gtk_text_iter_forward_lines((GtkTextIter *)(iter), (gint)(count));
}

int ok_text_iter_backward_lines(OkTextIter * iter, int count) {
    return (int)gtk_text_iter_backward_lines((GtkTextIter *)(iter), (gint)(count));
}

int ok_text_iter_forward_visible_lines(OkTextIter * iter, int count) {
    return (int)gtk_text_iter_forward_visible_lines((GtkTextIter *)(iter), (gint)(count));
}

int ok_text_iter_backward_visible_lines(OkTextIter * iter, int count) {
    return (int)gtk_text_iter_backward_visible_lines((GtkTextIter *)(iter), (gint)(count));
}

int ok_text_iter_forward_visible_line(OkTextIter * iter) {
    return (int)gtk_text_iter_forward_visible_line((GtkTextIter *)(iter));
}

int ok_text_iter_backward_visible_line(OkTextIter * iter) {
    return (int)gtk_text_iter_backward_visible_line((GtkTextIter *)(iter));
}

int ok_text_iter_forward_to_line_end(OkTextIter * iter) {
    return (int)gtk_text_iter_forward_to_line_end((GtkTextIter *)(iter));
}

int ok_text_iter_starts_line(const OkTextIter * iter) {
    return (int)gtk_text_iter_starts_line((const GtkTextIter *)(iter));
}

int ok_text_iter_ends_line(const OkTextIter * iter) {
    return (int)gtk_text_iter_ends_line((const GtkTextIter *)(iter));
}

void ok_text_iter_set_line_index(OkTextIter * iter, int byte_on_line) {
    gtk_text_iter_set_line_index((GtkTextIter *)(iter), (gint)(byte_on_line));
}

int ok_text_iter_get_bytes_in_line(const OkTextIter * iter) {
    return (int)gtk_text_iter_get_bytes_in_line((const GtkTextIter *)(iter));
}

int ok_text_iter_get_chars_in_line(const OkTextIter * iter) {
    return (int)gtk_text_iter_get_chars_in_line((const GtkTextIter *)(iter));
}

int ok_text_iter_get_visible_line_index(const OkTextIter * iter) {
    return (int)gtk_text_iter_get_visible_line_index((const GtkTextIter *)(iter));
}

int ok_text_iter_get_visible_line_offset(const OkTextIter * iter) {
    return (int)gtk_text_iter_get_visible_line_offset((const GtkTextIter *)(iter));
}

void ok_text_iter_set_visible_line_index(OkTextIter * iter, int byte_on_line) {
    gtk_text_iter_set_visible_line_index((GtkTextIter *)(iter), (gint)(byte_on_line));
}

void ok_text_iter_set_visible_line_offset(OkTextIter * iter, int char_on_line) {
    gtk_text_iter_set_visible_line_offset((GtkTextIter *)(iter), (gint)(char_on_line));
}

int ok_text_iter_is_cursor_position(const OkTextIter * iter) {
    return (int)gtk_text_iter_is_cursor_position((const GtkTextIter *)(iter));
}

int ok_text_iter_forward_cursor_position(OkTextIter * iter) {
    return (int)gtk_text_iter_forward_cursor_position((GtkTextIter *)(iter));
}

int ok_text_iter_backward_cursor_position(OkTextIter * iter) {
    return (int)gtk_text_iter_backward_cursor_position((GtkTextIter *)(iter));
}

int ok_text_iter_forward_cursor_positions(OkTextIter * iter, int count) {
    return (int)gtk_text_iter_forward_cursor_positions((GtkTextIter *)(iter), (gint)(count));
}

int ok_text_iter_backward_cursor_positions(OkTextIter * iter, int count) {
    return (int)gtk_text_iter_backward_cursor_positions((GtkTextIter *)(iter), (gint)(count));
}

int ok_text_iter_forward_visible_cursor_position(OkTextIter * iter) {
    return (int)gtk_text_iter_forward_visible_cursor_position((GtkTextIter *)(iter));
}

int ok_text_iter_backward_visible_cursor_position(OkTextIter * iter) {
    return (int)gtk_text_iter_backward_visible_cursor_position((GtkTextIter *)(iter));
}

int ok_text_iter_forward_visible_cursor_positions(OkTextIter * iter, int count) {
    return (int)gtk_text_iter_forward_visible_cursor_positions((GtkTextIter *)(iter), (gint)(count));
}

int ok_text_iter_backward_visible_cursor_positions(OkTextIter * iter, int count) {
    return (int)gtk_text_iter_backward_visible_cursor_positions((GtkTextIter *)(iter), (gint)(count));
}

int ok_text_iter_starts_word(const OkTextIter * iter) {
    return (int)gtk_text_iter_starts_word((const GtkTextIter *)(iter));
}

int ok_text_iter_ends_word(const OkTextIter * iter) {
    return (int)gtk_text_iter_ends_word((const GtkTextIter *)(iter));
}

int ok_text_iter_inside_word(const OkTextIter * iter) {
    return (int)gtk_text_iter_inside_word((const GtkTextIter *)(iter));
}

int ok_text_iter_forward_word_end(OkTextIter * iter) {
    return (int)gtk_text_iter_forward_word_end((GtkTextIter *)(iter));
}

int ok_text_iter_backward_word_start(OkTextIter * iter) {
    return (int)gtk_text_iter_backward_word_start((GtkTextIter *)(iter));
}

int ok_text_iter_forward_word_ends(OkTextIter * iter, int count) {
    return (int)gtk_text_iter_forward_word_ends((GtkTextIter *)(iter), (gint)(count));
}

int ok_text_iter_backward_word_starts(OkTextIter * iter, int count) {
    return (int)gtk_text_iter_backward_word_starts((GtkTextIter *)(iter), (gint)(count));
}

int ok_text_iter_forward_visible_word_end(OkTextIter * iter) {
    return (int)gtk_text_iter_forward_visible_word_end((GtkTextIter *)(iter));
}

int ok_text_iter_backward_visible_word_start(OkTextIter * iter) {
    return (int)gtk_text_iter_backward_visible_word_start((GtkTextIter *)(iter));
}

int ok_text_iter_forward_visible_word_ends(OkTextIter * iter, int count) {
    return (int)gtk_text_iter_forward_visible_word_ends((GtkTextIter *)(iter), (gint)(count));
}

int ok_text_iter_backward_visible_word_starts(OkTextIter * iter, int count) {
    return (int)gtk_text_iter_backward_visible_word_starts((GtkTextIter *)(iter), (gint)(count));
}

int ok_text_iter_starts_sentence(const OkTextIter * iter) {
    return (int)gtk_text_iter_starts_sentence((const GtkTextIter *)(iter));
}

int ok_text_iter_ends_sentence(const OkTextIter * iter) {
    return (int)gtk_text_iter_ends_sentence((const GtkTextIter *)(iter));
}

int ok_text_iter_inside_sentence(const OkTextIter * iter) {
    return (int)gtk_text_iter_inside_sentence((const GtkTextIter *)(iter));
}

int ok_text_iter_forward_sentence_end(OkTextIter * iter) {
    return (int)gtk_text_iter_forward_sentence_end((GtkTextIter *)(iter));
}

int ok_text_iter_backward_sentence_start(OkTextIter * iter) {
    return (int)gtk_text_iter_backward_sentence_start((GtkTextIter *)(iter));
}

int ok_text_iter_forward_sentence_ends(OkTextIter * iter, int count) {
    return (int)gtk_text_iter_forward_sentence_ends((GtkTextIter *)(iter), (gint)(count));
}

int ok_text_iter_backward_sentence_starts(OkTextIter * iter, int count) {
    return (int)gtk_text_iter_backward_sentence_starts((GtkTextIter *)(iter), (gint)(count));
}

char * ok_text_iter_get_text(const OkTextIter * start, const OkTextIter * end) {
    return (char *)gtk_text_iter_get_text((const GtkTextIter *)(start), (const GtkTextIter *)(end));
}

char * ok_text_iter_get_slice(const OkTextIter * start, const OkTextIter * end) {
    return (char *)gtk_text_iter_get_slice((const GtkTextIter *)(start), (const GtkTextIter *)(end));
}

char * ok_text_iter_get_visible_text(const OkTextIter * start, const OkTextIter * end) {
    return (char *)gtk_text_iter_get_visible_text((const GtkTextIter *)(start), (const GtkTextIter *)(end));
}

char * ok_text_iter_get_visible_slice(const OkTextIter * start, const OkTextIter * end) {
    return (char *)gtk_text_iter_get_visible_slice((const GtkTextIter *)(start), (const GtkTextIter *)(end));
}

int ok_text_iter_forward_search(const OkTextIter * iter, const char * str, OkTextSearchFlags flags, OkTextIter * match_start, OkTextIter * match_end, const OkTextIter * limit) {
    return (int)gtk_text_iter_forward_search((const GtkTextIter *)(iter), (const gchar *)(str), (GtkTextSearchFlags)(flags), (GtkTextIter *)(match_start), (GtkTextIter *)(match_end), (const GtkTextIter *)(limit));
}

int ok_text_iter_backward_search(const OkTextIter * iter, const char * str, OkTextSearchFlags flags, OkTextIter * match_start, OkTextIter * match_end, const OkTextIter * limit) {
    return (int)gtk_text_iter_backward_search((const GtkTextIter *)(iter), (const gchar *)(str), (GtkTextSearchFlags)(flags), (GtkTextIter *)(match_start), (GtkTextIter *)(match_end), (const GtkTextIter *)(limit));
}

int ok_text_iter_forward_find_char(OkTextIter * iter, OkTextCharPredicate pred, void * user_data, const OkTextIter * limit) {
    return (int)gtk_text_iter_forward_find_char((GtkTextIter *)(iter), (GtkTextCharPredicate)(pred), (gpointer)(user_data), (const GtkTextIter *)(limit));
}

int ok_text_iter_backward_find_char(OkTextIter * iter, OkTextCharPredicate pred, void * user_data, const OkTextIter * limit) {
    return (int)gtk_text_iter_backward_find_char((GtkTextIter *)(iter), (GtkTextCharPredicate)(pred), (gpointer)(user_data), (const GtkTextIter *)(limit));
}

int ok_text_iter_editable(const OkTextIter * iter, int default_setting) {
    return (int)gtk_text_iter_editable((const GtkTextIter *)(iter), (gboolean)(default_setting));
}

int ok_text_iter_can_insert(const OkTextIter * iter, int default_editability) {
    return (int)gtk_text_iter_can_insert((const GtkTextIter *)(iter), (gboolean)(default_editability));
}

OkGList * ok_text_iter_get_marks(const OkTextIter * iter) {
    return (OkGList *)gtk_text_iter_get_marks((const GtkTextIter *)(iter));
}

OkGList * ok_text_iter_get_tags(const OkTextIter * iter) {
    return (OkGList *)gtk_text_iter_get_tags((const GtkTextIter *)(iter));
}

OkGList * ok_text_iter_get_toggled_tags(const OkTextIter * iter, int toggled_on) {
    return (OkGList *)gtk_text_iter_get_toggled_tags((const GtkTextIter *)(iter), (gboolean)(toggled_on));
}

int ok_text_iter_has_tag(const OkTextIter * iter, void * tag) {
    return (int)gtk_text_iter_has_tag((const GtkTextIter *)(iter), (gpointer)(tag));
}

int ok_text_iter_toggles_tag(const OkTextIter * iter, void * tag) {
    return (int)gtk_text_iter_toggles_tag((const GtkTextIter *)(iter), (gpointer)(tag));
}

int ok_text_iter_begins_tag(const OkTextIter * iter, void * tag) {
    return (int)gtk_text_iter_begins_tag((const GtkTextIter *)(iter), (gpointer)(tag));
}

int ok_text_iter_ends_tag(const OkTextIter * iter, void * tag) {
    return (int)gtk_text_iter_ends_tag((const GtkTextIter *)(iter), (gpointer)(tag));
}

int ok_text_iter_forward_to_tag_toggle(OkTextIter * iter, void * tag) {
    return (int)gtk_text_iter_forward_to_tag_toggle((GtkTextIter *)(iter), (gpointer)(tag));
}

int ok_text_iter_backward_to_tag_toggle(OkTextIter * iter, void * tag) {
    return (int)gtk_text_iter_backward_to_tag_toggle((GtkTextIter *)(iter), (gpointer)(tag));
}

OkTextAttributes * ok_text_iter_get_attributes(const OkTextIter * iter) {
    return (OkTextAttributes *)gtk_text_iter_get_attributes((const GtkTextIter *)(iter));
}

OkPangoLanguage * ok_text_iter_get_language(const OkTextIter * iter) {
    return (OkPangoLanguage *)gtk_text_iter_get_language((const GtkTextIter *)(iter));
}

OkGdkPixbuf * ok_text_iter_get_pixbuf(const OkTextIter * iter) {
    return (OkGdkPixbuf *)gtk_text_iter_get_pixbuf((const GtkTextIter *)(iter));
}

OkTextChildAnchor * ok_text_iter_get_child_anchor(const OkTextIter * iter) {
    return (OkTextChildAnchor *)gtk_text_iter_get_child_anchor((const GtkTextIter *)(iter));
}

OkGType ok_text_buffer_get_type(void) {
    return (OkGType)gtk_text_buffer_get_type();
}

int ok_text_buffer_get_modified(OkTextBuffer * buffer) {
    return (int)gtk_text_buffer_get_modified((GtkTextBuffer *)(buffer));
}

void ok_text_buffer_set_modified(OkTextBuffer * buffer, int setting) {
    gtk_text_buffer_set_modified((GtkTextBuffer *)(buffer), (gboolean)(setting));
}

int ok_text_buffer_get_has_selection(OkTextBuffer * buffer) {
    return (int)gtk_text_buffer_get_has_selection((GtkTextBuffer *)(buffer));
}

void ok_text_buffer_select_range(OkTextBuffer * buffer, const OkTextIter * ins, const OkTextIter * bound) {
    gtk_text_buffer_select_range((GtkTextBuffer *)(buffer), (const GtkTextIter *)(ins), (const GtkTextIter *)(bound));
}

OkTextMark * ok_text_buffer_add_mark(OkTextBuffer * buffer, const char * mark_name, const OkTextIter * where) {
    return (OkTextMark *)gtk_text_buffer_add_mark((GtkTextBuffer *)(buffer), (const gchar *)(mark_name), (const GtkTextIter *)(where));
}

void ok_text_buffer_delete_mark(OkTextBuffer * buffer, OkTextMark * mark) {
    gtk_text_buffer_delete_mark((GtkTextBuffer *)(buffer), (GtkTextMark *)(mark));
}

void ok_text_buffer_delete_mark_by_name(OkTextBuffer * buffer, const char * name) {
    gtk_text_buffer_delete_mark_by_name((GtkTextBuffer *)(buffer), (const gchar *)(name));
}

void ok_text_buffer_move_mark_by_name(OkTextBuffer * buffer, const char * name, const OkTextIter * where) {
    gtk_text_buffer_move_mark_by_name((GtkTextBuffer *)(buffer), (const gchar *)(name), (const GtkTextIter *)(where));
}

OkTextTagTable * ok_text_buffer_get_tag_table(OkTextBuffer * buffer) {
    return (OkTextTagTable *)gtk_text_buffer_get_tag_table((GtkTextBuffer *)(buffer));
}

char * ok_text_buffer_get_slice(OkTextBuffer * buffer, const OkTextIter * start, const OkTextIter * end, int include_hidden_chars) {
    return (char *)gtk_text_buffer_get_slice((GtkTextBuffer *)(buffer), (const GtkTextIter *)(start), (const GtkTextIter *)(end), (gboolean)(include_hidden_chars));
}

void ok_text_buffer_add_selection_clipboard(OkTextBuffer * buffer, OkClipboard * clipboard) {
    gtk_text_buffer_add_selection_clipboard((GtkTextBuffer *)(buffer), (GtkClipboard *)(clipboard));
}

void ok_text_buffer_remove_selection_clipboard(OkTextBuffer * buffer, OkClipboard * clipboard) {
    gtk_text_buffer_remove_selection_clipboard((GtkTextBuffer *)(buffer), (GtkClipboard *)(clipboard));
}

void ok_text_buffer_copy_clipboard(OkTextBuffer * buffer, OkClipboard * clipboard) {
    gtk_text_buffer_copy_clipboard((GtkTextBuffer *)(buffer), (GtkClipboard *)(clipboard));
}

void ok_text_buffer_cut_clipboard(OkTextBuffer * buffer, OkClipboard * clipboard, int default_editable) {
    gtk_text_buffer_cut_clipboard((GtkTextBuffer *)(buffer), (GtkClipboard *)(clipboard), (gboolean)(default_editable));
}

void ok_text_buffer_paste_clipboard(OkTextBuffer * buffer, OkClipboard * clipboard, OkTextIter * override_location, int default_editable) {
    gtk_text_buffer_paste_clipboard((GtkTextBuffer *)(buffer), (GtkClipboard *)(clipboard), (GtkTextIter *)(override_location), (gboolean)(default_editable));
}

void ok_text_buffer_begin_user_action(OkTextBuffer * buffer) {
    gtk_text_buffer_begin_user_action((GtkTextBuffer *)(buffer));
}

void ok_text_buffer_end_user_action(OkTextBuffer * buffer) {
    gtk_text_buffer_end_user_action((GtkTextBuffer *)(buffer));
}

OkTargetList * ok_text_buffer_get_copy_target_list(OkTextBuffer * buffer) {
    return (OkTargetList *)gtk_text_buffer_get_copy_target_list((GtkTextBuffer *)(buffer));
}

OkTargetList * ok_text_buffer_get_paste_target_list(OkTextBuffer * buffer) {
    return (OkTargetList *)gtk_text_buffer_get_paste_target_list((GtkTextBuffer *)(buffer));
}

void ok_text_buffer_insert_range(OkTextBuffer * buffer, OkTextIter * iter, const OkTextIter * start, const OkTextIter * end) {
    gtk_text_buffer_insert_range((GtkTextBuffer *)(buffer), (GtkTextIter *)(iter), (const GtkTextIter *)(start), (const GtkTextIter *)(end));
}

int ok_text_buffer_insert_range_interactive(OkTextBuffer * buffer, OkTextIter * iter, const OkTextIter * start, const OkTextIter * end, int default_editable) {
    return (int)gtk_text_buffer_insert_range_interactive((GtkTextBuffer *)(buffer), (GtkTextIter *)(iter), (const GtkTextIter *)(start), (const GtkTextIter *)(end), (gboolean)(default_editable));
}

void ok_text_buffer_insert_pixbuf(OkTextBuffer * buffer, OkTextIter * iter, void * pixbuf) {
    gtk_text_buffer_insert_pixbuf((GtkTextBuffer *)(buffer), (GtkTextIter *)(iter), (gpointer)(pixbuf));
}

void ok_text_buffer_insert_child_anchor(OkTextBuffer * buffer, OkTextIter * iter, OkTextChildAnchor * anchor) {
    gtk_text_buffer_insert_child_anchor((GtkTextBuffer *)(buffer), (GtkTextIter *)(iter), (GtkTextChildAnchor *)(anchor));
}

void ok_text_buffer_insert_interactive(OkTextBuffer * buffer, OkTextIter * iter, const char * text, int len, int default_editable) {
    gtk_text_buffer_insert_interactive((GtkTextBuffer *)(buffer), (GtkTextIter *)(iter), (const gchar *)(text), (gint)(len), (gboolean)(default_editable));
}

void ok_text_buffer_insert_interactive_at_cursor(OkTextBuffer * buffer, const char * text, int len, int default_editable) {
    gtk_text_buffer_insert_interactive_at_cursor((GtkTextBuffer *)(buffer), (const gchar *)(text), (gint)(len), (gboolean)(default_editable));
}

int ok_text_buffer_delete_interactive(OkTextBuffer * buffer, OkTextIter * start_iter, OkTextIter * end_iter, int default_editable) {
    return (int)gtk_text_buffer_delete_interactive((GtkTextBuffer *)(buffer), (GtkTextIter *)(start_iter), (GtkTextIter *)(end_iter), (gboolean)(default_editable));
}

OkTextChildAnchor * ok_text_buffer_create_child_anchor(OkTextBuffer * buffer, OkTextIter * iter) {
    return (OkTextChildAnchor *)gtk_text_buffer_create_child_anchor((GtkTextBuffer *)(buffer), (GtkTextIter *)(iter));
}

void ok_text_buffer_get_iter_at_child_anchor(OkTextBuffer * buffer, OkTextIter * iter, OkTextChildAnchor * anchor) {
    gtk_text_buffer_get_iter_at_child_anchor((GtkTextBuffer *)(buffer), (GtkTextIter *)(iter), (GtkTextChildAnchor *)(anchor));
}

void ok_text_buffer_apply_tag(OkTextBuffer * buffer, void * tag, const OkTextIter * start, const OkTextIter * end) {
    gtk_text_buffer_apply_tag((GtkTextBuffer *)(buffer), (gpointer)(tag), (const GtkTextIter *)(start), (const GtkTextIter *)(end));
}

void ok_text_buffer_remove_tag(OkTextBuffer * buffer, void * tag, const OkTextIter * start, const OkTextIter * end) {
    gtk_text_buffer_remove_tag((GtkTextBuffer *)(buffer), (gpointer)(tag), (const GtkTextIter *)(start), (const GtkTextIter *)(end));
}

void ok_text_buffer_apply_tag_by_name(OkTextBuffer * buffer, const char * name, const OkTextIter * start, const OkTextIter * end) {
    gtk_text_buffer_apply_tag_by_name((GtkTextBuffer *)(buffer), (const gchar *)(name), (const GtkTextIter *)(start), (const GtkTextIter *)(end));
}

void ok_text_buffer_remove_tag_by_name(OkTextBuffer * buffer, const char * name, const OkTextIter * start, const OkTextIter * end) {
    gtk_text_buffer_remove_tag_by_name((GtkTextBuffer *)(buffer), (const gchar *)(name), (const GtkTextIter *)(start), (const GtkTextIter *)(end));
}

void ok_text_buffer_remove_all_tags(OkTextBuffer * buffer, const OkTextIter * start, const OkTextIter * end) {
    gtk_text_buffer_remove_all_tags((GtkTextBuffer *)(buffer), (const GtkTextIter *)(start), (const GtkTextIter *)(end));
}

OkGType ok_text_view_get_type(void) {
    return (OkGType)gtk_text_view_get_type();
}

void * ok_text_view_get_hadjustment(OkTextView * text_view) {
    return (void *)gtk_text_view_get_hadjustment((GtkTextView *)(text_view));
}

void * ok_text_view_get_vadjustment(OkTextView * text_view) {
    return (void *)gtk_text_view_get_vadjustment((GtkTextView *)(text_view));
}

void ok_text_view_set_border_window_size(OkTextView * text_view, OkTextWindowType type, int size) {
    gtk_text_view_set_border_window_size((GtkTextView *)(text_view), (GtkTextWindowType)(type), (gint)(size));
}

int ok_text_view_get_border_window_size(OkTextView * text_view, OkTextWindowType type) {
    return (int)gtk_text_view_get_border_window_size((GtkTextView *)(text_view), (GtkTextWindowType)(type));
}

void ok_text_view_set_justification(OkTextView * text_view, OkJustification justification) {
    gtk_text_view_set_justification((GtkTextView *)(text_view), (GtkJustification)(justification));
}

OkJustification ok_text_view_get_justification(OkTextView * text_view) {
    return (OkJustification)gtk_text_view_get_justification((GtkTextView *)(text_view));
}

void ok_text_view_set_overwrite(OkTextView * text_view, int overwrite) {
    gtk_text_view_set_overwrite((GtkTextView *)(text_view), (gboolean)(overwrite));
}

int ok_text_view_get_overwrite(OkTextView * text_view) {
    return (int)gtk_text_view_get_overwrite((GtkTextView *)(text_view));
}

int ok_text_view_get_pixels_above_lines(OkTextView * text_view) {
    return (int)gtk_text_view_get_pixels_above_lines((GtkTextView *)(text_view));
}

int ok_text_view_get_pixels_below_lines(OkTextView * text_view) {
    return (int)gtk_text_view_get_pixels_below_lines((GtkTextView *)(text_view));
}

int ok_text_view_get_pixels_inside_wrap(OkTextView * text_view) {
    return (int)gtk_text_view_get_pixels_inside_wrap((GtkTextView *)(text_view));
}

void ok_text_view_set_pixels_inside_wrap(OkTextView * text_view, int pixels_inside_wrap) {
    gtk_text_view_set_pixels_inside_wrap((GtkTextView *)(text_view), (gint)(pixels_inside_wrap));
}

void * ok_text_view_get_tabs(OkTextView * text_view) {
    return (void *)gtk_text_view_get_tabs((GtkTextView *)(text_view));
}

void ok_text_view_set_tabs(OkTextView * text_view, void * tabs) {
    gtk_text_view_set_tabs((GtkTextView *)(text_view), (gpointer)(tabs));
}

void ok_text_view_set_input_hints(OkTextView * text_view, int hints) {
    gtk_text_view_set_input_hints((GtkTextView *)(text_view), (gint)(hints));
}

int ok_text_view_get_input_hints(OkTextView * text_view) {
    return (int)gtk_text_view_get_input_hints((GtkTextView *)(text_view));
}

void ok_text_view_set_input_purpose(OkTextView * text_view, int purpose) {
    gtk_text_view_set_input_purpose((GtkTextView *)(text_view), (gint)(purpose));
}

int ok_text_view_get_input_purpose(OkTextView * text_view) {
    return (int)gtk_text_view_get_input_purpose((GtkTextView *)(text_view));
}

void ok_text_view_get_cursor_locations(OkTextView * text_view, const OkTextIter * iter, OkGdkRectangle * strong, OkGdkRectangle * weak) {
    gtk_text_view_get_cursor_locations((GtkTextView *)(text_view), (const GtkTextIter *)(iter), (GdkRectangle *)(strong), (GdkRectangle *)(weak));
}

void ok_text_view_get_visible_rect(OkTextView * text_view, OkGdkRectangle * visible_rect) {
    gtk_text_view_get_visible_rect((GtkTextView *)(text_view), (GdkRectangle *)(visible_rect));
}

void ok_text_view_get_iter_at_location(OkTextView * text_view, OkTextIter * iter, int x, int y) {
    gtk_text_view_get_iter_at_location((GtkTextView *)(text_view), (GtkTextIter *)(iter), (gint)(x), (gint)(y));
}

void ok_text_view_get_iter_at_position(OkTextView * text_view, OkTextIter * iter, int * trailing, int x, int y) {
    gtk_text_view_get_iter_at_position((GtkTextView *)(text_view), (GtkTextIter *)(iter), (gint *)(trailing), (gint)(x), (gint)(y));
}

void ok_text_view_buffer_to_window_coords(OkTextView * text_view, OkTextWindowType win, int buffer_x, int buffer_y, int * window_x, int * window_y) {
    gtk_text_view_buffer_to_window_coords((GtkTextView *)(text_view), (GtkTextWindowType)(win), (gint)(buffer_x), (gint)(buffer_y), (gint *)(window_x), (gint *)(window_y));
}

void ok_text_view_window_to_buffer_coords(OkTextView * text_view, OkTextWindowType win, int window_x, int window_y, int * buffer_x, int * buffer_y) {
    gtk_text_view_window_to_buffer_coords((GtkTextView *)(text_view), (GtkTextWindowType)(win), (gint)(window_x), (gint)(window_y), (gint *)(buffer_x), (gint *)(buffer_y));
}

void * ok_text_view_get_window(OkTextView * text_view, OkTextWindowType win) {
    return (void *)gtk_text_view_get_window((GtkTextView *)(text_view), (GtkTextWindowType)(win));
}

OkTextWindowType ok_text_view_get_window_type(OkTextView * text_view, void * window) {
    return (OkTextWindowType)gtk_text_view_get_window_type((GtkTextView *)(text_view), (gpointer)(window));
}

void ok_text_view_add_child_at_anchor(OkTextView * text_view, OkWidget * child, OkTextChildAnchor * anchor) {
    gtk_text_view_add_child_at_anchor((GtkTextView *)(text_view), (GtkWidget *)(child), (GtkTextChildAnchor *)(anchor));
}

void ok_text_view_add_child_in_window(OkTextView * text_view, OkWidget * child, OkTextWindowType which_window, int xpos, int ypos) {
    gtk_text_view_add_child_in_window((GtkTextView *)(text_view), (GtkWidget *)(child), (GtkTextWindowType)(which_window), (gint)(xpos), (gint)(ypos));
}

void ok_text_view_move_child(OkTextView * text_view, OkWidget * child, int xpos, int ypos) {
    gtk_text_view_move_child((GtkTextView *)(text_view), (GtkWidget *)(child), (gint)(xpos), (gint)(ypos));
}

int ok_text_view_forward_display_line(OkTextView * text_view, OkTextIter * iter) {
    return (int)gtk_text_view_forward_display_line((GtkTextView *)(text_view), (GtkTextIter *)(iter));
}

int ok_text_view_backward_display_line(OkTextView * text_view, OkTextIter * iter) {
    return (int)gtk_text_view_backward_display_line((GtkTextView *)(text_view), (GtkTextIter *)(iter));
}

int ok_text_view_forward_display_line_end(OkTextView * text_view, OkTextIter * iter) {
    return (int)gtk_text_view_forward_display_line_end((GtkTextView *)(text_view), (GtkTextIter *)(iter));
}

int ok_text_view_backward_display_line_start(OkTextView * text_view, OkTextIter * iter) {
    return (int)gtk_text_view_backward_display_line_start((GtkTextView *)(text_view), (GtkTextIter *)(iter));
}

int ok_text_view_starts_display_line(OkTextView * text_view, const OkTextIter * iter) {
    return (int)gtk_text_view_starts_display_line((GtkTextView *)(text_view), (const GtkTextIter *)(iter));
}

int ok_text_view_move_visually(OkTextView * text_view, OkTextIter * iter, int count) {
    return (int)gtk_text_view_move_visually((GtkTextView *)(text_view), (GtkTextIter *)(iter), (gint)(count));
}

int ok_text_view_move_mark_onscreen(OkTextView * text_view, OkTextMark * mark) {
    return (int)gtk_text_view_move_mark_onscreen((GtkTextView *)(text_view), (GtkTextMark *)(mark));
}

int ok_text_view_place_cursor_onscreen(OkTextView * text_view) {
    return (int)gtk_text_view_place_cursor_onscreen((GtkTextView *)(text_view));
}

void ok_text_view_reset_cursor_blink(OkTextView * text_view) {
    gtk_text_view_reset_cursor_blink((GtkTextView *)(text_view));
}

int ok_text_view_im_context_filter_keypress(OkTextView * text_view, void * event) {
    return (int)gtk_text_view_im_context_filter_keypress((GtkTextView *)(text_view), (gpointer)(event));
}

void ok_text_view_reset_im_context(OkTextView * text_view) {
    gtk_text_view_reset_im_context((GtkTextView *)(text_view));
}

void * ok_text_view_get_default_attributes(OkTextView * text_view) {
    return (void *)gtk_text_view_get_default_attributes((GtkTextView *)(text_view));
}

OkGType ok_icon_source_get_type(void) {
    return (OkGType)gtk_icon_source_get_type();
}

OkIconSource * ok_icon_source_new(void) {
    return (OkIconSource *)gtk_icon_source_new();
}

OkIconSource * ok_icon_source_copy(const OkIconSource * source) {
    return (OkIconSource *)gtk_icon_source_copy((const GtkIconSource *)(source));
}

void ok_icon_source_free(OkIconSource * source) {
    gtk_icon_source_free((GtkIconSource *)(source));
}

void ok_icon_source_set_filename(OkIconSource * source, const char * filename) {
    gtk_icon_source_set_filename((GtkIconSource *)(source), (const gchar *)(filename));
}

const char * ok_icon_source_get_filename(const OkIconSource * source) {
    return (const char *)gtk_icon_source_get_filename((const GtkIconSource *)(source));
}

void ok_icon_source_set_icon_name(OkIconSource * source, const char * icon_name) {
    gtk_icon_source_set_icon_name((GtkIconSource *)(source), (const gchar *)(icon_name));
}

const char * ok_icon_source_get_icon_name(const OkIconSource * source) {
    return (const char *)gtk_icon_source_get_icon_name((const GtkIconSource *)(source));
}

void ok_icon_source_set_pixbuf(OkIconSource * source, OkGdkPixbuf * pixbuf) {
    gtk_icon_source_set_pixbuf((GtkIconSource *)(source), (GdkPixbuf *)(pixbuf));
}

OkGdkPixbuf * ok_icon_source_get_pixbuf(const OkIconSource * source) {
    return (OkGdkPixbuf *)gtk_icon_source_get_pixbuf((const GtkIconSource *)(source));
}

void ok_icon_source_set_size(OkIconSource * source, OkIconSize size) {
    gtk_icon_source_set_size((GtkIconSource *)(source), (GtkIconSize)(size));
}

OkIconSize ok_icon_source_get_size(const OkIconSource * source) {
    return (OkIconSize)gtk_icon_source_get_size((const GtkIconSource *)(source));
}

void ok_icon_source_set_size_wildcarded(OkIconSource * source, int setting) {
    gtk_icon_source_set_size_wildcarded((GtkIconSource *)(source), (gboolean)(setting));
}

int ok_icon_source_get_size_wildcarded(const OkIconSource * source) {
    return (int)gtk_icon_source_get_size_wildcarded((const GtkIconSource *)(source));
}

void ok_icon_source_set_state(OkIconSource * source, OkStateType state) {
    gtk_icon_source_set_state((GtkIconSource *)(source), (GtkStateType)(state));
}

OkStateType ok_icon_source_get_state(const OkIconSource * source) {
    return (OkStateType)gtk_icon_source_get_state((const GtkIconSource *)(source));
}

void ok_icon_source_set_state_wildcarded(OkIconSource * source, int setting) {
    gtk_icon_source_set_state_wildcarded((GtkIconSource *)(source), (gboolean)(setting));
}

int ok_icon_source_get_state_wildcarded(const OkIconSource * source) {
    return (int)gtk_icon_source_get_state_wildcarded((const GtkIconSource *)(source));
}

void ok_icon_source_set_direction(OkIconSource * source, OkTextDirection direction) {
    gtk_icon_source_set_direction((GtkIconSource *)(source), (GtkTextDirection)(direction));
}

OkTextDirection ok_icon_source_get_direction(const OkIconSource * source) {
    return (OkTextDirection)gtk_icon_source_get_direction((const GtkIconSource *)(source));
}

void ok_icon_source_set_direction_wildcarded(OkIconSource * source, int setting) {
    gtk_icon_source_set_direction_wildcarded((GtkIconSource *)(source), (gboolean)(setting));
}

int ok_icon_source_get_direction_wildcarded(const OkIconSource * source) {
    return (int)gtk_icon_source_get_direction_wildcarded((const GtkIconSource *)(source));
}

OkGType ok_icon_info_get_type(void) {
    return (OkGType)gtk_icon_info_get_type();
}

OkIconInfo * ok_icon_info_new_for_pixbuf(OkIconTheme * icon_theme, OkGdkPixbuf * pixbuf) {
    return (OkIconInfo *)gtk_icon_info_new_for_pixbuf((GtkIconTheme *)(icon_theme), (GdkPixbuf *)(pixbuf));
}

OkIconInfo * ok_icon_info_copy(OkIconInfo * icon_info) {
    return (OkIconInfo *)gtk_icon_info_copy((GtkIconInfo *)(icon_info));
}

void ok_icon_info_free(OkIconInfo * icon_info) {
    gtk_icon_info_free((GtkIconInfo *)(icon_info));
}

char * ok_icon_info_get_filename(OkIconInfo * icon_info) {
    return (char *)gtk_icon_info_get_filename((GtkIconInfo *)(icon_info));
}

char * ok_icon_info_get_display_name(OkIconInfo * icon_info) {
    return (char *)gtk_icon_info_get_display_name((GtkIconInfo *)(icon_info));
}

OkGdkPixbuf * ok_icon_info_get_builtin_pixbuf(OkIconInfo * icon_info) {
    return (OkGdkPixbuf *)gtk_icon_info_get_builtin_pixbuf((GtkIconInfo *)(icon_info));
}

int ok_icon_info_get_embedded_rect(OkIconInfo * icon_info, OkGdkRectangle * rectangle) {
    return (int)gtk_icon_info_get_embedded_rect((GtkIconInfo *)(icon_info), (GdkRectangle *)(rectangle));
}

int ok_icon_info_get_attach_points(OkIconInfo * icon_info, OkGdkPoint ** points, int * n_points) {
    return (int)gtk_icon_info_get_attach_points((GtkIconInfo *)(icon_info), (GdkPoint **)(points), (gint *)(n_points));
}

int ok_icon_info_get_base_size(OkIconInfo * icon_info) {
    return (int)gtk_icon_info_get_base_size((GtkIconInfo *)(icon_info));
}

int ok_icon_info_get_base_scale(OkIconInfo * icon_info) {
    return (int)gtk_icon_info_get_base_scale((GtkIconInfo *)(icon_info));
}

int ok_icon_info_is_symbolic(OkIconInfo * icon_info) {
    return (int)gtk_icon_info_is_symbolic((GtkIconInfo *)(icon_info));
}

void ok_icon_info_set_raw_coordinates(OkIconInfo * icon_info, int raw_coordinates) {
    gtk_icon_info_set_raw_coordinates((GtkIconInfo *)(icon_info), (gboolean)(raw_coordinates));
}

OkGdkPixbuf * ok_icon_info_load_icon(OkIconInfo * icon_info, OkGError ** error) {
    return (OkGdkPixbuf *)gtk_icon_info_load_icon((GtkIconInfo *)(icon_info), (GError **)(error));
}

OkGdkPixbuf * ok_icon_info_load_symbolic(OkIconInfo * icon_info, const OkGdkRGBA * fg, const OkGdkRGBA * success_color, const OkGdkRGBA * warning_color, const OkGdkRGBA * error_color, int * was_symbolic, OkGError ** error) {
    return (OkGdkPixbuf *)gtk_icon_info_load_symbolic((GtkIconInfo *)(icon_info), (const GdkRGBA *)(fg), (const GdkRGBA *)(success_color), (const GdkRGBA *)(warning_color), (const GdkRGBA *)(error_color), (gboolean *)(was_symbolic), (GError **)(error));
}

OkGdkPixbuf * ok_icon_info_load_symbolic_for_context(OkIconInfo * icon_info, OkStyleContext * context, int * was_symbolic, OkGError ** error) {
    return (OkGdkPixbuf *)gtk_icon_info_load_symbolic_for_context((GtkIconInfo *)(icon_info), (GtkStyleContext *)(context), (gboolean *)(was_symbolic), (GError **)(error));
}

OkGdkPixbuf * ok_icon_info_load_symbolic_for_style(OkIconInfo * icon_info, OkStyle * style, OkStateType state, int * was_symbolic, OkGError ** error) {
    return (OkGdkPixbuf *)gtk_icon_info_load_symbolic_for_style((GtkIconInfo *)(icon_info), (GtkStyle *)(style), (GtkStateType)(state), (gboolean *)(was_symbolic), (GError **)(error));
}

void * ok_icon_info_load_surface(OkIconInfo * icon_info, void * display, OkGError ** error) {
    return (void *)gtk_icon_info_load_surface((GtkIconInfo *)(icon_info), (gpointer)(display), (GError **)(error));
}

void ok_icon_info_load_icon_async(OkIconInfo * icon_info, void * cancellable, void * callback, void * user_data) {
    gtk_icon_info_load_icon_async((GtkIconInfo *)(icon_info), (gpointer)(cancellable), (gpointer)(callback), (gpointer)(user_data));
}

OkGdkPixbuf * ok_icon_info_load_icon_finish(OkIconInfo * icon_info, void * res, OkGError ** error) {
    return (OkGdkPixbuf *)gtk_icon_info_load_icon_finish((GtkIconInfo *)(icon_info), (gpointer)(res), (GError **)(error));
}

void ok_icon_info_load_symbolic_async(OkIconInfo * icon_info, const OkGdkRGBA * fg, const OkGdkRGBA * success_color, const OkGdkRGBA * warning_color, const OkGdkRGBA * error_color, void * cancellable, void * callback, void * user_data) {
    gtk_icon_info_load_symbolic_async((GtkIconInfo *)(icon_info), (const GdkRGBA *)(fg), (const GdkRGBA *)(success_color), (const GdkRGBA *)(warning_color), (const GdkRGBA *)(error_color), (gpointer)(cancellable), (gpointer)(callback), (gpointer)(user_data));
}

OkGdkPixbuf * ok_icon_info_load_symbolic_finish(OkIconInfo * icon_info, void * res, int * was_symbolic, OkGError ** error) {
    return (OkGdkPixbuf *)gtk_icon_info_load_symbolic_finish((GtkIconInfo *)(icon_info), (gpointer)(res), (gboolean *)(was_symbolic), (GError **)(error));
}

void ok_icon_info_load_symbolic_for_context_async(OkIconInfo * icon_info, OkStyleContext * context, void * cancellable, void * callback, void * user_data) {
    gtk_icon_info_load_symbolic_for_context_async((GtkIconInfo *)(icon_info), (GtkStyleContext *)(context), (gpointer)(cancellable), (gpointer)(callback), (gpointer)(user_data));
}

OkGdkPixbuf * ok_icon_info_load_symbolic_for_context_finish(OkIconInfo * icon_info, void * res, int * was_symbolic, OkGError ** error) {
    return (OkGdkPixbuf *)gtk_icon_info_load_symbolic_for_context_finish((GtkIconInfo *)(icon_info), (gpointer)(res), (gboolean *)(was_symbolic), (GError **)(error));
}

OkIconSize ok_icon_size_register(const char * name, int width, int height) {
    return (OkIconSize)gtk_icon_size_register((const gchar *)(name), (gint)(width), (gint)(height));
}

void ok_icon_size_register_alias(const char * alias, OkIconSize target) {
    gtk_icon_size_register_alias((const gchar *)(alias), (GtkIconSize)(target));
}

OkIconSize ok_icon_size_from_name(const char * name) {
    return (OkIconSize)gtk_icon_size_from_name((const gchar *)(name));
}

const char * ok_icon_size_get_name(OkIconSize size) {
    return (const char *)gtk_icon_size_get_name((GtkIconSize)(size));
}

int ok_icon_size_lookup(OkIconSize size, int * width, int * height) {
    return (int)gtk_icon_size_lookup((GtkIconSize)(size), (gint *)(width), (gint *)(height));
}

int ok_icon_size_lookup_for_settings(void * settings, OkIconSize size, int * width, int * height) {
    return (int)gtk_icon_size_lookup_for_settings((gpointer)(settings), (GtkIconSize)(size), (gint *)(width), (gint *)(height));
}

OkGType ok_icon_set_get_type(void) {
    return (OkGType)gtk_icon_set_get_type();
}

OkIconSet * ok_icon_set_new(void) {
    return (OkIconSet *)gtk_icon_set_new();
}

OkIconSet * ok_icon_set_new_from_pixbuf(OkGdkPixbuf * pixbuf) {
    return (OkIconSet *)gtk_icon_set_new_from_pixbuf((GdkPixbuf *)(pixbuf));
}

OkIconSet * ok_icon_set_ref(OkIconSet * icon_set) {
    return (OkIconSet *)gtk_icon_set_ref((GtkIconSet *)(icon_set));
}

void ok_icon_set_unref(OkIconSet * icon_set) {
    gtk_icon_set_unref((GtkIconSet *)(icon_set));
}

OkIconSet * ok_icon_set_copy(OkIconSet * icon_set) {
    return (OkIconSet *)gtk_icon_set_copy((GtkIconSet *)(icon_set));
}

void ok_icon_set_add_source(OkIconSet * icon_set, const OkIconSource * source) {
    gtk_icon_set_add_source((GtkIconSet *)(icon_set), (const GtkIconSource *)(source));
}

void ok_icon_set_get_sizes(OkIconSet * icon_set, OkIconSize ** sizes, int * n_sizes) {
    gtk_icon_set_get_sizes((GtkIconSet *)(icon_set), (GtkIconSize **)(sizes), (gint *)(n_sizes));
}

OkGdkPixbuf * ok_icon_set_render_icon_pixbuf(OkIconSet * icon_set, OkStyleContext * context, OkIconSize size) {
    return (OkGdkPixbuf *)gtk_icon_set_render_icon_pixbuf((GtkIconSet *)(icon_set), (GtkStyleContext *)(context), (GtkIconSize)(size));
}

OkGdkPixbuf * ok_icon_set_render_icon(OkIconSet * icon_set, OkStyle * style, OkTextDirection direction, OkStateType state, OkIconSize size, OkWidget * widget, const char * detail) {
    return (OkGdkPixbuf *)gtk_icon_set_render_icon((GtkIconSet *)(icon_set), (GtkStyle *)(style), (GtkTextDirection)(direction), (GtkStateType)(state), (GtkIconSize)(size), (GtkWidget *)(widget), (const gchar *)(detail));
}

void * ok_icon_set_render_icon_surface(OkIconSet * icon_set, OkStyleContext * context, OkIconSize size, double scale, void * reference_window, const char * detail, void * display) {
    return (void *)gtk_icon_set_render_icon_surface((GtkIconSet *)(icon_set), (GtkStyleContext *)(context), (GtkIconSize)(size), (gdouble)(scale), (gpointer)(reference_window), (const gchar *)(detail), (gpointer)(display));
}

OkGType ok_icon_factory_get_type(void) {
    return (OkGType)gtk_icon_factory_get_type();
}

OkIconFactory * ok_icon_factory_new(void) {
    return (OkIconFactory *)gtk_icon_factory_new();
}

void ok_icon_factory_add(OkIconFactory * factory, const char * stock_id, OkIconSet * icon_set) {
    gtk_icon_factory_add((GtkIconFactory *)(factory), (const gchar *)(stock_id), (GtkIconSet *)(icon_set));
}

OkIconSet * ok_icon_factory_lookup(OkIconFactory * factory, const char * stock_id) {
    return (OkIconSet *)gtk_icon_factory_lookup((GtkIconFactory *)(factory), (const gchar *)(stock_id));
}

void ok_icon_factory_add_default(OkIconFactory * factory) {
    gtk_icon_factory_add_default((GtkIconFactory *)(factory));
}

void ok_icon_factory_remove_default(OkIconFactory * factory) {
    gtk_icon_factory_remove_default((GtkIconFactory *)(factory));
}

OkIconSet * ok_icon_factory_lookup_default(const char * stock_id) {
    return (OkIconSet *)gtk_icon_factory_lookup_default((const gchar *)(stock_id));
}

OkGType ok_icon_theme_get_type(void) {
    return (OkGType)gtk_icon_theme_get_type();
}

OkIconTheme * ok_icon_theme_new(void) {
    return (OkIconTheme *)gtk_icon_theme_new();
}

OkIconTheme * ok_icon_theme_get_default(void) {
    return (OkIconTheme *)gtk_icon_theme_get_default();
}

OkIconTheme * ok_icon_theme_get_for_screen(OkGdkScreen * screen) {
    return (OkIconTheme *)gtk_icon_theme_get_for_screen((GdkScreen *)(screen));
}

void ok_icon_theme_set_screen(OkIconTheme * icon_theme, OkGdkScreen * screen) {
    gtk_icon_theme_set_screen((GtkIconTheme *)(icon_theme), (GdkScreen *)(screen));
}

void ok_icon_theme_set_search_path(OkIconTheme * icon_theme, const char *const * path, int n_elements) {
    gtk_icon_theme_set_search_path((GtkIconTheme *)(icon_theme), (const gchar *const *)(path), (gint)(n_elements));
}

void ok_icon_theme_get_search_path(OkIconTheme * icon_theme, char *** path, int * n_elements) {
    gtk_icon_theme_get_search_path((GtkIconTheme *)(icon_theme), (gchar ***)(path), (gint *)(n_elements));
}

void ok_icon_theme_append_search_path(OkIconTheme * icon_theme, const char * path) {
    gtk_icon_theme_append_search_path((GtkIconTheme *)(icon_theme), (const gchar *)(path));
}

void ok_icon_theme_prepend_search_path(OkIconTheme * icon_theme, const char * path) {
    gtk_icon_theme_prepend_search_path((GtkIconTheme *)(icon_theme), (const gchar *)(path));
}

void ok_icon_theme_add_resource_path(OkIconTheme * icon_theme, const char * path) {
    gtk_icon_theme_add_resource_path((GtkIconTheme *)(icon_theme), (const gchar *)(path));
}

void ok_icon_theme_set_custom_theme(OkIconTheme * icon_theme, const char * theme_name) {
    gtk_icon_theme_set_custom_theme((GtkIconTheme *)(icon_theme), (const gchar *)(theme_name));
}

void ok_icon_theme_add_builtin_icon(const char * icon_name, int size, OkGdkPixbuf * pixbuf) {
    gtk_icon_theme_add_builtin_icon((const gchar *)(icon_name), (gint)(size), (GdkPixbuf *)(pixbuf));
}

int ok_icon_theme_has_icon(OkIconTheme * icon_theme, const char * icon_name) {
    return (int)gtk_icon_theme_has_icon((GtkIconTheme *)(icon_theme), (const gchar *)(icon_name));
}

char ** ok_icon_theme_list_icons(OkIconTheme * icon_theme, const char * context) {
    return (char **)gtk_icon_theme_list_icons((GtkIconTheme *)(icon_theme), (const gchar *)(context));
}

char ** ok_icon_theme_list_contexts(OkIconTheme * icon_theme) {
    return (char **)gtk_icon_theme_list_contexts((GtkIconTheme *)(icon_theme));
}

char * ok_icon_theme_get_example_icon_name(OkIconTheme * icon_theme) {
    return (char *)gtk_icon_theme_get_example_icon_name((GtkIconTheme *)(icon_theme));
}

int * ok_icon_theme_get_icon_sizes(OkIconTheme * icon_theme, const char * icon_name) {
    return (int *)gtk_icon_theme_get_icon_sizes((GtkIconTheme *)(icon_theme), (const gchar *)(icon_name));
}

int ok_icon_theme_rescan_if_needed(OkIconTheme * icon_theme) {
    return (int)gtk_icon_theme_rescan_if_needed((GtkIconTheme *)(icon_theme));
}

OkIconInfo * ok_icon_theme_lookup_icon(OkIconTheme * icon_theme, const char * icon_name, int size, int flags) {
    return (OkIconInfo *)gtk_icon_theme_lookup_icon((GtkIconTheme *)(icon_theme), (const gchar *)(icon_name), (gint)(size), (gint)(flags));
}

OkIconInfo * ok_icon_theme_lookup_icon_for_scale(OkIconTheme * icon_theme, const char * icon_name, int size, int scale, int flags) {
    return (OkIconInfo *)gtk_icon_theme_lookup_icon_for_scale((GtkIconTheme *)(icon_theme), (const gchar *)(icon_name), (gint)(size), (gint)(scale), (gint)(flags));
}

OkIconInfo * ok_icon_theme_lookup_by_gicon(OkIconTheme * icon_theme, void * icon, int size, int flags) {
    return (OkIconInfo *)gtk_icon_theme_lookup_by_gicon((GtkIconTheme *)(icon_theme), (gpointer)(icon), (gint)(size), (gint)(flags));
}

OkIconInfo * ok_icon_theme_lookup_by_gicon_for_scale(OkIconTheme * icon_theme, void * icon, int size, int scale, int flags) {
    return (OkIconInfo *)gtk_icon_theme_lookup_by_gicon_for_scale((GtkIconTheme *)(icon_theme), (gpointer)(icon), (gint)(size), (gint)(scale), (gint)(flags));
}

OkGdkPixbuf * ok_icon_theme_load_icon(OkIconTheme * icon_theme, const char * icon_name, int size, int flags, OkGError ** error) {
    return (OkGdkPixbuf *)gtk_icon_theme_load_icon((GtkIconTheme *)(icon_theme), (const gchar *)(icon_name), (gint)(size), (gint)(flags), (GError **)(error));
}

OkGdkPixbuf * ok_icon_theme_load_icon_for_scale(OkIconTheme * icon_theme, const char * icon_name, int size, int scale, int flags, OkGError ** error) {
    return (OkGdkPixbuf *)gtk_icon_theme_load_icon_for_scale((GtkIconTheme *)(icon_theme), (const gchar *)(icon_name), (gint)(size), (gint)(scale), (gint)(flags), (GError **)(error));
}

void * ok_icon_theme_load_surface(OkIconTheme * icon_theme, const char * icon_name, int size, int scale, void * reference_window, int flags, OkGError ** error) {
    return (void *)gtk_icon_theme_load_surface((GtkIconTheme *)(icon_theme), (const gchar *)(icon_name), (gint)(size), (gint)(scale), (gpointer)(reference_window), (gint)(flags), (GError **)(error));
}

OkGdkPixbuf * ok_icon_theme_choose_icon(OkIconTheme * icon_theme, const char ** icon_names, int size, int flags) {
    return (OkGdkPixbuf *)gtk_icon_theme_choose_icon((GtkIconTheme *)(icon_theme), (const gchar **)(icon_names), (gint)(size), (gint)(flags));
}

OkGdkPixbuf * ok_icon_theme_choose_icon_for_scale(OkIconTheme * icon_theme, const char ** icon_names, int size, int scale, int flags) {
    return (OkGdkPixbuf *)gtk_icon_theme_choose_icon_for_scale((GtkIconTheme *)(icon_theme), (const gchar **)(icon_names), (gint)(size), (gint)(scale), (gint)(flags));
}

unsigned int ok_icon_theme_error_quark(void) {
    return (unsigned int)gtk_icon_theme_error_quark();
}

OkGType ok_print_settings_get_type(void) {
    return (OkGType)gtk_print_settings_get_type();
}

OkPrintSettings * ok_print_settings_new(void) {
    return (OkPrintSettings *)gtk_print_settings_new();
}

OkPrintSettings * ok_print_settings_copy(OkPrintSettings * other) {
    return (OkPrintSettings *)gtk_print_settings_copy((GtkPrintSettings *)(other));
}

OkPrintSettings * ok_print_settings_new_from_file(const char * file_name, OkGError ** error) {
    return (OkPrintSettings *)gtk_print_settings_new_from_file((const gchar *)(file_name), (GError **)(error));
}

int ok_print_settings_load_file(OkPrintSettings * settings, const char * file_name, OkGError ** error) {
    return (int)gtk_print_settings_load_file((GtkPrintSettings *)(settings), (const gchar *)(file_name), (GError **)(error));
}

int ok_print_settings_to_file(OkPrintSettings * settings, const char * file_name, OkGError ** error) {
    return (int)gtk_print_settings_to_file((GtkPrintSettings *)(settings), (const gchar *)(file_name), (GError **)(error));
}

OkPrintSettings * ok_print_settings_new_from_key_file(void * key_file, const char * group_name, OkGError ** error) {
    return (OkPrintSettings *)gtk_print_settings_new_from_key_file((gpointer)(key_file), (const gchar *)(group_name), (GError **)(error));
}

int ok_print_settings_load_key_file(OkPrintSettings * settings, void * key_file, const char * group_name, OkGError ** error) {
    return (int)gtk_print_settings_load_key_file((GtkPrintSettings *)(settings), (gpointer)(key_file), (const gchar *)(group_name), (GError **)(error));
}

void ok_print_settings_to_key_file(OkPrintSettings * settings, void * key_file, const char * group_name) {
    gtk_print_settings_to_key_file((GtkPrintSettings *)(settings), (gpointer)(key_file), (const gchar *)(group_name));
}

int ok_print_settings_has_key(OkPrintSettings * settings, const char * key) {
    return (int)gtk_print_settings_has_key((GtkPrintSettings *)(settings), (const gchar *)(key));
}

const char * ok_print_settings_get(OkPrintSettings * settings, const char * key) {
    return (const char *)gtk_print_settings_get((GtkPrintSettings *)(settings), (const gchar *)(key));
}

void ok_print_settings_set(OkPrintSettings * settings, const char * key, const char * value) {
    gtk_print_settings_set((GtkPrintSettings *)(settings), (const gchar *)(key), (const gchar *)(value));
}

void ok_print_settings_unset(OkPrintSettings * settings, const char * key) {
    gtk_print_settings_unset((GtkPrintSettings *)(settings), (const gchar *)(key));
}

void ok_print_settings_foreach(OkPrintSettings * settings, void * func, void * user_data) {
    gtk_print_settings_foreach((GtkPrintSettings *)(settings), (gpointer)(func), (gpointer)(user_data));
}

int ok_print_settings_get_bool(OkPrintSettings * settings, const char * key) {
    return (int)gtk_print_settings_get_bool((GtkPrintSettings *)(settings), (const gchar *)(key));
}

void ok_print_settings_set_bool(OkPrintSettings * settings, const char * key, int value) {
    gtk_print_settings_set_bool((GtkPrintSettings *)(settings), (const gchar *)(key), (gboolean)(value));
}

double ok_print_settings_get_double(OkPrintSettings * settings, const char * key) {
    return (double)gtk_print_settings_get_double((GtkPrintSettings *)(settings), (const gchar *)(key));
}

double ok_print_settings_get_double_with_default(OkPrintSettings * settings, const char * key, double def) {
    return (double)gtk_print_settings_get_double_with_default((GtkPrintSettings *)(settings), (const gchar *)(key), (gdouble)(def));
}

void ok_print_settings_set_double(OkPrintSettings * settings, const char * key, double value) {
    gtk_print_settings_set_double((GtkPrintSettings *)(settings), (const gchar *)(key), (gdouble)(value));
}

double ok_print_settings_get_length(OkPrintSettings * settings, const char * key, OkUnit unit) {
    return (double)gtk_print_settings_get_length((GtkPrintSettings *)(settings), (const gchar *)(key), (GtkUnit)(unit));
}

void ok_print_settings_set_length(OkPrintSettings * settings, const char * key, double value, OkUnit unit) {
    gtk_print_settings_set_length((GtkPrintSettings *)(settings), (const gchar *)(key), (gdouble)(value), (GtkUnit)(unit));
}

int ok_print_settings_get_int(OkPrintSettings * settings, const char * key) {
    return (int)gtk_print_settings_get_int((GtkPrintSettings *)(settings), (const gchar *)(key));
}

int ok_print_settings_get_int_with_default(OkPrintSettings * settings, const char * key, int def) {
    return (int)gtk_print_settings_get_int_with_default((GtkPrintSettings *)(settings), (const gchar *)(key), (gint)(def));
}

void ok_print_settings_set_int(OkPrintSettings * settings, const char * key, int value) {
    gtk_print_settings_set_int((GtkPrintSettings *)(settings), (const gchar *)(key), (gint)(value));
}

const char * ok_print_settings_get_printer(OkPrintSettings * settings) {
    return (const char *)gtk_print_settings_get_printer((GtkPrintSettings *)(settings));
}

void ok_print_settings_set_printer(OkPrintSettings * settings, const char * printer) {
    gtk_print_settings_set_printer((GtkPrintSettings *)(settings), (const gchar *)(printer));
}

OkPageOrientation ok_print_settings_get_orientation(OkPrintSettings * settings) {
    return (OkPageOrientation)gtk_print_settings_get_orientation((GtkPrintSettings *)(settings));
}

void ok_print_settings_set_orientation(OkPrintSettings * settings, OkPageOrientation orientation) {
    gtk_print_settings_set_orientation((GtkPrintSettings *)(settings), (GtkPageOrientation)(orientation));
}

OkPaperSize * ok_print_settings_get_paper_size(OkPrintSettings * settings) {
    return (OkPaperSize *)gtk_print_settings_get_paper_size((GtkPrintSettings *)(settings));
}

void ok_print_settings_set_paper_size(OkPrintSettings * settings, OkPaperSize * paper_size) {
    gtk_print_settings_set_paper_size((GtkPrintSettings *)(settings), (GtkPaperSize *)(paper_size));
}

double ok_print_settings_get_paper_width(OkPrintSettings * settings, OkUnit unit) {
    return (double)gtk_print_settings_get_paper_width((GtkPrintSettings *)(settings), (GtkUnit)(unit));
}

void ok_print_settings_set_paper_width(OkPrintSettings * settings, double width, OkUnit unit) {
    gtk_print_settings_set_paper_width((GtkPrintSettings *)(settings), (gdouble)(width), (GtkUnit)(unit));
}

double ok_print_settings_get_paper_height(OkPrintSettings * settings, OkUnit unit) {
    return (double)gtk_print_settings_get_paper_height((GtkPrintSettings *)(settings), (GtkUnit)(unit));
}

void ok_print_settings_set_paper_height(OkPrintSettings * settings, double height, OkUnit unit) {
    gtk_print_settings_set_paper_height((GtkPrintSettings *)(settings), (gdouble)(height), (GtkUnit)(unit));
}

int ok_print_settings_get_use_color(OkPrintSettings * settings) {
    return (int)gtk_print_settings_get_use_color((GtkPrintSettings *)(settings));
}

void ok_print_settings_set_use_color(OkPrintSettings * settings, int use_color) {
    gtk_print_settings_set_use_color((GtkPrintSettings *)(settings), (gboolean)(use_color));
}

int ok_print_settings_get_collate(OkPrintSettings * settings) {
    return (int)gtk_print_settings_get_collate((GtkPrintSettings *)(settings));
}

void ok_print_settings_set_collate(OkPrintSettings * settings, int collate) {
    gtk_print_settings_set_collate((GtkPrintSettings *)(settings), (gboolean)(collate));
}

int ok_print_settings_get_reverse(OkPrintSettings * settings) {
    return (int)gtk_print_settings_get_reverse((GtkPrintSettings *)(settings));
}

void ok_print_settings_set_reverse(OkPrintSettings * settings, int reverse) {
    gtk_print_settings_set_reverse((GtkPrintSettings *)(settings), (gboolean)(reverse));
}

OkPrintDuplex ok_print_settings_get_duplex(OkPrintSettings * settings) {
    return (OkPrintDuplex)gtk_print_settings_get_duplex((GtkPrintSettings *)(settings));
}

void ok_print_settings_set_duplex(OkPrintSettings * settings, OkPrintDuplex duplex) {
    gtk_print_settings_set_duplex((GtkPrintSettings *)(settings), (GtkPrintDuplex)(duplex));
}

OkPrintQuality ok_print_settings_get_quality(OkPrintSettings * settings) {
    return (OkPrintQuality)gtk_print_settings_get_quality((GtkPrintSettings *)(settings));
}

void ok_print_settings_set_quality(OkPrintSettings * settings, OkPrintQuality quality) {
    gtk_print_settings_set_quality((GtkPrintSettings *)(settings), (GtkPrintQuality)(quality));
}

int ok_print_settings_get_n_copies(OkPrintSettings * settings) {
    return (int)gtk_print_settings_get_n_copies((GtkPrintSettings *)(settings));
}

void ok_print_settings_set_n_copies(OkPrintSettings * settings, int num_copies) {
    gtk_print_settings_set_n_copies((GtkPrintSettings *)(settings), (gint)(num_copies));
}

int ok_print_settings_get_number_up(OkPrintSettings * settings) {
    return (int)gtk_print_settings_get_number_up((GtkPrintSettings *)(settings));
}

void ok_print_settings_set_number_up(OkPrintSettings * settings, int number_up) {
    gtk_print_settings_set_number_up((GtkPrintSettings *)(settings), (gint)(number_up));
}

OkNumberUpLayout ok_print_settings_get_number_up_layout(OkPrintSettings * settings) {
    return (OkNumberUpLayout)gtk_print_settings_get_number_up_layout((GtkPrintSettings *)(settings));
}

void ok_print_settings_set_number_up_layout(OkPrintSettings * settings, OkNumberUpLayout number_up_layout) {
    gtk_print_settings_set_number_up_layout((GtkPrintSettings *)(settings), (GtkNumberUpLayout)(number_up_layout));
}

int ok_print_settings_get_resolution(OkPrintSettings * settings) {
    return (int)gtk_print_settings_get_resolution((GtkPrintSettings *)(settings));
}

void ok_print_settings_set_resolution(OkPrintSettings * settings, int resolution) {
    gtk_print_settings_set_resolution((GtkPrintSettings *)(settings), (gint)(resolution));
}

int ok_print_settings_get_resolution_x(OkPrintSettings * settings) {
    return (int)gtk_print_settings_get_resolution_x((GtkPrintSettings *)(settings));
}

int ok_print_settings_get_resolution_y(OkPrintSettings * settings) {
    return (int)gtk_print_settings_get_resolution_y((GtkPrintSettings *)(settings));
}

void ok_print_settings_set_resolution_xy(OkPrintSettings * settings, int resolution_x, int resolution_y) {
    gtk_print_settings_set_resolution_xy((GtkPrintSettings *)(settings), (gint)(resolution_x), (gint)(resolution_y));
}

double ok_print_settings_get_printer_lpi(OkPrintSettings * settings) {
    return (double)gtk_print_settings_get_printer_lpi((GtkPrintSettings *)(settings));
}

void ok_print_settings_set_printer_lpi(OkPrintSettings * settings, double lpi) {
    gtk_print_settings_set_printer_lpi((GtkPrintSettings *)(settings), (gdouble)(lpi));
}

double ok_print_settings_get_scale(OkPrintSettings * settings) {
    return (double)gtk_print_settings_get_scale((GtkPrintSettings *)(settings));
}

void ok_print_settings_set_scale(OkPrintSettings * settings, double scale) {
    gtk_print_settings_set_scale((GtkPrintSettings *)(settings), (gdouble)(scale));
}

OkPrintPages ok_print_settings_get_print_pages(OkPrintSettings * settings) {
    return (OkPrintPages)gtk_print_settings_get_print_pages((GtkPrintSettings *)(settings));
}

void ok_print_settings_set_print_pages(OkPrintSettings * settings, OkPrintPages pages) {
    gtk_print_settings_set_print_pages((GtkPrintSettings *)(settings), (GtkPrintPages)(pages));
}

OkPageRange * ok_print_settings_get_page_ranges(OkPrintSettings * settings, int * num_ranges) {
    return (OkPageRange *)gtk_print_settings_get_page_ranges((GtkPrintSettings *)(settings), (gint *)(num_ranges));
}

void ok_print_settings_set_page_ranges(OkPrintSettings * settings, OkPageRange * page_ranges, int num_ranges) {
    gtk_print_settings_set_page_ranges((GtkPrintSettings *)(settings), (GtkPageRange *)(page_ranges), (gint)(num_ranges));
}

OkPageSet ok_print_settings_get_page_set(OkPrintSettings * settings) {
    return (OkPageSet)gtk_print_settings_get_page_set((GtkPrintSettings *)(settings));
}

void ok_print_settings_set_page_set(OkPrintSettings * settings, OkPageSet page_set) {
    gtk_print_settings_set_page_set((GtkPrintSettings *)(settings), (GtkPageSet)(page_set));
}

const char * ok_print_settings_get_default_source(OkPrintSettings * settings) {
    return (const char *)gtk_print_settings_get_default_source((GtkPrintSettings *)(settings));
}

void ok_print_settings_set_default_source(OkPrintSettings * settings, const char * default_source) {
    gtk_print_settings_set_default_source((GtkPrintSettings *)(settings), (const gchar *)(default_source));
}

const char * ok_print_settings_get_media_type(OkPrintSettings * settings) {
    return (const char *)gtk_print_settings_get_media_type((GtkPrintSettings *)(settings));
}

void ok_print_settings_set_media_type(OkPrintSettings * settings, const char * media_type) {
    gtk_print_settings_set_media_type((GtkPrintSettings *)(settings), (const gchar *)(media_type));
}

const char * ok_print_settings_get_dither(OkPrintSettings * settings) {
    return (const char *)gtk_print_settings_get_dither((GtkPrintSettings *)(settings));
}

void ok_print_settings_set_dither(OkPrintSettings * settings, const char * dither) {
    gtk_print_settings_set_dither((GtkPrintSettings *)(settings), (const gchar *)(dither));
}

const char * ok_print_settings_get_finishings(OkPrintSettings * settings) {
    return (const char *)gtk_print_settings_get_finishings((GtkPrintSettings *)(settings));
}

void ok_print_settings_set_finishings(OkPrintSettings * settings, const char * finishings) {
    gtk_print_settings_set_finishings((GtkPrintSettings *)(settings), (const gchar *)(finishings));
}

const char * ok_print_settings_get_output_bin(OkPrintSettings * settings) {
    return (const char *)gtk_print_settings_get_output_bin((GtkPrintSettings *)(settings));
}

void ok_print_settings_set_output_bin(OkPrintSettings * settings, const char * output_bin) {
    gtk_print_settings_set_output_bin((GtkPrintSettings *)(settings), (const gchar *)(output_bin));
}

void * ok_print_settings_to_gvariant(OkPrintSettings * settings) {
    return (void *)gtk_print_settings_to_gvariant((GtkPrintSettings *)(settings));
}

OkPrintSettings * ok_print_settings_new_from_gvariant(void * variant) {
    return (OkPrintSettings *)gtk_print_settings_new_from_gvariant((gpointer)(variant));
}

OkGType ok_print_context_get_type(void) {
    return (OkGType)gtk_print_context_get_type();
}

OkCairo * ok_print_context_get_cairo_context(OkPrintContext * context) {
    return (OkCairo *)gtk_print_context_get_cairo_context((GtkPrintContext *)(context));
}

double ok_print_context_get_dpi_x(OkPrintContext * context) {
    return (double)gtk_print_context_get_dpi_x((GtkPrintContext *)(context));
}

double ok_print_context_get_dpi_y(OkPrintContext * context) {
    return (double)gtk_print_context_get_dpi_y((GtkPrintContext *)(context));
}

double ok_print_context_get_width(OkPrintContext * context) {
    return (double)gtk_print_context_get_width((GtkPrintContext *)(context));
}

double ok_print_context_get_height(OkPrintContext * context) {
    return (double)gtk_print_context_get_height((GtkPrintContext *)(context));
}

OkPageSetup * ok_print_context_get_page_setup(OkPrintContext * context) {
    return (OkPageSetup *)gtk_print_context_get_page_setup((GtkPrintContext *)(context));
}

void * ok_print_context_get_pango_fontmap(OkPrintContext * context) {
    return (void *)gtk_print_context_get_pango_fontmap((GtkPrintContext *)(context));
}

void * ok_print_context_create_pango_context(OkPrintContext * context) {
    return (void *)gtk_print_context_create_pango_context((GtkPrintContext *)(context));
}

void * ok_print_context_create_pango_layout(OkPrintContext * context) {
    return (void *)gtk_print_context_create_pango_layout((GtkPrintContext *)(context));
}

int ok_print_context_get_hard_margins(OkPrintContext * context, double * top, double * bottom, double * left, double * right) {
    return (int)gtk_print_context_get_hard_margins((GtkPrintContext *)(context), (gdouble *)(top), (gdouble *)(bottom), (gdouble *)(left), (gdouble *)(right));
}

void ok_print_context_set_cairo_context(OkPrintContext * context, OkCairo * cr, double dpi_x, double dpi_y) {
    gtk_print_context_set_cairo_context((GtkPrintContext *)(context), (cairo_t *)(cr), (gdouble)(dpi_x), (gdouble)(dpi_y));
}

OkGType ok_print_operation_get_type(void) {
    return (OkGType)gtk_print_operation_get_type();
}

OkGType ok_print_operation_preview_get_type(void) {
    return (OkGType)gtk_print_operation_preview_get_type();
}

OkGType ok_page_setup_get_type(void) {
    return (OkGType)gtk_page_setup_get_type();
}

unsigned int ok_print_error_quark(void) {
    return (unsigned int)gtk_print_error_quark();
}

OkPrintOperation * ok_print_operation_new(void) {
    return (OkPrintOperation *)gtk_print_operation_new();
}

void ok_print_operation_set_default_page_setup(OkPrintOperation * op, OkPageSetup * default_page_setup) {
    gtk_print_operation_set_default_page_setup((GtkPrintOperation *)(op), (GtkPageSetup *)(default_page_setup));
}

OkPageSetup * ok_print_operation_get_default_page_setup(OkPrintOperation * op) {
    return (OkPageSetup *)gtk_print_operation_get_default_page_setup((GtkPrintOperation *)(op));
}

void ok_print_operation_set_print_settings(OkPrintOperation * op, OkPrintSettings * print_settings) {
    gtk_print_operation_set_print_settings((GtkPrintOperation *)(op), (GtkPrintSettings *)(print_settings));
}

OkPrintSettings * ok_print_operation_get_print_settings(OkPrintOperation * op) {
    return (OkPrintSettings *)gtk_print_operation_get_print_settings((GtkPrintOperation *)(op));
}

void ok_print_operation_set_job_name(OkPrintOperation * op, const char * job_name) {
    gtk_print_operation_set_job_name((GtkPrintOperation *)(op), (const gchar *)(job_name));
}

void ok_print_operation_set_n_pages(OkPrintOperation * op, int n_pages) {
    gtk_print_operation_set_n_pages((GtkPrintOperation *)(op), (gint)(n_pages));
}

void ok_print_operation_set_current_page(OkPrintOperation * op, int current_page) {
    gtk_print_operation_set_current_page((GtkPrintOperation *)(op), (gint)(current_page));
}

void ok_print_operation_set_use_full_page(OkPrintOperation * op, int full_page) {
    gtk_print_operation_set_use_full_page((GtkPrintOperation *)(op), (gboolean)(full_page));
}

void ok_print_operation_set_unit(OkPrintOperation * op, OkUnit unit) {
    gtk_print_operation_set_unit((GtkPrintOperation *)(op), (GtkUnit)(unit));
}

void ok_print_operation_set_export_filename(OkPrintOperation * op, const char * filename) {
    gtk_print_operation_set_export_filename((GtkPrintOperation *)(op), (const gchar *)(filename));
}

void ok_print_operation_set_track_print_status(OkPrintOperation * op, int track_status) {
    gtk_print_operation_set_track_print_status((GtkPrintOperation *)(op), (gboolean)(track_status));
}

void ok_print_operation_set_show_progress(OkPrintOperation * op, int show_progress) {
    gtk_print_operation_set_show_progress((GtkPrintOperation *)(op), (gboolean)(show_progress));
}

void ok_print_operation_set_allow_async(OkPrintOperation * op, int allow_async) {
    gtk_print_operation_set_allow_async((GtkPrintOperation *)(op), (gboolean)(allow_async));
}

void ok_print_operation_set_custom_tab_label(OkPrintOperation * op, const char * label) {
    gtk_print_operation_set_custom_tab_label((GtkPrintOperation *)(op), (const gchar *)(label));
}

OkPrintOperationResult ok_print_operation_run(OkPrintOperation * op, OkPrintOperationAction action, OkWidget * parent, OkGError ** error) {
    return (OkPrintOperationResult)gtk_print_operation_run((GtkPrintOperation *)(op), (GtkPrintOperationAction)(action), (GtkWindow *)(parent), (GError **)(error));
}

void ok_print_operation_get_error(OkPrintOperation * op, OkGError ** error) {
    gtk_print_operation_get_error((GtkPrintOperation *)(op), (GError **)(error));
}

OkPrintStatus ok_print_operation_get_status(OkPrintOperation * op) {
    return (OkPrintStatus)gtk_print_operation_get_status((GtkPrintOperation *)(op));
}

const char * ok_print_operation_get_status_string(OkPrintOperation * op) {
    return (const char *)gtk_print_operation_get_status_string((GtkPrintOperation *)(op));
}

int ok_print_operation_is_finished(OkPrintOperation * op) {
    return (int)gtk_print_operation_is_finished((GtkPrintOperation *)(op));
}

void ok_print_operation_cancel(OkPrintOperation * op) {
    gtk_print_operation_cancel((GtkPrintOperation *)(op));
}

void ok_print_operation_draw_page_finish(OkPrintOperation * op) {
    gtk_print_operation_draw_page_finish((GtkPrintOperation *)(op));
}

void ok_print_operation_set_defer_drawing(OkPrintOperation * op) {
    gtk_print_operation_set_defer_drawing((GtkPrintOperation *)(op));
}

void ok_print_operation_set_support_selection(OkPrintOperation * op, int support_selection) {
    gtk_print_operation_set_support_selection((GtkPrintOperation *)(op), (gboolean)(support_selection));
}

int ok_print_operation_get_support_selection(OkPrintOperation * op) {
    return (int)gtk_print_operation_get_support_selection((GtkPrintOperation *)(op));
}

void ok_print_operation_set_has_selection(OkPrintOperation * op, int has_selection) {
    gtk_print_operation_set_has_selection((GtkPrintOperation *)(op), (gboolean)(has_selection));
}

int ok_print_operation_get_has_selection(OkPrintOperation * op) {
    return (int)gtk_print_operation_get_has_selection((GtkPrintOperation *)(op));
}

void ok_print_operation_set_embed_page_setup(OkPrintOperation * op, int embed) {
    gtk_print_operation_set_embed_page_setup((GtkPrintOperation *)(op), (gboolean)(embed));
}

int ok_print_operation_get_embed_page_setup(OkPrintOperation * op) {
    return (int)gtk_print_operation_get_embed_page_setup((GtkPrintOperation *)(op));
}

int ok_print_operation_get_n_pages_to_print(OkPrintOperation * op) {
    return (int)gtk_print_operation_get_n_pages_to_print((GtkPrintOperation *)(op));
}

void ok_print_operation_preview_render_page(OkPrintOperationPreview * preview, int page_nr) {
    gtk_print_operation_preview_render_page((GtkPrintOperationPreview *)(preview), (gint)(page_nr));
}

int ok_print_operation_preview_is_selected(OkPrintOperationPreview * preview, int page_nr) {
    return (int)gtk_print_operation_preview_is_selected((GtkPrintOperationPreview *)(preview), (gint)(page_nr));
}

void ok_print_operation_preview_end_preview(OkPrintOperationPreview * preview) {
    gtk_print_operation_preview_end_preview((GtkPrintOperationPreview *)(preview));
}

void ok_print_job_set_page_set(void * job, OkPageSet page_set) {
    gtk_print_job_set_page_set((gpointer)(job), (GtkPageSet)(page_set));
}

void ok_print_job_set_pages(void * job, int start_page, int end_page) {
    gtk_print_job_set_pages((gpointer)(job), (gint)(start_page), (gint)(end_page));
}

OkPageSetup * ok_run_page_setup_dialog(OkWidget * parent, OkPageSetup * page_setup, OkPrintSettings * settings) {
    return (OkPageSetup *)gtk_run_page_setup_dialog((GtkWindow *)(parent), (GtkPageSetup *)(page_setup), (GtkPrintSettings *)(settings));
}

void ok_run_page_setup_dialog_async(OkWidget * parent, OkPageSetup * page_setup, OkPrintSettings * settings, void * done_cb, void * data) {
    gtk_run_page_setup_dialog_async((GtkWindow *)(parent), (GtkPageSetup *)(page_setup), (GtkPrintSettings *)(settings), (gpointer)(done_cb), (gpointer)(data));
}

unsigned int ok_recent_manager_error_quark(void) {
    return (unsigned int)gtk_recent_manager_error_quark();
}

OkGType ok_recent_manager_get_type(void) {
    return (OkGType)gtk_recent_manager_get_type();
}

OkGType ok_recent_info_get_type(void) {
    return (OkGType)gtk_recent_info_get_type();
}

OkGType ok_recent_filter_get_type(void) {
    return (OkGType)gtk_recent_filter_get_type();
}

unsigned int ok_recent_chooser_error_quark(void) {
    return (unsigned int)gtk_recent_chooser_error_quark();
}

OkRecentManager * ok_recent_manager_new(void) {
    return (OkRecentManager *)gtk_recent_manager_new();
}

OkRecentManager * ok_recent_manager_get_default(void) {
    return (OkRecentManager *)gtk_recent_manager_get_default();
}

int ok_recent_manager_add_item(OkRecentManager * manager, const char * uri) {
    return (int)gtk_recent_manager_add_item((GtkRecentManager *)(manager), (const gchar *)(uri));
}

int ok_recent_manager_add_full(OkRecentManager * manager, const char * uri, const OkRecentData * recent_data) {
    return (int)gtk_recent_manager_add_full((GtkRecentManager *)(manager), (const gchar *)(uri), (const GtkRecentData *)(recent_data));
}

int ok_recent_manager_remove_item(OkRecentManager * manager, const char * uri, OkGError ** error) {
    return (int)gtk_recent_manager_remove_item((GtkRecentManager *)(manager), (const gchar *)(uri), (GError **)(error));
}

OkRecentInfo * ok_recent_manager_lookup_item(OkRecentManager * manager, const char * uri, OkGError ** error) {
    return (OkRecentInfo *)gtk_recent_manager_lookup_item((GtkRecentManager *)(manager), (const gchar *)(uri), (GError **)(error));
}

int ok_recent_manager_has_item(OkRecentManager * manager, const char * uri) {
    return (int)gtk_recent_manager_has_item((GtkRecentManager *)(manager), (const gchar *)(uri));
}

int ok_recent_manager_move_item(OkRecentManager * manager, const char * uri, const char * new_uri, OkGError ** error) {
    return (int)gtk_recent_manager_move_item((GtkRecentManager *)(manager), (const gchar *)(uri), (const gchar *)(new_uri), (GError **)(error));
}

OkGList * ok_recent_manager_get_items(OkRecentManager * manager) {
    return (OkGList *)gtk_recent_manager_get_items((GtkRecentManager *)(manager));
}

int ok_recent_manager_purge_items(OkRecentManager * manager, OkGError ** error) {
    return (int)gtk_recent_manager_purge_items((GtkRecentManager *)(manager), (GError **)(error));
}

OkRecentInfo * ok_recent_info_ref(OkRecentInfo * info) {
    return (OkRecentInfo *)gtk_recent_info_ref((GtkRecentInfo *)(info));
}

void ok_recent_info_unref(OkRecentInfo * info) {
    gtk_recent_info_unref((GtkRecentInfo *)(info));
}

const char * ok_recent_info_get_uri(OkRecentInfo * info) {
    return (const char *)gtk_recent_info_get_uri((GtkRecentInfo *)(info));
}

const char * ok_recent_info_get_display_name(OkRecentInfo * info) {
    return (const char *)gtk_recent_info_get_display_name((GtkRecentInfo *)(info));
}

const char * ok_recent_info_get_description(OkRecentInfo * info) {
    return (const char *)gtk_recent_info_get_description((GtkRecentInfo *)(info));
}

const char * ok_recent_info_get_mime_type(OkRecentInfo * info) {
    return (const char *)gtk_recent_info_get_mime_type((GtkRecentInfo *)(info));
}

time_t ok_recent_info_get_added(OkRecentInfo * info) {
    return (time_t)gtk_recent_info_get_added((GtkRecentInfo *)(info));
}

time_t ok_recent_info_get_modified(OkRecentInfo * info) {
    return (time_t)gtk_recent_info_get_modified((GtkRecentInfo *)(info));
}

time_t ok_recent_info_get_visited(OkRecentInfo * info) {
    return (time_t)gtk_recent_info_get_visited((GtkRecentInfo *)(info));
}

int ok_recent_info_get_private_hint(OkRecentInfo * info) {
    return (int)gtk_recent_info_get_private_hint((GtkRecentInfo *)(info));
}

int ok_recent_info_get_application_info(OkRecentInfo * info, const char * app_name, const char ** app_exec, unsigned int * count, time_t * stamp) {
    return (int)gtk_recent_info_get_application_info((GtkRecentInfo *)(info), (const gchar *)(app_name), (const gchar **)(app_exec), (guint *)(count), (time_t *)(stamp));
}

void * ok_recent_info_create_app_info(OkRecentInfo * info, const char * app_name, OkGError ** error) {
    return (void *)gtk_recent_info_create_app_info((GtkRecentInfo *)(info), (const gchar *)(app_name), (GError **)(error));
}

char ** ok_recent_info_get_applications(OkRecentInfo * info, size_t * length) {
    return (char **)gtk_recent_info_get_applications((GtkRecentInfo *)(info), (gsize *)(length));
}

char * ok_recent_info_last_application(OkRecentInfo * info) {
    return (char *)gtk_recent_info_last_application((GtkRecentInfo *)(info));
}

int ok_recent_info_has_application(OkRecentInfo * info, const char * app_name) {
    return (int)gtk_recent_info_has_application((GtkRecentInfo *)(info), (const gchar *)(app_name));
}

char ** ok_recent_info_get_groups(OkRecentInfo * info, size_t * length) {
    return (char **)gtk_recent_info_get_groups((GtkRecentInfo *)(info), (gsize *)(length));
}

int ok_recent_info_has_group(OkRecentInfo * info, const char * group_name) {
    return (int)gtk_recent_info_has_group((GtkRecentInfo *)(info), (const gchar *)(group_name));
}

OkGdkPixbuf * ok_recent_info_get_icon(OkRecentInfo * info, int size) {
    return (OkGdkPixbuf *)gtk_recent_info_get_icon((GtkRecentInfo *)(info), (gint)(size));
}

void * ok_recent_info_get_gicon(OkRecentInfo * info) {
    return (void *)gtk_recent_info_get_gicon((GtkRecentInfo *)(info));
}

char * ok_recent_info_get_short_name(OkRecentInfo * info) {
    return (char *)gtk_recent_info_get_short_name((GtkRecentInfo *)(info));
}

char * ok_recent_info_get_uri_display(OkRecentInfo * info) {
    return (char *)gtk_recent_info_get_uri_display((GtkRecentInfo *)(info));
}

int ok_recent_info_get_age(OkRecentInfo * info) {
    return (int)gtk_recent_info_get_age((GtkRecentInfo *)(info));
}

int ok_recent_info_is_local(OkRecentInfo * info) {
    return (int)gtk_recent_info_is_local((GtkRecentInfo *)(info));
}

int ok_recent_info_exists(OkRecentInfo * info) {
    return (int)gtk_recent_info_exists((GtkRecentInfo *)(info));
}

int ok_recent_info_match(OkRecentInfo * info_a, OkRecentInfo * info_b) {
    return (int)gtk_recent_info_match((GtkRecentInfo *)(info_a), (GtkRecentInfo *)(info_b));
}

OkRecentFilter * ok_recent_filter_new(void) {
    return (OkRecentFilter *)gtk_recent_filter_new();
}

void ok_recent_filter_set_name(OkRecentFilter * filter, const char * name) {
    gtk_recent_filter_set_name((GtkRecentFilter *)(filter), (const gchar *)(name));
}

const char * ok_recent_filter_get_name(OkRecentFilter * filter) {
    return (const char *)gtk_recent_filter_get_name((GtkRecentFilter *)(filter));
}

void ok_recent_filter_add_mime_type(OkRecentFilter * filter, const char * mime_type) {
    gtk_recent_filter_add_mime_type((GtkRecentFilter *)(filter), (const gchar *)(mime_type));
}

void ok_recent_filter_add_pattern(OkRecentFilter * filter, const char * pattern) {
    gtk_recent_filter_add_pattern((GtkRecentFilter *)(filter), (const gchar *)(pattern));
}

void ok_recent_filter_add_pixbuf_formats(OkRecentFilter * filter) {
    gtk_recent_filter_add_pixbuf_formats((GtkRecentFilter *)(filter));
}

void ok_recent_filter_add_application(OkRecentFilter * filter, const char * application) {
    gtk_recent_filter_add_application((GtkRecentFilter *)(filter), (const gchar *)(application));
}

void ok_recent_filter_add_group(OkRecentFilter * filter, const char * group) {
    gtk_recent_filter_add_group((GtkRecentFilter *)(filter), (const gchar *)(group));
}

void ok_recent_filter_add_age(OkRecentFilter * filter, int days) {
    gtk_recent_filter_add_age((GtkRecentFilter *)(filter), (gint)(days));
}

void ok_recent_filter_add_custom(OkRecentFilter * filter, OkRecentFilterFlags needed, void * func, void * data, void * data_destroy) {
    gtk_recent_filter_add_custom((GtkRecentFilter *)(filter), (GtkRecentFilterFlags)(needed), (gpointer)(func), (gpointer)(data), (gpointer)(data_destroy));
}

OkRecentFilterFlags ok_recent_filter_get_needed(OkRecentFilter * filter) {
    return (OkRecentFilterFlags)gtk_recent_filter_get_needed((GtkRecentFilter *)(filter));
}

int ok_recent_filter_filter(OkRecentFilter * filter, const OkRecentFilterInfo * filter_info) {
    return (int)gtk_recent_filter_filter((GtkRecentFilter *)(filter), (const GtkRecentFilterInfo *)(filter_info));
}

OkRecentFilter * ok_recent_filter_ref(OkRecentFilter * filter) {
    return (OkRecentFilter *)gtk_recent_filter_ref((GtkRecentFilter *)(filter));
}

void ok_recent_filter_unref(OkRecentFilter * filter) {
    gtk_recent_filter_unref((GtkRecentFilter *)(filter));
}

OkGType ok_gesture_get_type(void) {
    return (OkGType)gtk_gesture_get_type();
}

OkGType ok_gesture_single_get_type(void) {
    return (OkGType)gtk_gesture_single_get_type();
}

OkGType ok_gesture_multi_press_get_type(void) {
    return (OkGType)gtk_gesture_multi_press_get_type();
}

OkGType ok_gesture_drag_get_type(void) {
    return (OkGType)gtk_gesture_drag_get_type();
}

OkGType ok_gesture_long_press_get_type(void) {
    return (OkGType)gtk_gesture_long_press_get_type();
}

OkGType ok_gesture_pan_get_type(void) {
    return (OkGType)gtk_gesture_pan_get_type();
}

OkGType ok_gesture_rotate_get_type(void) {
    return (OkGType)gtk_gesture_rotate_get_type();
}

OkGType ok_gesture_swipe_get_type(void) {
    return (OkGType)gtk_gesture_swipe_get_type();
}

OkGType ok_gesture_zoom_get_type(void) {
    return (OkGType)gtk_gesture_zoom_get_type();
}

OkGType ok_gesture_stylus_get_type(void) {
    return (OkGType)gtk_gesture_stylus_get_type();
}

OkGesture * ok_gesture_drag_new(OkWidget * widget) {
    return (OkGesture *)gtk_gesture_drag_new((GtkWidget *)(widget));
}

OkGesture * ok_gesture_long_press_new(OkWidget * widget) {
    return (OkGesture *)gtk_gesture_long_press_new((GtkWidget *)(widget));
}

OkGesture * ok_gesture_multi_press_new(OkWidget * widget) {
    return (OkGesture *)gtk_gesture_multi_press_new((GtkWidget *)(widget));
}

OkGesture * ok_gesture_pan_new(OkWidget * widget, OkGdkOrientation orientation) {
    return (OkGesture *)gtk_gesture_pan_new((GtkWidget *)(widget), (GdkOrientation)(orientation));
}

OkGesture * ok_gesture_rotate_new(OkWidget * widget) {
    return (OkGesture *)gtk_gesture_rotate_new((GtkWidget *)(widget));
}

OkGesture * ok_gesture_swipe_new(OkWidget * widget) {
    return (OkGesture *)gtk_gesture_swipe_new((GtkWidget *)(widget));
}

OkGesture * ok_gesture_zoom_new(OkWidget * widget) {
    return (OkGesture *)gtk_gesture_zoom_new((GtkWidget *)(widget));
}

OkGesture * ok_gesture_stylus_new(OkWidget * widget) {
    return (OkGesture *)gtk_gesture_stylus_new((GtkWidget *)(widget));
}

OkWidget * ok_gesture_get_widget(OkGesture * gesture) {
    return (OkWidget *)gtk_gesture_get_widget((GtkGesture *)(gesture));
}

int ok_gesture_handles_sequence(OkGesture * gesture, OkGdkEventSequence * sequence) {
    return (int)gtk_gesture_handles_sequence((GtkGesture *)(gesture), (GdkEventSequence *)(sequence));
}

int ok_gesture_is_active(OkGesture * gesture) {
    return (int)gtk_gesture_is_active((GtkGesture *)(gesture));
}

int ok_gesture_is_grouped_with(OkGesture * gesture, OkGesture * other) {
    return (int)gtk_gesture_is_grouped_with((GtkGesture *)(gesture), (GtkGesture *)(other));
}

OkGestureGroup * ok_gesture_get_group(OkGesture * gesture) {
    return (OkGestureGroup *)gtk_gesture_get_group((GtkGesture *)(gesture));
}

void ok_gesture_set_group(OkGesture * gesture, OkGestureGroup * group) {
    gtk_gesture_set_group((GtkGesture *)(gesture), (GtkGestureGroup *)(group));
}

void ok_gesture_group(OkGesture * lead, OkGesture * other) {
    gtk_gesture_group((GtkGesture *)(lead), (GtkGesture *)(other));
}

void ok_gesture_ungroup(OkGesture * gesture) {
    gtk_gesture_ungroup((GtkGesture *)(gesture));
}

OkGdkWindow * ok_gesture_get_window(OkGesture * gesture) {
    return (OkGdkWindow *)gtk_gesture_get_window((GtkGesture *)(gesture));
}

void ok_gesture_set_window(OkGesture * gesture, OkGdkWindow * window) {
    gtk_gesture_set_window((GtkGesture *)(gesture), (GdkWindow *)(window));
}

int ok_gesture_set_state(OkGesture * gesture, OkEventSequenceState state) {
    return (int)gtk_gesture_set_state((GtkGesture *)(gesture), (GtkEventSequenceState)(state));
}

OkEventSequenceState ok_gesture_get_sequence_state(OkGesture * gesture, OkGdkEventSequence * sequence) {
    return (OkEventSequenceState)gtk_gesture_get_sequence_state((GtkGesture *)(gesture), (GdkEventSequence *)(sequence));
}

int ok_gesture_set_sequence_state(OkGesture * gesture, OkGdkEventSequence * sequence, OkEventSequenceState state) {
    return (int)gtk_gesture_set_sequence_state((GtkGesture *)(gesture), (GdkEventSequence *)(sequence), (GtkEventSequenceState)(state));
}

OkGList * ok_gesture_get_sequences(OkGesture * gesture) {
    return (OkGList *)gtk_gesture_get_sequences((GtkGesture *)(gesture));
}

OkGdkEventSequence * ok_gesture_get_last_updated_sequence(OkGesture * gesture) {
    return (OkGdkEventSequence *)gtk_gesture_get_last_updated_sequence((GtkGesture *)(gesture));
}

OkGdkEvent * ok_gesture_get_last_event(OkGesture * gesture, OkGdkEventSequence * sequence) {
    return (OkGdkEvent *)gtk_gesture_get_last_event((GtkGesture *)(gesture), (GdkEventSequence *)(sequence));
}

int ok_gesture_get_point(OkGesture * gesture, OkGdkEventSequence * sequence, double * x, double * y) {
    return (int)gtk_gesture_get_point((GtkGesture *)(gesture), (GdkEventSequence *)(sequence), (gdouble *)(x), (gdouble *)(y));
}

OkGdkDevice * ok_gesture_get_device(OkGesture * gesture) {
    return (OkGdkDevice *)gtk_gesture_get_device((GtkGesture *)(gesture));
}

int ok_gesture_get_bounding_box(OkGesture * gesture, OkGdkRectangle * rect) {
    return (int)gtk_gesture_get_bounding_box((GtkGesture *)(gesture), (GdkRectangle *)(rect));
}

int ok_gesture_get_bounding_box_center(OkGesture * gesture, double * x, double * y) {
    return (int)gtk_gesture_get_bounding_box_center((GtkGesture *)(gesture), (gdouble *)(x), (gdouble *)(y));
}

int ok_gesture_is_recognized(OkGesture * gesture) {
    return (int)gtk_gesture_is_recognized((GtkGesture *)(gesture));
}

int ok_gesture_single_get_button(OkGesture * gesture) {
    return (int)gtk_gesture_single_get_button((GtkGesture *)(gesture));
}

void ok_gesture_single_set_button(OkGesture * gesture, unsigned int button) {
    gtk_gesture_single_set_button((GtkGesture *)(gesture), (guint)(button));
}

unsigned int ok_gesture_single_get_current_button(OkGesture * gesture) {
    return (unsigned int)gtk_gesture_single_get_current_button((GtkGesture *)(gesture));
}

OkGdkEventSequence * ok_gesture_single_get_current_sequence(OkGesture * gesture) {
    return (OkGdkEventSequence *)gtk_gesture_single_get_current_sequence((GtkGesture *)(gesture));
}

int ok_gesture_single_get_exclusive(OkGesture * gesture) {
    return (int)gtk_gesture_single_get_exclusive((GtkGesture *)(gesture));
}

void ok_gesture_single_set_exclusive(OkGesture * gesture, int exclusive) {
    gtk_gesture_single_set_exclusive((GtkGesture *)(gesture), (gboolean)(exclusive));
}

int ok_gesture_single_get_touch_only(OkGesture * gesture) {
    return (int)gtk_gesture_single_get_touch_only((GtkGesture *)(gesture));
}

void ok_gesture_single_set_touch_only(OkGesture * gesture, int touch_only) {
    gtk_gesture_single_set_touch_only((GtkGesture *)(gesture), (gboolean)(touch_only));
}

void ok_gesture_multi_press_get_area(OkGesture * gesture, OkGdkRectangle * rect) {
    gtk_gesture_multi_press_get_area((GtkGesture *)(gesture), (GdkRectangle *)(rect));
}

void ok_gesture_multi_press_set_area(OkGesture * gesture, OkGdkRectangle * rect) {
    gtk_gesture_multi_press_set_area((GtkGesture *)(gesture), (GdkRectangle *)(rect));
}

int ok_gesture_drag_get_start_point(OkGesture * gesture, double * x, double * y) {
    return (int)gtk_gesture_drag_get_start_point((GtkGesture *)(gesture), (gdouble *)(x), (gdouble *)(y));
}

int ok_gesture_drag_get_offset(OkGesture * gesture, double * x, double * y) {
    return (int)gtk_gesture_drag_get_offset((GtkGesture *)(gesture), (gdouble *)(x), (gdouble *)(y));
}

OkGdkOrientation ok_gesture_pan_get_orientation(OkGesture * gesture) {
    return (OkGdkOrientation)gtk_gesture_pan_get_orientation((GtkGesture *)(gesture));
}

void ok_gesture_pan_set_orientation(OkGesture * gesture, OkGdkOrientation orientation) {
    gtk_gesture_pan_set_orientation((GtkGesture *)(gesture), (GdkOrientation)(orientation));
}

double ok_gesture_rotate_get_angle_delta(OkGesture * gesture) {
    return (double)gtk_gesture_rotate_get_angle_delta((GtkGesture *)(gesture));
}

int ok_gesture_swipe_get_velocity(OkGesture * gesture, double * velocity_x, double * velocity_y) {
    return (int)gtk_gesture_swipe_get_velocity((GtkGesture *)(gesture), (gdouble *)(velocity_x), (gdouble *)(velocity_y));
}

double ok_gesture_zoom_get_scale_delta(OkGesture * gesture) {
    return (double)gtk_gesture_zoom_get_scale_delta((GtkGesture *)(gesture));
}

int ok_gesture_stylus_get_axes(OkGesture * gesture, OkGdkEventSequence * sequence, double ** axes) {
    return (int)gtk_gesture_stylus_get_axes((GtkGesture *)(gesture), (GdkEventSequence *)(sequence), (gdouble **)(axes));
}

int ok_gesture_stylus_get_axis(OkGesture * gesture, OkGdkEventSequence * sequence, int axis, double * value) {
    return (int)gtk_gesture_stylus_get_axis((GtkGesture *)(gesture), (GdkEventSequence *)(sequence), (gint)(axis), (gdouble *)(value));
}

int ok_gesture_stylus_get_device_tool(OkGesture * gesture, void * * tool) {
    return (int)gtk_gesture_stylus_get_device_tool((GtkGesture *)(gesture), (gpointer *)(tool));
}

OkGType ok_cell_renderer_get_type(void) {
    return (OkGType)gtk_cell_renderer_get_type();
}

OkGType ok_cell_renderer_accel_get_type(void) {
    return (OkGType)gtk_cell_renderer_accel_get_type();
}

OkGType ok_cell_renderer_combo_get_type(void) {
    return (OkGType)gtk_cell_renderer_combo_get_type();
}

OkGType ok_cell_renderer_pixbuf_get_type(void) {
    return (OkGType)gtk_cell_renderer_pixbuf_get_type();
}

OkGType ok_cell_renderer_progress_get_type(void) {
    return (OkGType)gtk_cell_renderer_progress_get_type();
}

OkGType ok_cell_renderer_spin_get_type(void) {
    return (OkGType)gtk_cell_renderer_spin_get_type();
}

OkGType ok_cell_renderer_spinner_get_type(void) {
    return (OkGType)gtk_cell_renderer_spinner_get_type();
}

OkGType ok_cell_renderer_text_get_type(void) {
    return (OkGType)gtk_cell_renderer_text_get_type();
}

OkGType ok_cell_renderer_toggle_get_type(void) {
    return (OkGType)gtk_cell_renderer_toggle_get_type();
}

OkCellRenderer * ok_cell_renderer_accel_new(void) {
    return (OkCellRenderer *)gtk_cell_renderer_accel_new();
}

OkCellRenderer * ok_cell_renderer_combo_new(void) {
    return (OkCellRenderer *)gtk_cell_renderer_combo_new();
}

OkCellRenderer * ok_cell_renderer_pixbuf_new(void) {
    return (OkCellRenderer *)gtk_cell_renderer_pixbuf_new();
}

OkCellRenderer * ok_cell_renderer_progress_new(void) {
    return (OkCellRenderer *)gtk_cell_renderer_progress_new();
}

OkCellRenderer * ok_cell_renderer_spin_new(void) {
    return (OkCellRenderer *)gtk_cell_renderer_spin_new();
}

OkCellRenderer * ok_cell_renderer_spinner_new(void) {
    return (OkCellRenderer *)gtk_cell_renderer_spinner_new();
}

OkCellRenderer * ok_cell_renderer_toggle_new(void) {
    return (OkCellRenderer *)gtk_cell_renderer_toggle_new();
}

void ok_cell_renderer_get_alignment(OkCellRenderer * cell, float * xalign, float * yalign) {
    gtk_cell_renderer_get_alignment((GtkCellRenderer *)(cell), (gfloat *)(xalign), (gfloat *)(yalign));
}

void ok_cell_renderer_get_padding(OkCellRenderer * cell, int * xpad, int * ypad) {
    gtk_cell_renderer_get_padding((GtkCellRenderer *)(cell), (gint *)(xpad), (gint *)(ypad));
}

int ok_cell_renderer_get_visible(OkCellRenderer * cell) {
    return (int)gtk_cell_renderer_get_visible((GtkCellRenderer *)(cell));
}

/* ---- GLib-compatible helper implementations ---- */
void ok_g_free(void *mem) { g_free(mem); }
char *ok_g_strdup(const char *str) { return g_strdup(str); }
void ok_g_list_free(OkGList *list) { g_list_free((GList *)list); }
void ok_g_slist_free(OkGSList *list) { g_slist_free((GSList *)list); }
void ok_g_strfreev(char **str_array) { g_strfreev(str_array); }
void ok_g_error_free(OkGError *error) {
    if (!error) return;
    g_free(error->message);
    g_free(error);
}