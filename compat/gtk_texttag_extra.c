/* Round 55: text tag table, tag ranges and tag iteration queries */
#include "gtk_internal.h"
#include <string.h>
#include <stdarg.h>
typedef struct OkTagRange { GtkTextTag *tag; int start, end; } OkTagRange;
typedef struct OkTagTable { GtkTextTagTable base; } OkTagTable;
static GtkTextTagTable *buf_table(GtkTextBuffer *b, int create) {
    if (!b) return NULL;
    if (!b->tag_table && create) {
        GtkTextTagTable *t = g_new0(GtkTextTagTable, 1); okgo_object_init(&t->parent_instance, 0, NULL); b->tag_table = t;
    }
    return b->tag_table;
}
GtkTextTagTable *gtk_text_buffer_get_tag_table(GtkTextBuffer *b) { return buf_table(b, 1); }
GtkTextTag *gtk_text_buffer_create_tag(GtkTextBuffer *b, const gchar *tag_name, const gchar *first_property_name, ...) {
    GtkTextTagTable *t = buf_table(b, 1); if (!t) return NULL;
    if (tag_name) { GtkTextTag *old = gtk_text_tag_table_lookup(t, tag_name); if (old) return old; }
    GtkTextTag *tag = gtk_text_tag_new(tag_name); gtk_text_tag_table_add(t, tag); (void)first_property_name; return tag;
}
static GtkTextTag *find_tag_name(GtkTextBuffer *b, const gchar *name) { GtkTextTagTable *t = buf_table(b, 0); return t ? gtk_text_tag_table_lookup(t, name) : NULL; }
static int clamp_off(GtkTextBuffer *b, int off) { int n = b ? (int)b->len : 0; if (off < 0) return 0; if (off > n) return n; return off; }
static int iter_off(const GtkTextIter *it) { return it ? it->offset : 0; }
void gtk_text_buffer_apply_tag(GtkTextBuffer *b, gpointer tagp, const GtkTextIter *s, const GtkTextIter *e) {
    GtkTextTag *tag = (GtkTextTag *)tagp; if (!b || !tag) return; int a = clamp_off(b, iter_off(s)), z = clamp_off(b, iter_off(e)); if (a > z) { int t = a; a = z; z = t; }
    OkTagRange *r = g_new0(OkTagRange, 1); r->tag = tag; r->start = a; r->end = z; b->tag_ranges = g_list_append(b->tag_ranges, r);
}
static void remove_range(GtkTextBuffer *b, GtkTextTag *tag, int a, int z) {
    for (GList *l = b->tag_ranges; l; ) {
        GList *nx = l->next; OkTagRange *r = l->data;
        if ((!tag || r->tag == tag) && r->start < z && a < r->end) {
            int os = r->start, oe = r->end;
            if (os >= a && oe <= z) { b->tag_ranges = g_list_remove(b->tag_ranges, r); g_free(r); l = nx; continue; }
            if (os < a && oe > z) { OkTagRange *nr = g_new0(OkTagRange, 1); nr->tag = r->tag; nr->start = z; nr->end = oe; r->end = a; b->tag_ranges = g_list_prepend(b->tag_ranges, nr); }
            else if (os < a) r->end = a;
            else if (oe > z) r->start = z;
        }
        l = nx;
    }
}
void gtk_text_buffer_remove_tag(GtkTextBuffer *b, gpointer tagp, const GtkTextIter *s, const GtkTextIter *e) { if (!b) return; int a = clamp_off(b, iter_off(s)), z = clamp_off(b, iter_off(e)); if (a > z) { int t = a; a = z; z = t; } remove_range(b, (GtkTextTag *)tagp, a, z); }
void gtk_text_buffer_apply_tag_by_name(GtkTextBuffer *b, const gchar *name, const GtkTextIter *s, const GtkTextIter *e) { GtkTextTag *t = find_tag_name(b, name); if (!t) t = gtk_text_buffer_create_tag(b, name, NULL); gtk_text_buffer_apply_tag(b, t, s, e); }
void gtk_text_buffer_remove_tag_by_name(GtkTextBuffer *b, const gchar *name, const GtkTextIter *s, const GtkTextIter *e) { GtkTextTag *t = find_tag_name(b, name); if (t) gtk_text_buffer_remove_tag(b, t, s, e); }
static int range_active(const OkTagRange *r, int off, int is_end) { return is_end ? (off >= r->start && off < r->end) : (off >= r->start && off < r->end); }
GList *gtk_text_iter_get_tags(const GtkTextIter *iter) {
    if (!iter || !iter->buffer) return NULL; GList *out = NULL; int off = iter->offset;
    for (GList *l = iter->buffer->tag_ranges; l; l = l->next) { OkTagRange *r = l->data; if (range_active(r, off, 0) && !g_list_find(out, r->tag)) out = g_list_prepend(out, r->tag); }
    return out;
}
GList *gtk_text_iter_get_toggled_tags(const GtkTextIter *iter, gboolean on) {
    if (!iter || !iter->buffer) return NULL; GList *out = NULL; int off = iter->offset;
    for (GList *l = iter->buffer->tag_ranges; l; l = l->next) { OkTagRange *r = l->data; if ((on && r->start == off) || (!on && r->end == off)) out = g_list_prepend(out, r->tag); }
    return out;
}
gboolean gtk_text_iter_has_tag(const GtkTextIter *iter, gpointer tagp) {
    if (!iter || !iter->buffer) return FALSE; int off = iter->offset; GtkTextTag *tag = (GtkTextTag *)tagp;
    for (GList *l = iter->buffer->tag_ranges; l; l = l->next) { OkTagRange *r = l->data; if ((!tag || r->tag == tag) && off >= r->start && off < r->end) return TRUE; }
    return FALSE;
}
gboolean gtk_text_iter_toggles_tag(const GtkTextIter *iter, gpointer tagp) {
    if (!iter || !iter->buffer) return FALSE; int off = iter->offset; GtkTextTag *tag = (GtkTextTag *)tagp;
    for (GList *l = iter->buffer->tag_ranges; l; l = l->next) { OkTagRange *r = l->data; if ((!tag || r->tag == tag) && (r->start == off || r->end == off)) return TRUE; }
    return FALSE;
}
gboolean gtk_text_iter_begins_tag(const GtkTextIter *iter, gpointer tagp) {
    if (!iter || !iter->buffer) return FALSE; int off = iter->offset; GtkTextTag *tag = (GtkTextTag *)tagp;
    for (GList *l = iter->buffer->tag_ranges; l; l = l->next) { OkTagRange *r = l->data; if ((!tag || r->tag == tag) && r->start == off) return TRUE; }
    return FALSE;
}
gboolean gtk_text_iter_ends_tag(const GtkTextIter *iter, gpointer tagp) {
    if (!iter || !iter->buffer) return FALSE; int off = iter->offset; GtkTextTag *tag = (GtkTextTag *)tagp;
    for (GList *l = iter->buffer->tag_ranges; l; l = l->next) { OkTagRange *r = l->data; if ((!tag || r->tag == tag) && r->end == off) return TRUE; }
    return FALSE;
}
gboolean gtk_text_iter_starts_tag(const GtkTextIter *iter, GtkTextTag *tag) { return gtk_text_iter_begins_tag(iter, tag); }
gboolean gtk_text_iter_forward_to_tag_toggle(GtkTextIter *iter, gpointer tagp) {
    if (!iter || !iter->buffer) return FALSE; int off = iter->offset, best = -1; GtkTextTag *tag = (GtkTextTag *)tagp;
    for (GList *l = iter->buffer->tag_ranges; l; l = l->next) { OkTagRange *r = l->data; if (tag && r->tag != tag) continue; int cand[2] = { r->start, r->end }; for (int i = 0; i < 2; i++) if (cand[i] > off && (best < 0 || cand[i] < best)) best = cand[i]; }
    if (best < 0) return FALSE; iter->offset = best; return TRUE;
}
gboolean gtk_text_iter_backward_to_tag_toggle(GtkTextIter *iter, gpointer tagp) {
    if (!iter || !iter->buffer) return FALSE; int off = iter->offset, best = -1; GtkTextTag *tag = (GtkTextTag *)tagp;
    for (GList *l = iter->buffer->tag_ranges; l; l = l->next) { OkTagRange *r = l->data; if (tag && r->tag != tag) continue; int cand[2] = { r->start, r->end }; for (int i = 0; i < 2; i++) if (cand[i] < off && (best < 0 || cand[i] > best)) best = cand[i]; }
    if (best < 0) return FALSE; iter->offset = best; return TRUE;
}
GtkTextAttributes *gtk_text_iter_get_attributes(const GtkTextIter *iter) { (void)iter; return gtk_text_attributes_new(); }
void gtk_text_buffer_insert_with_tags(GtkTextBuffer *b, GtkTextIter *iter, const gchar *text, gint len, gpointer first_tag, ...) {
    if (!b || !iter) return; int start = iter->offset; gtk_text_buffer_insert(b, iter, text, len); int end = iter->offset; GtkTextIter s = *iter, e = *iter; s.offset = start; e.offset = end;
    va_list ap; va_start(ap, first_tag); gpointer tag = first_tag; while (tag) { gtk_text_buffer_apply_tag(b, tag, &s, &e); tag = va_arg(ap, gpointer); } va_end(ap);
}
void gtk_text_buffer_insert_with_tags_by_name(GtkTextBuffer *b, GtkTextIter *iter, const gchar *text, gint len, const gchar *first_tag_name, ...) {
    if (!b || !iter) return; int start = iter->offset; gtk_text_buffer_insert(b, iter, text, len); int end = iter->offset; GtkTextIter s = *iter, e = *iter; s.offset = start; e.offset = end;
    va_list ap; va_start(ap, first_tag_name); const gchar *name = first_tag_name; while (name) { GtkTextTag *t = find_tag_name(b, name); if (!t) t = gtk_text_buffer_create_tag(b, name, NULL); gtk_text_buffer_apply_tag(b, t, &s, &e); name = va_arg(ap, const gchar *); } va_end(ap);
}
