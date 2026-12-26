/* gtk_textview_extra.c — Round 13: remaining GtkTextView property/geometry helpers. */
#include "gtk_internal.h"
#include <string.h>

static GtkTextBuffer *tv_buf(GtkWidget *tv) {
    if (!tv) return NULL;
    if (tv->text_buffer) return tv->text_buffer;
    GtkWidget *ch = tv->child;
    if (ch && ch->text_buffer) return ch->text_buffer;
    return NULL;
}
static void tv_line_info(GtkWidget *tv, GtkTextBuffer *b, int *lh, int *cw) {
    (void)b;
    int h = 13 + 4 + (tv ? tv->pixels_above_lines + tv->pixels_below_lines : 0);
    if (h < 8) h = 8;
    if (lh) *lh = h;
    if (cw) *cw = 8;
}
GType gtk_text_view_get_type(void) { return GTK_TYPE_TEXT_VIEW; }
void gtk_text_view_set_border_window_size(GtkTextView *tv, GtkTextWindowType type, gint size) {
    GtkWidget *w = (GtkWidget *)tv;
    if (!w) return;
    switch (type) {
        case GTK_TEXT_WINDOW_LEFT: w->tv_border_left = size; break;
        case GTK_TEXT_WINDOW_RIGHT: w->tv_border_right = size; break;
        case GTK_TEXT_WINDOW_TOP: w->tv_border_top = size; break;
        case GTK_TEXT_WINDOW_BOTTOM: w->tv_border_bottom = size; break;
        default: break;
    }
    okgtk_request_redraw(w);
}
gint gtk_text_view_get_border_window_size(GtkTextView *tv, GtkTextWindowType type) {
    GtkWidget *w = (GtkWidget *)tv;
    if (!w) return 0;
    switch (type) {
        case GTK_TEXT_WINDOW_LEFT: return w->tv_border_left;
        case GTK_TEXT_WINDOW_RIGHT: return w->tv_border_right;
        case GTK_TEXT_WINDOW_TOP: return w->tv_border_top;
        case GTK_TEXT_WINDOW_BOTTOM: return w->tv_border_bottom;
        default: return 0;
    }
}
void gtk_text_view_set_justification(GtkTextView *tv, GtkJustification j) {
    GtkWidget *w = (GtkWidget *)tv;
    if (w) { w->tv_justification = (int)j; okgtk_request_redraw(w); }
}
GtkJustification gtk_text_view_get_justification(GtkTextView *tv) {
    GtkWidget *w = (GtkWidget *)tv;
    return w ? (GtkJustification)w->tv_justification : GTK_JUSTIFY_LEFT;
}
void gtk_text_view_set_overwrite(GtkTextView *tv, gboolean overwrite) {
    GtkWidget *w = (GtkWidget *)tv;
    if (w) w->tv_overwrite = overwrite ? 1 : 0;
}
gboolean gtk_text_view_get_overwrite(GtkTextView *tv) {
    GtkWidget *w = (GtkWidget *)tv;
    return w && w->tv_overwrite ? TRUE : FALSE;
}
gint gtk_text_view_get_pixels_above_lines(GtkTextView *tv) { GtkWidget *w = (GtkWidget *)tv; return w ? w->pixels_above_lines : 0; }
gint gtk_text_view_get_pixels_below_lines(GtkTextView *tv) { GtkWidget *w = (GtkWidget *)tv; return w ? w->pixels_below_lines : 0; }
gint gtk_text_view_get_pixels_inside_wrap(GtkTextView *tv) { GtkWidget *w = (GtkWidget *)tv; return w ? w->tv_pixels_inside_wrap : 0; }
void gtk_text_view_set_pixels_inside_wrap(GtkTextView *tv, gint n) {
    GtkWidget *w = (GtkWidget *)tv;
    if (w) { w->tv_pixels_inside_wrap = n; okgtk_request_redraw(w); }
}
gpointer gtk_text_view_get_tabs(GtkTextView *tv) { GtkWidget *w = (GtkWidget *)tv; return w ? w->tv_tabs : NULL; }
void gtk_text_view_set_tabs(GtkTextView *tv, gpointer tabs) {
    GtkWidget *w = (GtkWidget *)tv;
    if (w) w->tv_tabs = tabs;
}
void gtk_text_view_set_input_hints(GtkTextView *tv, gint hints) { GtkWidget *w = (GtkWidget *)tv; if (w) w->tv_input_hints = hints; }
gint gtk_text_view_get_input_hints(GtkTextView *tv) { GtkWidget *w = (GtkWidget *)tv; return w ? w->tv_input_hints : 0; }
void gtk_text_view_set_input_purpose(GtkTextView *tv, gint purpose) { GtkWidget *w = (GtkWidget *)tv; if (w) w->tv_input_purpose = purpose; }
gint gtk_text_view_get_input_purpose(GtkTextView *tv) { GtkWidget *w = (GtkWidget *)tv; return w ? w->tv_input_purpose : 0; }
static void tv_iter_origin(GtkWidget *tv, GtkTextBuffer *b, const GtkTextIter *iter, int *ox, int *oy) {
    int cw = 8, lh = 8;
    tv_line_info(tv, b, &lh, &cw);
    /* use existing get_line_yrange for vertical position */
    int y = 0, h = lh;
    if (tv && iter) gtk_text_view_get_line_yrange(GTK_TEXT_VIEW(tv), iter, &y, &h);
    int off = iter ? iter->offset : 0;
    int line = 0;
    int len = b ? (int)b->len : 0;
    for (int i = 0; i < off && i < len; i++) if (b->text[i] == '\n') line++;
    (void)line;
    int col = gtk_text_iter_get_line_offset(iter);
    if (ox) *ox = (tv ? tv->alloc_x : 0) + 6 + col * cw;
    if (oy) *oy = (tv ? tv->alloc_y : 0) + 6 + y;
}
void gtk_text_view_get_cursor_locations(GtkTextView *tv, const GtkTextIter *iter, GdkRectangle *strong, GdkRectangle *weak) {
    GtkWidget *w = (GtkWidget *)tv;
    GtkTextBuffer *b = tv_buf(w);
    if (!iter || !iter->buffer) {
        GtkTextIter cur;
        if (b) { gtk_text_buffer_get_iter_at_mark(b, &cur, gtk_text_buffer_get_insert(b)); iter = &cur; }
    }
    int ox = 0, oy = 0, cw = 8, lh = 8;
    if (iter && iter->buffer) { tv_line_info(w, iter->buffer, &lh, &cw); tv_iter_origin(w, iter->buffer, iter, &ox, &oy); }
    if (strong) { strong->x = ox; strong->y = oy; strong->width = 1; strong->height = lh; }
    if (weak) { weak->x = ox; weak->y = oy; weak->width = 1; weak->height = lh; }
}
void gtk_text_view_get_visible_rect(GtkTextView *tv, GdkRectangle *rect) {
    GtkWidget *w = (GtkWidget *)tv;
    if (!rect) return;
    if (!w) { memset(rect, 0, sizeof(*rect)); return; }
    rect->x = w->alloc_x + 6;
    rect->y = w->alloc_y + 6;
    rect->width = w->alloc_w > 12 ? w->alloc_w - 12 : 0;
    rect->height = w->alloc_h > 12 ? w->alloc_h - 12 : 0;
}
void gtk_text_view_get_iter_at_location(GtkTextView *tv, GtkTextIter *iter, gint x, gint y) {
    GtkWidget *w = (GtkWidget *)tv;
    GtkTextBuffer *b = tv_buf(w);
    if (!b) { if (iter) { iter->buffer = NULL; iter->offset = 0; } return; }
    int lh = 8, cw = 8;
    tv_line_info(w, b, &lh, &cw);
    GtkTextIter tmp;
    gtk_text_buffer_get_start_iter(b, &tmp);
    /* convert y to a line using existing get_line_at_y */
    int local_y = y - (w ? w->alloc_y : 0) - 6;
    gtk_text_view_get_line_at_y(GTK_TEXT_VIEW(w), &tmp, local_y, NULL);
    int local_x = x - (w ? w->alloc_x : 0) - 6;
    int col = local_x / cw;
    if (col < 0) col = 0;
    gtk_text_iter_set_line_offset(&tmp, col);
    if (iter) *iter = tmp;
}
void gtk_text_view_get_iter_at_position(GtkTextView *tv, GtkTextIter *iter, gint *trailing, gint x, gint y) {
    gtk_text_view_get_iter_at_location(tv, iter, x, y);
    if (trailing) *trailing = 0;
}
void gtk_text_view_buffer_to_window_coords(GtkTextView *tv, GtkTextWindowType win, gint bx, gint by, gint *wx, gint *wy) {
    (void)win;
    GtkWidget *w = (GtkWidget *)tv;
    if (wx) *wx = bx - (w ? w->alloc_x : 0) + w->text_scroll_line * 0;
    if (wy) *wy = by - (w ? w->alloc_y : 0);
}
void gtk_text_view_window_to_buffer_coords(GtkTextView *tv, GtkTextWindowType win, gint wx, gint wy, gint *bx, gint *by) {
    (void)win;
    GtkWidget *w = (GtkWidget *)tv;
    if (bx) *bx = wx + (w ? w->alloc_x : 0);
    if (by) *by = wy + (w ? w->alloc_y : 0);
}
gpointer gtk_text_view_get_window(GtkTextView *tv, GtkTextWindowType win) { (void)tv; (void)win; return NULL; }
GtkTextWindowType gtk_text_view_get_window_type(GtkTextView *tv, gpointer window) {
    (void)tv;
    if (!window) return GTK_TEXT_WINDOW_TEXT;
    return (GtkTextWindowType)(intptr_t)window;
}
void gtk_text_view_add_child_at_anchor(GtkTextView *tv, GtkWidget *child, GtkTextChildAnchor *anchor) {
    (void)anchor;
    if (tv && child) { child->parent = (GtkWidget *)tv; }
}
void gtk_text_view_add_child_in_window(GtkTextView *tv, GtkWidget *child, GtkTextWindowType which, gint xpos, gint ypos) {
    (void)which; (void)xpos; (void)ypos;
    if (tv && child) { child->parent = (GtkWidget *)tv; }
}
void gtk_text_view_move_child(GtkTextView *tv, GtkWidget *child, gint xpos, gint ypos) {
    (void)tv; (void)child; (void)xpos; (void)ypos;
}
gboolean gtk_text_view_forward_display_line(GtkTextView *tv, GtkTextIter *iter) {
    (void)tv;
    return gtk_text_iter_forward_line(iter);
}
gboolean gtk_text_view_backward_display_line(GtkTextView *tv, GtkTextIter *iter) {
    (void)tv;
    return gtk_text_iter_backward_line(iter);
}
gboolean gtk_text_view_forward_display_line_end(GtkTextView *tv, GtkTextIter *iter) {
    (void)tv;
    if (!iter || !iter->buffer) return FALSE;
    int off = iter->offset;
    while (off < (int)iter->buffer->len && iter->buffer->text[off] != '\n') off++;
    if (off == iter->offset) return FALSE;
    iter->offset = off;
    return TRUE;
}
gboolean gtk_text_view_backward_display_line_start(GtkTextView *tv, GtkTextIter *iter) {
    (void)tv;
    if (!iter || !iter->buffer) return FALSE;
    int off = iter->offset;
    while (off > 0 && iter->buffer->text[off - 1] != '\n') off--;
    if (off == iter->offset) return FALSE;
    iter->offset = off;
    return TRUE;
}
gboolean gtk_text_view_starts_display_line(GtkTextView *tv, const GtkTextIter *iter) {
    (void)tv;
    return gtk_text_iter_starts_line(iter);
}
gboolean gtk_text_view_move_visually(GtkTextView *tv, GtkTextIter *iter, gint count) {
    (void)tv;
    if (!iter) return FALSE;
    if (count >= 0) return gtk_text_iter_forward_chars(iter, count);
    return gtk_text_iter_backward_chars(iter, -count);
}
gboolean gtk_text_view_move_mark_onscreen(GtkTextView *tv, GtkTextMark *mark) {
    GtkWidget *w = (GtkWidget *)tv;
    GtkTextBuffer *b = tv_buf(w);
    if (!w || !b || !mark) return FALSE;
    if (mark->offset == (b->insert_mark ? b->insert_mark->offset : 0)) {
        okgtk_request_redraw(w);
        return TRUE;
    }
    gtk_text_buffer_place_cursor(b, &(GtkTextIter){b, mark->offset});
    w->text_scroll_line = 0;
    okgtk_request_redraw(w);
    return TRUE;
}
gboolean gtk_text_view_place_cursor_onscreen(GtkTextView *tv) { GtkWidget *w = (GtkWidget *)tv; if (w) w->text_scroll_line = 0; return TRUE; }
void gtk_text_view_reset_cursor_blink(GtkTextView *tv) { (void)tv; }
gboolean gtk_text_view_im_context_filter_keypress(GtkTextView *tv, gpointer event) { (void)tv; (void)event; return FALSE; }
void gtk_text_view_reset_im_context(GtkTextView *tv) { (void)tv; }
gpointer gtk_text_view_get_default_attributes(GtkTextView *tv) { (void)tv; return NULL; }
gpointer gtk_text_view_get_hadjustment(GtkTextView *tv) { (void)tv; return NULL; }
gpointer gtk_text_view_get_vadjustment(GtkTextView *tv) { (void)tv; return NULL; }
