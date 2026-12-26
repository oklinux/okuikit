/* Round 27: GtkEntryBuffer and GtkEntryCompletion extras */
#include "gtk_internal.h"
#include <string.h>

struct _GtkEntryBuffer { char *text; int max_length; gpointer priv; };
GType gtk_entry_buffer_get_type(void) { return 0x2501; }
GtkEntryBuffer *gtk_entry_buffer_new(const gchar *initial_text, gint n_initial_chars) {
    GtkEntryBuffer *b = g_new0(GtkEntryBuffer, 1); if (initial_text) { int n = n_initial_chars < 0 ? (int)strlen(initial_text) : n_initial_chars; b->text = g_strndup(initial_text, (gsize)n); } return b;
}
const gchar *gtk_entry_buffer_get_text(GtkEntryBuffer *b) { return b && b->text ? b->text : ""; }
void gtk_entry_buffer_set_text(GtkEntryBuffer *b, const gchar *text, gint n) { if (!b) return; g_free(b->text); int len = text ? (n < 0 ? (int)strlen(text) : n) : 0; if (b->max_length > 0 && len > b->max_length) len = b->max_length; b->text = text ? g_strndup(text, (gsize)len) : g_strdup(""); }
gsize gtk_entry_buffer_get_bytes(GtkEntryBuffer *b) { return b && b->text ? strlen(b->text) : 0; }
guint gtk_entry_buffer_get_length(GtkEntryBuffer *b) { return b && b->text ? (guint)g_utf8_strlen(b->text, -1) : 0; }
gint gtk_entry_buffer_get_max_length(GtkEntryBuffer *b) { return b ? b->max_length : 0; }
void gtk_entry_buffer_set_max_length(GtkEntryBuffer *b, gint max) { if (!b) return; b->max_length = max; if (max > 0 && b->text && (int)strlen(b->text) > max) b->text[max] = '\0'; }
guint gtk_entry_buffer_insert_text(GtkEntryBuffer *b, guint pos, const gchar *text, gint n) { if (!b || !text || n == 0) return 0; const char *s = b->text ? b->text : ""; int len = (int)strlen(s); if ((int)pos > len) pos = (guint)len; int add = n < 0 ? (int)strlen(text) : n; if (b->max_length > 0) { int avail = b->max_length - len; if (avail <= 0) return 0; if (add > avail) add = avail; } if (add <= 0) return 0; char *nt = g_malloc((size_t)len + (size_t)add + 1); memcpy(nt, s, pos); memcpy(nt + pos, text, (size_t)add); memcpy(nt + pos + add, s + pos, (size_t)(len - (int)pos) + 1); g_free(b->text); b->text = nt; return (guint)add; }
guint gtk_entry_buffer_delete_text(GtkEntryBuffer *b, guint pos, gint n) { if (!b || !b->text) return 0; int len = (int)strlen(b->text); if ((int)pos >= len) return 0; if (n < 0 || (int)pos + n > len) n = len - (int)pos; if (n <= 0) return 0; memmove(b->text + pos, b->text + pos + n, (size_t)(len - (int)pos - n) + 1); return (guint)n; }
void gtk_entry_buffer_emit_inserted_text(GtkEntryBuffer *b, guint pos, const gchar *text, guint n) { (void)b; (void)pos; (void)text; (void)n; }
void gtk_entry_buffer_emit_deleted_text(GtkEntryBuffer *b, guint pos, guint n) { (void)b; (void)pos; (void)n; }
GType gtk_entry_completion_get_type(void) { return 0x2502; }
GtkEntryCompletion *gtk_entry_completion_new_with_area(GtkCellArea *area) { (void)area; return gtk_entry_completion_new(); }
GtkWidget *gtk_entry_completion_get_entry(GtkEntryCompletion *c) { return c ? c->entry : NULL; }
void gtk_entry_completion_set_inline_selection(GtkEntryCompletion *c, gboolean v) { if (c) c->inline_selection = v ? 1 : 0; }
gboolean gtk_entry_completion_get_inline_selection(GtkEntryCompletion *c) { return c && c->inline_selection ? TRUE : FALSE; }
void gtk_entry_completion_set_popup_single_match(GtkEntryCompletion *c, gboolean v) { if (c) c->popup_single_match = v ? 1 : 0; }
gboolean gtk_entry_completion_get_popup_single_match(GtkEntryCompletion *c) { return c ? (c->popup_single_match ? TRUE : FALSE) : TRUE; }
void gtk_entry_completion_set_match_func(GtkEntryCompletion *c, gpointer func, gpointer data, gpointer notify) { (void)notify; if (c) { c->match_func = func; c->match_data = data; } }
const gchar *gtk_entry_completion_get_completion_prefix(GtkEntryCompletion *c) { return c && c->prefix ? c->prefix : ""; }
void gtk_entry_completion_complete(GtkEntryCompletion *c) { if (c && c->entry) { g_free(c->prefix); c->prefix = g_strdup(""); } }
gchar *gtk_entry_completion_compute_prefix(GtkEntryCompletion *c, const gchar *key) { if (!c || !key || !c->entry) return NULL; const gchar *txt = c->entry->text ? c->entry->text : ""; return strncmp(txt, key, strlen(key)) == 0 ? g_strdup("") : NULL; }
void gtk_entry_completion_insert_action_text(GtkEntryCompletion *c, gint index_, const gchar *text) { if (!c) return; OkECompAction *a = g_new0(OkECompAction, 1); a->index = index_; a->text = g_strdup(text); a->markup = FALSE; c->actions = g_list_append(c->actions, a); }
void gtk_entry_completion_insert_action_markup(GtkEntryCompletion *c, gint index_, const gchar *markup) { if (!c) return; OkECompAction *a = g_new0(OkECompAction, 1); a->index = index_; a->text = g_strdup(markup); a->markup = TRUE; c->actions = g_list_append(c->actions, a); }
void gtk_entry_completion_delete_action(GtkEntryCompletion *c, gint index_) { if (!c) return; for (GList *l = c->actions; l; l = l->next) { OkECompAction *a = l->data; if (a->index == index_) { c->actions = g_list_delete_link(c->actions, l); g_free(a->text); g_free(a); break; } } }
void gtk_entry_completion_insert_prefix(GtkEntryCompletion *c) { if (c && c->entry && c->prefix) { g_free(c->entry->text); c->entry->text = g_strdup(c->prefix); } }
void gtk_entry_set_icon_tooltip_markup(GtkEntry *entry, GtkEntryIconPosition icon_pos, const gchar *tooltip) { (void)icon_pos; GtkWidget *w = (GtkWidget *)entry; if (w) { g_free(w->tooltip_markup); w->tooltip_markup = g_strdup(tooltip); } }
