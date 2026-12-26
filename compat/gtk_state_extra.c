/* Round 50: version/global getters, GtkSettings storage, CSS sections, style provider */
#include "gtk_internal.h"
#include <string.h>
#include <stdlib.h>
typedef struct OkSetProp { char *name; int kind; double d; long l; char *s; } OkSetProp;
struct _GtkSettings { GObject parent_instance; GList *props; };
typedef struct OkCompatCssSection { int type, refs; unsigned start_line, start_pos, end_line, end_pos; void *file; struct OkCompatCssSection *parent; } OkCompatCssSection;
static GtkSettings *g_settings;
guint gtk_get_major_version(void) { return 3; }
guint gtk_get_minor_version(void) { return 24; }
guint gtk_get_micro_version(void) { return 41; }
guint gtk_get_binary_age(void) { return 0; }
guint gtk_get_interface_age(void) { return 0; }
guint gtk_get_debug_flags(void) { return 0; }
GdkEvent *gtk_get_current_event(void) { return NULL; }
GdkDevice *gtk_get_current_event_device(void) { return NULL; }
gboolean gtk_get_current_event_state(GdkModifierType *state) { if (state) *state = 0; return FALSE; }
guint32 gtk_get_current_event_time(void) { return 0; }
PangoLanguage *gtk_get_default_language(void) { return NULL; }
GtkTextDirection gtk_get_locale_direction(void) { return GTK_TEXT_DIR_LTR; }
GOptionGroup *gtk_get_option_group(gboolean open) { (void)open; static int dummy; return (GOptionGroup *)&dummy; }

GType gtk_settings_get_type(void) { return 0x5001; }
GtkSettings *gtk_settings_get_default(void) { if (!g_settings) { g_settings = g_new0(GtkSettings, 1); g_settings->parent_instance.type_tag = 0x5001; } return g_settings; }
GtkSettings *gtk_settings_get_for_screen(GdkScreen *s) { (void)s; return gtk_settings_get_default(); }
static OkSetProp *sp_find(GtkSettings *s, const char *name, int create) { if (!s || !name) return NULL; for (GList *l = s->props; l; l = l->next) { OkSetProp *p = l->data; if (g_strcmp0(p->name, name) == 0) return p; } if (!create) return NULL; OkSetProp *p = g_new0(OkSetProp, 1); p->name = g_strdup(name); s->props = g_list_append(s->props, p); return p; }
void gtk_settings_reset_property(GtkSettings *s, const gchar *name) { OkSetProp *p = sp_find(s, name, 0); if (p) { g_free(p->s); p->s = NULL; p->d = 0; p->l = 0; p->kind = 0; } }
void gtk_settings_set_double_property(GtkSettings *s, const gchar *name, gdouble v, const gchar *origin) { (void)origin; OkSetProp *p = sp_find(s, name, 1); if (p) { p->kind = 1; p->d = v; } }
void gtk_settings_set_long_property(GtkSettings *s, const gchar *name, glong v, const gchar *origin) { (void)origin; OkSetProp *p = sp_find(s, name, 1); if (p) { p->kind = 2; p->l = v; } }
void gtk_settings_set_string_property(GtkSettings *s, const gchar *name, const gchar *v, const gchar *origin) { (void)origin; OkSetProp *p = sp_find(s, name, 1); if (p) { p->kind = 3; g_free(p->s); p->s = g_strdup(v); } }
void gtk_settings_set_property_value(GtkSettings *s, const gchar *name, const GtkSettingsValue *v) { (void)s; (void)name; (void)v; }
void gtk_settings_install_property(GParamSpec *pspec) { (void)pspec; }
void gtk_settings_install_property_parser(GParamSpec *pspec, GtkRcPropertyParser parser) { (void)pspec; (void)parser; }

GType gtk_css_section_get_type(void) { return 0x5010; }
GtkCssSection *gtk_css_section_ref(GtkCssSection *sec) { OkCompatCssSection *c = (OkCompatCssSection *)sec; if (c) c->refs++; return sec; }
void gtk_css_section_unref(GtkCssSection *sec) { OkCompatCssSection *c = (OkCompatCssSection *)sec; if (c && --c->refs <= 0) g_free(c); }
guint gtk_css_section_get_start_line(const GtkCssSection *sec) { return sec ? ((OkCompatCssSection *)sec)->start_line : 0; }
guint gtk_css_section_get_start_position(const GtkCssSection *sec) { return sec ? ((OkCompatCssSection *)sec)->start_pos : 0; }
guint gtk_css_section_get_end_line(const GtkCssSection *sec) { return sec ? ((OkCompatCssSection *)sec)->end_line : 0; }
guint gtk_css_section_get_end_position(const GtkCssSection *sec) { return sec ? ((OkCompatCssSection *)sec)->end_pos : 0; }
GFile *gtk_css_section_get_file(const GtkCssSection *sec) { return sec ? (GFile *)((OkCompatCssSection *)sec)->file : NULL; }
GtkCssSection *gtk_css_section_get_parent(const GtkCssSection *sec) { return sec ? (GtkCssSection *)((OkCompatCssSection *)sec)->parent : NULL; }
GtkCssSectionType gtk_css_section_get_section_type(const GtkCssSection *sec) { return sec ? (GtkCssSectionType)((OkCompatCssSection *)sec)->type : 0; }

GType gtk_style_provider_get_type(void) { return 0x5020; }
GtkIconFactory *gtk_style_provider_get_icon_factory(GtkStyleProvider *p, GtkWidgetPath *path) { (void)p; (void)path; return NULL; }
GtkStyleProperties *gtk_style_provider_get_style(GtkStyleProvider *p, GtkWidgetPath *path) { (void)p; (void)path; return NULL; }
gboolean gtk_style_provider_get_style_property(GtkStyleProvider *p, GtkWidgetPath *path, GtkStateFlags st, GParamSpec *pspec, GValue *v) { (void)p; (void)path; (void)st; (void)pspec; (void)v; return FALSE; }
