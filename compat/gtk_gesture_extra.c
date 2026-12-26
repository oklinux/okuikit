/* Round 17: gesture family */
#include "gtk_internal.h"
#include <string.h>

typedef struct _GtkGesture {
    GObject parent_instance;
    GtkWidget *widget;
    GdkWindow *window;
    gpointer device;
    gpointer group;
    gpointer seq;
    GdkEvent *last_event;
    gint state, subtype, n_active;
    gboolean recognized, exclusive, touch_only;
    gint button, group_id;
    gdouble start_x, start_y, offset_x, offset_y;
    gdouble angle, scale, dx, dy;
    GdkOrientation orientation;
    GdkEventSequence *area;
    gint n_area;
} GtkGesture;
static GType gesture_types[8];
static gint gesture_type_ids[8] = {0x1701,0x1702,0x1703,0x1704,0x1705,0x1706,0x1707,0x1708};
GType gtk_gesture_get_type(void) { return 0x1700; }
GType gtk_gesture_single_get_type(void) { return 0x1710; }
GType gtk_gesture_multi_press_get_type(void) { return 0x1711; }
GType gtk_gesture_drag_get_type(void) { return 0x1712; }
GType gtk_gesture_long_press_get_type(void) { return 0x1713; }
GType gtk_gesture_pan_get_type(void) { return 0x1714; }
GType gtk_gesture_rotate_get_type(void) { return 0x1715; }
GType gtk_gesture_swipe_get_type(void) { return 0x1716; }
GType gtk_gesture_zoom_get_type(void) { return 0x1717; }
GType gtk_gesture_stylus_get_type(void) { return 0x1718; }
static GtkGesture *gesture_alloc(int sub) {
    GtkGesture *g = g_malloc0(sizeof(GtkGesture)); g->subtype = sub; g->state = 1; g->exclusive = TRUE; g->scale = 1.0; g->angle = 0.0;
    if (sub >= 1 && sub <= 7) gesture_types[sub] = gtk_gesture_get_type() + (GType)sub * 0x10;
    return g;
}
static void gesture_set_widget(GtkGesture *g, GtkWidget *w) { if (g) { g->widget = w; g->window = w ? gtk_widget_get_window(w) : NULL; } }
GtkGesture *gtk_gesture_drag_new(GtkWidget *widget) { GtkGesture *g = gesture_alloc(3); gesture_set_widget(g, widget); return g; }
GtkGesture *gtk_gesture_long_press_new(GtkWidget *widget) { GtkGesture *g = gesture_alloc(4); gesture_set_widget(g, widget); return g; }
GtkGesture *gtk_gesture_multi_press_new(GtkWidget *widget) { GtkGesture *g = gesture_alloc(2); gesture_set_widget(g, widget); return g; }
GtkGesture *gtk_gesture_pan_new(GtkWidget *widget, GdkOrientation o) { GtkGesture *g = gesture_alloc(5); gesture_set_widget(g, widget); g->orientation = o; return g; }
GtkGesture *gtk_gesture_rotate_new(GtkWidget *widget) { GtkGesture *g = gesture_alloc(6); gesture_set_widget(g, widget); return g; }
GtkGesture *gtk_gesture_swipe_new(GtkWidget *widget) { GtkGesture *g = gesture_alloc(7); gesture_set_widget(g, widget); return g; }
GtkGesture *gtk_gesture_zoom_new(GtkWidget *widget) { GtkGesture *g = gesture_alloc(1); gesture_set_widget(g, widget); return g; }
GtkGesture *gtk_gesture_stylus_new(GtkWidget *widget) { GtkGesture *g = gesture_alloc(0); gesture_set_widget(g, widget); return g; }
GtkWidget *gtk_gesture_get_widget(GtkGesture *g) { return g ? g->widget : NULL; }
gboolean gtk_gesture_handles_sequence(GtkGesture *g, GdkEventSequence *s) { if (!g) return FALSE; return g->seq == s || (g->seq == NULL && s == NULL); }
gboolean gtk_gesture_is_active(GtkGesture *g) { return g ? g->n_active > 0 : FALSE; }
gboolean gtk_gesture_is_grouped_with(GtkGesture *a, GtkGesture *b) { return a && b && (a == b || a->group == b || b->group == a || (a->group && a->group == b->group)); }
GtkGestureGroup *gtk_gesture_get_group(GtkGesture *g) { return g ? (GtkGestureGroup *)g->group : NULL; }
void gtk_gesture_set_group(GtkGesture *g, GtkGestureGroup *grp) { if (g) g->group = grp; }
void gtk_gesture_group(GtkGesture *lead, GtkGesture *other) { if (lead && other) { other->group = lead; } }
void gtk_gesture_ungroup(GtkGesture *g) { if (g) g->group = NULL; }
GdkWindow *gtk_gesture_get_window(GtkGesture *g) { return g ? g->window : NULL; }
void gtk_gesture_set_window(GtkGesture *g, GdkWindow *w) { if (g) g->window = w; }
gboolean gtk_gesture_set_state(GtkGesture *g, GtkEventSequenceState s) { if (!g) return FALSE; g->state = (int)s; return TRUE; }
GtkEventSequenceState gtk_gesture_get_sequence_state(GtkGesture *g, GdkEventSequence *s) { (void)s; return g ? (GtkEventSequenceState)g->state : GTK_EVENT_SEQUENCE_NONE; }
gboolean gtk_gesture_set_sequence_state(GtkGesture *g, GdkEventSequence *s, GtkEventSequenceState st) { (void)s; if (!g) return FALSE; g->state = (int)st; return TRUE; }
static void gesture_seq_cb(gpointer k, gpointer v, gpointer d) { (void)k; (void)v; GList **l = d; *l = g_list_append(*l, k); }
GList *gtk_gesture_get_sequences(GtkGesture *g) { (void)g; GList *l = NULL; return l; }
GdkEventSequence *gtk_gesture_get_last_updated_sequence(GtkGesture *g) { return g ? g->seq : NULL; }
GdkEvent *gtk_gesture_get_last_event(GtkGesture *g, GdkEventSequence *s) { (void)s; return g ? g->last_event : NULL; }
gboolean gtk_gesture_get_point(GtkGesture *g, GdkEventSequence *s, gdouble *x, gdouble *y) {
    (void)s; if (!g || !g->n_active) return FALSE; if (x) *x = g->dx; if (y) *y = g->dy; return TRUE;
}
GdkDevice *gtk_gesture_get_device(GtkGesture *g) { return g ? (GdkDevice *)g->device : NULL; }
gboolean gtk_gesture_get_bounding_box(GtkGesture *g, GdkRectangle *r) { if (!g || !r || !g->n_active) return FALSE; r->x = 0; r->y = 0; r->width = 1; r->height = 1; return TRUE; }
gboolean gtk_gesture_get_bounding_box_center(GtkGesture *g, gdouble *x, gdouble *y) { if (!g || !g->n_active) return FALSE; if (x) *x = 0.5; if (y) *y = 0.5; return TRUE; }
gboolean gtk_gesture_is_recognized(GtkGesture *g) { return g ? g->recognized : FALSE; }

gint gtk_gesture_single_get_button(GtkGesture *g) { return g ? g->button : 0; }
void gtk_gesture_single_set_button(GtkGesture *g, guint b) { if (g) g->button = (gint)b; }
guint gtk_gesture_single_get_current_button(GtkGesture *g) { return g ? (guint)g->button : 0; }
GdkEventSequence *gtk_gesture_single_get_current_sequence(GtkGesture *g) { return g ? g->seq : NULL; }
gboolean gtk_gesture_single_get_exclusive(GtkGesture *g) { return g ? g->exclusive : TRUE; }
void gtk_gesture_single_set_exclusive(GtkGesture *g, gboolean v) { if (g) g->exclusive = v; }
gboolean gtk_gesture_single_get_touch_only(GtkGesture *g) { return g ? g->touch_only : FALSE; }
void gtk_gesture_single_set_touch_only(GtkGesture *g, gboolean v) { if (g) g->touch_only = v; }

void gtk_gesture_multi_press_get_area(GtkGesture *g, GdkRectangle *r) { if (r) { if (g && g->area) { r->x = 0; r->y = 0; r->width = g->n_area; r->height = g->n_area; } else { r->x = r->y = r->width = r->height = 0; } } }
void gtk_gesture_multi_press_set_area(GtkGesture *g, GdkRectangle *r) { (void)g; (void)r; }

gboolean gtk_gesture_drag_get_start_point(GtkGesture *g, gdouble *x, gdouble *y) { if (!g) return FALSE; if (x) *x = g->start_x; if (y) *y = g->start_y; return g->n_active > 0 || g->offset_x != 0; }
gboolean gtk_gesture_drag_get_offset(GtkGesture *g, gdouble *x, gdouble *y) { if (!g) return FALSE; if (x) *x = g->offset_x; if (y) *y = g->offset_y; return g->n_active > 0 || g->offset_x != 0; }
GdkOrientation gtk_gesture_pan_get_orientation(GtkGesture *g) { return g ? g->orientation : GDK_ORIENTATION_HORIZONTAL; }
void gtk_gesture_pan_set_orientation(GtkGesture *g, GdkOrientation o) { if (g) g->orientation = o; }
gdouble gtk_gesture_rotate_get_angle_delta(GtkGesture *g) { return g ? g->angle : 0.0; }
gboolean gtk_gesture_swipe_get_velocity(GtkGesture *g, gdouble *x, gdouble *y) { if (x) *x = g ? g->offset_x : 0; if (y) *y = g ? g->offset_y : 0; return g && (g->offset_x != 0 || g->offset_y != 0); }
gdouble gtk_gesture_zoom_get_scale_delta(GtkGesture *g) { return g ? g->scale : 1.0; }
gboolean gtk_gesture_stylus_get_axes(GtkGesture *g, GdkEventSequence *s, gdouble **axes) { (void)g; (void)s; if (axes) *axes = NULL; return FALSE; }
gboolean gtk_gesture_stylus_get_axis(GtkGesture *g, GdkEventSequence *s, gint axis, gdouble *v) { (void)g; (void)s; (void)axis; if (v) *v = 0; return FALSE; }
gboolean gtk_gesture_stylus_get_device_tool(GtkGesture *g, gpointer *tool) { (void)g; if (tool) *tool = NULL; return FALSE; }
