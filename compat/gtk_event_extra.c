/* Round 44: event controllers */
#include "gtk_internal.h"
struct _GtkEventController { int kind; GtkWidget *widget; GtkPropagationPhase phase; GtkEventControllerScrollFlags flags; GtkIMContext *im; };
GType gtk_event_controller_get_type(void) { return 0x4401; }
GType gtk_event_controller_motion_get_type(void) { return 0x4402; }
GType gtk_event_controller_scroll_get_type(void) { return 0x4403; }
static GtkEventController *ec_new(int kind, GtkWidget *w) { GtkEventController *c = g_new0(GtkEventController, 1); c->kind = kind; c->widget = w; c->phase = GTK_PHASE_BUBBLE; return c; }
GtkEventController *gtk_event_controller_key_new(GtkWidget *widget) { GtkEventController *c = ec_new(1, widget); if (c) { GtkIMContext *im = gtk_im_context_simple_new(); c->im = im; if (widget) widget->r44_ec = c; } return c; }
GtkEventController *gtk_event_controller_motion_new(GtkWidget *widget) { GtkEventController *c = ec_new(2, widget); if (c && widget) widget->r44_ec = c; return c; }
GtkEventController *gtk_event_controller_scroll_new(GtkWidget *widget, GtkEventControllerScrollFlags flags) { GtkEventController *c = ec_new(3, widget); if (c) { c->flags = flags; if (widget) widget->r44_ec = c; } return c; }
GtkWidget *gtk_event_controller_get_widget(GtkEventController *c) { return c ? c->widget : NULL; }
GtkPropagationPhase gtk_event_controller_get_propagation_phase(GtkEventController *c) { return c ? c->phase : GTK_PHASE_NONE; }
void gtk_event_controller_set_propagation_phase(GtkEventController *c, GtkPropagationPhase p) { if (c) c->phase = p; }
void gtk_event_controller_reset(GtkEventController *c) { if (c) c->kind = c->kind; }
gboolean gtk_event_controller_handle_event(GtkEventController *c, const GdkEvent *ev) { (void)c; (void)ev; return FALSE; }
gboolean gtk_event_controller_key_forward(GtkEventControllerKey *c, GtkWidget *w) { (void)c; (void)w; return FALSE; }
guint gtk_event_controller_key_get_group(GtkEventControllerKey *c) { (void)c; return 0; }
GtkIMContext *gtk_event_controller_key_get_im_context(GtkEventControllerKey *c) { return c ? c->im : NULL; }
void gtk_event_controller_key_set_im_context(GtkEventControllerKey *c, GtkIMContext *im) { if (c) c->im = im; }
GtkEventControllerScrollFlags gtk_event_controller_scroll_get_flags(GtkEventControllerScroll *c) { return c ? c->flags : 0; }
void gtk_event_controller_scroll_set_flags(GtkEventControllerScroll *c, GtkEventControllerScrollFlags f) { if (c) c->flags = f; }
