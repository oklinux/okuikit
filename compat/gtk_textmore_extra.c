/* Round 35: text attributes, tags, child anchors, marks and serialization */
#include "gtk_internal.h"
#include <string.h>

struct _GtkTextAttributes { int refcount; int dummy; };
GType gtk_text_attributes_get_type(void) { return 0x3501; }
GtkTextAttributes *gtk_text_attributes_new(void) { GtkTextAttributes *a = g_new0(GtkTextAttributes, 1); a->refcount = 1; return a; }
GtkTextAttributes *gtk_text_attributes_copy(GtkTextAttributes *src) { if (!src) return NULL; GtkTextAttributes *a = gtk_text_attributes_new(); a->dummy = src->dummy; return a; }
void gtk_text_attributes_copy_values(GtkTextAttributes *src, GtkTextAttributes *dest) { if (src && dest) { dest->dummy = src->dummy; } }
GtkTextAttributes *gtk_text_attributes_ref(GtkTextAttributes *a) { if (a) a->refcount++; return a; }
void gtk_text_attributes_unref(GtkTextAttributes *a) { if (a && --a->refcount <= 0) g_free(a); }

GType gtk_text_child_anchor_get_type(void) { return 0x3502; }
GtkTextChildAnchor *gtk_text_child_anchor_new(void) { return g_new0(GtkTextChildAnchor, 1); }
GList *gtk_text_child_anchor_get_widgets(GtkTextChildAnchor *a) { return a ? a->widgets : NULL; }
gboolean gtk_text_child_anchor_get_deleted(GtkTextChildAnchor *a) { return a && a->deleted; }

GType gtk_text_mark_get_type(void) { return 0x3503; }
GtkTextMark *gtk_text_mark_new(const gchar *name, gboolean left_gravity) { GtkTextMark *m = g_new0(GtkTextMark, 1); if (name) m->name = g_strdup(name); m->left_gravity = left_gravity ? 1 : 0; m->visible = 1; return m; }
GtkTextBuffer *gtk_text_mark_get_buffer(GtkTextMark *m) { return m ? m->buffer : NULL; }
const gchar *gtk_text_mark_get_name(GtkTextMark *m) { return m ? m->name : NULL; }
gboolean gtk_text_mark_get_left_gravity(GtkTextMark *m) { return m && m->left_gravity; }

GType gtk_text_tag_get_type(void) { return 0x3504; }
GType gtk_text_tag_table_get_type(void) { return 0x3505; }
GtkTextTag *gtk_text_tag_new(const gchar *name) { GtkTextTag *t = g_new0(GtkTextTag, 1); okgo_object_init(&t->parent_instance, 0, NULL); if (name) t->name = g_strdup(name); t->priority = 0; return t; }
gint gtk_text_tag_get_priority(GtkTextTag *t) { return t ? t->priority : 0; }
void gtk_text_tag_set_priority(GtkTextTag *t, gint prio) { if (!t) return; t->priority = prio; if (t->table && t->table->tags) { t->table->tags = g_list_remove(t->table->tags, t); t->table->tags = g_list_insert_sorted(t->table->tags, t, (GCompareFunc)gtk_text_tag_get_priority); } }
void gtk_text_tag_changed(GtkTextTag *t, gboolean size_changed) { (void)t; (void)size_changed; }
gboolean gtk_text_tag_event(GtkTextTag *t, GObject *ev_obj, GdkEvent *ev, const GtkTextIter *iter) { (void)t; (void)ev_obj; (void)ev; (void)iter; return FALSE; }
static gint tag_cmp(gconstpointer a, gconstpointer b) { return ((GtkTextTag *)a)->priority - ((GtkTextTag *)b)->priority; }
void gtk_text_tag_table_add(GtkTextTagTable *table, GtkTextTag *tag) { if (!table || !tag) return; if (g_list_find(table->tags, tag)) return; tag->table = table; table->tags = g_list_insert_sorted(table->tags, tag, tag_cmp); }
void gtk_text_tag_table_remove(GtkTextTagTable *table, GtkTextTag *tag) { if (!table || !tag) return; table->tags = g_list_remove(table->tags, tag); if (tag->table == table) tag->table = NULL; }
GtkTextTag *gtk_text_tag_table_lookup(GtkTextTagTable *table, const gchar *name) { if (!table || !name) return NULL; for (GList *l = table->tags; l; l = l->next) { GtkTextTag *t = l->data; if (t && g_strcmp0(t->name, name) == 0) return t; } return NULL; }
void gtk_text_tag_table_foreach(GtkTextTagTable *table, GtkTextTagTableForeach fn, gpointer data) { if (!table || !fn) return; for (GList *l = table->tags; l; l = l->next) fn(l->data, data); }
gint gtk_text_tag_table_get_size(GtkTextTagTable *table) { return table ? (gint)g_list_length(table->tags) : 0; }
gboolean gtk_text_iter_starts_tag(const GtkTextIter *iter, GtkTextTag *tag) { (void)iter; (void)tag; return FALSE; }

GdkAtom gtk_text_buffer_register_serialize_format(GtkTextBuffer *b, const gchar *mime, gpointer fn, gpointer data, gpointer destroy) { (void)b; (void)fn; (void)data; (void)destroy; return gdk_atom_intern(mime ? mime : "text/plain", TRUE); }
GdkAtom gtk_text_buffer_register_deserialize_format(GtkTextBuffer *b, const gchar *mime, gpointer fn, gpointer data, gpointer destroy) { (void)b; (void)fn; (void)data; (void)destroy; return gdk_atom_intern(mime ? mime : "text/plain", TRUE); }
GdkAtom gtk_text_buffer_register_serialize_tagset(GtkTextBuffer *b, const gchar *name) { (void)b; (void)name; return gdk_atom_intern_static_string("application/x-gtk-text-buffer-rich-text"); }
GdkAtom gtk_text_buffer_register_deserialize_tagset(GtkTextBuffer *b, const gchar *name) { (void)b; (void)name; return gdk_atom_intern_static_string("application/x-gtk-text-buffer-rich-text"); }
void gtk_text_buffer_unregister_serialize_format(GtkTextBuffer *b, GdkAtom format) { (void)b; (void)format; }
void gtk_text_buffer_unregister_deserialize_format(GtkTextBuffer *b, GdkAtom format) { (void)b; (void)format; }
void gtk_text_buffer_deserialize_set_can_create_tags(GtkTextBuffer *b, GdkAtom format, gboolean v) { (void)format; if (b) b->deser_can_tags = v ? 1 : 0; }
gboolean gtk_text_buffer_deserialize_get_can_create_tags(GtkTextBuffer *b, GdkAtom format) { (void)format; return b ? (b->deser_can_tags ? TRUE : FALSE) : TRUE; }
GdkAtom *gtk_text_buffer_get_serialize_formats(GtkTextBuffer *b, gint *n) { (void)b; if (n) *n = 0; return NULL; }
GdkAtom *gtk_text_buffer_get_deserialize_formats(GtkTextBuffer *b, gint *n) { (void)b; if (n) *n = 0; return NULL; }
guint8 *gtk_text_buffer_serialize(GtkTextBuffer *reg, GtkTextBuffer *content, GdkAtom format, const GtkTextIter *start, const GtkTextIter *end, gsize *length) { (void)reg; (void)format; if (!content || !start || !end || !length) return NULL; int s = start->offset < 0 ? 0 : start->offset, e = end->offset; int len = (int)content->len; if (e > len) e = len; if (s > e) s = e; *length = (gsize)(e - s); guint8 *out = g_malloc(*length + 1); if (*length) memcpy(out, content->text + s, *length); out[*length] = 0; return out; }
gboolean gtk_text_buffer_deserialize(GtkTextBuffer *reg, GtkTextBuffer *content, GdkAtom format, GtkTextIter *iter, const guint8 *data, gsize length, GError **error) { (void)reg; (void)format; if (error) *error = NULL; if (!content || !iter || !data) return FALSE; gchar *s = g_strndup((const char *)data, length); gtk_text_buffer_insert(content, iter, s, (gint)length); g_free(s); return TRUE; }
