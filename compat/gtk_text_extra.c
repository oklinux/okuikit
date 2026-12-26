/* gtk_text_extra.c — Round 12: GtkTextIter movement/query/search helpers and
 * GtkTextBuffer marks/tags/clipboard/range extension APIs. */
#include "gtk_internal.h"
#include <string.h>
#include <ctype.h>

static int te_blen(GtkTextBuffer *b) { return b ? (int)b->len : 0; }
static void te_set(GtkTextIter *it, GtkTextBuffer *b, int off) {
    if (!it) return;
    if (!b) { it->buffer = NULL; it->offset = 0; return; }
    if (off < 0) off = 0;
    if (off > te_blen(b)) off = te_blen(b);
    it->buffer = b;
    it->offset = off;
}
static int te_next(const char *s, int len, int off) {
    if (!s || off < 0 || off >= len) return len;
    unsigned char c = (unsigned char)s[off];
    int n = 1;
    if ((c & 0x80) == 0) n = 1;
    else if ((c & 0xE0) == 0xC0) n = 2;
    else if ((c & 0xF0) == 0xE0) n = 3;
    else if ((c & 0xF8) == 0xF0) n = 4;
    if (off + n > len) n = 1;
    return off + n;
}
static int te_prev(const char *s, int off) {
    if (!s || off <= 0) return 0;
    int p = off - 1;
    while (p > 0 && ((unsigned char)s[p] & 0xC0) == 0x80) p--;
    return p;
}
static int te_line_start(GtkTextBuffer *b, int off) {
    if (!b || !b->text) return 0;
    if (off > (int)b->len) off = (int)b->len;
    while (off > 0 && b->text[off - 1] != '\n') off--;
    return off;
}
static int te_line_end(GtkTextBuffer *b, int off) {
    if (!b || !b->text) return 0;
    int len = (int)b->len;
    if (off < 0) off = 0;
    if (off > len) off = len;
    while (off < len && b->text[off] != '\n') off++;
    return off;
}
static int te_char_at(GtkTextBuffer *b, int off) {
    if (!b || !b->text || off < 0 || off >= (int)b->len) return 0;
    const unsigned char *p = (const unsigned char *)b->text + off;
    int n = p[0] < 0x80 ? 1 : (p[0] & 0xE0) == 0xC0 ? 2 : (p[0] & 0xF0) == 0xE0 ? 3 : 4;
    if (off + n > (int)b->len) return p[0];
    if (n == 1) return p[0];
    if (n == 2) return ((p[0] & 0x1F) << 6) | (p[1] & 0x3F);
    if (n == 3) return ((p[0] & 0x0F) << 12) | ((p[1] & 0x3F) << 6) | (p[2] & 0x3F);
    return ((p[0] & 0x07) << 18) | ((p[1] & 0x3F) << 12) | ((p[2] & 0x3F) << 6) | (p[3] & 0x3F);
}
static int te_is_word_char(int ch) { return ch == '_' || (ch >= '0' && ch <= '9') || (ch >= 'A' && ch <= 'Z') || (ch >= 'a' && ch <= 'z') || ch >= 0x80; }
static int te_is_space(int ch) { return ch == ' ' || ch == '\t' || ch == '\n' || ch == '\r' || ch == '\f'; }
static int te_is_sentence_end(int ch) { return ch == '.' || ch == '!' || ch == '?'; }

GType gtk_text_iter_get_type(void) { return 2501; }
GtkTextIter *gtk_text_iter_copy(const GtkTextIter *iter) {
    GtkTextIter *cp = g_malloc0(sizeof(GtkTextIter));
    if (iter) *cp = *iter;
    return cp;
}
void gtk_text_iter_free(GtkTextIter *iter) { g_free(iter); }
void gtk_text_iter_assign(GtkTextIter *iter, const GtkTextIter *other) { if (iter) { if (other) *iter = *other; else { iter->buffer = NULL; iter->offset = 0; } } }
GtkTextBuffer *gtk_text_iter_get_buffer(const GtkTextIter *iter) { return iter ? iter->buffer : NULL; }
gboolean gtk_text_iter_is_start(const GtkTextIter *iter) { return iter && iter->offset == 0; }
gboolean gtk_text_iter_is_end(const GtkTextIter *iter) { return iter && iter->buffer && iter->offset >= (int)iter->buffer->len; }
gboolean gtk_text_iter_in_range(const GtkTextIter *iter, const GtkTextIter *start, const GtkTextIter *end) {
    if (!iter || !start || !end) return FALSE;
    return iter->offset > start->offset && iter->offset < end->offset;
}
void gtk_text_iter_order(GtkTextIter *first, GtkTextIter *second) {
    if (!first || !second) return;
    if (first->offset > second->offset) { GtkTextIter t = *first; *first = *second; *second = t; }
}
gboolean gtk_text_iter_forward_chars(GtkTextIter *iter, gint count) {
    if (!iter || !iter->buffer) return FALSE;
    int n = count < 0 ? -count : count; int dir = count < 0 ? -1 : 1;
    gboolean moved = FALSE;
    for (int i = 0; i < n; i++) {
        if (dir > 0) {
            int len = te_blen(iter->buffer);
            if (iter->offset >= len) break;
            iter->offset = te_next(iter->buffer->text, len, iter->offset); moved = TRUE;
        } else {
            if (iter->offset <= 0) break;
            iter->offset = te_prev(iter->buffer->text, iter->offset); moved = TRUE;
        }
    }
    return moved;
}
gboolean gtk_text_iter_backward_chars(GtkTextIter *iter, gint count) { return gtk_text_iter_forward_chars(iter, -count); }
gboolean gtk_text_iter_forward_line(GtkTextIter *iter);
gboolean gtk_text_iter_backward_line(GtkTextIter *iter);
gboolean gtk_text_iter_forward_lines(GtkTextIter *iter, gint count) {
    if (!iter || !iter->buffer) return FALSE;
    if (count < 0) return gtk_text_iter_backward_chars(iter, 0) || FALSE;
    gboolean moved = FALSE;
    for (int i = 0; i < count; i++) { if (!gtk_text_iter_forward_line(iter)) return moved; moved = TRUE; }
    return count == 0 ? TRUE : moved;
}
gboolean gtk_text_iter_backward_lines(GtkTextIter *iter, gint count) {
    if (!iter || !iter->buffer) return FALSE;
    if (count < 0) return FALSE;
    gboolean moved = FALSE;
    for (int i = 0; i < count; i++) { if (!gtk_text_iter_backward_line(iter)) return moved; moved = TRUE; }
    return count == 0 ? TRUE : moved;
}
gboolean gtk_text_iter_forward_visible_line(GtkTextIter *iter) { return gtk_text_iter_forward_line(iter); }
gboolean gtk_text_iter_backward_visible_line(GtkTextIter *iter) { return gtk_text_iter_backward_line(iter); }
gboolean gtk_text_iter_forward_visible_lines(GtkTextIter *iter, gint count) { return gtk_text_iter_forward_lines(iter, count); }
gboolean gtk_text_iter_backward_visible_lines(GtkTextIter *iter, gint count) { return gtk_text_iter_backward_lines(iter, count); }
gboolean gtk_text_iter_forward_to_line_end(GtkTextIter *iter) {
    if (!iter || !iter->buffer) return FALSE;
    int end = te_line_end(iter->buffer, iter->offset);
    if (end == iter->offset) return FALSE;
    iter->offset = end;
    return TRUE;
}
gboolean gtk_text_iter_starts_line(const GtkTextIter *iter) {
    return iter && iter->buffer && iter->offset == te_line_start(iter->buffer, iter->offset);
}
gboolean gtk_text_iter_ends_line(const GtkTextIter *iter) {
    return iter && iter->buffer && iter->offset == te_line_end(iter->buffer, iter->offset);
}
void gtk_text_iter_set_line_index(GtkTextIter *iter, gint byte_on_line) {
    if (!iter || !iter->buffer) return;
    int start = te_line_start(iter->buffer, iter->offset);
    int end = te_line_end(iter->buffer, start);
    int off = start + (byte_on_line > 0 ? byte_on_line : 0);
    if (off > end) off = end;
    te_set(iter, iter->buffer, off);
}
void gtk_text_iter_set_line_offset(GtkTextIter *iter, gint char_on_line);
gint gtk_text_iter_get_bytes_in_line(const GtkTextIter *iter) {
    if (!iter || !iter->buffer) return 0;
    int start = te_line_start(iter->buffer, iter->offset);
    int end = te_line_end(iter->buffer, start);
    return end - start + (end < (int)iter->buffer->len && iter->buffer->text[end] == '\n' ? 1 : 0);
}
gint gtk_text_iter_get_chars_in_line(const GtkTextIter *iter) {
    if (!iter || !iter->buffer) return 0;
    int start = te_line_start(iter->buffer, iter->offset);
    int p = start, n = 0, len = te_blen(iter->buffer);
    while (p < len && iter->buffer->text[p] != '\n') { p = te_next(iter->buffer->text, len, p); n++; }
    if (p < len && iter->buffer->text[p] == '\n') n++;
    return n;
}
gint gtk_text_iter_get_visible_line_index(const GtkTextIter *iter) {
    if (!iter || !iter->buffer) return 0;
    return iter->offset - te_line_start(iter->buffer, iter->offset);
}
gint gtk_text_iter_get_visible_line_offset(const GtkTextIter *iter) {
    if (!iter || !iter->buffer) return 0;
    int start = te_line_start(iter->buffer, iter->offset);
    int p = start, n = 0, len = te_blen(iter->buffer);
    while (p < iter->offset && p < len) { p = te_next(iter->buffer->text, len, p); n++; }
    return n;
}
void gtk_text_iter_set_visible_line_index(GtkTextIter *iter, gint byte_on_line) { gtk_text_iter_set_line_index(iter, byte_on_line); }
void gtk_text_iter_set_visible_line_offset(GtkTextIter *iter, gint char_on_line) { gtk_text_iter_set_line_offset(iter, char_on_line); }
gboolean gtk_text_iter_is_cursor_position(const GtkTextIter *iter) {
    if (!iter || !iter->buffer) return FALSE;
    if (iter->offset <= 0 || iter->offset >= (int)iter->buffer->len) return TRUE;
    return (((unsigned char)iter->buffer->text[iter->offset] & 0xC0) != 0x80);
}
gboolean gtk_text_iter_forward_cursor_position(GtkTextIter *iter) { return gtk_text_iter_forward_char(iter); }
gboolean gtk_text_iter_backward_cursor_position(GtkTextIter *iter) { return gtk_text_iter_backward_char(iter); }
gboolean gtk_text_iter_forward_cursor_positions(GtkTextIter *iter, gint count) { return gtk_text_iter_forward_chars(iter, count); }
gboolean gtk_text_iter_backward_cursor_positions(GtkTextIter *iter, gint count) { return gtk_text_iter_backward_chars(iter, count); }
gboolean gtk_text_iter_forward_visible_cursor_position(GtkTextIter *iter) { return gtk_text_iter_forward_cursor_position(iter); }
gboolean gtk_text_iter_backward_visible_cursor_position(GtkTextIter *iter) { return gtk_text_iter_backward_cursor_position(iter); }
gboolean gtk_text_iter_forward_visible_cursor_positions(GtkTextIter *iter, gint count) { return gtk_text_iter_forward_cursor_positions(iter, count); }
gboolean gtk_text_iter_backward_visible_cursor_positions(GtkTextIter *iter, gint count) { return gtk_text_iter_backward_cursor_positions(iter, count); }
gboolean gtk_text_iter_inside_word(const GtkTextIter *iter) {
    if (!iter || !iter->buffer) return FALSE;
    int ch = te_char_at(iter->buffer, iter->offset);
    return te_is_word_char(ch);
}
gboolean gtk_text_iter_starts_word(const GtkTextIter *iter) {
    if (!iter || !iter->buffer) return FALSE;
    if (!te_is_word_char(te_char_at(iter->buffer, iter->offset))) return FALSE;
    if (iter->offset <= 0) return TRUE;
    int p = te_prev(iter->buffer->text, iter->offset);
    return !te_is_word_char(te_char_at(iter->buffer, p));
}
gboolean gtk_text_iter_ends_word(const GtkTextIter *iter) {
    if (!iter || !iter->buffer) return FALSE;
    if (iter->offset <= 0) return FALSE;
    int p = te_prev(iter->buffer->text, iter->offset);
    if (!te_is_word_char(te_char_at(iter->buffer, p))) return FALSE;
    return !te_is_word_char(te_char_at(iter->buffer, iter->offset));
}
gboolean gtk_text_iter_forward_word_end(GtkTextIter *iter) {
    if (!iter || !iter->buffer) return FALSE;
    int len = te_blen(iter->buffer);
    int p = iter->offset;
    while (p < len && !te_is_word_char(te_char_at(iter->buffer, p))) p = te_next(iter->buffer->text, len, p);
    if (p >= len) { te_set(iter, iter->buffer, len); return FALSE; }
    while (p < len && te_is_word_char(te_char_at(iter->buffer, p))) p = te_next(iter->buffer->text, len, p);
    te_set(iter, iter->buffer, p);
    return TRUE;
}
gboolean gtk_text_iter_backward_word_start(GtkTextIter *iter) {
    if (!iter || !iter->buffer) return FALSE;
    int p = te_prev(iter->buffer->text, iter->offset);
    while (p > 0 && !te_is_word_char(te_char_at(iter->buffer, p))) p = te_prev(iter->buffer->text, p);
    if (!te_is_word_char(te_char_at(iter->buffer, p))) return FALSE;
    while (p > 0) {
        int q = te_prev(iter->buffer->text, p);
        if (!te_is_word_char(te_char_at(iter->buffer, q))) break;
        p = q;
    }
    te_set(iter, iter->buffer, p);
    return TRUE;
}
gboolean gtk_text_iter_forward_word_ends(GtkTextIter *iter, gint count) {
    gboolean ok = TRUE;
    for (int i = 0; i < count; i++) if (!gtk_text_iter_forward_word_end(iter)) { ok = FALSE; break; }
    return ok;
}
gboolean gtk_text_iter_backward_word_starts(GtkTextIter *iter, gint count) {
    gboolean ok = TRUE;
    for (int i = 0; i < count; i++) if (!gtk_text_iter_backward_word_start(iter)) { ok = FALSE; break; }
    return ok;
}
gboolean gtk_text_iter_forward_visible_word_end(GtkTextIter *iter) { return gtk_text_iter_forward_word_end(iter); }
gboolean gtk_text_iter_backward_visible_word_start(GtkTextIter *iter) { return gtk_text_iter_backward_word_start(iter); }
gboolean gtk_text_iter_forward_visible_word_ends(GtkTextIter *iter, gint count) { return gtk_text_iter_forward_word_ends(iter, count); }
gboolean gtk_text_iter_backward_visible_word_starts(GtkTextIter *iter, gint count) { return gtk_text_iter_backward_word_starts(iter, count); }
static int te_sentence_start_scan(GtkTextBuffer *b, int off) {
    if (!b) return 0;
    int p = te_prev(b->text, off);
    while (p >= 0) {
        int ch = te_char_at(b, p);
        if (te_is_sentence_end(ch)) {
            int q = te_next(b->text, te_blen(b), p);
            while (q < (int)b->len && (b->text[q] == ' ' || b->text[q] == '\t')) q++;
            if (q < off) return q;
            if (q == off) return off;
        }
        if (ch == '\n') return p + 1;
        if (p == 0) break;
        p = te_prev(b->text, p);
    }
    return 0;
}
gboolean gtk_text_iter_starts_sentence(const GtkTextIter *iter) {
    if (!iter || !iter->buffer) return FALSE;
    int s = te_sentence_start_scan(iter->buffer, iter->offset);
    return iter->offset == s;
}
gboolean gtk_text_iter_ends_sentence(const GtkTextIter *iter) {
    if (!iter || !iter->buffer) return FALSE;
    int p = te_prev(iter->buffer->text, iter->offset);
    return p >= 0 && te_is_sentence_end(te_char_at(iter->buffer, p));
}
gboolean gtk_text_iter_inside_sentence(const GtkTextIter *iter) {
    if (!iter || !iter->buffer) return FALSE;
    int s = te_sentence_start_scan(iter->buffer, iter->offset);
    return iter->offset >= s && !gtk_text_iter_starts_sentence(iter);
}
gboolean gtk_text_iter_forward_sentence_end(GtkTextIter *iter) {
    if (!iter || !iter->buffer) return FALSE;
    int len = te_blen(iter->buffer), p = iter->offset;
    while (p < len) {
        int ch = te_char_at(iter->buffer, p);
        p = te_next(iter->buffer->text, len, p);
        if (te_is_sentence_end(ch)) {
            while (p < len && te_is_space((unsigned char)iter->buffer->text[p])) p++;
            te_set(iter, iter->buffer, p);
            return TRUE;
        }
    }
    te_set(iter, iter->buffer, len);
    return FALSE;
}
gboolean gtk_text_iter_backward_sentence_start(GtkTextIter *iter) {
    if (!iter || !iter->buffer) return FALSE;
    if (iter->offset == 0) return FALSE;
    int p = iter->offset;
    int s = te_sentence_start_scan(iter->buffer, p);
    while (s == p && s > 0) { p = te_prev(iter->buffer->text, p); s = te_sentence_start_scan(iter->buffer, p); }
    te_set(iter, iter->buffer, s);
    return TRUE;
}
gboolean gtk_text_iter_forward_sentence_ends(GtkTextIter *iter, gint count) {
    gboolean ok = TRUE;
    for (int i = 0; i < count; i++) if (!gtk_text_iter_forward_sentence_end(iter)) { ok = FALSE; break; }
    return ok;
}
gboolean gtk_text_iter_backward_sentence_starts(GtkTextIter *iter, gint count) {
    gboolean ok = TRUE;
    for (int i = 0; i < count; i++) if (!gtk_text_iter_backward_sentence_start(iter)) { ok = FALSE; break; }
    return ok;
}
static char *te_substr(const GtkTextIter *start, const GtkTextIter *end) {
    if (!start || !start->buffer) return g_strdup("");
    int a = start->offset, z = end ? end->offset : a;
    if (a < 0) a = 0;
    if (z > (int)start->buffer->len) z = (int)start->buffer->len;
    if (z < a) { int t = a; a = z; z = t; }
    size_t n = (size_t)(z - a);
    char *out = g_malloc(n + 1);
    if (n && start->buffer->text) memcpy(out, start->buffer->text + a, n);
    out[n] = '\0';
    return out;
}
gchar *gtk_text_iter_get_text(const GtkTextIter *start, const GtkTextIter *end) { return te_substr(start, end); }
gchar *gtk_text_iter_get_slice(const GtkTextIter *start, const GtkTextIter *end) { return te_substr(start, end); }
gchar *gtk_text_iter_get_visible_text(const GtkTextIter *start, const GtkTextIter *end) { return te_substr(start, end); }
gchar *gtk_text_iter_get_visible_slice(const GtkTextIter *start, const GtkTextIter *end) { return te_substr(start, end); }
static int te_ci_find(const char *hay, int haylen, const char *needle, int from, int *found_end) {
    int nl = (int)strlen(needle);
    if (nl == 0) { *found_end = from; return from; }
    for (int i = from; i + nl <= haylen; i++) {
        int j = 0;
        for (; j < nl; j++) {
            unsigned char a = (unsigned char)hay[i + j], c = (unsigned char)needle[j];
            if (tolower(a) != tolower(c)) break;
        }
        if (j == nl) { *found_end = i + nl; return i; }
    }
    return -1;
}
gboolean gtk_text_iter_forward_search(const GtkTextIter *iter, const gchar *str, GtkTextSearchFlags flags, GtkTextIter *match_start, GtkTextIter *match_end, const GtkTextIter *limit) {
    if (!iter || !iter->buffer || !str) return FALSE;
    int len = te_blen(iter->buffer), from = iter->offset;
    int max = limit && limit->offset < len ? limit->offset : len;
    int nl = (int)strlen(str);
    if (!nl || from < 0) return FALSE;
    int ci = (flags & GTK_TEXT_SEARCH_CASE_INSENSITIVE) != 0;
    if (!ci) {
        for (int i = from; i + nl <= max; i++) if (memcmp(iter->buffer->text + i, str, (size_t)nl) == 0) {
            if (match_start) te_set(match_start, iter->buffer, i);
            if (match_end) te_set(match_end, iter->buffer, i + nl);
            return TRUE;
        }
    } else {
        int end = 0;
        int i = te_ci_find(iter->buffer->text, max, str, from, &end);
        if (i >= 0) {
            if (match_start) te_set(match_start, iter->buffer, i);
            if (match_end) te_set(match_end, iter->buffer, end);
            return TRUE;
        }
    }
    return FALSE;
}
gboolean gtk_text_iter_backward_search(const GtkTextIter *iter, const gchar *str, GtkTextSearchFlags flags, GtkTextIter *match_start, GtkTextIter *match_end, const GtkTextIter *limit) {
    if (!iter || !iter->buffer || !str) return FALSE;
    int len = te_blen(iter->buffer), from = iter->offset;
    int min = limit ? limit->offset : 0;
    int nl = (int)strlen(str);
    if (!nl || from > len) from = len;
    int ci = (flags & GTK_TEXT_SEARCH_CASE_INSENSITIVE) != 0;
    for (int i = from - nl; i >= min; i--) {
        int ok = 1;
        for (int j = 0; j < nl; j++) {
            unsigned char a = (unsigned char)iter->buffer->text[i + j], c = (unsigned char)str[j];
            if (ci ? (tolower(a) != tolower(c)) : (a != c)) { ok = 0; break; }
        }
        if (ok) {
            if (match_start) te_set(match_start, iter->buffer, i);
            if (match_end) te_set(match_end, iter->buffer, i + nl);
            return TRUE;
        }
    }
    return FALSE;
}
gboolean gtk_text_iter_forward_find_char(GtkTextIter *iter, GtkTextCharPredicate pred, gpointer user_data, const GtkTextIter *limit) {
    if (!iter || !iter->buffer || !pred) return FALSE;
    int len = te_blen(iter->buffer), p = iter->offset;
    int max = limit && limit->offset < len ? limit->offset : len;
    while (p < max) {
        int ch = te_char_at(iter->buffer, p);
        if (pred((gunichar)ch, user_data)) { te_set(iter, iter->buffer, p); return TRUE; }
        p = te_next(iter->buffer->text, len, p);
    }
    return FALSE;
}
gboolean gtk_text_iter_backward_find_char(GtkTextIter *iter, GtkTextCharPredicate pred, gpointer user_data, const GtkTextIter *limit) {
    if (!iter || !iter->buffer || !pred) return FALSE;
    int p = te_prev(iter->buffer->text, iter->offset);
    int min = limit ? limit->offset : 0;
    while (p >= min) {
        int ch = te_char_at(iter->buffer, p);
        if (pred((gunichar)ch, user_data)) { te_set(iter, iter->buffer, p); return TRUE; }
        if (p == 0) break;
        p = te_prev(iter->buffer->text, p);
    }
    return FALSE;
}
gboolean gtk_text_iter_editable(const GtkTextIter *iter, gboolean default_setting) { (void)iter; return default_setting; }
gboolean gtk_text_iter_can_insert(const GtkTextIter *iter, gboolean default_editability) { (void)iter; return default_editability; }
GList *gtk_text_iter_get_marks(const GtkTextIter *iter) {
    GList *out = NULL;
    if (!iter || !iter->buffer) return NULL;
    for (int i = 0; i < iter->buffer->n_marks; i++) {
        GtkTextMark *m = iter->buffer->marks[i];
        if (m && m->offset == iter->offset) out = g_list_append(out, m);
    }
    return out;
}
GList *gtk_text_iter_get_tags(const GtkTextIter *iter) { (void)iter; return NULL; }
GList *gtk_text_iter_get_toggled_tags(const GtkTextIter *iter, gboolean on) { (void)iter; (void)on; return NULL; }
gboolean gtk_text_iter_has_tag(const GtkTextIter *iter, gpointer tag) { (void)iter; (void)tag; return FALSE; }
gboolean gtk_text_iter_toggles_tag(const GtkTextIter *iter, gpointer tag) { (void)iter; (void)tag; return FALSE; }
gboolean gtk_text_iter_begins_tag(const GtkTextIter *iter, gpointer tag) { (void)iter; (void)tag; return FALSE; }
gboolean gtk_text_iter_ends_tag(const GtkTextIter *iter, gpointer tag) { (void)iter; (void)tag; return FALSE; }
gboolean gtk_text_iter_forward_to_tag_toggle(GtkTextIter *iter, gpointer tag) { (void)iter; (void)tag; return FALSE; }
gboolean gtk_text_iter_backward_to_tag_toggle(GtkTextIter *iter, gpointer tag) { (void)iter; (void)tag; return FALSE; }
GtkTextAttributes *gtk_text_iter_get_attributes(const GtkTextIter *iter) { (void)iter; return NULL; }
PangoLanguage *gtk_text_iter_get_language(const GtkTextIter *iter) { (void)iter; return NULL; }
GdkPixbuf *gtk_text_iter_get_pixbuf(const GtkTextIter *iter) { (void)iter; return NULL; }
GtkTextChildAnchor *gtk_text_iter_get_child_anchor(const GtkTextIter *iter) { (void)iter; return NULL; }

/* ---------------- GtkTextBuffer extras ---------------- */
GType gtk_text_buffer_get_type(void) { return GTK_TYPE_TEXT_BUFFER; }
gboolean gtk_text_buffer_get_modified(GtkTextBuffer *b) { return b && b->modified ? TRUE : FALSE; }
void gtk_text_buffer_set_modified(GtkTextBuffer *b, gboolean setting) {
    if (!b) return;
    b->modified = setting ? 1 : 0;
    okgtk_emit_notify((GObject *)b, "modified-changed");
}
gboolean gtk_text_buffer_get_has_selection(GtkTextBuffer *b) {
    return gtk_text_buffer_get_selection_bounds(b, NULL, NULL);
}
void gtk_text_buffer_select_range(GtkTextBuffer *b, const GtkTextIter *ins, const GtkTextIter *bound) {
    if (!b) return;
    if (b->insert_mark && ins) b->insert_mark->offset = ins->offset;
    if (b->selection_mark && bound) b->selection_mark->offset = bound->offset;
    okgtk_emit_void((GObject *)b, "mark-set");
    okgtk_request_redraw(NULL);
}
GtkTextMark *gtk_text_buffer_add_mark(GtkTextBuffer *b, const gchar *name, const GtkTextIter *where) {
    if (!b) return NULL;
    return gtk_text_buffer_create_mark(b, name, where, FALSE);
}
void gtk_text_buffer_delete_mark(GtkTextBuffer *b, GtkTextMark *mark) {
    if (!b || !mark) return;
    for (int i = 0; i < b->n_marks; i++) {
        if (b->marks[i] == mark) {
            for (int j = i + 1; j < b->n_marks; j++) b->marks[j - 1] = b->marks[j];
            b->n_marks--;
            break;
        }
    }
    mark->buffer = NULL;
}
void gtk_text_buffer_delete_mark_by_name(GtkTextBuffer *b, const gchar *name) {
    if (!b || !name) return;
    for (int i = 0; i < b->n_marks; i++) {
        GtkTextMark *m = b->marks[i];
        if (m && m->name && strcmp(m->name, name) == 0) { gtk_text_buffer_delete_mark(b, m); return; }
    }
}
void gtk_text_buffer_move_mark_by_name(GtkTextBuffer *b, const gchar *name, const GtkTextIter *where) {
    if (!b || !name || !where) return;
    GtkTextMark *m = gtk_text_buffer_get_mark(b, name);
    if (m) gtk_text_buffer_move_mark(b, m, where);
}
GtkTextTag *gtk_text_buffer_create_tag(GtkTextBuffer *b, const gchar *tag_name, const gchar *first_property_name, ...) {
    (void)b; (void)tag_name; (void)first_property_name;
    return g_malloc0(8);
}
GtkTextTagTable *gtk_text_buffer_get_tag_table(GtkTextBuffer *b) { (void)b; return NULL; }
gchar *gtk_text_buffer_get_slice(GtkTextBuffer *b, const GtkTextIter *start, const GtkTextIter *end, gboolean include_hidden_chars) {
    return gtk_text_buffer_get_text(b, start, end, include_hidden_chars);
}
void gtk_text_buffer_add_selection_clipboard(GtkTextBuffer *b, GtkClipboard *cb) { (void)b; (void)cb; }
void gtk_text_buffer_remove_selection_clipboard(GtkTextBuffer *b, GtkClipboard *cb) { (void)b; (void)cb; }
static char *te_buffer_selection_text(GtkTextBuffer *b) {
    GtkTextIter s, e;
    if (!gtk_text_buffer_get_selection_bounds(b, &s, &e)) return NULL;
    return gtk_text_buffer_get_text(b, &s, &e, TRUE);
}
void gtk_text_buffer_copy_clipboard(GtkTextBuffer *b, GtkClipboard *cb) {
    if (!b || !cb) return;
    char *t = te_buffer_selection_text(b);
    if (t) { gtk_clipboard_set_text(cb, t, -1); g_free(t); }
}
void gtk_text_buffer_cut_clipboard(GtkTextBuffer *b, GtkClipboard *cb, gboolean default_editable) {
    if (!b || !cb || !default_editable) return;
    GtkTextIter s, e;
    if (!gtk_text_buffer_get_selection_bounds(b, &s, &e)) return;
    char *t = gtk_text_buffer_get_text(b, &s, &e, TRUE);
    if (t) { gtk_clipboard_set_text(cb, t, -1); g_free(t); }
    gtk_text_buffer_delete(b, &s, &e);
}
void gtk_text_buffer_paste_clipboard(GtkTextBuffer *b, GtkClipboard *cb, GtkTextIter *loc, gboolean default_editable) {
    if (!b || !cb || !default_editable) return;
    char *t = gtk_clipboard_wait_for_text(cb);
    if (!t) return;
    GtkTextIter it;
    if (loc) it = *loc;
    else { gtk_text_buffer_get_iter_at_mark(b, &it, gtk_text_buffer_get_insert(b)); }
    GtkTextIter s, e;
    if (!loc && gtk_text_buffer_get_selection_bounds(b, &s, &e)) gtk_text_buffer_delete(b, &s, &e);
    gtk_text_buffer_insert(b, &it, t, -1);
    g_free(t);
}
void gtk_text_buffer_begin_user_action(GtkTextBuffer *b) { (void)b; }
void gtk_text_buffer_end_user_action(GtkTextBuffer *b) { (void)b; }
GtkTargetList *gtk_text_buffer_get_copy_target_list(GtkTextBuffer *b) { (void)b; return NULL; }
GtkTargetList *gtk_text_buffer_get_paste_target_list(GtkTextBuffer *b) { (void)b; return NULL; }
void gtk_text_buffer_insert_with_tags(GtkTextBuffer *b, GtkTextIter *iter, const gchar *text, gint len, gpointer first_tag, ...) {
    (void)first_tag;
    gtk_text_buffer_insert(b, iter, text, len);
}
void gtk_text_buffer_insert_with_tags_by_name(GtkTextBuffer *b, GtkTextIter *iter, const gchar *text, gint len, const gchar *first_tag_name, ...) {
    (void)first_tag_name;
    gtk_text_buffer_insert(b, iter, text, len);
}
void gtk_text_buffer_insert_range(GtkTextBuffer *b, GtkTextIter *iter, const GtkTextIter *start, const GtkTextIter *end) {
    if (!b || !iter || !start || !end) return;
    char *t = te_substr(start, end);
    if (t[0]) gtk_text_buffer_insert(b, iter, t, -1);
    g_free(t);
}
gboolean gtk_text_buffer_insert_range_interactive(GtkTextBuffer *b, GtkTextIter *iter, const GtkTextIter *start, const GtkTextIter *end, gboolean default_editable) {
    if (!default_editable) return FALSE;
    gtk_text_buffer_insert_range(b, iter, start, end);
    return TRUE;
}
void gtk_text_buffer_insert_pixbuf(GtkTextBuffer *b, GtkTextIter *iter, gpointer pixbuf) {
    (void)pixbuf;
    gtk_text_buffer_insert(b, iter, "\xEF\xBF\xBC", -1);
}
void gtk_text_buffer_insert_child_anchor(GtkTextBuffer *b, GtkTextIter *iter, GtkTextChildAnchor *anchor) {
    (void)anchor;
    gtk_text_buffer_insert(b, iter, "\xEF\xBF\xBC", -1);
}
void gtk_text_buffer_insert_interactive(GtkTextBuffer *b, GtkTextIter *iter, const gchar *text, gint len, gboolean default_editable) {
    if (!default_editable) return;
    gtk_text_buffer_insert(b, iter, text, len);
}
void gtk_text_buffer_insert_interactive_at_cursor(GtkTextBuffer *b, const gchar *text, gint len, gboolean default_editable) {
    if (!default_editable || !b) return;
    GtkTextIter it;
    gtk_text_buffer_get_iter_at_mark(b, &it, gtk_text_buffer_get_insert(b));
    gtk_text_buffer_insert(b, &it, text, len);
}
gboolean gtk_text_buffer_delete_interactive(GtkTextBuffer *b, GtkTextIter *start_iter, GtkTextIter *end_iter, gboolean default_editable) {
    if (!b || !start_iter || !end_iter || !default_editable) return FALSE;
    int a = start_iter->offset, z = end_iter->offset;
    if (z <= a) return FALSE;
    gtk_text_buffer_delete(b, start_iter, end_iter);
    return TRUE;
}
GtkTextChildAnchor *gtk_text_buffer_create_child_anchor(GtkTextBuffer *b, GtkTextIter *iter) {
    if (b && iter) gtk_text_buffer_insert(b, iter, "\xEF\xBF\xBC", -1);
    return NULL;
}
void gtk_text_buffer_get_iter_at_child_anchor(GtkTextBuffer *b, GtkTextIter *iter, GtkTextChildAnchor *anchor) {
    (void)anchor;
    gtk_text_buffer_get_start_iter(b, iter);
}
void gtk_text_buffer_apply_tag(GtkTextBuffer *b, gpointer tag, const GtkTextIter *s, const GtkTextIter *e) { (void)b; (void)tag; (void)s; (void)e; }
void gtk_text_buffer_remove_tag(GtkTextBuffer *b, gpointer tag, const GtkTextIter *s, const GtkTextIter *e) { (void)b; (void)tag; (void)s; (void)e; }
void gtk_text_buffer_apply_tag_by_name(GtkTextBuffer *b, const gchar *name, const GtkTextIter *s, const GtkTextIter *e) { (void)b; (void)name; (void)s; (void)e; }
void gtk_text_buffer_remove_tag_by_name(GtkTextBuffer *b, const gchar *name, const GtkTextIter *s, const GtkTextIter *e) { (void)b; (void)name; (void)s; (void)e; }
void gtk_text_buffer_remove_all_tags(GtkTextBuffer *b, const GtkTextIter *s, const GtkTextIter *e) { (void)b; (void)s; (void)e; }
