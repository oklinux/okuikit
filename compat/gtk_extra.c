/* gtk_extra.c — Round 11: extra GtkLabel / GtkEntry / GtkComboBox / GtkWindow
 * properties and utility APIs (mostly state storage + query + light behavior). */
#include "gtk_internal.h"
#include <string.h>
#include <stdio.h>

static void extra_set_str(char **dst, const char *src) {
    g_free(*dst);
    *dst = g_strdup(src ? src : "");
}
static void extra_str(char **dst, const char *src) {
    g_free(*dst);
    *dst = src ? g_strdup(src) : NULL;
}
static char *extra_strip_markup(const char *s) {
    if (!s) return g_strdup("");
    size_t n = strlen(s);
    char *out = g_malloc(n + 1);
    size_t j = 0;
    for (size_t i = 0; i < n; i++) {
        if (s[i] == '<') {
            while (i < n && s[i] != '>') i++;
            continue;
        }
        out[j++] = s[i];
    }
    out[j] = '\0';
    return out;
}
/* strip mnemonic underscore used by label helpers */
static char *strip_mn(const char *s) {
    if (!s) return g_strdup("");
    size_t n = strlen(s);
    char *out = g_malloc(n + 1);
    size_t j = 0;
    for (size_t i = 0; i < n; i++) {
        if (s[i] == '_' && s[i + 1] == '_') { out[j++] = '_'; i++; }
        else if (s[i] == '_' && s[i + 1]) continue;
        else out[j++] = s[i];
    }
    out[j] = '\0';
    return out;
}

/* ---------------- GtkLabel ---------------- */
GType gtk_label_get_type(void) { return GTK_TYPE_LABEL; }
GtkWidget *gtk_label_new_with_mnemonic(const gchar *str) {
    GtkWidget *w = gtk_label_new("");
    if (str) {
        for (const char *p = str; *p; p++) {
            if (*p == '_' && p[1] && p[1] != '_') {
                unsigned char ch = (unsigned char)p[1];
                w->label_mnemonic_keyval = (ch >= 'A' && ch <= 'Z') ? (guint)(ch + 32) : (guint)ch;
                break;
            }
            if (*p == '_' && p[1] == '_') p++;
        }
        char *plain = strip_mn(str);
        gtk_label_set_text((GtkLabel *)w, plain);
        g_free(plain);
    }
    w->label_use_underline = 1;
    return w;
}
const gchar *gtk_label_get_label(GtkLabel *label) {
    GtkWidget *w = (GtkWidget *)label;
    return w && w->text ? w->text : "";
}
void gtk_label_set_label(GtkLabel *label, const gchar *str) { gtk_label_set_text(label, str); }
void gtk_label_set_markup_with_mnemonic(GtkLabel *label, const gchar *str) {
    GtkWidget *w = (GtkWidget *)label;
    if (!w) return;
    char *shown = extra_strip_markup(str ? str : "");
    char *plain = strip_mn(shown);
    gtk_label_set_text(label, plain);
    g_free(shown);
    g_free(plain);
    w->label_use_markup = 1;
    w->label_use_underline = 1;
}
void gtk_label_set_text_with_mnemonic(GtkLabel *label, const gchar *str) {
    GtkWidget *w = (GtkWidget *)label;
    if (!w) return;
    char *plain = strip_mn(str ? str : "");
    gtk_label_set_text(label, plain);
    g_free(plain);
    w->label_use_underline = 1;
}
void gtk_label_set_pattern(GtkLabel *label, const gchar *pattern) {
    GtkWidget *w = (GtkWidget *)label;
    if (w) extra_str(&w->label_pattern, pattern);
}
gfloat gtk_label_get_angle(GtkLabel *label) {
    GtkWidget *w = (GtkWidget *)label;
    return w ? (gfloat)w->label_angle : 0.0f;
}
void gtk_label_set_angle(GtkLabel *label, gfloat angle) {
    GtkWidget *w = (GtkWidget *)label;
    if (w) { w->label_angle = (int)angle; okgtk_request_redraw(w); }
}
gboolean gtk_label_get_use_markup(GtkLabel *label) {
    GtkWidget *w = (GtkWidget *)label;
    return w && w->label_use_markup ? TRUE : FALSE;
}
void gtk_label_set_use_markup(GtkLabel *label, gboolean setting) {
    GtkWidget *w = (GtkWidget *)label;
    if (w) w->label_use_markup = setting ? 1 : 0;
}
gboolean gtk_label_get_use_underline(GtkLabel *label) {
    GtkWidget *w = (GtkWidget *)label;
    return w && w->label_use_underline ? TRUE : FALSE;
}
void gtk_label_set_use_underline(GtkLabel *label, gboolean setting) {
    GtkWidget *w = (GtkWidget *)label;
    if (w) w->label_use_underline = setting ? 1 : 0;
}
gint gtk_label_get_ellipsize(GtkLabel *label) {
    GtkWidget *w = (GtkWidget *)label;
    return w ? w->label_ellipsize : 0;
}
void gtk_label_set_ellipsize(GtkLabel *label, gint mode) {
    GtkWidget *w = (GtkWidget *)label;
    if (w) { w->label_ellipsize = mode; okgtk_request_redraw(w); }
}
gint gtk_label_get_justify(GtkLabel *label) {
    GtkWidget *w = (GtkWidget *)label;
    return w ? w->label_justify : GTK_JUSTIFY_LEFT;
}
void gtk_label_set_justify(GtkLabel *label, GtkJustification jtype) {
    GtkWidget *w = (GtkWidget *)label;
    if (w) { w->label_justify = (int)jtype; okgtk_request_redraw(w); }
}
gboolean gtk_label_get_line_wrap(GtkLabel *label) {
    GtkWidget *w = (GtkWidget *)label;
    return w && w->label_wrap ? TRUE : FALSE;
}
void gtk_label_set_line_wrap(GtkLabel *label, gboolean wrap) {
    GtkWidget *w = (GtkWidget *)label;
    if (w) { w->label_wrap = wrap ? 1 : 0; okgtk_request_redraw(w); }
}
GtkWrapMode gtk_label_get_line_wrap_mode(GtkLabel *label) {
    GtkWidget *w = (GtkWidget *)label;
    return w ? (GtkWrapMode)w->label_wrap_mode : GTK_WRAP_WORD;
}
void gtk_label_set_line_wrap_mode(GtkLabel *label, GtkWrapMode wrap_mode) {
    GtkWidget *w = (GtkWidget *)label;
    if (w) { w->label_wrap_mode = (int)wrap_mode; w->label_wrap = 1; okgtk_request_redraw(w); }
}
gint gtk_label_get_lines(GtkLabel *label) {
    GtkWidget *w = (GtkWidget *)label;
    return w ? w->label_lines : -1;
}
void gtk_label_set_lines(GtkLabel *label, gint lines) {
    GtkWidget *w = (GtkWidget *)label;
    if (w) { w->label_lines = lines; okgtk_request_redraw(w); }
}
gint gtk_label_get_max_width_chars(GtkLabel *label) {
    GtkWidget *w = (GtkWidget *)label;
    return w ? w->label_max_width_chars : -1;
}
void gtk_label_set_max_width_chars(GtkLabel *label, gint n_chars) {
    GtkWidget *w = (GtkWidget *)label;
    if (w) { w->label_max_width_chars = n_chars; okgtk_request_redraw(w); }
}
gint gtk_label_get_width_chars(GtkLabel *label) {
    GtkWidget *w = (GtkWidget *)label;
    return w ? w->label_width_chars : -1;
}
void gtk_label_set_width_chars(GtkLabel *label, gint n_chars) {
    GtkWidget *w = (GtkWidget *)label;
    if (w) { w->label_width_chars = n_chars; okgtk_request_redraw(w); }
}
gfloat gtk_label_get_xalign(GtkLabel *label) {
    GtkWidget *w = (GtkWidget *)label;
    return w ? w->label_xalign : 0.0f;
}
void gtk_label_set_xalign(GtkLabel *label, gfloat xalign) {
    GtkWidget *w = (GtkWidget *)label;
    if (w) { w->label_xalign = xalign; okgtk_request_redraw(w); }
}
gfloat gtk_label_get_yalign(GtkLabel *label) {
    GtkWidget *w = (GtkWidget *)label;
    return w ? w->label_yalign : 0.5f;
}
void gtk_label_set_yalign(GtkLabel *label, gfloat yalign) {
    GtkWidget *w = (GtkWidget *)label;
    if (w) { w->label_yalign = yalign; okgtk_request_redraw(w); }
}
guint gtk_label_get_mnemonic_keyval(GtkLabel *label) {
    GtkWidget *w = (GtkWidget *)label;
    if (!w) return 0;
    if (w->label_mnemonic_keyval) return w->label_mnemonic_keyval;
    if (!w->label_use_underline || !w->text) return 0;
    for (const char *p = w->text; *p; p++) {
        if (*p == '_' && p[1] && p[1] != '_') { unsigned char ch = (unsigned char)p[1]; return (ch >= 'A' && ch <= 'Z') ? (guint)(ch + 32) : (guint)ch; }
        if (*p == '_' && p[1] == '_') p++;
    }
    return 0;
}
GtkWidget *gtk_label_get_mnemonic_widget(GtkLabel *label) {
    GtkWidget *w = (GtkWidget *)label;
    return w ? w->label_mnemonic_widget : NULL;
}
void gtk_label_set_mnemonic_widget(GtkLabel *label, GtkWidget *widget) {
    GtkWidget *w = (GtkWidget *)label;
    if (w) w->label_mnemonic_widget = widget;
}
gboolean gtk_label_get_selectable(GtkLabel *label) {
    GtkWidget *w = (GtkWidget *)label;
    return w && w->label_selectable ? TRUE : FALSE;
}
void gtk_label_set_selectable(GtkLabel *label, gboolean setting) {
    GtkWidget *w = (GtkWidget *)label;
    if (!w) return;
    w->label_selectable = setting ? 1 : 0;
    if (!setting) w->label_selection_start = w->label_selection_end = 0;
    okgtk_request_redraw(w);
}
void gtk_label_select_region(GtkLabel *label, gint start_offset, gint end_offset) {
    GtkWidget *w = (GtkWidget *)label;
    if (!w) return;
    w->label_selection_start = start_offset;
    w->label_selection_end = end_offset;
}
gboolean gtk_label_get_selection_bounds(GtkLabel *label, gint *start, gint *end) {
    GtkWidget *w = (GtkWidget *)label;
    if (!w || w->label_selection_start == w->label_selection_end) return FALSE;
    if (start) *start = w->label_selection_start;
    if (end) *end = w->label_selection_end;
    return TRUE;
}
gboolean gtk_label_get_single_line_mode(GtkLabel *label) {
    GtkWidget *w = (GtkWidget *)label;
    return w && w->label_single_line_mode ? TRUE : FALSE;
}
void gtk_label_set_single_line_mode(GtkLabel *label, gboolean single_line_mode) {
    GtkWidget *w = (GtkWidget *)label;
    if (w) w->label_single_line_mode = single_line_mode ? 1 : 0;
}
gboolean gtk_label_get_track_visited_links(GtkLabel *label) {
    GtkWidget *w = (GtkWidget *)label;
    return w && w->label_track_visited_links ? TRUE : FALSE;
}
void gtk_label_set_track_visited_links(GtkLabel *label, gboolean track_links) {
    GtkWidget *w = (GtkWidget *)label;
    if (w) w->label_track_visited_links = track_links ? 1 : 0;
}
gpointer gtk_label_get_attributes(GtkLabel *label) {
    GtkWidget *w = (GtkWidget *)label;
    return w ? w->label_attrs : NULL;
}
void gtk_label_set_attributes(GtkLabel *label, gpointer attrs) {
    GtkWidget *w = (GtkWidget *)label;
    if (w) w->label_attrs = attrs;
}
gpointer gtk_label_get_layout(GtkLabel *label) {
    (void)label; return NULL;
}
void gtk_label_get_layout_offsets(GtkLabel *label, gint *x, gint *y) {
    GtkWidget *w = (GtkWidget *)label;
    if (x) *x = w ? w->alloc_x : 0;
    if (y) *y = w ? w->alloc_y : 0;
}
const gchar *gtk_label_get_current_uri(GtkLabel *label) {
    GtkWidget *w = (GtkWidget *)label;
    return w ? w->label_current_uri : NULL;
}

/* ---------------- GtkEntry ---------------- */
GType gtk_entry_get_type(void) { return GTK_TYPE_ENTRY; }
GtkWidget *gtk_entry_new_with_buffer(GtkEntryBuffer *buffer) {
    GtkWidget *w = gtk_entry_new();
    gtk_entry_set_buffer((GtkEntry *)w, buffer);
    return w;
}
GtkEntryBuffer *gtk_entry_get_buffer(GtkEntry *entry) {
    GtkWidget *w = (GtkWidget *)entry;
    return w ? (GtkEntryBuffer *)w->entry_buffer : NULL;
}
void gtk_entry_set_buffer(GtkEntry *entry, GtkEntryBuffer *buffer) {
    GtkWidget *w = (GtkWidget *)entry;
    if (w) w->entry_buffer = buffer;
}
gint gtk_entry_get_text_length(GtkEntry *entry) {
    GtkWidget *w = (GtkWidget *)entry;
    if (!w) return 0;
    const char *t = w->okw && w->okw->text ? w->okw->text : (w->text ? w->text : "");
    return (gint)g_utf8_strlen(t, -1);
}
gfloat gtk_entry_get_alignment(GtkEntry *entry) {
    GtkWidget *w = (GtkWidget *)entry;
    return w ? (gfloat)w->entry_alignment : 0.0f;
}
void gtk_entry_set_alignment(GtkEntry *entry, gfloat xalign) {
    GtkWidget *w = (GtkWidget *)entry;
    if (w) { w->entry_alignment = xalign; okgtk_request_redraw(w); }
}
void gtk_entry_set_activates_default(GtkEntry *entry, gboolean setting) {
    GtkWidget *w = (GtkWidget *)entry;
    if (w) w->entry_activates_default = setting ? 1 : 0;
}
gboolean gtk_entry_get_activates_default(GtkEntry *entry) {
    GtkWidget *w = (GtkWidget *)entry;
    return w && w->entry_activates_default ? TRUE : FALSE;
}
void gtk_entry_set_has_frame(GtkEntry *entry, gboolean setting) {
    GtkWidget *w = (GtkWidget *)entry;
    if (w) { w->entry_has_frame = setting ? 1 : 0; okgtk_request_redraw(w); }
}
gboolean gtk_entry_get_has_frame(GtkEntry *entry) {
    GtkWidget *w = (GtkWidget *)entry;
    return w && w->entry_has_frame ? TRUE : FALSE;
}
void gtk_entry_set_max_width_chars(GtkEntry *entry, gint n_chars) {
    GtkWidget *w = (GtkWidget *)entry;
    if (w) { w->entry_max_width_chars = n_chars; okgtk_request_redraw(w); }
}
gint gtk_entry_get_max_width_chars(GtkEntry *entry) {
    GtkWidget *w = (GtkWidget *)entry;
    return w ? w->entry_max_width_chars : -1;
}
gint gtk_entry_get_width_chars(GtkEntry *entry) {
    GtkWidget *w = (GtkWidget *)entry;
    return w ? w->width_chars : -1;
}
void gtk_entry_set_visibility(GtkEntry *entry, gboolean visible) {
    GtkWidget *w = (GtkWidget *)entry;
    if (w) { w->entry_visibility = visible ? 1 : 0; okgtk_request_redraw(w); }
}
gboolean gtk_entry_get_visibility(GtkEntry *entry) {
    GtkWidget *w = (GtkWidget *)entry;
    return w && w->entry_visibility ? TRUE : FALSE;
}
void gtk_entry_set_invisible_char(GtkEntry *entry, gunichar ch) {
    GtkWidget *w = (GtkWidget *)entry;
    if (w) { w->entry_invisible_char = (int)ch; w->entry_invisible_set = 1; }
}
gunichar gtk_entry_get_invisible_char(GtkEntry *entry) {
    GtkWidget *w = (GtkWidget *)entry;
    return (w && w->entry_invisible_set) ? (gunichar)w->entry_invisible_char : (gunichar)'*';
}
void gtk_entry_unset_invisible_char(GtkEntry *entry) {
    GtkWidget *w = (GtkWidget *)entry;
    if (w) { w->entry_invisible_char = '*'; w->entry_invisible_set = 0; }
}
void gtk_entry_set_overwrite_mode(GtkEntry *entry, gboolean overwrite) {
    GtkWidget *w = (GtkWidget *)entry;
    if (w) w->entry_overwrite_mode = overwrite ? 1 : 0;
}
gboolean gtk_entry_get_overwrite_mode(GtkEntry *entry) {
    GtkWidget *w = (GtkWidget *)entry;
    return w && w->entry_overwrite_mode ? TRUE : FALSE;
}
void gtk_entry_set_progress_fraction(GtkEntry *entry, gdouble fraction) {
    GtkWidget *w = (GtkWidget *)entry;
    if (!w) return;
    if (fraction < 0.0) fraction = 0.0;
    if (fraction > 1.0) fraction = 1.0;
    w->entry_progress = fraction;
    okgtk_request_redraw(w);
}
gdouble gtk_entry_get_progress_fraction(GtkEntry *entry) {
    GtkWidget *w = (GtkWidget *)entry;
    return w ? w->entry_progress : 0.0;
}
void gtk_entry_set_progress_pulse_step(GtkEntry *entry, gdouble fraction) {
    GtkWidget *w = (GtkWidget *)entry;
    if (w) w->entry_pulse_step = fraction;
}
gdouble gtk_entry_get_progress_pulse_step(GtkEntry *entry) {
    GtkWidget *w = (GtkWidget *)entry;
    return w ? w->entry_pulse_step : 0.1;
}
void gtk_entry_progress_pulse(GtkEntry *entry) {
    GtkWidget *w = (GtkWidget *)entry;
    if (!w) return;
    w->entry_progress += w->entry_pulse_step;
    if (w->entry_progress > 1.0) w->entry_progress = 0.0;
    okgtk_request_redraw(w);
}
const gchar *gtk_entry_get_placeholder_text(GtkEntry *entry) {
    GtkWidget *w = (GtkWidget *)entry;
    return w && w->subtitle ? w->subtitle : NULL;
}
static const char *entry_icon_val(GtkWidget *w, GtkEntryIconPosition pos) {
    if (!w) return NULL;
    return pos == GTK_ENTRY_ICON_PRIMARY ? w->entry_icon_primary : w->entry_icon_secondary;
}
const gchar *gtk_entry_get_icon_stock(GtkEntry *entry, GtkEntryIconPosition pos) {
    return entry_icon_val((GtkWidget *)entry, pos);
}
gpointer gtk_entry_get_icon_gicon(GtkEntry *entry, GtkEntryIconPosition pos) {
    const char *v = entry_icon_val((GtkWidget *)entry, pos);
    return (v && strcmp(v, "gicon") == 0) ? (gpointer)v : NULL;
}
gpointer gtk_entry_get_icon_pixbuf(GtkEntry *entry, GtkEntryIconPosition pos) {
    const char *v = entry_icon_val((GtkWidget *)entry, pos);
    return (v && strcmp(v, "pixbuf") == 0) ? (gpointer)v : NULL;
}
const gchar *gtk_entry_get_icon_tooltip_text(GtkEntry *entry, GtkEntryIconPosition pos) {
    (void)entry; (void)pos; return NULL;
}
const gchar *gtk_entry_get_icon_tooltip_markup(GtkEntry *entry, GtkEntryIconPosition pos) {
    (void)entry; (void)pos; return NULL;
}
gboolean gtk_entry_get_icon_sensitive(GtkEntry *entry, GtkEntryIconPosition pos) {
    (void)pos;
    GtkWidget *w = (GtkWidget *)entry;
    return w && w->entry_icon_pos ? TRUE : FALSE;
}
void gtk_entry_set_icon_sensitive(GtkEntry *entry, GtkEntryIconPosition pos, gboolean sensitive) {
    (void)pos;
    GtkWidget *w = (GtkWidget *)entry;
    if (w) w->entry_icon_pos = sensitive ? 1 : 0;
}
void gtk_entry_set_icon_from_gicon(GtkEntry *entry, GtkEntryIconPosition pos, gpointer icon) {
    GtkWidget *w = (GtkWidget *)entry;
    if (!w || !icon) return;
    if (pos == GTK_ENTRY_ICON_PRIMARY) extra_set_str(&w->entry_icon_primary, "gicon");
    else extra_set_str(&w->entry_icon_secondary, "gicon");
    okgtk_request_redraw(w);
}
void gtk_entry_set_icon_from_stock(GtkEntry *entry, GtkEntryIconPosition pos, const gchar *stock_id) {
    GtkWidget *w = (GtkWidget *)entry;
    if (!w) return;
    if (pos == GTK_ENTRY_ICON_PRIMARY) extra_set_str(&w->entry_icon_primary, stock_id);
    else extra_set_str(&w->entry_icon_secondary, stock_id);
    okgtk_request_redraw(w);
}
void gtk_entry_set_icon_drag_source(GtkEntry *entry, GtkEntryIconPosition pos, gpointer target_list, gint actions) {
    (void)pos; (void)target_list; (void)actions;
    GtkWidget *w = (GtkWidget *)entry;
    if (w) w->entry_icon_drag_source = pos == GTK_ENTRY_ICON_PRIMARY ? 1 : 2;
}
gint gtk_entry_get_current_icon_drag_source(GtkEntry *entry) {
    GtkWidget *w = (GtkWidget *)entry;
    return w ? (w->entry_icon_drag_source == 1 ? GTK_ENTRY_ICON_PRIMARY : w->entry_icon_drag_source == 2 ? GTK_ENTRY_ICON_SECONDARY : -1) : -1;
}
gint gtk_entry_get_icon_at_pos(GtkEntry *entry, gint x, gint y) {
    (void)y;
    GtkWidget *w = (GtkWidget *)entry;
    if (!w) return -1;
    if (w->entry_icon_secondary && w->entry_icon_secondary[0] && x >= w->alloc_w - 26) return GTK_ENTRY_ICON_SECONDARY;
    if (w->entry_icon_primary && w->entry_icon_primary[0] && x <= 26) return GTK_ENTRY_ICON_PRIMARY;
    return -1;
}
void gtk_entry_get_icon_area(GtkEntry *entry, GtkEntryIconPosition pos, GdkRectangle *rect) {
    GtkWidget *w = (GtkWidget *)entry;
    if (!rect) return;
    int iw = 20, ih = 20;
    rect->width = iw;
    rect->height = ih;
    rect->y = w ? w->alloc_y + (w->alloc_h - ih) / 2 : 0;
    rect->x = w ? (pos == GTK_ENTRY_ICON_PRIMARY ? w->alloc_x + 4 : w->alloc_x + w->alloc_w - iw - 4) : 0;
}
void gtk_entry_get_text_area(GtkEntry *entry, GdkRectangle *rect) {
    GtkWidget *w = (GtkWidget *)entry;
    if (!rect) return;
    if (!w) { memset(rect, 0, sizeof(*rect)); return; }
    rect->x = w->alloc_x + 6;
    rect->y = w->alloc_y + 4;
    rect->width = w->alloc_w > 12 ? w->alloc_w - 12 : 0;
    rect->height = w->alloc_h > 8 ? w->alloc_h - 8 : 0;
}
void gtk_entry_set_inner_border(GtkEntry *entry, gpointer border_) {
    GtkWidget *w = (GtkWidget *)entry;
    if (w) w->entry_inner_border = border_;
}
gpointer gtk_entry_get_inner_border(GtkEntry *entry) {
    GtkWidget *w = (GtkWidget *)entry;
    return w ? w->entry_inner_border : NULL;
}
void gtk_entry_set_tabs(GtkEntry *entry, gpointer tabs) {
    GtkWidget *w = (GtkWidget *)entry;
    if (w) w->entry_tabs = tabs;
}
gpointer gtk_entry_get_tabs(GtkEntry *entry) {
    GtkWidget *w = (GtkWidget *)entry;
    return w ? w->entry_tabs : NULL;
}
gpointer gtk_entry_get_layout(GtkEntry *entry) {
    (void)entry; return NULL;
}
void gtk_entry_get_layout_offsets(GtkEntry *entry, gint *x, gint *y) {
    GtkWidget *w = (GtkWidget *)entry;
    if (x) *x = w ? w->alloc_x + 6 : 0;
    if (y) *y = w ? w->alloc_y + 4 : 0;
}
gint gtk_entry_layout_index_to_text_index(GtkEntry *entry, gint layout_index) {
    (void)entry; return layout_index;
}
gint gtk_entry_text_index_to_layout_index(GtkEntry *entry, gint text_index) {
    (void)entry; return text_index;
}
void gtk_entry_set_cursor_hadjustment(GtkEntry *entry, gpointer adjustment) {
    GtkWidget *w = (GtkWidget *)entry;
    if (w) w->entry_cursor_hadjustment = adjustment;
}
gpointer gtk_entry_get_cursor_hadjustment(GtkEntry *entry) {
    GtkWidget *w = (GtkWidget *)entry;
    return w ? w->entry_cursor_hadjustment : NULL;
}
void gtk_entry_set_input_hints(GtkEntry *entry, gint hints) {
    GtkWidget *w = (GtkWidget *)entry;
    if (w) w->entry_input_hints = hints;
}
gint gtk_entry_get_input_hints(GtkEntry *entry) {
    GtkWidget *w = (GtkWidget *)entry;
    return w ? w->entry_input_hints : 0;
}
void gtk_entry_set_input_purpose(GtkEntry *entry, gint purpose) {
    GtkWidget *w = (GtkWidget *)entry;
    if (w) w->entry_input_purpose = purpose;
}
gint gtk_entry_get_input_purpose(GtkEntry *entry) {
    GtkWidget *w = (GtkWidget *)entry;
    return w ? w->entry_input_purpose : 0;
}
void gtk_entry_set_attributes(GtkEntry *entry, gpointer attrs) {
    GtkWidget *w = (GtkWidget *)entry;
    if (w) w->entry_attrs = attrs;
}
gpointer gtk_entry_get_attributes(GtkEntry *entry) {
    GtkWidget *w = (GtkWidget *)entry;
    return w ? w->entry_attrs : NULL;
}
gboolean gtk_entry_grab_focus_without_selecting(GtkEntry *entry) {
    GtkWidget *w = (GtkWidget *)entry;
    if (!w) return FALSE;
    return gtk_widget_grab_focus(w);
}
gboolean gtk_entry_im_context_filter_keypress(GtkEntry *entry, gpointer event) {
    (void)entry; (void)event; return FALSE;
}
void gtk_entry_reset_im_context(GtkEntry *entry) { (void)entry; }

/* ---------------- GtkComboBox ---------------- */
GType gtk_combo_box_get_type(void) { return GTK_TYPE_COMBO_BOX_TEXT; }
static GtkWidget *combo_alloc(int has_entry) {
    GtkWidget *w = gtk_combo_box_text_new();
    w->combo_has_entry = has_entry ? 1 : 0;
    return w;
}
GtkWidget *gtk_combo_box_new(void) { return combo_alloc(0); }
GtkWidget *gtk_combo_box_new_with_entry(void) { return combo_alloc(1); }
GtkWidget *gtk_combo_box_new_with_area(gpointer area) { (void)area; return combo_alloc(0); }
GtkWidget *gtk_combo_box_new_with_area_and_entry(gpointer area) { (void)area; return combo_alloc(1); }
GtkWidget *gtk_combo_box_new_with_model(GtkTreeModel *model) {
    GtkWidget *w = combo_alloc(0);
    w->combo_model = model;
    return w;
}
GtkWidget *gtk_combo_box_new_with_model_and_entry(GtkTreeModel *model) {
    GtkWidget *w = combo_alloc(1);
    w->combo_model = model;
    return w;
}
gboolean gtk_combo_box_get_has_entry(GtkComboBox *combo_box) {
    GtkWidget *w = (GtkWidget *)combo_box;
    return w && w->combo_has_entry ? TRUE : FALSE;
}
gboolean gtk_combo_box_get_active_iter(GtkComboBox *combo_box, GtkTreeIter *iter) {
    GtkWidget *w = (GtkWidget *)combo_box;
    if (!w || !w->combo_active_iter_set || !iter) return FALSE;
    *iter = w->combo_active_iter;
    return TRUE;
}
void gtk_combo_box_set_active_iter(GtkComboBox *combo_box, GtkTreeIter *iter) {
    GtkWidget *w = (GtkWidget *)combo_box;
    if (!w) return;
    if (!iter) { w->combo_active_iter_set = 0; return; }
    w->combo_active_iter = *iter;
    w->combo_active_iter_set = 1;
    gtk_combo_box_set_active(combo_box, 0);
}
GtkTreeModel *gtk_combo_box_get_model(GtkComboBox *combo_box) {
    GtkWidget *w = (GtkWidget *)combo_box;
    return w ? w->combo_model : NULL;
}
void gtk_combo_box_set_model(GtkComboBox *combo_box, GtkTreeModel *model) {
    GtkWidget *w = (GtkWidget *)combo_box;
    if (w) w->combo_model = model;
}
gint gtk_combo_box_get_wrap_width(GtkComboBox *combo_box) {
    GtkWidget *w = (GtkWidget *)combo_box;
    return w ? w->combo_wrap_width : 0;
}
void gtk_combo_box_set_wrap_width(GtkComboBox *combo_box, gint width) {
    GtkWidget *w = (GtkWidget *)combo_box;
    if (w) w->combo_wrap_width = width;
}
gint gtk_combo_box_get_row_span_column(GtkComboBox *combo_box) {
    GtkWidget *w = (GtkWidget *)combo_box;
    return w ? w->combo_row_span : 0;
}
void gtk_combo_box_set_row_span_column(GtkComboBox *combo_box, gint row_span) {
    GtkWidget *w = (GtkWidget *)combo_box;
    if (w) w->combo_row_span = row_span;
}
gint gtk_combo_box_get_column_span_column(GtkComboBox *combo_box) {
    GtkWidget *w = (GtkWidget *)combo_box;
    return w ? w->combo_col_span : 0;
}
void gtk_combo_box_set_column_span_column(GtkComboBox *combo_box, gint column_span) {
    GtkWidget *w = (GtkWidget *)combo_box;
    if (w) w->combo_col_span = column_span;
}
gboolean gtk_combo_box_get_add_tearoffs(GtkComboBox *combo_box) {
    GtkWidget *w = (GtkWidget *)combo_box;
    return w && w->combo_add_tearoffs ? TRUE : FALSE;
}
void gtk_combo_box_set_add_tearoffs(GtkComboBox *combo_box, gboolean add_tearoffs) {
    GtkWidget *w = (GtkWidget *)combo_box;
    if (w) w->combo_add_tearoffs = add_tearoffs ? 1 : 0;
}
gboolean gtk_combo_box_get_focus_on_click(GtkComboBox *combo_box) {
    GtkWidget *w = (GtkWidget *)combo_box;
    return w && w->combo_focus_on_click ? TRUE : FALSE;
}
void gtk_combo_box_set_focus_on_click(GtkComboBox *combo_box, gboolean focus_on_click) {
    GtkWidget *w = (GtkWidget *)combo_box;
    if (w) w->combo_focus_on_click = focus_on_click ? 1 : 0;
}
gint gtk_combo_box_get_button_sensitivity(GtkComboBox *combo_box) {
    GtkWidget *w = (GtkWidget *)combo_box;
    return w ? w->combo_button_sensitivity : 1;
}
void gtk_combo_box_set_button_sensitivity(GtkComboBox *combo_box, gint sensitivity) {
    GtkWidget *w = (GtkWidget *)combo_box;
    if (w) w->combo_button_sensitivity = sensitivity;
}
gboolean gtk_combo_box_get_popup_fixed_width(GtkComboBox *combo_box) {
    GtkWidget *w = (GtkWidget *)combo_box;
    return w && w->combo_popup_fixed_width ? TRUE : FALSE;
}
void gtk_combo_box_set_popup_fixed_width(GtkComboBox *combo_box, gboolean fixed_width) {
    GtkWidget *w = (GtkWidget *)combo_box;
    if (w) w->combo_popup_fixed_width = fixed_width ? 1 : 0;
}
gint gtk_combo_box_get_id_column(GtkComboBox *combo_box) {
    GtkWidget *w = (GtkWidget *)combo_box;
    return w ? w->combo_id_column : -1;
}
void gtk_combo_box_set_id_column(GtkComboBox *combo_box, gint id_column) {
    GtkWidget *w = (GtkWidget *)combo_box;
    if (w) w->combo_id_column = id_column;
}
gint gtk_combo_box_get_entry_text_column(GtkComboBox *combo_box) {
    GtkWidget *w = (GtkWidget *)combo_box;
    return w ? w->combo_entry_text_col : -1;
}
void gtk_combo_box_set_entry_text_column(GtkComboBox *combo_box, gint text_column) {
    GtkWidget *w = (GtkWidget *)combo_box;
    if (w) w->combo_entry_text_col = text_column;
}
const gchar *gtk_combo_box_get_title(GtkComboBox *combo_box) {
    GtkWidget *w = (GtkWidget *)combo_box;
    return w && w->combo_title ? w->combo_title : NULL;
}
void gtk_combo_box_set_title(GtkComboBox *combo_box, const gchar *title) {
    GtkWidget *w = (GtkWidget *)combo_box;
    if (w) extra_str(&w->combo_title, title);
}
gpointer gtk_combo_box_get_row_separator_func(GtkComboBox *combo_box) {
    GtkWidget *w = (GtkWidget *)combo_box;
    return w ? w->combo_row_sep_func : NULL;
}
void gtk_combo_box_set_row_separator_func(GtkComboBox *combo_box, gpointer func, gpointer data, gpointer destroy) {
    (void)destroy;
    GtkWidget *w = (GtkWidget *)combo_box;
    if (!w) return;
    w->combo_row_sep_func = func;
    w->combo_row_sep_data = data;
}
gpointer gtk_combo_box_get_popup_accessible(GtkComboBox *combo_box) { (void)combo_box; return NULL; }
void gtk_combo_box_popup(GtkComboBox *combo_box) {
    GtkWidget *w = (GtkWidget *)combo_box;
    if (w) okgtk_request_redraw(w);
}
void gtk_combo_box_popup_for_device(GtkComboBox *combo_box, gpointer device) { (void)device; gtk_combo_box_popup(combo_box); }
void gtk_combo_box_popdown(GtkComboBox *combo_box) {
    GtkWidget *w = (GtkWidget *)combo_box;
    if (w) okgtk_request_redraw(w);
}

/* ---------------- GtkWindow ---------------- */
GType gtk_window_get_type(void) { return GTK_TYPE_WINDOW; }
static GtkWidget *win_of(GtkWindow *w) { return (GtkWidget *)w; }
gboolean gtk_window_activate_default(GtkWindow *window) {
    GtkWidget *w = win_of(window);
    if (!w || !w->win_default_widget) return FALSE;
    GtkWidget *d = w->win_default_widget;
    if (d->kind == OKGTK_KIND_BUTTON || d->kind == OKGTK_KIND_TOGGLE_BUTTON) {
        okgtk_emit_void((GObject *)d, "clicked");
        return TRUE;
    }
    return FALSE;
}
gboolean gtk_window_activate_focus(GtkWindow *window) {
    GtkWidget *w = win_of(window);
    if (!w || !w->win_focus_widget) return FALSE;
    GtkWidget *f = w->win_focus_widget;
    if (f->kind == OKGTK_KIND_ENTRY) {
        if (f->entry_activates_default) return gtk_window_activate_default(window);
        okgtk_emit_void((GObject *)f, "activate");
        return TRUE;
    }
    if (f->kind == OKGTK_KIND_BUTTON || f->kind == OKGTK_KIND_TOGGLE_BUTTON) {
        okgtk_emit_void((GObject *)f, "clicked");
        return TRUE;
    }
    return FALSE;
}
gboolean gtk_window_activate_key(GtkWindow *window, gpointer event) {
    (void)window; (void)event; return FALSE;
}
void gtk_window_add_mnemonic(GtkWindow *window, guint keyval, GtkWidget *target) { (void)window; (void)keyval; (void)target; }
void gtk_window_remove_mnemonic(GtkWindow *window, guint keyval, GtkWidget *target) { (void)window; (void)keyval; (void)target; }
gboolean gtk_window_mnemonic_activate(GtkWindow *window, guint keyval, gpointer modifier) {
    (void)window; (void)keyval; (void)modifier; return FALSE;
}
void gtk_window_begin_move_drag(GtkWindow *window, gint button, gint root_x, gint root_y, guint32 timestamp) {
    (void)button; (void)timestamp;
    GtkWidget *w = win_of(window);
    if (w) { w->win_pos_x = root_x; w->win_pos_y = root_y; }
}
void gtk_window_begin_resize_drag(GtkWindow *window, gint edge, gint button, gint root_x, gint root_y, guint32 timestamp) {
    (void)window; (void)edge; (void)button; (void)root_x; (void)root_y; (void)timestamp;
}
void gtk_window_deiconify(GtkWindow *window) { GtkWidget *w = win_of(window); if (w) { w->win_iconify = 0; gtk_widget_show(w); } }
void gtk_window_iconify(GtkWindow *window) { GtkWidget *w = win_of(window); if (w) w->win_iconify = 1; }
void gtk_window_fullscreen(GtkWindow *window) { GtkWidget *w = win_of(window); if (w) w->win_fullscreen = 1; }
void gtk_window_fullscreen_on_monitor(GtkWindow *window, gpointer screen, gint monitor) {
    (void)screen;
    GtkWidget *w = win_of(window);
    if (w) { w->win_fullscreen = 1; w->win_fullscreen_monitor = monitor; }
}
void gtk_window_unfullscreen(GtkWindow *window) { GtkWidget *w = win_of(window); if (w) w->win_fullscreen = 0; }
void gtk_window_maximize(GtkWindow *window) { GtkWidget *w = win_of(window); if (w) w->win_maximized = 1; }
void gtk_window_unmaximize(GtkWindow *window) { GtkWidget *w = win_of(window); if (w) w->win_maximized = 0; }
void gtk_window_stick(GtkWindow *window) { GtkWidget *w = win_of(window); if (w) w->win_stick = 1; }
void gtk_window_unstick(GtkWindow *window) { GtkWidget *w = win_of(window); if (w) w->win_stick = 0; }
gboolean gtk_window_is_active(GtkWindow *window) {
    GtkWidget *w = win_of(window);
    return w && w->shown && !w->win_iconify ? TRUE : FALSE;
}
gboolean gtk_window_is_maximized(GtkWindow *window) {
    GtkWidget *w = win_of(window);
    return w && w->win_maximized ? TRUE : FALSE;
}
gboolean gtk_window_has_toplevel_focus(GtkWindow *window) {
    GtkWidget *w = win_of(window);
    return w && w->shown && w->win_focus_widget ? TRUE : FALSE;
}
gboolean gtk_window_get_accept_focus(GtkWindow *window) { GtkWidget *w = win_of(window); return w && w->win_accept_focus ? TRUE : FALSE; }
void gtk_window_set_accept_focus(GtkWindow *window, gboolean setting) { GtkWidget *w = win_of(window); if (w) w->win_accept_focus = setting ? 1 : 0; }
gboolean gtk_window_get_deletable(GtkWindow *window) { GtkWidget *w = win_of(window); return w && w->win_deletable ? TRUE : FALSE; }
void gtk_window_set_deletable(GtkWindow *window, gboolean setting) { GtkWidget *w = win_of(window); if (w) w->win_deletable = setting ? 1 : 0; }
gboolean gtk_window_get_destroy_with_parent(GtkWindow *window) { GtkWidget *w = win_of(window); return w && w->win_destroy_with_parent ? TRUE : FALSE; }
void gtk_window_set_destroy_with_parent(GtkWindow *window, gboolean setting) { GtkWidget *w = win_of(window); if (w) w->win_destroy_with_parent = setting ? 1 : 0; }
gboolean gtk_window_get_focus_on_map(GtkWindow *window) { GtkWidget *w = win_of(window); return w && w->win_focus_on_map ? TRUE : FALSE; }
void gtk_window_set_focus_on_map(GtkWindow *window, gboolean setting) { GtkWidget *w = win_of(window); if (w) w->win_focus_on_map = setting ? 1 : 0; }
gboolean gtk_window_get_focus_visible(GtkWindow *window) { GtkWidget *w = win_of(window); return w && w->win_focus_visible ? TRUE : FALSE; }
void gtk_window_set_focus_visible(GtkWindow *window, gboolean setting) { GtkWidget *w = win_of(window); if (w) w->win_focus_visible = setting ? 1 : 0; }
GtkWidget *gtk_window_get_default_widget(GtkWindow *window) {
    GtkWidget *w = win_of(window);
    return w ? w->win_default_widget : NULL;
}
void gtk_window_set_default(GtkWindow *window, GtkWidget *default_widget) {
    GtkWidget *w = win_of(window);
    if (w) w->win_default_widget = default_widget;
}
gboolean gtk_window_set_focus(GtkWindow *window, GtkWidget *focus) {
    GtkWidget *w = win_of(window);
    if (!w) return FALSE;
    w->win_focus_widget = focus;
    if (focus) gtk_widget_grab_focus(focus);
    return TRUE;
}
GtkWidget *gtk_window_get_focus(GtkWindow *window) {
    GtkWidget *w = win_of(window);
    return w ? w->win_focus_widget : NULL;
}
gint gtk_window_get_gravity(GtkWindow *window) { GtkWidget *w = win_of(window); return w ? w->win_gravity : 0; }
void gtk_window_set_gravity(GtkWindow *window, gint gravity) { GtkWidget *w = win_of(window); if (w) w->win_gravity = gravity; }
gint gtk_window_get_type_hint(GtkWindow *window) { GtkWidget *w = win_of(window); return w ? w->win_type_hint : 0; }
void gtk_window_set_type_hint(GtkWindow *window, gint hint) { GtkWidget *w = win_of(window); if (w) w->win_type_hint = hint; }
gboolean gtk_window_get_skip_pager_hint(GtkWindow *window) { GtkWidget *w = win_of(window); return w && w->win_skip_pager ? TRUE : FALSE; }
void gtk_window_set_skip_pager_hint(GtkWindow *window, gboolean setting) { GtkWidget *w = win_of(window); if (w) w->win_skip_pager = setting ? 1 : 0; }
gboolean gtk_window_get_skip_taskbar_hint(GtkWindow *window) { GtkWidget *w = win_of(window); return w && w->win_skip_taskbar ? TRUE : FALSE; }
void gtk_window_set_skip_taskbar_hint(GtkWindow *window, gboolean setting) { GtkWidget *w = win_of(window); if (w) w->win_skip_taskbar = setting ? 1 : 0; }
gboolean gtk_window_get_urgency_hint(GtkWindow *window) { GtkWidget *w = win_of(window); return w && w->win_urgency ? TRUE : FALSE; }
void gtk_window_set_urgency_hint(GtkWindow *window, gboolean setting) { GtkWidget *w = win_of(window); if (w) w->win_urgency = setting ? 1 : 0; }
gboolean gtk_window_get_mnemonics_visible(GtkWindow *window) { GtkWidget *w = win_of(window); return w && w->win_mnemonics_visible ? TRUE : FALSE; }
void gtk_window_set_mnemonics_visible(GtkWindow *window, gboolean setting) { GtkWidget *w = win_of(window); if (w) w->win_mnemonics_visible = setting ? 1 : 0; }
gint gtk_window_get_mnemonic_modifier(GtkWindow *window) { GtkWidget *w = win_of(window); return w ? w->win_mnemonic_modifier : 0; }
void gtk_window_set_mnemonic_modifier(GtkWindow *window, gint modifier) { GtkWidget *w = win_of(window); if (w) w->win_mnemonic_modifier = modifier; }
gboolean gtk_window_get_has_resize_grip(GtkWindow *window) { GtkWidget *w = win_of(window); return w && w->win_resize_grip ? TRUE : FALSE; }
void gtk_window_set_has_resize_grip(GtkWindow *window, gboolean setting) { GtkWidget *w = win_of(window); if (w) w->win_resize_grip = setting ? 1 : 0; }
gboolean gtk_window_get_hide_titlebar_when_maximized(GtkWindow *window) {
    GtkWidget *w = win_of(window);
    return w && w->win_hide_titlebar_when_max ? TRUE : FALSE;
}
void gtk_window_set_hide_titlebar_when_maximized(GtkWindow *window, gboolean setting) {
    GtkWidget *w = win_of(window);
    if (w) w->win_hide_titlebar_when_max = setting ? 1 : 0;
}
gboolean gtk_window_resize_grip_is_visible(GtkWindow *window) {
    GtkWidget *w = win_of(window);
    return w && w->resizable && w->win_resize_grip ? TRUE : FALSE;
}
void gtk_window_get_resize_grip_area(GtkWindow *window, GdkRectangle *rect) {
    GtkWidget *w = win_of(window);
    if (!rect) return;
    if (w && w->resizable && w->win_resize_grip) {
        rect->x = w->alloc_x + w->alloc_w - 16;
        rect->y = w->alloc_y + w->alloc_h - 16;
        rect->width = 16; rect->height = 16;
    } else memset(rect, 0, sizeof(*rect));
}
void gtk_window_set_keep_below(GtkWindow *window, gboolean setting) { GtkWidget *w = win_of(window); if (w) w->win_keep_below = setting ? 1 : 0; }
void gtk_window_set_keep_above(GtkWindow *window, gboolean setting) { GtkWidget *w = win_of(window); if (w) w->win_keep_above = setting ? 1 : 0; }
void gtk_window_set_opacity(GtkWindow *window, gdouble opacity) {
    GtkWidget *w = win_of(window);
    if (!w) return;
    if (opacity < 0.0) opacity = 0.0;
    if (opacity > 1.0) opacity = 1.0;
    w->win_opacity = opacity;
    w->opacity = opacity;
}
gdouble gtk_window_get_opacity(GtkWindow *window) { GtkWidget *w = win_of(window); return w ? w->win_opacity : 1.0; }
void gtk_window_get_position(GtkWindow *window, gint *root_x, gint *root_y) {
    GtkWidget *w = win_of(window);
    int x = 0, y = 0;
    if (w) {
        if (w->okwin) ok_window_get_root_xy(w->okwin, &x, &y);
        else { x = w->win_pos_x; y = w->win_pos_y; }
    }
    if (root_x) *root_x = x;
    if (root_y) *root_y = y;
}
void gtk_window_get_size(GtkWindow *window, gint *width, gint *height) {
    GtkWidget *w = win_of(window);
    if (width) *width = w ? w->default_w : 0;
    if (height) *height = w ? w->default_h : 0;
}
void gtk_window_set_default_geometry(GtkWindow *window, gint width, gint height) { gtk_window_set_default_size(window, width, height); }
void gtk_window_resize_to_geometry(GtkWindow *window, gint width, gint height) { gtk_window_resize(window, width, height); }
gboolean gtk_window_parse_geometry(GtkWindow *window, const gchar *geometry) {
    GtkWidget *w = win_of(window);
    if (!w || !geometry) return FALSE;
    int width = 0, height = 0, x = 0, y = 0;
    if (sscanf(geometry, "%dx%d+%d+%d", &width, &height, &x, &y) >= 2) {
        if (width > 0) w->default_w = width;
        if (height > 0) w->default_h = height;
        if (strchr(geometry, '+') || strchr(geometry, '-')) { w->win_pos_x = x; w->win_pos_y = y; }
        return TRUE;
    }
    return FALSE;
}
void gtk_window_set_geometry_hints(GtkWindow *window, GtkWidget *geometry_widget, gpointer geometry, gint geom_mask) {
    (void)window; (void)geometry_widget; (void)geometry; (void)geom_mask;
}
void gtk_window_set_wmclass(GtkWindow *window, const gchar *wmclass_name, const gchar *wmclass_class) {
    (void)window; (void)wmclass_name; (void)wmclass_class;
}
void gtk_window_set_startup_id(GtkWindow *window, const gchar *startup_id) { (void)window; (void)startup_id; }
void gtk_window_present_with_time(GtkWindow *window, guint32 timestamp) { (void)timestamp; gtk_window_present(window); }
void gtk_window_set_attached_to(GtkWindow *window, GtkWidget *attach_widget) {
    GtkWidget *w = win_of(window);
    if (w) w->win_attached_to = attach_widget;
}
GtkWidget *gtk_window_get_attached_to(GtkWindow *window) {
    GtkWidget *w = win_of(window);
    return w ? w->win_attached_to : NULL;
}
GtkApplication *gtk_window_get_application(GtkWindow *window) {
    GtkWidget *w = win_of(window);
    return w ? w->app : NULL;
}
static GtkWidget *g_default_icon_list_placeholder = NULL;
GtkWidget *gtk_window_get_default_icon_list(void) { return g_default_icon_list_placeholder; }
void gtk_window_set_default_icon_list(GList *list) { (void)list; }
void gtk_window_set_default_icon(gpointer icon) { (void)icon; }
gboolean gtk_window_set_default_icon_from_file(const gchar *filename, GError **err) {
    (void)filename; if (err) *err = NULL; return FALSE;
}
static char *g_default_icon_name = NULL;
void gtk_window_set_default_icon_name(const gchar *name) {
    extra_str(&g_default_icon_name, name);
}
const gchar *gtk_window_get_default_icon_name(void) { return g_default_icon_name; }
gpointer gtk_window_get_icon(GtkWindow *window) { (void)window; return NULL; }
void gtk_window_set_icon(GtkWindow *window, gpointer icon) { (void)window; (void)icon; }
GList *gtk_window_get_icon_list(GtkWindow *window) { (void)window; return NULL; }
void gtk_window_set_icon_list(GtkWindow *window, GList *list) { (void)window; (void)list; }
const gchar *gtk_window_get_icon_name(GtkWindow *window) {
    GtkWidget *w = win_of(window);
    return w && w->icon_name ? w->icon_name : NULL;
}
void gtk_window_set_has_user_ref_count(GtkWindow *window, gboolean setting) { (void)window; (void)setting; }
void gtk_window_reshow_with_initial_size(GtkWindow *window) {
    GtkWidget *w = win_of(window);
    if (w) { gtk_widget_show(w); gtk_window_resize(window, w->default_w, w->default_h); }
}
void gtk_window_remove_accel_group(GtkWindow *window, GtkAccelGroup *accel_group) { (void)window; (void)accel_group; }
gboolean gtk_window_propagate_key_event(GtkWindow *window, gpointer event) { (void)window; (void)event; return FALSE; }
GtkWidget *gtk_window_get_group(GtkWindow *window) {
    GtkWidget *w = win_of(window);
    return w && w->win_group ? (GtkWidget *)w->win_group : NULL;
}
gboolean gtk_window_has_group(GtkWindow *window) {
    GtkWidget *w = win_of(window);
    return w && w->win_group ? TRUE : FALSE;
}
GList *gtk_window_list_toplevels(void) { return NULL; }
void gtk_window_set_interactive_debugging(gboolean enable) { (void)enable; }
