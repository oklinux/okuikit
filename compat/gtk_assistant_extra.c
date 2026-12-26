/* Round 30: GtkAssistant */
#include "gtk_internal.h"
GType gtk_assistant_get_type(void) { return 0x3001; }
GtkWidget *gtk_assistant_new(void) { GtkWidget *w = gtk_window_new(GTK_WINDOW_TOPLEVEL); return w; }
static OkGtkPage *apage(GtkAssistant *a, GtkWidget *child) { GtkWidget *w = (GtkWidget *)a; if (!w || !child) return NULL; for (int i = 0; i < w->n_pages; i++) if (w->pages[i].child == child) return &w->pages[i]; return NULL; }
static gint ainsert(GtkAssistant *a, GtkWidget *child, gint pos) { GtkWidget *w = (GtkWidget *)a; if (!w || !child || w->n_pages >= 16) return -1; if (pos < 0 || pos > w->n_pages) pos = w->n_pages; memmove(&w->pages[pos + 1], &w->pages[pos], sizeof(OkGtkPage) * (size_t)(w->n_pages - pos)); memset(&w->pages[pos], 0, sizeof(OkGtkPage)); w->pages[pos].child = child; w->pages[pos].has_padding = 1; w->pages[pos].page_type = GTK_ASSISTANT_PAGE_CONTENT; child->parent = w; w->n_pages++; return pos; }
gint gtk_assistant_append_page(GtkAssistant *a, GtkWidget *page) { GtkWidget *w = (GtkWidget *)a; return ainsert(a, page, w ? w->n_pages : -1); }
gint gtk_assistant_prepend_page(GtkAssistant *a, GtkWidget *page) { return ainsert(a, page, 0); }
gint gtk_assistant_insert_page(GtkAssistant *a, GtkWidget *page, gint pos) { return ainsert(a, page, pos); }
void gtk_assistant_remove_page(GtkAssistant *a, gint n) { GtkWidget *w = (GtkWidget *)a; if (!w || n < 0 || n >= w->n_pages) return; if (w->pages[n].child) w->pages[n].child->parent = NULL; g_free(w->pages[n].title); g_free(w->pages[n].id); memmove(&w->pages[n], &w->pages[n + 1], sizeof(OkGtkPage) * (size_t)(w->n_pages - n - 1)); w->n_pages--; if (w->assistant_current >= w->n_pages) w->assistant_current = w->n_pages > 0 ? w->n_pages - 1 : -1; }
gint gtk_assistant_get_n_pages(GtkAssistant *a) { GtkWidget *w = (GtkWidget *)a; return w ? w->n_pages : 0; }
GtkWidget *gtk_assistant_get_nth_page(GtkAssistant *a, gint n) { GtkWidget *w = (GtkWidget *)a; return (w && n >= 0 && n < w->n_pages) ? w->pages[n].child : NULL; }
gint gtk_assistant_get_current_page(GtkAssistant *a) { GtkWidget *w = (GtkWidget *)a; return w ? w->assistant_current : -1; }
void gtk_assistant_set_current_page(GtkAssistant *a, gint n) { GtkWidget *w = (GtkWidget *)a; if (w && n >= 0 && n < w->n_pages) w->assistant_current = n; }
void gtk_assistant_next_page(GtkAssistant *a) { GtkWidget *w = (GtkWidget *)a; if (w && w->assistant_current + 1 < w->n_pages) w->assistant_current++; }
void gtk_assistant_previous_page(GtkAssistant *a) { GtkWidget *w = (GtkWidget *)a; if (w && w->assistant_current > 0) w->assistant_current--; }
gboolean gtk_assistant_get_page_complete(GtkAssistant *a, GtkWidget *p) { OkGtkPage *pg = apage(a, p); return pg && pg->complete; }
void gtk_assistant_set_page_complete(GtkAssistant *a, GtkWidget *p, gboolean v) { OkGtkPage *pg = apage(a, p); if (pg) pg->complete = v ? 1 : 0; }
gboolean gtk_assistant_get_page_has_padding(GtkAssistant *a, GtkWidget *p) { OkGtkPage *pg = apage(a, p); return pg && pg->has_padding; }
void gtk_assistant_set_page_has_padding(GtkAssistant *a, GtkWidget *p, gboolean v) { OkGtkPage *pg = apage(a, p); if (pg) pg->has_padding = v ? 1 : 0; }
const gchar *gtk_assistant_get_page_title(GtkAssistant *a, GtkWidget *p) { OkGtkPage *pg = apage(a, p); return pg ? pg->title : NULL; }
void gtk_assistant_set_page_title(GtkAssistant *a, GtkWidget *p, const gchar *title) { OkGtkPage *pg = apage(a, p); if (pg) { g_free(pg->title); pg->title = g_strdup(title); } }
GtkAssistantPageType gtk_assistant_get_page_type(GtkAssistant *a, GtkWidget *p) { OkGtkPage *pg = apage(a, p); return pg ? (GtkAssistantPageType)pg->page_type : GTK_ASSISTANT_PAGE_CONTENT; }
void gtk_assistant_set_page_type(GtkAssistant *a, GtkWidget *p, GtkAssistantPageType t) { OkGtkPage *pg = apage(a, p); if (pg) pg->page_type = (int)t; }
GdkPixbuf *gtk_assistant_get_page_header_image(GtkAssistant *a, GtkWidget *p) { OkGtkPage *pg = apage(a, p); return pg ? (GdkPixbuf *)pg->header_image : NULL; }
void gtk_assistant_set_page_header_image(GtkAssistant *a, GtkWidget *p, GdkPixbuf *img) { OkGtkPage *pg = apage(a, p); if (pg) pg->header_image = (GtkWidget *)img; }
GdkPixbuf *gtk_assistant_get_page_side_image(GtkAssistant *a, GtkWidget *p) { OkGtkPage *pg = apage(a, p); return pg ? (GdkPixbuf *)pg->side_image : NULL; }
void gtk_assistant_set_page_side_image(GtkAssistant *a, GtkWidget *p, GdkPixbuf *img) { OkGtkPage *pg = apage(a, p); if (pg) pg->side_image = (GtkWidget *)img; }
void gtk_assistant_add_action_widget(GtkAssistant *a, GtkWidget *child) { GtkWidget *w = (GtkWidget *)a; if (w && child) w->assistant_actions = g_list_append(w->assistant_actions, child); }
void gtk_assistant_remove_action_widget(GtkAssistant *a, GtkWidget *child) { GtkWidget *w = (GtkWidget *)a; if (w && child) w->assistant_actions = g_list_remove(w->assistant_actions, child); }
void gtk_assistant_set_forward_page_func(GtkAssistant *a, GtkAssistantPageFunc func, gpointer data, gpointer destroy) { (void)destroy; GtkWidget *w = (GtkWidget *)a; if (w) { w->assistant_forward_func = (gpointer)func; w->assistant_forward_data = data; } }
void gtk_assistant_update_buttons_state(GtkAssistant *a) { (void)a; }
void gtk_assistant_commit(GtkAssistant *a) { (void)a; }
