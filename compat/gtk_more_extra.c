/* Round 48: actionable, image setters, viewport */
#include "gtk_internal.h"
#include <string.h>
static GtkWidget *MW(gpointer p) { return (GtkWidget *)p; }
GType gtk_actionable_get_type(void) { return 0x4801; }
void gtk_actionable_set_action_name(GtkActionable *a, const gchar *name) { GtkWidget *w = MW(a); if (w) { g_free(w->r48_action_name); w->r48_action_name = g_strdup(name); } }
const gchar *gtk_actionable_get_action_name(GtkActionable *a) { GtkWidget *w = MW(a); return w ? w->r48_action_name : NULL; }
void gtk_actionable_set_action_target_value(GtkActionable *a, GVariant *v) { GtkWidget *w = MW(a); if (w) w->r48_target = v; }
GVariant *gtk_actionable_get_action_target_value(GtkActionable *a) { GtkWidget *w = MW(a); return w ? (GVariant *)w->r48_target : NULL; }
void gtk_actionable_set_action_target(GtkActionable *a, const gchar *fmt, ...) { (void)fmt; GtkWidget *w = MW(a); if (w) { g_free(w->r48_action_name); w->r48_action_name = g_strdup(fmt ? fmt : ""); } }
void gtk_actionable_set_detailed_action_name(GtkActionable *a, const gchar *name) { gtk_actionable_set_action_name(a, name); }
void gtk_image_set_from_pixbuf(GtkImage *im, GdkPixbuf *pb) { GtkWidget *w = MW(im); if (w) { w->img_storage = 1; w->img_pixbuf = pb; } }
void gtk_image_set_from_animation(GtkImage *im, GdkPixbufAnimation *an) { GtkWidget *w = MW(im); if (w) { w->img_storage = 5; w->img_anim = an; } }
void gtk_image_set_from_icon_set(GtkImage *im, GtkIconSet *set, GtkIconSize sz) { (void)sz; GtkWidget *w = MW(im); if (w) { w->img_storage = 6; w->img_icon_set = set; } }
void gtk_image_set_from_gicon(GtkImage *im, GIcon *gi, GtkIconSize sz) { (void)sz; GtkWidget *w = MW(im); if (w) { w->img_storage = 4; w->img_gicon = gi; } }
void gtk_image_set_from_stock(GtkImage *im, const gchar *id, GtkIconSize sz) { (void)sz; GtkWidget *w = MW(im); if (w) { w->img_storage = 2; g_free(w->icon_name); w->icon_name = g_strdup(id); } }
void gtk_image_set_from_resource(GtkImage *im, const gchar *path) { gtk_image_set_from_file(im, path); }
void gtk_image_set_from_surface(GtkImage *im, cairo_surface_t *surf) { GtkWidget *w = MW(im); if (w) { w->img_storage = 7; w->img_surface = surf; } }
GType gtk_viewport_get_type(void) { return 0x4802; }
void gtk_viewport_set_hadjustment(GtkViewport *v, GtkAdjustment *a) { GtkWidget *w = MW(v); if (w) w->r48_vhadj = a; }
GtkAdjustment *gtk_viewport_get_hadjustment(GtkViewport *v) { GtkWidget *w = MW(v); return w ? (GtkAdjustment *)w->r48_vhadj : NULL; }
void gtk_viewport_set_vadjustment(GtkViewport *v, GtkAdjustment *a) { GtkWidget *w = MW(v); if (w) w->r48_vadj = a; }
GtkAdjustment *gtk_viewport_get_vadjustment(GtkViewport *v) { GtkWidget *w = MW(v); return w ? (GtkAdjustment *)w->r48_vadj : NULL; }
GdkWindow *gtk_viewport_get_bin_window(GtkViewport *v) { (void)v; return NULL; }
GdkWindow *gtk_viewport_get_view_window(GtkViewport *v) { (void)v; return NULL; }

/* Round 49: fix declared-but-unimplemented symbols */
void gtk_entry_set_max_length(GtkEntry *entry, gint max) { GtkWidget *w = MW(entry); if (w) w->r49_mlen = max; }
gint gtk_entry_get_max_length(GtkEntry *entry) { GtkWidget *w = MW(entry); return w ? w->r49_mlen : 0; }
void gtk_widget_add_accelerator(GtkWidget *widget, const gchar *signal, GtkAccelGroup *group, guint key, guint mods, guint flags) { (void)widget; (void)signal; (void)group; (void)key; (void)mods; (void)flags; }
