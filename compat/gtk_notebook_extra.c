/* Round 28: GtkNotebook extras */
#include "gtk_internal.h"
#include <string.h>

GType gtk_notebook_get_type(void) { return 0x2801; }
static OkGtkPage *npage(GtkNotebook *n, GtkWidget *child) { GtkWidget *w = (GtkWidget *)n; if (!w || !child) return NULL; for (int i = 0; i < w->n_pages; i++) if (w->pages[i].child == child) return &w->pages[i]; return NULL; }
static int pindex(GtkNotebook *n, GtkWidget *child) { GtkWidget *w = (GtkWidget *)n; if (!w || !child) return -1; for (int i = 0; i < w->n_pages; i++) if (w->pages[i].child == child) return i; return -1; }
gint gtk_notebook_insert_page(GtkNotebook *n, GtkWidget *child, GtkWidget *tab_label, gint position) { GtkWidget *w = (GtkWidget *)n; int old = w ? w->n_pages : 0; if (gtk_notebook_append_page(n, child, tab_label) < 0) return -1; if (position < 0 || position >= old) return old; OkGtkPage pg = w->pages[old]; memmove(&w->pages[position + 1], &w->pages[position], sizeof(OkGtkPage) * (size_t)(old - position)); w->pages[position] = pg; return position; }
static gint append_menu(GtkNotebook *n, GtkWidget *child, GtkWidget *tab_label, GtkWidget *menu_label) { gint i = gtk_notebook_append_page(n, child, tab_label); if (i >= 0) { OkGtkPage *p = npage(n, child); if (p) p->menu_label = menu_label; } return i; }
gint gtk_notebook_append_page_menu(GtkNotebook *n, GtkWidget *c, GtkWidget *t, GtkWidget *m) { return append_menu(n, c, t, m); }
gint gtk_notebook_prepend_page_menu(GtkNotebook *n, GtkWidget *c, GtkWidget *t, GtkWidget *m) { (void)t; (void)m; return gtk_notebook_insert_page(n, c, t, 0); }
gint gtk_notebook_insert_page_menu(GtkNotebook *n, GtkWidget *c, GtkWidget *t, GtkWidget *m, gint pos) { (void)m; return gtk_notebook_insert_page(n, c, t, pos); }
void gtk_notebook_detach_tab(GtkNotebook *n, GtkWidget *child) { int i = pindex(n, child); if (i >= 0) gtk_notebook_remove_page(n, i); }
GtkWidget *gtk_notebook_get_tab_label(GtkNotebook *n, GtkWidget *child) { OkGtkPage *p = npage(n, child); return p ? p->tab_label : NULL; }
void gtk_notebook_set_tab_label(GtkNotebook *n, GtkWidget *child, GtkWidget *label) { OkGtkPage *p = npage(n, child); if (p) p->tab_label = label; }
const gchar *gtk_notebook_get_tab_label_text(GtkNotebook *n, GtkWidget *child) { OkGtkPage *p = npage(n, child); if (!p) return NULL; if (p->tab_label && p->tab_label->text) return p->tab_label->text; return p->title; }
GtkWidget *gtk_notebook_get_menu_label(GtkNotebook *n, GtkWidget *child) { OkGtkPage *p = npage(n, child); return p ? p->menu_label : NULL; }
void gtk_notebook_set_menu_label(GtkNotebook *n, GtkWidget *child, GtkWidget *label) { OkGtkPage *p = npage(n, child); if (p) p->menu_label = label; }
const gchar *gtk_notebook_get_menu_label_text(GtkNotebook *n, GtkWidget *child) { OkGtkPage *p = npage(n, child); if (!p) return NULL; if (p->menu_label && p->menu_label->text) return p->menu_label->text; return p->title; }
void gtk_notebook_set_menu_label_text(GtkNotebook *n, GtkWidget *child, const gchar *text) { OkGtkPage *p = npage(n, child); if (!p) return; if (!p->menu_label) p->menu_label = gtk_label_new(text ? text : ""); else { g_free(p->menu_label->text); p->menu_label->text = g_strdup(text ? text : ""); } }
gboolean gtk_notebook_get_scrollable(GtkNotebook *n) { GtkWidget *w = (GtkWidget *)n; return w && w->scrollable; }
gboolean gtk_notebook_get_show_border(GtkNotebook *n) { GtkWidget *w = (GtkWidget *)n; return w && w->show_border; }
gboolean gtk_notebook_get_show_tabs(GtkNotebook *n) { GtkWidget *w = (GtkWidget *)n; return w && w->show_tabs; }
GtkPositionType gtk_notebook_get_tab_pos(GtkNotebook *n) { GtkWidget *w = (GtkWidget *)n; return w ? w->tab_pos : GTK_POS_TOP; }
gboolean gtk_notebook_get_tab_detachable(GtkNotebook *n, GtkWidget *child) { OkGtkPage *p = npage(n, child); return p && p->detachable; }
void gtk_notebook_set_tab_detachable(GtkNotebook *n, GtkWidget *child, gboolean d) { OkGtkPage *p = npage(n, child); if (p) p->detachable = d ? 1 : 0; }
gboolean gtk_notebook_get_tab_reorderable(GtkNotebook *n, GtkWidget *child) { OkGtkPage *p = npage(n, child); return p && p->reorderable; }
void gtk_notebook_set_tab_reorderable(GtkNotebook *n, GtkWidget *child, gboolean r) { OkGtkPage *p = npage(n, child); if (p) p->reorderable = r ? 1 : 0; }
gint gtk_notebook_get_tab_hborder(GtkNotebook *n) { (void)n; return 0; }
gint gtk_notebook_get_tab_vborder(GtkNotebook *n) { (void)n; return 0; }
void gtk_notebook_set_group_name(GtkNotebook *n, const gchar *name) { GtkWidget *w = (GtkWidget *)n; if (w) { g_free(w->group_name); w->group_name = g_strdup(name); } }
const gchar *gtk_notebook_get_group_name(GtkNotebook *n) { GtkWidget *w = (GtkWidget *)n; return w ? w->group_name : NULL; }
GtkWidget *gtk_notebook_get_action_widget(GtkNotebook *n, GtkPackType t) { (void)t; GtkWidget *w = (GtkWidget *)n; return w ? w->action_widget : NULL; }
void gtk_notebook_set_action_widget(GtkNotebook *n, GtkWidget *child, GtkPackType t) { (void)t; GtkWidget *w = (GtkWidget *)n; if (w) w->action_widget = child; }
gboolean gtk_notebook_reorder_child(GtkNotebook *n, GtkWidget *child, gint position) { GtkWidget *w = (GtkWidget *)n; int i = pindex(n, child); if (i < 0) return FALSE; if (position < 0 || position >= w->n_pages) position = w->n_pages - 1; OkGtkPage pg = w->pages[i]; if (i < position) memmove(&w->pages[i], &w->pages[i + 1], sizeof(OkGtkPage) * (size_t)(position - i)); else if (i > position) memmove(&w->pages[position + 1], &w->pages[position], sizeof(OkGtkPage) * (size_t)(i - position)); w->pages[position] = pg; return TRUE; }
void gtk_notebook_popup_enable(GtkNotebook *n) { GtkWidget *w = (GtkWidget *)n; if (w) w->nb_menu_popup = 1; }
void gtk_notebook_popup_disable(GtkNotebook *n) { GtkWidget *w = (GtkWidget *)n; if (w) w->nb_menu_popup = 0; }
