/* Round 42: page setup, places sidebar, IM context, about dialog, editable */
#include "gtk_internal.h"
#include <string.h>
#include <stdlib.h>
typedef struct OkCompatPageSetup { GtkPaperSize *paper; double top, bottom, left, right; int orient; } OkCompatPageSetup;
static void add_str(char ***arr, const char *s) { if (!s) return; int n = 0; if (*arr) while ((*arr)[n]) n++; char **na = g_new0(char *, (gsize)n + 2); for (int i = 0; i < n; i++) na[i] = g_strdup((*arr)[i]); na[n] = g_strdup(s); if (*arr) { for (int i = 0; i < n; i++) g_free((*arr)[i]); g_free(*arr); } *arr = na; }
static void set_strv(char ***dst, const gchar * const *src) { if (*dst) { for (int i = 0; (*dst)[i]; i++) g_free((*dst)[i]); g_free(*dst); } *dst = NULL; if (src) for (int i = 0; src[i]; i++) add_str(dst, src[i]); }
/* Page setup */
GtkPageSetup *gtk_page_setup_new(void) { OkCompatPageSetup *p = g_new0(OkCompatPageSetup, 1); p->paper = gtk_paper_size_new("iso_a4"); p->orient = GTK_PAGE_ORIENTATION_PORTRAIT; return (GtkPageSetup *)p; }
GtkPageSetup *gtk_page_setup_copy(GtkPageSetup *other) { if (!other) return NULL; OkCompatPageSetup *o = (OkCompatPageSetup *)other, *p = g_new0(OkCompatPageSetup, 1); *p = *o; if (o->paper) p->paper = gtk_paper_size_copy(o->paper); return (GtkPageSetup *)p; }
GtkPageOrientation gtk_page_setup_get_orientation(GtkPageSetup *s) { return s ? (GtkPageOrientation)((OkCompatPageSetup *)s)->orient : GTK_PAGE_ORIENTATION_PORTRAIT; }
void gtk_page_setup_set_orientation(GtkPageSetup *s, GtkPageOrientation o) { if (s) ((OkCompatPageSetup *)s)->orient = o; }
GtkPaperSize *gtk_page_setup_get_paper_size(GtkPageSetup *s) { return s ? ((OkCompatPageSetup *)s)->paper : NULL; }
void gtk_page_setup_set_paper_size(GtkPageSetup *s, GtkPaperSize *p) { if (s) ((OkCompatPageSetup *)s)->paper = p; }
void gtk_page_setup_set_paper_size_and_default_margins(GtkPageSetup *s, GtkPaperSize *p) { if (!s) return; OkCompatPageSetup *o = (OkCompatPageSetup *)s; o->paper = p; o->top = o->bottom = o->left = o->right = 10; }
gdouble gtk_page_setup_get_top_margin(GtkPageSetup *s, GtkUnit u) { (void)u; return s ? ((OkCompatPageSetup *)s)->top : 0; }
void gtk_page_setup_set_top_margin(GtkPageSetup *s, gdouble m, GtkUnit u) { (void)u; if (s) ((OkCompatPageSetup *)s)->top = m; }
gdouble gtk_page_setup_get_bottom_margin(GtkPageSetup *s, GtkUnit u) { (void)u; return s ? ((OkCompatPageSetup *)s)->bottom : 0; }
void gtk_page_setup_set_bottom_margin(GtkPageSetup *s, gdouble m, GtkUnit u) { (void)u; if (s) ((OkCompatPageSetup *)s)->bottom = m; }
gdouble gtk_page_setup_get_left_margin(GtkPageSetup *s, GtkUnit u) { (void)u; return s ? ((OkCompatPageSetup *)s)->left : 0; }
void gtk_page_setup_set_left_margin(GtkPageSetup *s, gdouble m, GtkUnit u) { (void)u; if (s) ((OkCompatPageSetup *)s)->left = m; }
gdouble gtk_page_setup_get_right_margin(GtkPageSetup *s, GtkUnit u) { (void)u; return s ? ((OkCompatPageSetup *)s)->right : 0; }
void gtk_page_setup_set_right_margin(GtkPageSetup *s, gdouble m, GtkUnit u) { (void)u; if (s) ((OkCompatPageSetup *)s)->right = m; }
static double ps_w(OkCompatPageSetup *o) { return o->paper ? gtk_paper_size_get_width(o->paper, GTK_UNIT_MM) : 210.0; }
static double ps_h(OkCompatPageSetup *o) { return o->paper ? gtk_paper_size_get_height(o->paper, GTK_UNIT_MM) : 297.0; }
gdouble gtk_page_setup_get_paper_width(GtkPageSetup *s, GtkUnit u) { (void)u; OkCompatPageSetup *o = (OkCompatPageSetup *)s; if (!o) return 0; return o->orient == GTK_PAGE_ORIENTATION_LANDSCAPE || o->orient == GTK_PAGE_ORIENTATION_REVERSE_LANDSCAPE ? ps_h(o) : ps_w(o); }
gdouble gtk_page_setup_get_paper_height(GtkPageSetup *s, GtkUnit u) { (void)u; OkCompatPageSetup *o = (OkCompatPageSetup *)s; if (!o) return 0; return o->orient == GTK_PAGE_ORIENTATION_LANDSCAPE || o->orient == GTK_PAGE_ORIENTATION_REVERSE_LANDSCAPE ? ps_w(o) : ps_h(o); }
gdouble gtk_page_setup_get_page_width(GtkPageSetup *s, GtkUnit u) { OkCompatPageSetup *o = (OkCompatPageSetup *)s; if (!o) return 0; return gtk_page_setup_get_paper_width(s, u) - o->left - o->right; }
gdouble gtk_page_setup_get_page_height(GtkPageSetup *s, GtkUnit u) { OkCompatPageSetup *o = (OkCompatPageSetup *)s; if (!o) return 0; return gtk_page_setup_get_paper_height(s, u) - o->top - o->bottom; }
gboolean gtk_page_setup_load_file(GtkPageSetup *s, const gchar *f, GError **e) { (void)s; (void)f; if (e) *e = NULL; return FALSE; }
gboolean gtk_page_setup_to_file(GtkPageSetup *s, const gchar *f, GError **e) { (void)s; (void)f; if (e) *e = NULL; return FALSE; }
GtkPageSetup *gtk_page_setup_new_from_file(const gchar *f, GError **e) { (void)f; if (e) *e = NULL; return NULL; }
gboolean gtk_page_setup_load_key_file(GtkPageSetup *s, gpointer kf, const gchar *g, GError **e) { (void)s; (void)kf; (void)g; if (e) *e = NULL; return FALSE; }
gboolean gtk_page_setup_to_key_file(GtkPageSetup *s, gpointer kf, const gchar *g) { (void)s; (void)kf; (void)g; return FALSE; }
GtkPageSetup *gtk_page_setup_new_from_key_file(gpointer kf, const gchar *g, GError **e) { (void)kf; (void)g; if (e) *e = NULL; return NULL; }
gpointer gtk_page_setup_to_gvariant(GtkPageSetup *s) { (void)s; return NULL; }
GtkPageSetup *gtk_page_setup_new_from_gvariant(gpointer v) { (void)v; return NULL; }

/* Places sidebar */
GType gtk_places_sidebar_get_type(void) { return 0x4201; }
GtkWidget *gtk_places_sidebar_new(void) { GtkWidget *w = gtk_box_new(GTK_ORIENTATION_VERTICAL, 0); if (w) { w->r42_p_local = 1; w->r42_p_recent = 1; w->r42_p_starred = 1; w->r42_p_trash = 1; } return w; }
static GtkWidget *SB(gpointer p) { return (GtkWidget *)p; }
gboolean gtk_places_sidebar_get_local_only(GtkPlacesSidebar *s) { GtkWidget *w = SB(s); return w && w->r42_p_local; }
void gtk_places_sidebar_set_local_only(GtkPlacesSidebar *s, gboolean v) { GtkWidget *w = SB(s); if (w) w->r42_p_local = v ? 1 : 0; }
gpointer gtk_places_sidebar_get_location(GtkPlacesSidebar *s) { (void)s; return NULL; }
void gtk_places_sidebar_set_location(GtkPlacesSidebar *s, gpointer f) { (void)f; GtkWidget *w = SB(s); if (w) { g_free(w->r42_places_loc); w->r42_places_loc = f ? g_strdup((const char *)f) : NULL; } }
GtkPlacesOpenFlags gtk_places_sidebar_get_open_flags(GtkPlacesSidebar *s) { GtkWidget *w = SB(s); return w ? (GtkPlacesOpenFlags)w->r42_p_flags : 0; }
void gtk_places_sidebar_set_open_flags(GtkPlacesSidebar *s, GtkPlacesOpenFlags f) { GtkWidget *w = SB(s); if (w) w->r42_p_flags = f; }
gpointer gtk_places_sidebar_get_nth_bookmark(GtkPlacesSidebar *s, gint n) { (void)s; (void)n; return NULL; }
#define PBOOL(fn, field) gboolean gtk_places_sidebar_get_##fn(GtkPlacesSidebar *s) { GtkWidget *w = SB(s); return w && w->r42_p_##field; } void gtk_places_sidebar_set_##fn(GtkPlacesSidebar *s, gboolean v) { GtkWidget *w = SB(s); if (w) w->r42_p_##field = v ? 1 : 0; }
PBOOL(show_connect_to_server, connect) PBOOL(show_desktop, desktop) PBOOL(show_enter_location, enter) PBOOL(show_other_locations, other) PBOOL(show_recent, recent) PBOOL(show_starred_location, starred) PBOOL(show_trash, trash)
void gtk_places_sidebar_add_shortcut(GtkPlacesSidebar *s, gpointer loc) { (void)loc; GtkWidget *w = SB(s); if (w) w->r42_p_shortcuts = g_list_append(w->r42_p_shortcuts, loc); }
void gtk_places_sidebar_remove_shortcut(GtkPlacesSidebar *s, gpointer loc) { GtkWidget *w = SB(s); if (w) w->r42_p_shortcuts = g_list_remove(w->r42_p_shortcuts, loc); }
gpointer gtk_places_sidebar_list_shortcuts(GtkPlacesSidebar *s) { GtkWidget *w = SB(s); return w ? g_list_copy(w->r42_p_shortcuts) : NULL; }
void gtk_places_sidebar_set_drop_targets_visible(GtkPlacesSidebar *s, gboolean v, gpointer ctx) { (void)s; (void)v; (void)ctx; }

/* IM context */
typedef struct OkCompatIMContext { int simple, use_preedit, cursor_x, cursor_y; char *surrounding; int surr_len, surr_pos; GtkWidget *widget; gpointer client_window; GList *tables; } OkCompatIMContext;
GType gtk_im_context_get_type(void) { return 0x4210; }
GType gtk_im_context_simple_get_type(void) { return 0x4211; }
GType gtk_im_multicontext_get_type(void) { return 0x4212; }
GtkIMContext *gtk_im_context_simple_new(void) { OkCompatIMContext *c = g_new0(OkCompatIMContext, 1); c->simple = 1; c->use_preedit = 1; return (GtkIMContext *)c; }
GtkIMContext *gtk_im_multicontext_new(void) { OkCompatIMContext *c = g_new0(OkCompatIMContext, 1); c->use_preedit = 1; return (GtkIMContext *)c; }
static OkCompatIMContext *imc(gpointer p) { return (OkCompatIMContext *)p; }
void gtk_im_context_set_client_window(GtkIMContext *c, gpointer w) { if (c) imc(c)->client_window = w; }
void gtk_im_context_get_preedit_string(GtkIMContext *c, gchar **str, gpointer attrs, gint *cursor) { (void)c; (void)attrs; if (str) *str = g_strdup(""); if (cursor) *cursor = 0; }
gboolean gtk_im_context_filter_keypress(GtkIMContext *c, gpointer ev) { (void)c; (void)ev; return FALSE; }
void gtk_im_context_focus_in(GtkIMContext *c) { (void)c; }
void gtk_im_context_focus_out(GtkIMContext *c) { (void)c; }
void gtk_im_context_reset(GtkIMContext *c) { (void)c; }
void gtk_im_context_set_cursor_location(GtkIMContext *c, GdkRectangle *r) { if (c && r) { imc(c)->cursor_x = r->x; imc(c)->cursor_y = r->y; } }
void gtk_im_context_set_use_preedit(GtkIMContext *c, gboolean v) { if (c) imc(c)->use_preedit = v ? 1 : 0; }
void gtk_im_context_set_surrounding(GtkIMContext *c, const gchar *text, gint len, gint cursor_index) { if (!c) return; g_free(imc(c)->surrounding); imc(c)->surrounding = g_strdup(text ? text : ""); imc(c)->surr_len = len; imc(c)->surr_pos = cursor_index; }
gboolean gtk_im_context_get_surrounding(GtkIMContext *c, gchar **text, gint *cursor_index) { if (!c) return FALSE; if (text) *text = g_strdup(imc(c)->surrounding ? imc(c)->surrounding : ""); if (cursor_index) *cursor_index = imc(c)->surr_pos; return imc(c)->surrounding != NULL; }
gboolean gtk_im_context_delete_surrounding(GtkIMContext *c, gint offset, gint n_chars) { (void)c; (void)offset; (void)n_chars; return FALSE; }
void gtk_im_context_simple_add_table(GtkIMContextSimple *c, guint16 *data, gint max_seq_len, gint n_seqs) { (void)data; (void)max_seq_len; (void)n_seqs; if (c) imc(c)->tables = g_list_append(imc(c)->tables, data); }
void gtk_im_context_simple_add_compose_file(GtkIMContextSimple *c, const gchar *f) { (void)c; (void)f; }
const gchar *gtk_im_multicontext_get_context_id(GtkIMContext *c) { (void)c; return NULL; }
void gtk_im_multicontext_set_context_id(GtkIMContext *c, const gchar *id) { (void)c; (void)id; }
void gtk_im_multicontext_append_menuitems(GtkIMContext *c, gpointer box) { (void)c; (void)box; }

/* About dialog */
GType gtk_about_dialog_get_type(void) { return 0x4220; }
gchar **gtk_about_dialog_get_artists(GtkAboutDialog *a) { GtkWidget *w = SB(a); return w ? w->r42_ab_artists : NULL; }
void gtk_about_dialog_set_artists(GtkAboutDialog *a, const gchar **v) { GtkWidget *w = SB(a); if (w) set_strv(&w->r42_ab_artists, v); }
gchar **gtk_about_dialog_get_authors(GtkAboutDialog *a) { GtkWidget *w = SB(a); return w ? w->r42_ab_authors : NULL; }
gchar **gtk_about_dialog_get_documenters(GtkAboutDialog *a) { GtkWidget *w = SB(a); return w ? w->r42_ab_doc : NULL; }
void gtk_about_dialog_set_documenters(GtkAboutDialog *a, const gchar **v) { GtkWidget *w = SB(a); if (w) set_strv(&w->r42_ab_doc, v); }
const gchar *gtk_about_dialog_get_translator_credits(GtkAboutDialog *a) { GtkWidget *w = SB(a); return w && w->r42_ab_trans ? w->r42_ab_trans[0] : NULL; }
void gtk_about_dialog_set_translator_credits(GtkAboutDialog *a, const gchar *t) { GtkWidget *w = SB(a); if (w) set_strv(&w->r42_ab_trans, (const gchar *[]) { t, NULL }); }
void gtk_about_dialog_add_credit_section(GtkAboutDialog *a, const gchar *name, const gchar **people) { (void)a; (void)name; (void)people; }
GtkLicense gtk_about_dialog_get_license_type(GtkAboutDialog *a) { GtkWidget *w = SB(a); return w ? (GtkLicense)w->r42_ab_license_type : GTK_LICENSE_UNKNOWN; }
void gtk_about_dialog_set_license_type(GtkAboutDialog *a, GtkLicense l) { GtkWidget *w = SB(a); if (w) w->r42_ab_license_type = l; }
gpointer gtk_about_dialog_get_logo(GtkAboutDialog *a) { GtkWidget *w = SB(a); return w ? w->r42_ab_logo : NULL; }
void gtk_about_dialog_set_logo(GtkAboutDialog *a, gpointer pb) { GtkWidget *w = SB(a); if (w) w->r42_ab_logo = pb; }
const gchar *gtk_about_dialog_get_logo_icon_name(GtkAboutDialog *a) { GtkWidget *w = SB(a); return w ? w->r42_ab_logo_icon : NULL; }

/* Editable */
GType gtk_editable_get_type(void) { return 0x4230; }
static GtkWidget *ED(gpointer p) { return (GtkWidget *)p; }
static GtkWidget *edw(gpointer p) { return (GtkWidget *)p; }
void gtk_editable_insert_text(GtkEditable *e, const gchar *text, gint len, gint *pos) { GtkWidget *w = edw(e); if (!w || !text) return; int tl = len < 0 ? (int)strlen(text) : len; const char *old = w->r42_editable_text ? w->r42_editable_text : ""; int ol = (int)strlen(old); if (!pos) return; int at = *pos < 0 ? 0 : (*pos > ol ? ol : *pos); char *nw = g_malloc((size_t)(ol + tl + 1)); memcpy(nw, old, (size_t)at); memcpy(nw + at, text, (size_t)tl); memcpy(nw + at + tl, old + at, (size_t)(ol - at + 1)); g_free(w->r42_editable_text); w->r42_editable_text = nw; *pos = at + tl; }
void gtk_editable_delete_text(GtkEditable *e, gint start, gint end) { GtkWidget *w = edw(e); if (!w || !w->r42_editable_text) return; int l = (int)strlen(w->r42_editable_text); if (start < 0) start = 0; if (end < 0 || end > l) end = l; if (start >= end) return; memmove(w->r42_editable_text + start, w->r42_editable_text + end, (size_t)(l - end + 1)); }
gchar *gtk_editable_get_chars(GtkEditable *e, gint start, gint end) { GtkWidget *w = edw(e); const char *t = (w && w->r42_editable_text) ? w->r42_editable_text : ""; int l = (int)strlen(t); if (start < 0) start = 0; if (end < 0 || end > l) end = l; if (start > end) start = end; char *r = g_malloc((size_t)(end - start + 1)); memcpy(r, t + start, (size_t)(end - start)); r[end - start] = 0; return r; }
void gtk_editable_set_position(GtkEditable *e, gint pos) { GtkWidget *w = edw(e); if (w) w->r42_edit_cursor = pos; }
gint gtk_editable_get_position(GtkEditable *e) { GtkWidget *w = edw(e); return w ? w->r42_edit_cursor : 0; }
void gtk_editable_select_region(GtkEditable *e, gint start, gint end) { GtkWidget *w = edw(e); if (w) { w->r42_sel_start = start; w->r42_sel_end = end; } }
gboolean gtk_editable_get_selection_bounds(GtkEditable *e, gint *start, gint *end) { GtkWidget *w = edw(e); if (start) *start = w ? w->r42_sel_start : 0; if (end) *end = w ? w->r42_sel_end : 0; return w && w->r42_sel_start != w->r42_sel_end; }
void gtk_editable_cut_clipboard(GtkEditable *e) { (void)e; }
void gtk_editable_copy_clipboard(GtkEditable *e) { (void)e; }
void gtk_editable_paste_clipboard(GtkEditable *e) { (void)e; }
void gtk_editable_delete_selection(GtkEditable *e) { gtk_editable_delete_text(e, -1, -1); }
gboolean gtk_editable_get_editable(GtkEditable *e) { GtkWidget *w = edw(e); return w && w->r42_editable; }
