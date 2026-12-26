/* Round 31: GtkFontChooser and GtkPaperSize */
#include "gtk_internal.h"
#include <string.h>
#include <strings.h>
#include <stdlib.h>

GType gtk_font_chooser_get_type(void) { return 0x3101; }
GType gtk_font_button_get_type(void) { return 0x3102; }
GType gtk_font_chooser_widget_get_type(void) { return 0x3103; }
GType gtk_font_chooser_dialog_get_type(void) { return 0x3104; }
GtkWidget *gtk_font_chooser_widget_new(void) { return gtk_font_button_new(); }
GtkWidget *gtk_font_chooser_dialog_new(const gchar *title, GtkWindow *parent) {
    GtkWidget *w = gtk_dialog_new();
    if (w) { g_free(w->text); w->text = g_strdup(title ? title : ""); }
    (void)parent; return w;
}
gchar *gtk_font_chooser_get_font(GtkFontChooser *chooser) { GtkWidget *w = (GtkWidget *)chooser; return g_strdup(w && w->font_name ? w->font_name : "Sans 10"); }
void gtk_font_chooser_set_font(GtkFontChooser *chooser, const gchar *fontname) { GtkWidget *w = (GtkWidget *)chooser; if (w) { g_free(w->font_name); w->font_name = g_strdup(fontname ? fontname : "Sans 10"); } }
PangoFontDescription *gtk_font_chooser_get_font_desc(GtkFontChooser *chooser) { (void)chooser; return NULL; }
void gtk_font_chooser_set_font_desc(GtkFontChooser *chooser, const PangoFontDescription *desc) { (void)chooser; (void)desc; }
gchar *gtk_font_chooser_get_font_family(GtkFontChooser *chooser) { GtkWidget *w = (GtkWidget *)chooser; const char *s = w && w->font_name ? w->font_name : "Sans 10"; const char *sp = strchr(s, ' '); return sp ? g_strndup(s, (gsize)(sp - s)) : g_strdup(s); }
gchar *gtk_font_chooser_get_font_face(GtkFontChooser *chooser) { (void)chooser; return NULL; }
gchar *gtk_font_chooser_get_font_features(GtkFontChooser *chooser) { (void)chooser; return NULL; }
gint gtk_font_chooser_get_font_size(GtkFontChooser *chooser) { GtkWidget *w = (GtkWidget *)chooser; const char *s = w && w->font_name ? w->font_name : ""; const char *sp = strrchr(s, ' '); return sp ? atoi(sp + 1) : 10; }
PangoFontMap *gtk_font_chooser_get_font_map(GtkFontChooser *chooser) { (void)chooser; return NULL; }
void gtk_font_chooser_set_font_map(GtkFontChooser *chooser, PangoFontMap *font_map) { (void)chooser; (void)font_map; }
gchar *gtk_font_chooser_get_language(GtkFontChooser *chooser) { GtkWidget *w = (GtkWidget *)chooser; return w ? g_strdup(w->fc_language ? w->fc_language : "C") : NULL; }
void gtk_font_chooser_set_language(GtkFontChooser *chooser, const gchar *language) { GtkWidget *w = (GtkWidget *)chooser; if (w) { g_free(w->fc_language); w->fc_language = g_strdup(language); } }
gint gtk_font_chooser_get_level(GtkFontChooser *chooser) { GtkWidget *w = (GtkWidget *)chooser; return w ? w->fc_level : 0; }
void gtk_font_chooser_set_level(GtkFontChooser *chooser, GtkFontChooserLevel level) { GtkWidget *w = (GtkWidget *)chooser; if (w) w->fc_level = (int)level; }
gchar *gtk_font_chooser_get_preview_text(GtkFontChooser *chooser) { GtkWidget *w = (GtkWidget *)chooser; return g_strdup(w && w->fc_preview_text ? w->fc_preview_text : "The quick brown fox jumps over the lazy dog"); }
void gtk_font_chooser_set_preview_text(GtkFontChooser *chooser, const gchar *text) { GtkWidget *w = (GtkWidget *)chooser; if (w) { g_free(w->fc_preview_text); w->fc_preview_text = g_strdup(text); } }
gboolean gtk_font_chooser_get_show_preview_entry(GtkFontChooser *chooser) { GtkWidget *w = (GtkWidget *)chooser; return w ? (w->fc_show_preview ? TRUE : FALSE) : TRUE; }
void gtk_font_chooser_set_show_preview_entry(GtkFontChooser *chooser, gboolean show_preview_entry) { GtkWidget *w = (GtkWidget *)chooser; if (w) w->fc_show_preview = show_preview_entry ? 1 : 0; }
void gtk_font_chooser_set_filter_func(GtkFontChooser *chooser, gpointer filter, gpointer user_data, gpointer destroy) { (void)destroy; GtkWidget *w = (GtkWidget *)chooser; if (w) { w->fc_filter_func = filter; w->fc_filter_data = user_data; } }

struct _GtkPaperSize { char *name, *display, *ppd; double width, height, top, bottom, left, right; gboolean custom, ipp; };
GType gtk_paper_size_get_type(void) { return 0x3110; }
static GtkPaperSize *ps_new(const char *name, const char *display, double w, double h, gboolean custom, gboolean ipp) { GtkPaperSize *p = g_new0(GtkPaperSize, 1); p->name = g_strdup(name); p->display = g_strdup(display ? display : name); p->width = w; p->height = h; p->top = p->bottom = p->left = p->right = 10.0; p->custom = custom; p->ipp = ipp; return p; }
GtkPaperSize *gtk_paper_size_new(const gchar *name) { if (!name) return ps_new("A4", "A4", 210, 297, FALSE, FALSE); if (strcasecmp(name, "A3") == 0) return ps_new("A3", "A3", 297, 420, FALSE, FALSE); if (strcasecmp(name, "Letter") == 0) return ps_new("na_letter", "Letter", 215.9, 279.4, FALSE, FALSE); if (strcasecmp(name, "A4") == 0) return ps_new("A4", "A4", 210, 297, FALSE, FALSE); return ps_new(name, name, 210, 297, FALSE, FALSE); }
GtkPaperSize *gtk_paper_size_new_custom(const gchar *name, const gchar *display_name, gdouble w, gdouble h, GtkUnit unit) { if (unit == GTK_UNIT_INCH) { w *= 25.4; h *= 25.4; } else if (unit == GTK_UNIT_POINTS) { w = w * 25.4 / 72.0; h = h * 25.4 / 72.0; } return ps_new(name ? name : "custom", display_name ? display_name : name, w, h, TRUE, FALSE); }
GtkPaperSize *gtk_paper_size_new_from_ppd(const gchar *ppd_name, const gchar *ppd_display_name, gdouble w, gdouble h) { GtkPaperSize *p = ps_new(ppd_name ? ppd_name : "ppd", ppd_display_name ? ppd_display_name : ppd_name, w * 25.4 / 72.0, h * 25.4 / 72.0, FALSE, FALSE); p->ppd = g_strdup(ppd_name); return p; }
GtkPaperSize *gtk_paper_size_new_from_ipp(const gchar *ipp_name, gdouble w, gdouble h) { return ps_new(ipp_name ? ipp_name : "ipp", ipp_name, w, h, FALSE, TRUE); }
GtkPaperSize *gtk_paper_size_new_from_key_file(gpointer key_file, const gchar *group, GError **error) { (void)key_file; (void)group; if (error) *error = NULL; return gtk_paper_size_new("A4"); }
GtkPaperSize *gtk_paper_size_new_from_gvariant(gpointer variant) { (void)variant; return gtk_paper_size_new("A4"); }
GtkPaperSize *gtk_paper_size_copy(GtkPaperSize *src) { if (!src) return NULL; GtkPaperSize *p = g_new0(GtkPaperSize, 1); *p = *src; p->name = g_strdup(src->name); p->display = g_strdup(src->display); p->ppd = g_strdup(src->ppd); return p; }
void gtk_paper_size_free(GtkPaperSize *p) { if (!p) return; g_free(p->name); g_free(p->display); g_free(p->ppd); g_free(p); }
gchar *gtk_paper_size_get_name(GtkPaperSize *p) { return p ? p->name : NULL; }
gchar *gtk_paper_size_get_display_name(GtkPaperSize *p) { return p ? p->display : NULL; }
gchar *gtk_paper_size_get_ppd_name(GtkPaperSize *p) { return p ? p->ppd : NULL; }
gdouble gtk_paper_size_get_width(GtkPaperSize *p, GtkUnit u) { if (!p) return 0; if (u == GTK_UNIT_INCH) return p->width / 25.4; if (u == GTK_UNIT_POINTS) return p->width * 72.0 / 25.4; return p->width; }
gdouble gtk_paper_size_get_height(GtkPaperSize *p, GtkUnit u) { if (!p) return 0; if (u == GTK_UNIT_INCH) return p->height / 25.4; if (u == GTK_UNIT_POINTS) return p->height * 72.0 / 25.4; return p->height; }
gboolean gtk_paper_size_is_custom(GtkPaperSize *p) { return p && p->custom; }
gboolean gtk_paper_size_is_ipp(GtkPaperSize *p) { return p && p->ipp; }
void gtk_paper_size_set_size(GtkPaperSize *p, gdouble w, gdouble h, GtkUnit u) { if (!p) return; if (u == GTK_UNIT_INCH) { w *= 25.4; h *= 25.4; } else if (u == GTK_UNIT_POINTS) { w = w * 25.4 / 72.0; h = h * 25.4 / 72.0; } p->width = w; p->height = h; }
double gtk_paper_size_get_default_top_margin(GtkPaperSize *p, GtkUnit u) { return p ? (u == GTK_UNIT_INCH ? p->top / 25.4 : u == GTK_UNIT_POINTS ? p->top * 72.0 / 25.4 : p->top) : 0; }
double gtk_paper_size_get_default_bottom_margin(GtkPaperSize *p, GtkUnit u) { return p ? (u == GTK_UNIT_INCH ? p->bottom / 25.4 : u == GTK_UNIT_POINTS ? p->bottom * 72.0 / 25.4 : p->bottom) : 0; }
double gtk_paper_size_get_default_left_margin(GtkPaperSize *p, GtkUnit u) { return p ? (u == GTK_UNIT_INCH ? p->left / 25.4 : u == GTK_UNIT_POINTS ? p->left * 72.0 / 25.4 : p->left) : 0; }
double gtk_paper_size_get_default_right_margin(GtkPaperSize *p, GtkUnit u) { return p ? (u == GTK_UNIT_INCH ? p->right / 25.4 : u == GTK_UNIT_POINTS ? p->right * 72.0 / 25.4 : p->right) : 0; }
const gchar *gtk_paper_size_get_default(void) { return "A4"; }
gboolean gtk_paper_size_is_equal(GtkPaperSize *a, GtkPaperSize *b) { if (!a || !b) return FALSE; double e = 0.01; return a->width >= b->width - e && a->width <= b->width + e && a->height >= b->height - e && a->height <= b->height + e; }
GList *gtk_paper_size_get_paper_sizes(gboolean include_custom) { (void)include_custom; GList *l = NULL; l = g_list_append(l, gtk_paper_size_new("A4")); l = g_list_append(l, gtk_paper_size_new("A3")); l = g_list_append(l, gtk_paper_size_new("Letter")); return l; }
gboolean gtk_paper_size_to_key_file(GtkPaperSize *p, gpointer f, const gchar *group) { (void)p; (void)f; (void)group; return TRUE; }
gpointer gtk_paper_size_to_gvariant(GtkPaperSize *p) { (void)p; return NULL; }
