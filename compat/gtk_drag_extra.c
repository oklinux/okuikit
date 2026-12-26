/* Round 32: drag and drop source/destination APIs */
#include "gtk_internal.h"
#define OA_DEFAULT (1 << 0)
#define OA_COPY (1 << 1)
#define OA_MOVE (1 << 2)
#define OA_LINK (1 << 3)
struct _GdkDragContext { GtkWidget *source, *dest; GdkDragAction actions, suggested_action, action; guint button; gint start_x, start_y; gpointer data; };
static GtkWidget *dw(gpointer p) { return (GtkWidget *)p; }
static void drag_add_targets(GtkWidget *w, gpointer make) {
    if (!w) return; GtkTargetList *tl = gtk_target_list_new(NULL, 0); if (!tl) return;
    if (make == (gpointer)1) gtk_target_list_add_text_targets(tl, 0);
    else if (make == (gpointer)2) gtk_target_list_add_image_targets(tl, 0, TRUE);
    else if (make == (gpointer)3) gtk_target_list_add_uri_targets(tl, 0);
    if (w->drag_src_targets) gtk_target_list_unref((GtkTargetList *)w->drag_src_targets);
    w->drag_src_targets = tl;
}
void gtk_drag_source_set(GtkWidget *w, GdkModifierType start_button_mask, const GtkTargetEntry *targets, gint n_targets, GdkDragAction actions) { if (!w) return; GtkTargetList *old = w->drag_src_targets; if (old) gtk_target_list_unref(old); w->drag_src_targets = gtk_target_list_new(targets, (guint)(n_targets > 0 ? n_targets : 0)); w->drag_src_actions = actions; w->drag_src_mask = start_button_mask; }
void gtk_drag_source_set_target_list(GtkWidget *w, GtkTargetList *tl) { if (w) w->drag_src_targets = tl; }
GtkTargetList *gtk_drag_source_get_target_list(GtkWidget *w) { return w ? (GtkTargetList *)w->drag_src_targets : NULL; }
void gtk_drag_source_add_text_targets(GtkWidget *w) { drag_add_targets(w, (gpointer)1); }
void gtk_drag_source_add_image_targets(GtkWidget *w) { drag_add_targets(w, (gpointer)2); }
void gtk_drag_source_add_uri_targets(GtkWidget *w) { drag_add_targets(w, (gpointer)3); }
void gtk_drag_source_unset(GtkWidget *w) { if (!w) return; if (w->drag_src_targets) { gtk_target_list_unref((GtkTargetList *)w->drag_src_targets); w->drag_src_targets = NULL; } w->drag_src_actions = 0; w->drag_src_mask = 0; }
void gtk_drag_source_set_icon_pixbuf(GtkWidget *w, GdkPixbuf *p) { (void)w; (void)p; }
void gtk_drag_source_set_icon_stock(GtkWidget *w, const gchar *s) { (void)w; (void)s; }
void gtk_drag_source_set_icon_name(GtkWidget *w, const gchar *s) { (void)w; (void)s; }
void gtk_drag_source_set_icon_gicon(GtkWidget *w, gpointer i) { (void)w; (void)i; }
void gtk_drag_dest_set(GtkWidget *w, GtkDestDefaults flags, const GtkTargetEntry *targets, gint n_targets, GdkDragAction actions) { if (!w) return; GtkTargetList *old = w->drag_dest_targets; if (old) gtk_target_list_unref(old); w->drag_dest_targets = gtk_target_list_new(targets, (guint)(n_targets > 0 ? n_targets : 0)); w->drag_dest_flags = (int)flags; w->drag_dest_actions = actions; }
void gtk_drag_dest_set_target_list(GtkWidget *w, GtkTargetList *tl) { if (w) w->drag_dest_targets = tl; }
GtkTargetList *gtk_drag_dest_get_target_list(GtkWidget *w) { return w ? (GtkTargetList *)w->drag_dest_targets : NULL; }
static void drag_add_dest_targets(GtkWidget *w, int kind) { if (!w) return; GtkTargetList *tl = gtk_target_list_new(NULL, 0); if (!tl) return; if (kind == 1) gtk_target_list_add_text_targets(tl, 0); else if (kind == 2) gtk_target_list_add_image_targets(tl, 0, TRUE); else gtk_target_list_add_uri_targets(tl, 0); if (w->drag_dest_targets) gtk_target_list_unref((GtkTargetList *)w->drag_dest_targets); w->drag_dest_targets = tl; }
void gtk_drag_dest_add_text_targets(GtkWidget *w) { drag_add_dest_targets(w, 1); }
void gtk_drag_dest_add_image_targets(GtkWidget *w) { drag_add_dest_targets(w, 2); }
void gtk_drag_dest_add_uri_targets(GtkWidget *w) { drag_add_dest_targets(w, 3); }
void gtk_drag_dest_unset(GtkWidget *w) { if (!w) return; if (w->drag_dest_targets) { gtk_target_list_unref((GtkTargetList *)w->drag_dest_targets); w->drag_dest_targets = NULL; } w->drag_dest_flags = 0; w->drag_dest_actions = 0; w->drag_dest_track = 0; w->drag_dest_proxy = 0; }
void gtk_drag_dest_set_proxy(GtkWidget *w, gpointer win, gpointer proto, gboolean use_coords) { (void)win; (void)proto; (void)use_coords; if (w) w->drag_dest_proxy = 1; }
void gtk_drag_dest_set_track_motion(GtkWidget *w, gboolean t) { if (w) w->drag_dest_track = t ? 1 : 0; }
gboolean gtk_drag_dest_get_track_motion(GtkWidget *w) { return w && w->drag_dest_track; }
GdkAtom gtk_drag_dest_find_target(GtkWidget *w, GdkDragContext *ctx, GtkTargetList *tl) { (void)ctx; (void)tl; if (!w || !w->drag_dest_targets) return 0; return gdk_atom_intern_static_string("UTF8_STRING"); }
GdkDragContext *gtk_drag_begin(GtkWidget *w, GtkTargetList *tl, GdkDragAction actions, gint button, GdkEvent *ev) { (void)tl; (void)ev; GdkDragContext *c = g_new0(GdkDragContext, 1); c->source = w; c->actions = actions; c->button = (guint)button; return c; }
GdkDragContext *gtk_drag_begin_with_coordinates(GtkWidget *w, GtkTargetList *tl, GdkDragAction actions, gint button, GdkEvent *ev, gint x, gint y) { GdkDragContext *c = gtk_drag_begin(w, tl, actions, button, ev); if (c) { c->start_x = x; c->start_y = y; } return c; }
GtkWidget *gtk_drag_get_source_widget(GdkDragContext *ctx) { return ctx ? ctx->source : NULL; }
void gtk_drag_finish(GdkDragContext *ctx, gboolean success, gboolean del, guint time) { (void)success; (void)del; (void)time; if (ctx) ctx->action = success ? ctx->suggested_action : 0; }
gboolean gtk_drag_cancel(GdkDragContext *ctx) { if (ctx) ctx->action = 0; return TRUE; }
gboolean gtk_drag_check_threshold(GtkWidget *w, gint sx, gint sy, gint cx, gint cy) { (void)w; int dx = cx - sx, dy = cy - sy; if (dx < 0) dx = -dx; if (dy < 0) dy = -dy; return dx > 8 || dy > 8; }
void gtk_drag_get_data(GtkWidget *w, GdkDragContext *ctx, GdkAtom atom, guint time) { (void)w; (void)ctx; (void)atom; (void)time; }
void gtk_drag_highlight(GtkWidget *w) { (void)w; }
void gtk_drag_unhighlight(GtkWidget *w) { (void)w; }
void gtk_drag_set_icon_default(GdkDragContext *ctx) { if (ctx) ctx->data = NULL; }
void gtk_drag_set_icon_widget(GdkDragContext *ctx, GtkWidget *w, gint x, gint y) { (void)w; (void)x; (void)y; if (ctx) ctx->data = w; }
void gtk_drag_set_icon_pixbuf(GdkDragContext *ctx, GdkPixbuf *p, gint x, gint y) { (void)p; (void)x; (void)y; if (ctx) ctx->data = p; }
void gtk_drag_set_icon_stock(GdkDragContext *ctx, const gchar *s, gint x, gint y) { (void)s; (void)x; (void)y; if (ctx) ctx->data = (gpointer)s; }
void gtk_drag_set_icon_name(GdkDragContext *ctx, const gchar *s, gint x, gint y) { (void)s; (void)x; (void)y; if (ctx) ctx->data = (gpointer)s; }
void gtk_drag_set_icon_gicon(GdkDragContext *ctx, gpointer i, gint x, gint y) { (void)i; (void)x; (void)y; if (ctx) ctx->data = i; }
void gtk_drag_set_icon_surface(GdkDragContext *ctx, gpointer s) { if (ctx) ctx->data = s; }
