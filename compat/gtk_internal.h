#ifndef OKGTK_INTERNAL_H
#define OKGTK_INTERNAL_H

#include <gtk/gtk.h>
#include "okuikit.h"

typedef struct OkGtkHandler {
    gulong id;
    char *name;
    GCallback cb;
    gpointer data;
    GClosureNotify destroy;
    int swapped;
} OkGtkHandler;

typedef struct OkGtkQData {
    char *key;
    gpointer data;
    GDestroyNotify destroy;
} OkGtkQData;

struct _GObject {
    guint ref_count;
    int type_tag;
    OkGtkHandler *handlers;
    int n_handlers, cap_handlers;
    gulong next_handler_id;
    OkGtkQData *qdata;
    int n_qdata, cap_qdata;
    void (*finalize)(GObject *);
};

struct _GtkStyleContext {
    GtkWidget *owner_widget;
    GtkWidgetPath *path;
    GtkStyleContext *parent;
    GdkScreen *screen;
    GdkFrameClock *frame_clock;
    guint state;
    gint scale;
    gint direction;
    gint junction_sides;
    GSList *classes;
    GSList *regions;
    GSList *providers;
    GSList *saved;
};

typedef enum OkGtkKind {
    OKGTK_KIND_WINDOW = 1,
    OKGTK_KIND_BOX,
    OKGTK_KIND_GRID,
    OKGTK_KIND_FIXED,
    OKGTK_KIND_OVERLAY,
    OKGTK_KIND_SCROLLED_WINDOW,
    OKGTK_KIND_FRAME,
    OKGTK_KIND_LABEL,
    OKGTK_KIND_BUTTON,
    OKGTK_KIND_TOGGLE_BUTTON,
    OKGTK_KIND_CHECK_BUTTON,
    OKGTK_KIND_RADIO_BUTTON,
    OKGTK_KIND_ENTRY,
    OKGTK_KIND_SWITCH,
    OKGTK_KIND_PROGRESS_BAR,
    OKGTK_KIND_SCALE,
    OKGTK_KIND_SEPARATOR,
    OKGTK_KIND_NOTEBOOK,
    OKGTK_KIND_COMBO_BOX_TEXT,
    OKGTK_KIND_IMAGE,
    OKGTK_KIND_EXPANDER,
    OKGTK_KIND_REVEALER,
    OKGTK_KIND_STACK,
    OKGTK_KIND_STACK_SWITCHER,
    OKGTK_KIND_HEADERBAR,
    OKGTK_KIND_SPIN_BUTTON,
    OKGTK_KIND_TREE_VIEW,
    OKGTK_KIND_TEXT_VIEW,
    OKGTK_KIND_DIALOG,
    OKGTK_KIND_APPLICATION,
    OKGTK_KIND_PANED,
    OKGTK_KIND_LIST_BOX,
    OKGTK_KIND_LIST_BOX_ROW,
    OKGTK_KIND_FLOW_BOX,
    OKGTK_KIND_FLOW_BOX_CHILD,
    OKGTK_KIND_ACTION_BAR,
    OKGTK_KIND_INFO_BAR,
    OKGTK_KIND_SEARCH_BAR,
    OKGTK_KIND_SEARCH_ENTRY,
    OKGTK_KIND_SPINNER,
    OKGTK_KIND_LEVEL_BAR,
    OKGTK_KIND_STATUSBAR,
    OKGTK_KIND_MENU_BAR,
    OKGTK_KIND_MENU,
    OKGTK_KIND_MENU_ITEM,
    OKGTK_KIND_CHECK_MENU_ITEM,
    OKGTK_KIND_RADIO_MENU_ITEM,
    OKGTK_KIND_SEPARATOR_MENU_ITEM,
    OKGTK_KIND_MENU_BUTTON,
    OKGTK_KIND_TOOLBAR,
    OKGTK_KIND_TOOL_ITEM,
    OKGTK_KIND_TOOL_BUTTON,
    OKGTK_KIND_TOGGLE_TOOL_BUTTON,
    OKGTK_KIND_MENU_TOOL_BUTTON,
    OKGTK_KIND_SEPARATOR_TOOL_ITEM,
    OKGTK_KIND_DRAWING_AREA,
    OKGTK_KIND_POPOVER,
    OKGTK_KIND_CALENDAR,
    OKGTK_KIND_COLOR_BUTTON,
    OKGTK_KIND_FONT_BUTTON,
    OKGTK_KIND_LINK_BUTTON,
    OKGTK_KIND_EVENT_BOX,
    OKGTK_KIND_VIEWPORT,
    OKGTK_KIND_ARROW,
    OKGTK_KIND_SCALE_BUTTON,
    OKGTK_KIND_VOLUME_BUTTON,
    OKGTK_KIND_FILE_CHOOSER_BUTTON
} OkGtkKind;

struct _GtkSizeGroup {
    GObject parent_instance;
    GtkSizeGroupMode mode;
    GList *widgets;
};
struct _GtkFileFilter {
    char *name;
    GList *patterns;
    GList *mime_types;
    guint needed;
    gpointer custom_func, custom_data, custom_destroy;
};
typedef struct OkECompAction { int index; char *text; int markup; } OkECompAction;
struct _GtkEntryCompletion {
    GtkTreeModel *model;
    int text_column;
    int min_key_length;
    int popup_completion;
    int inline_completion;
    int popup_set_width;
    GtkWidget *entry;
    char *prefix;
    int inline_selection;
    int popup_single_match;
    gpointer match_func;
    gpointer match_data;
    GList *actions;
};

typedef struct OkGtkGridChild {
    GtkWidget *child;
    int left, top, width, height;
} OkGtkGridChild;

typedef struct OkGtkPage {
    GtkWidget *child;
    char *title;
    char *id;
    GtkWidget *tab_label;
    GtkWidget *menu_label;
    int detachable, reorderable;
    int complete, has_padding, page_type; GtkWidget *header_image, *side_image;
} OkGtkPage;

typedef struct OkGtkOption {
    char *id;
    char *text;
} OkGtkOption;

typedef struct OkTreeCell {
    GType type;
    gint64 i64;
    guint64 u64;
    double dbl;
    char *str;
    gpointer ptr;
} OkTreeCell;

struct _GtkListStore {
    GObject parent_instance;
    int n_columns;
    GType *types;
    OkTreeCell **rows;
    int n_rows, cap_rows;
    int stamp;
    gpointer store_priv;
    int sort_id; gpointer sort_func, default_sort_func;
};

struct _GtkCellRenderer {
    GObject parent_instance;
    int visible, sensitive, subtype, active, radio, toggle_activatable, mode;
    float xalign, yalign;
    int xpad, ypad, fixed_w, fixed_h, width, height;
    float align_x, align_y;
};

struct _GtkTreeViewColumn {
    GObject parent_instance;
    GtkWidget *view;
    char *title;
    GtkCellRenderer *renderer;
    int text_column;
    int expand;
    int resizable;
    int clickable;
    int visible;
    int min_width, max_width, fixed_width, spacing;
    int sort_column_id;
    int reorderable, sort_indicator, sort_order, sizing, width, x_offset;
    float alignment;
    GtkWidget *widget;
    gpointer cell_data_func, cell_data_destroy, cell_data_user_data;
};

struct _GtkTreeSelection {
    GObject parent_instance;
    GtkWidget *view;
    GtkSelectionMode mode;
    gpointer select_func, user_data;
};

struct _GtkTreePath {
    int row;
    int depth;
    int indices[32];
};

struct _GtkTextMark {
    GObject parent_instance;
    char *name;
    GtkTextBuffer *buffer;
    int offset;
    int left_gravity;
    int is_insert;
    int visible;
};

struct _GtkTextBuffer {
    GObject parent_instance;
    char *text;
    size_t len, cap;
    GtkTextMark **marks;
    int n_marks, cap_marks;
    GtkTextMark *insert_mark;
    GtkTextMark *selection_mark;
    int modified;
    int deser_can_tags;
    struct _GtkTextTagTable *tag_table;
    GList *tag_ranges;
};

struct _GtkTextTagTable {
    GObject parent_instance;
    GList *tags;
};
struct _GtkTextTag {
    GObject parent_instance;
    char *name;
    int priority;
    GtkTextTagTable *table;
    gpointer priv;
};
struct _GtkTextChildAnchor { int deleted; GList *widgets; };

struct _GtkWidget {
    GObject parent_instance;
    OkGtkKind kind;

    GtkWidget *parent;
    GtkWidget **children;
    int n_children, cap_children;

    OkGtkGridChild *grid;
    int n_grid, cap_grid;

    OkGtkPage pages[16];
    int n_pages;

    OkGtkOption options[16];
    int n_options;
    int active;

    int visible;
    int sensitive;
    int can_focus;
    int hexpand, vexpand;
    GtkAlign halign, valign;
    int hexpand_set, vexpand_set;
    int margin_start, margin_end, margin_top, margin_bottom;
    /* Round 9: widget state / utility properties */
    char *widget_name;
    char *tooltip_text, *tooltip_markup;
    GtkWidget *tooltip_window;
    double opacity;
    guint state_flags;
    guint events;
    GdkRectangle clip_rect;
    int has_clip;
    int child_visible;
    int no_show_all;
    int can_default, receives_default, app_paintable, focus_on_click;
    int has_window, double_buffered, mapped, support_multidevice, redraw_on_allocate;
    int has_tooltip;
    int direction;              /* 0 none/inherit, 1 ltr, 2 rtl */
    int allocated_baseline;
    GtkWidget *default_widget;  /* cached owner window default */
    int device_events;
    int device_enabled;
    int width_req, height_req; /* -1 = unset */
    int alloc_x, alloc_y, alloc_w, alloc_h;
    int natural_w, natural_h;

    OkWidget *okw;
    OkUiContext *uictx; /* only for top-level windows/dialogs */

    char *text;       /* label / button / window title / placeholder */
    char *subtitle;   /* entry placeholder / dialog secondary text */
    char *icon_name;

    int active_flag;  /* GtkToggleButton active state */
    int switch_state; /* desired GtkSwitch state if not realized */

    GtkOrientation orientation;
    int spacing;
    gboolean homogeneous;
    int fixed_x, fixed_y;
    double fraction;
    gboolean show_text;
    float label_xalign;

    /* top-level window */
    OkWindow *okwin;
    int default_w, default_h;
    int shown;
    int closed;
    int decorated;
    int resizable;
    GtkWindowType win_type;
    GtkWidget *child;              /* binary container child */
    GtkWidget *dialog_content;     /* dialog vbox */
    GtkWidget *dialog_action;      /* dialog hbox */
    int response_id;
    int response_received;
    int modal_running;
    int modal_done;
    GtkApplication *app;
    GtkWidget *transient;

    int radio_group;
    double range_value, range_min, range_max, range_step;
    int range_inited;
    int dialog_default_response;
    int nb_current;
    GtkPositionType tab_pos; int show_tabs, show_border, scrollable, nb_menu_popup; char *group_name; GtkWidget *action_widget;
    int width_chars;
    int pixel_size;

    int expanded;          /* GtkExpander */
    int reveal_child;      /* GtkRevealer */
    int digits;            /* GtkSpinButton */
    int header_end;        /* GtkHeaderBar: child packed at end */
    GtkWidget *target;     /* GtkStackSwitcher -> GtkStack */
    GtkWidget *titlebar;   /* GtkWindow custom titlebar */

    /* GtkTreeView */
    GtkTreeModel *tree_model;
    GtkTreeViewColumn **tree_columns;
    int n_tree_columns, cap_tree_columns;
    GtkTreeSelection *tree_selection;
    int sel_row;
    int headers_visible;
    double last_click_time;
    int last_click_row;

    /* GtkTextView */
    GtkTextBuffer *text_buffer;
    int editable;
    int cursor_visible;
    int wrap_mode;
    int left_margin, right_margin, top_margin, bottom_margin;
    int text_scroll_line;
    int monospace;
    int accepts_tab;
    int pixels_above_lines, pixels_below_lines;

    /* paned / listbox / flowbox / bars / search / spinner / levelbar / statusbar */
    int paned_pos;
    int paned_wide;
    int drag_active;
    int drag_offset;
    int search_mode;
    int selected_flag;
    int activatable;
    int selectable;
    int activate_on_single_click;
    GtkSelectionMode list_selection_mode;
    GtkWidget *placeholder;
    GtkWidget *row_header;
    GtkWidget *center_widget;
    GtkWidget *action_area;
    int info_message_type;
    int info_show_close;
    int info_revealed;
    GtkWidget *search_entry;
    int search_show_close;
    int spinner_spinning;
    guint spinner_timer;
    int spinner_frame;
    double level_min, level_max, level_value;
    GtkLevelBarMode level_mode;
    char *level_offset_names[8];
    double level_offset_values[8];
    int n_level_offsets;
    char *status_contexts[8];
    int n_status_contexts;
    char *status_messages[32];
    int status_msg_context[32];
    guint status_msg_id[32];
    int n_status_messages;
    guint next_status_id;
    int flow_homogeneous;
    int flow_col_spacing, flow_row_spacing;
    int flow_min_children, flow_max_children;

    /* menus / menu button / toolbar */
    GtkWidget *submenu;
    GtkWidget *menu_popup;
    GtkWidget *menu_attach_widget, *menu_accel_group, *menu_align_widget;
    gpointer menu_monitor, menu_model;
    char *menu_title, *menu_accel_path;
    int menu_right_just, menu_reserve, menu_inconsistent, menu_tearoff, menu_use_underline;
    int menu_bar_dir, menu_bar_child_dir, menu_button_dir, menu_use_popover, menu_shell_take_focus;
    int is_separator_item;
    int draw_as_radio;
    int tool_style;
    int toolbar_show_arrow;
    int separator_draw;
    int tool_is_important;
    int tool_use_underline;
    char *stock_id;
    int tool_icon_size, tool_use_drag, tool_ellipsize, tool_orientation, tool_text_orientation, tool_text_align, tool_relief;
    int tool_visible_h, tool_visible_v;
    GtkWidget *tool_proxy, *tool_label_widget, *tool_icon_widget, *tool_text_size_group;

    /* GtkDrawingArea */
    int da_last_w, da_last_h;
    int da_configured;
    int da_events;

    /* popover / calendar / color & font buttons / link button */
    GtkWidget *relative_to;
    GtkWidget *popup_window;
    int popover_modal;
    int popover_constrain;
    int popover_pos;
    GdkRectangle popover_pointing;
    int has_pointing;
    int popover_transitions;
    int cal_year, cal_month, cal_sel_day;
    guint32 cal_marks_mask;
    int cal_display_options;
    double cal_last_click_time;
    int cal_last_click_day;
    GdkRGBA color_rgba;
    int color_use_alpha;
    char *color_title;
    char *font_name;
    int font_use_font, font_use_size, font_show_style, font_show_size;
    char *uri;
    int link_visited;
    int button_box_layout;
    float aspect_ratio, aspect_xalign, aspect_yalign;
    int aspect_obey;

    /* Round-5: event box / viewport / arrow / scale & volume buttons / about / popover menu */
    int arrow_type, arrow_shadow;
    int eb_visible_window, eb_above_child;
    int vp_shadow;
    GtkTreeModel *ec_model;
    int ec_text_col, ec_min_key_length, ec_popup_completion, ec_inline_completion, ec_popup_set_width;
    GtkWidget *button_popover;
    GtkWidget *popover_menu_box;
    int is_radio_tool;
    int sb_orientation, sb_is_volume;
    double sb_value, sb_min, sb_max, sb_step;
    GtkWidget *about_name_label, *about_ver_label, *about_text_label;
    char *about_program_name, *about_version_s, *about_comments_s, *about_copyright_s;
    char *about_website_s, *about_website_label_s, *about_license_s, *about_authors_s;

    /* Round-6: file chooser, layout, entry completion/icons */
    int chooser_action, chooser_select_multiple, chooser_local_only;
    int chooser_show_hidden, chooser_do_overwrite, chooser_create_folders, chooser_preview_active, chooser_use_preview_label;
    char *chooser_folder, *chooser_name, *chooser_uri;
    GtkWidget *chooser_entry, *chooser_list, *chooser_fb_label, *chooser_preview, *chooser_extra;
    GList *chooser_filters;
    GtkFileFilter *chooser_filter;
    int layout_width, layout_height;
    GtkEntryCompletion *entry_completion;
    char *entry_icon_primary, *entry_icon_secondary;
    int entry_icon_pos;
    char *transient_window; /* unused placeholder kept for ABI-free struct */
    GtkWidget *transient_for;
    char *window_role;
    int window_modal, window_decorated, window_resizable;


    /* Round 11: GtkLabel / GtkEntry / GtkComboBox / GtkWindow extra properties */
    int label_angle;
    int label_ellipsize;
    int label_justify;
    int label_wrap;
    int label_wrap_mode;
    int label_lines;
    int label_max_width_chars;
    guint label_mnemonic_keyval;
    GtkWidget *label_mnemonic_widget;
    int label_selectable;
    int label_selection_start, label_selection_end;
    int label_single_line_mode;
    int label_track_visited_links;
    int label_use_markup;
    int label_use_underline;
    float label_yalign;
    gpointer label_attrs;
    char *label_pattern;
    char *label_current_uri;
    int label_width_chars;

    int entry_activates_default;
    int entry_has_frame;
    float entry_alignment;
    gpointer entry_buffer;
    gpointer entry_cursor_hadjustment;
    int entry_invisible_char;
    int entry_invisible_set;
    int entry_max_width_chars;
    int entry_overwrite_mode;
    double entry_progress;
    double entry_pulse_step;
    gpointer entry_tabs;
    int entry_visibility;
    gpointer entry_layout;
    gpointer entry_inner_border;
    gpointer entry_attrs;
    int entry_icon_drag_source;
    int entry_input_hints;
    int entry_input_purpose;

    int combo_wrap_width, combo_row_span, combo_col_span;
    int combo_add_tearoffs, combo_focus_on_click, combo_button_sensitivity;
    int combo_popup_fixed_width;
    int combo_id_column, combo_entry_text_col;
    int combo_has_entry;
    GtkTreeModel *combo_model;
    gpointer combo_row_sep_func, combo_row_sep_data;
    char *combo_title;
    int combo_active_iter_set;
    GtkTreeIter combo_active_iter;

    int win_accept_focus, win_deletable, win_destroy_with_parent;
    int win_focus_on_map, win_focus_visible, win_gravity, win_type_hint;
    int win_skip_pager, win_skip_taskbar, win_urgency, win_mnemonics_visible;
    int win_mnemonic_modifier;
    int win_resize_grip, win_hide_titlebar_when_max, win_keep_below, win_keep_above;
    int win_stick, win_iconify, win_maximized, win_fullscreen;
    int win_fullscreen_monitor;
    double win_opacity;
    GtkWidget *win_default_widget;
    GtkWidget *win_focus_widget;
    int win_pos_x, win_pos_y;
    GtkWidget *win_attached_to;
    guint win_default_icon_list; /* placeholder for GList* pointers kept in app */
    char *win_icon_name_cached;
    gpointer win_group;

    /* Round 13: GtkTextView extra properties */
    GtkAdjustment *tv_hadj, *tv_vadj; GtkTreePath *tv_drag_dest_row; GtkWidget *tv_search_entry; gpointer tv_row_sep_func, tv_row_sep_data, tv_search_equal, tv_search_pos, tv_col_drag, tv_destroy_count; int tv_drag_dest_pos, tv_headers_clickable, tv_hover_expand, tv_hover_selection, tv_level_indent, tv_reorderable, tv_rubber, tv_rules_hint, tv_search_column, tv_search_enabled, tv_show_expanders, tv_tooltip_column, tv_enable_tree_lines, tv_fixed_height, tv_grid_lines, tv_single_click, tv_expand_all;
    int tv_border_left, tv_border_right, tv_border_top, tv_border_bottom;
    int tv_pixels_inside_wrap;
    int tv_input_hints, tv_input_purpose;
    int tv_justification;
    int tv_overwrite;
    gpointer tv_tabs;
    GtkStyleContext style;
    int realized;
    guint accel_label_key; GdkModifierType accel_label_mods; gpointer accel_label_widget; gpointer accel_label_closure;
    GtkWidget *focus_child; GList *focus_chain; GtkAdjustment *focus_hadj, *focus_vadj; int resize_mode;
    char *ac_content_type, *ac_heading, *ac_default_text; int ac_show_default, ac_show_fallback, ac_show_other, ac_show_recommended, ac_show_all, ac_show_dialog_item, ac_show_default_item, ac_active_custom; gpointer ac_help_overlay; guint appwin_id; int appwin_show_menubar;
    char *r42_editable_text; int r42_edit_cursor, r42_sel_start, r42_sel_end, r42_editable; char *r42_places_loc; guint r42_p_flags; int r42_p_local, r42_p_connect, r42_p_desktop, r42_p_enter, r42_p_other, r42_p_recent, r42_p_starred, r42_p_trash; GList *r42_p_shortcuts; char *r42_ab_logo_icon; gpointer r42_ab_logo; int r42_ab_license_type; char **r42_ab_artists, **r42_ab_authors, **r42_ab_doc, **r42_ab_trans;
    gpointer r53_lhadj, r53_lvadj, r53_lock_perm, r53_accessible_widget, r53_pad_actions; GList *r53_pass_list, *r53_pad_list; int r53_take_focus, r53_indent, r53_edit_ok, r53_overlay_ortho;
    GList *r55_expanded; gpointer r55_frame_label; GtkWidget *r55_dialog_alt; char *r55_last_uri; int r55_dialog_alt_n; gint *r55_alt_order;
    int r51_box_base, r51_frame_shadow, r51_toggle_inconsistent, r51_toggle_mode, r51_rev_type, r51_rev_dur, r51_size_ignore, r51_cal_rows, r51_cal_cols, r51_level_inv, r51_pop_trans, r51_hdr_show_close, r51_hdr_subtitle_show, r51_hdr_take_focus; float r51_frame_xa, r51_frame_ya; char *r51_hdr_decoration; GList *r51_responses; gpointer r51_hdr_custom, r51_pop_default, r51_pop_model, r51_dialog_header; double r51_pulse;
    int r49_mlen;
    char *r48_action_name; gpointer r48_target, r48_vadj, r48_vhadj; gpointer r47_hadj, r47_vadj; int r47_hpol, r47_vpol, r47_color_set, r47_use_alpha, r47_pb_inv, r47_pb_ellipsize; double r47_cr, r47_cg, r47_cb, r47_ca;
    GList *r46_sel; gpointer r46_model, r46_adj, r46_header_func, r46_filter_func, r46_sort_func, r46_user_data, r46_placeholder, r46_row_header; int r46_single, r46_sel_mode, r46_active, r46_columns, r46_max_per_line, r46_min_per_line, r46_homog, r46_row_sp, r46_col_sp; GtkOrientation r46_orient;
    gpointer r44_ec; int r44_gl_alpha, r44_gl_depth, r44_gl_stencil, r44_gl_es, r44_gl_auto; char *r44_gl_err; int r44_gl_req_major, r44_gl_req_minor;
    gpointer r41_adj; float r41_btn_xalign, r41_btn_yalign; int r41_btn_always_img, r41_btn_use_stock, r41_btn_use_underline, r41_btn_img_pos, r41_focus_click; GtkWidget *r41_btn_image; char *r41_btn_stock;
    int r41_scale_digits, r41_scale_draw_value, r41_scale_origin, r41_scale_value_pos; char *r41_scale_marks;
    int r41_fill_level_pct, r41_restrict_fill, r41_show_fill, r41_flippable, r41_inverted, r41_round_digits, r41_slider_fixed, r41_min_slider, r41_lower_sens, r41_upper_sens; double r41_fill_level;
    int r41_spin_numeric, r41_spin_snap, r41_spin_wrap, r41_spin_policy;
    int r41_grid_row_homog, r41_grid_col_homog, r41_grid_row_spacing, r41_grid_col_spacing, r41_grid_baseline_row, r41_grid_baseline_pos;
    int r41_stack_hhomog, r41_stack_vhomog, r41_stack_homog, r41_stack_interp, r41_stack_dur, r41_stack_trans_type, r41_stack_running;
    int r41_exp_label_fill, r41_exp_spacing, r41_exp_resize_top, r41_exp_use_markup, r41_exp_use_underline; GtkWidget *r41_exp_label_widget;
    GdkPixbuf *img_pixbuf; gpointer img_gicon, img_anim, img_surface, img_icon_set; int img_storage, img_pixel_size2;
    gpointer iv_model; GList *iv_selected; int iv_columns, iv_item_width, iv_spacing, iv_row_spacing, iv_col_spacing, iv_margin, iv_item_padding, iv_text_col, iv_markup_col, iv_pixbuf_col, iv_tooltip_col, iv_sel_mode, iv_orientation, iv_reorderable, iv_single_click, iv_cursor_row, iv_dest_row;
    gpointer rc_manager; GList *rc_filters, *rc_uris; gpointer rc_filter, rc_sort_func, rc_sort_data; char *rc_current_uri; int rc_limit, rc_local_only, rc_select_multiple, rc_show_icons, rc_show_not_found, rc_show_private, rc_show_tips, rc_sort_type, rc_show_numbers, rc_is_menu;
    gpointer cellview_model; gpointer cellview_row; GdkPixbuf *cellview_pixbuf; GdkRGBA cellview_bg; int cellview_fit, cellview_draw_sensitive; gpointer cell_layout_area; GList *cell_layout_cells;
    gpointer drag_src_targets, drag_dest_targets; guint drag_src_actions, drag_dest_actions, drag_src_mask; int drag_dest_flags, drag_dest_track, drag_dest_proxy;
    char *fc_preview_text, *fc_language; int fc_level, fc_show_preview; gpointer fc_filter_func, fc_filter_data;
    int assistant_current; gpointer assistant_forward_func, assistant_forward_data; GList *assistant_actions;
    GtkPolicyType sw_hpol, sw_vpol; int sw_shadow, sw_minw, sw_minh, sw_maxw, sw_maxh, sw_placement, sw_kinetic, sw_overlay, sw_capture, sw_propw, sw_proph; GtkAdjustment *sw_hadj, *sw_vadj; GtkWidget *sw_hscroll, *sw_vscroll;
};

struct _GtkApplication {
    GObject parent_instance;
    char *app_id;
    guint flags;
    GList *windows, *accels, *menus; GtkWidget *active_window, *app_menu, *menubar; guint next_win_id; int inhibit_count;
    int quit;
    int running;
};

/* gobject helpers */
void okgo_object_init(GObject *obj, int type_tag, void (*finalize)(GObject *));
OkGtkHandler *okgo_get_handlers(GObject *obj, int *n_handlers);
void okgo_disconnect_handlers(GObject *obj);

/* glib timer helpers */
gboolean okgtk_timers_pending(void);
void okgtk_run_timers(void);
int okgtk_next_timer_ms(void);

/* gtk compat internals */
void okgtk_ensure_init(void);
OkFont *okgtk_font(void);
void okgtk_emit_void(GObject *obj, const char *name);
void okgtk_emit_notify(GObject *obj, const char *name);
gboolean okgtk_emit_bool(GObject *obj, const char *name, gboolean value);
void okgtk_emit_response(GtkWidget *dlg, int response);
void okgtk_emit_switch_page(GtkWidget *nb, GtkWidget *page, guint page_num);
void okgtk_widget_emit_destroy(GtkWidget *w);

void okgtk_append_child(GtkWidget *parent, GtkWidget *child);
void okgtk_remove_child(GtkWidget *parent, GtkWidget *child);
void okgtk_realize_tree(GtkWidget *w, OkUiContext *ctx);
void okgtk_layout_tree(GtkWidget *w, int x, int y, int width, int height);
void okgtk_sync_visibility(GtkWidget *w);
void okgtk_measure(GtkWidget *w);
void okgtk_request_redraw(GtkWidget *w);
void okgtk_layout_and_sync(GtkWidget *win);
GtkWidget *okgtk_window_of(GtkWidget *w);
GtkWidget *okgtk_dialog_message(GtkWidget *parent, GtkDialogFlags flags,
                                GtkMessageType type, GtkButtonsType buttons,
                                const char *message);

/* gtk entry points implemented in gtk_compat.c */
gpointer okgtk_object_new(GType type, const char *first_name, va_list ap);
void okgtk_object_set(GObject *obj, const char *first_name, va_list ap);
void okgtk_object_get(GObject *obj, const char *first_name, va_list ap);
void okgtk_emit_by_name(GObject *obj, const char *name, va_list ap);

extern OkGtkHandler *okgo_handlers_begin(GObject *obj, int *count);

#endif