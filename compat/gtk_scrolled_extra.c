/* Round 29: GtkScrolledWindow extras */
#include "gtk_internal.h"
GType gtk_scrolled_window_get_type(void) { return 0x2901; }
void gtk_scrolled_window_add_with_viewport(GtkScrolledWindow *sw, GtkWidget *child) { if (sw && child) gtk_container_add(GTK_CONTAINER(sw), child); }
void gtk_scrolled_window_get_policy(GtkScrolledWindow *sw, GtkPolicyType *h, GtkPolicyType *v) { GtkWidget *w = (GtkWidget *)sw; if (h) *h = w ? w->sw_hpol : GTK_POLICY_AUTOMATIC; if (v) *v = w ? w->sw_vpol : GTK_POLICY_AUTOMATIC; }
GtkShadowType gtk_scrolled_window_get_shadow_type(GtkScrolledWindow *sw) { GtkWidget *w = (GtkWidget *)sw; return w ? (GtkShadowType)w->sw_shadow : GTK_SHADOW_NONE; }
gint gtk_scrolled_window_get_min_content_height(GtkScrolledWindow *sw) { GtkWidget *w = (GtkWidget *)sw; return w ? w->sw_minh : 0; }
gint gtk_scrolled_window_get_min_content_width(GtkScrolledWindow *sw) { GtkWidget *w = (GtkWidget *)sw; return w ? w->sw_minw : 0; }
void gtk_scrolled_window_set_max_content_height(GtkScrolledWindow *sw, gint h) { GtkWidget *w = (GtkWidget *)sw; if (w) w->sw_maxh = h; }
gint gtk_scrolled_window_get_max_content_height(GtkScrolledWindow *sw) { GtkWidget *w = (GtkWidget *)sw; return w ? w->sw_maxh : 0; }
void gtk_scrolled_window_set_max_content_width(GtkScrolledWindow *sw, gint w0) { GtkWidget *w = (GtkWidget *)sw; if (w) w->sw_maxw = w0; }
gint gtk_scrolled_window_get_max_content_width(GtkScrolledWindow *sw) { GtkWidget *w = (GtkWidget *)sw; return w ? w->sw_maxw : 0; }
GtkAdjustment *gtk_scrolled_window_get_hadjustment(GtkScrolledWindow *sw) { GtkWidget *w = (GtkWidget *)sw; return w ? w->sw_hadj : NULL; }
GtkAdjustment *gtk_scrolled_window_get_vadjustment(GtkScrolledWindow *sw) { GtkWidget *w = (GtkWidget *)sw; return w ? w->sw_vadj : NULL; }
void gtk_scrolled_window_set_hadjustment(GtkScrolledWindow *sw, GtkAdjustment *a) { GtkWidget *w = (GtkWidget *)sw; if (w) w->sw_hadj = a; }
void gtk_scrolled_window_set_vadjustment(GtkScrolledWindow *sw, GtkAdjustment *a) { GtkWidget *w = (GtkWidget *)sw; if (w) w->sw_vadj = a; }
GtkWidget *gtk_scrolled_window_get_hscrollbar(GtkScrolledWindow *sw) { GtkWidget *w = (GtkWidget *)sw; return w ? w->sw_hscroll : NULL; }
GtkWidget *gtk_scrolled_window_get_vscrollbar(GtkScrolledWindow *sw) { GtkWidget *w = (GtkWidget *)sw; return w ? w->sw_vscroll : NULL; }
void gtk_scrolled_window_set_placement(GtkScrolledWindow *sw, GtkCornerType p) { GtkWidget *w = (GtkWidget *)sw; if (w) w->sw_placement = (int)p; }
void gtk_scrolled_window_unset_placement(GtkScrolledWindow *sw) { GtkWidget *w = (GtkWidget *)sw; if (w) w->sw_placement = GTK_CORNER_TOP_LEFT; }
GtkCornerType gtk_scrolled_window_get_placement(GtkScrolledWindow *sw) { GtkWidget *w = (GtkWidget *)sw; return w ? (GtkCornerType)w->sw_placement : GTK_CORNER_TOP_LEFT; }
void gtk_scrolled_window_set_kinetic_scrolling(GtkScrolledWindow *sw, gboolean k) { GtkWidget *w = (GtkWidget *)sw; if (w) w->sw_kinetic = k ? 1 : 0; }
gboolean gtk_scrolled_window_get_kinetic_scrolling(GtkScrolledWindow *sw) { GtkWidget *w = (GtkWidget *)sw; return w && w->sw_kinetic; }
void gtk_scrolled_window_set_overlay_scrolling(GtkScrolledWindow *sw, gboolean o) { GtkWidget *w = (GtkWidget *)sw; if (w) w->sw_overlay = o ? 1 : 0; }
gboolean gtk_scrolled_window_get_overlay_scrolling(GtkScrolledWindow *sw) { GtkWidget *w = (GtkWidget *)sw; return w && w->sw_overlay; }
void gtk_scrolled_window_set_capture_button_press(GtkScrolledWindow *sw, gboolean c) { GtkWidget *w = (GtkWidget *)sw; if (w) w->sw_capture = c ? 1 : 0; }
gboolean gtk_scrolled_window_get_capture_button_press(GtkScrolledWindow *sw) { GtkWidget *w = (GtkWidget *)sw; return w && w->sw_capture; }
void gtk_scrolled_window_set_propagate_natural_height(GtkScrolledWindow *sw, gboolean p) { GtkWidget *w = (GtkWidget *)sw; if (w) w->sw_proph = p ? 1 : 0; }
gboolean gtk_scrolled_window_get_propagate_natural_height(GtkScrolledWindow *sw) { GtkWidget *w = (GtkWidget *)sw; return w && w->sw_proph; }
void gtk_scrolled_window_set_propagate_natural_width(GtkScrolledWindow *sw, gboolean p) { GtkWidget *w = (GtkWidget *)sw; if (w) w->sw_propw = p ? 1 : 0; }
gboolean gtk_scrolled_window_get_propagate_natural_width(GtkScrolledWindow *sw) { GtkWidget *w = (GtkWidget *)sw; return w && w->sw_propw; }
