/* Round 20: menu / menubar / menuitem / menubutton extras */
#include "gtk_internal.h"
#include <string.h>
static GtkWidget *mw(gpointer p) { return (GtkWidget *)p; }
static void menu_popup_below(GtkWidget *menu, GtkWidget *anchor) { if (!menu) return; if (anchor) gtk_menu_popup_at_widget((GtkMenu *)menu, anchor, 0, 0, NULL); else gtk_menu_popup_at_pointer((GtkMenu *)menu, NULL); }
GType gtk_menu_get_type(void) { return 0x2001; }
GType gtk_menu_bar_get_type(void) { return 0x2002; }
GType gtk_menu_button_get_type(void) { return 0x2003; }
GType gtk_menu_item_get_type(void) { return 0x2004; }
GType gtk_check_menu_item_get_type(void) { return 0x2005; }
GType gtk_radio_menu_item_get_type(void) { return 0x2006; }
GType gtk_menu_shell_get_type(void) { return 0x2007; }
void gtk_menu_attach(GtkMenu *menu, GtkWidget *child, guint left, guint right, guint top, guint bottom) {
    (void)left; (void)right; (void)top; (void)bottom; if (menu && child) gtk_menu_shell_append((GtkMenuShell *)menu, child);
}
void gtk_menu_attach_to_widget(GtkMenu *menu, GtkWidget *attach_widget, gpointer detacher) { (void)detacher; if (menu) mw(menu)->menu_attach_widget = attach_widget; }
void gtk_menu_detach(GtkMenu *menu) { if (menu) mw(menu)->menu_attach_widget = NULL; }
GtkAccelGroup *gtk_menu_get_accel_group(GtkMenu *menu) { return menu ? (GtkAccelGroup *)mw(menu)->menu_accel_group : NULL; }
const gchar *gtk_menu_get_accel_path(GtkMenu *menu) { return menu ? mw(menu)->menu_accel_path : NULL; }
void gtk_menu_set_accel_path(GtkMenu *menu, const gchar *p) { if (menu) { g_free(mw(menu)->menu_accel_path); mw(menu)->menu_accel_path = g_strdup(p); } }
gboolean gtk_menu_get_active(GtkMenu *menu) { return menu ? mw(menu)->active != 0 : FALSE; }
GtkWidget *gtk_menu_get_for_attach_widget(GtkWidget *widget) { (void)widget; return NULL; }
gpointer gtk_menu_get_monitor(GtkMenu *menu) { return menu ? mw(menu)->menu_monitor : NULL; }
void gtk_menu_set_monitor(GtkMenu *menu, gint monitor) { if (menu) mw(menu)->menu_monitor = (gpointer)(long)monitor; }
gboolean gtk_menu_get_reserve_toggle_size(GtkMenu *menu) { return menu ? mw(menu)->menu_reserve != 0 : FALSE; }
void gtk_menu_set_reserve_toggle_size(GtkMenu *menu, gboolean v) { if (menu) mw(menu)->menu_reserve = v ? 1 : 0; }
gboolean gtk_menu_get_tearoff_state(GtkMenu *menu) { return menu ? mw(menu)->menu_tearoff != 0 : FALSE; }
void gtk_menu_set_tearoff_state(GtkMenu *menu, gboolean v) { if (menu) mw(menu)->menu_tearoff = v ? 1 : 0; }
const gchar *gtk_menu_get_title(GtkMenu *menu) { return menu && mw(menu)->menu_title ? mw(menu)->menu_title : ""; }
void gtk_menu_set_title(GtkMenu *menu, const gchar *t) { if (menu) { g_free(mw(menu)->menu_title); mw(menu)->menu_title = g_strdup(t); } }
void gtk_menu_place_on_monitor(GtkMenu *menu, gpointer monitor) { if (menu) mw(menu)->menu_monitor = monitor; }
void gtk_menu_reposition(GtkMenu *menu) { (void)menu; }
void gtk_menu_set_screen(GtkMenu *menu, gpointer screen) { (void)menu; (void)screen; }
void gtk_menu_popup_at_rect(GtkMenu *menu, GdkWindow *window, const GdkRectangle *rect, gint rect_anchor_directions, gint menu_anchor_directions, gpointer trigger_event) {
    (void)window; (void)rect; (void)rect_anchor_directions; (void)menu_anchor_directions; (void)trigger_event;
    if (menu) menu_popup_below(mw(menu), mw(menu)->menu_attach_widget);
}
void gtk_menu_popup_for_device(GtkMenu *menu, gpointer device, GtkWidget *parent_menu_shell, GtkWidget *parent_menu_item, gpointer at_func, GtkWidget *data, gpointer destroy, guint button, guint32 activate_time) {
    (void)device; (void)parent_menu_shell; (void)parent_menu_item; (void)at_func; (void)destroy; (void)button; (void)activate_time;
    if (menu) menu_popup_below(mw(menu), data ? data : mw(menu)->menu_attach_widget);
}
gint gtk_menu_bar_get_pack_direction(GtkMenuBar *b) { return b ? mw(b)->menu_bar_dir : 0; }
gint gtk_menu_bar_get_child_pack_direction(GtkMenuBar *b) { return b ? mw(b)->menu_bar_child_dir : 0; }
GtkWidget *gtk_menu_button_get_align_widget(GtkMenuButton *b) { return b ? mw(b)->menu_align_widget : NULL; }
void gtk_menu_button_set_align_widget(GtkMenuButton *b, GtkWidget *w) { if (b) mw(b)->menu_align_widget = w; }
gint gtk_menu_button_get_direction(GtkMenuButton *b) { return b ? mw(b)->menu_button_dir : 0; }
gpointer gtk_menu_button_get_menu_model(GtkMenuButton *b) { return b ? mw(b)->menu_model : NULL; }
gboolean gtk_menu_button_get_use_popover(GtkMenuButton *b) { return b ? mw(b)->menu_use_popover != 0 : FALSE; }
const gchar *gtk_menu_item_get_accel_path(GtkMenuItem *i) { return i ? mw(i)->menu_accel_path : NULL; }
void gtk_menu_item_set_accel_path(GtkMenuItem *i, const gchar *p) { if (i) { g_free(mw(i)->menu_accel_path); mw(i)->menu_accel_path = g_strdup(p); } }
gboolean gtk_menu_item_get_reserve_indicator(GtkMenuItem *i) { return i ? mw(i)->menu_reserve != 0 : FALSE; }
gboolean gtk_menu_item_get_right_justified(GtkMenuItem *i) { return i ? mw(i)->menu_right_just != 0 : FALSE; }
gboolean gtk_menu_item_get_use_underline(GtkMenuItem *i) { return i ? mw(i)->menu_use_underline != 0 : FALSE; }
void gtk_menu_item_toggle_size_request(GtkMenuItem *i, gint *req) { (void)i; if (req) *req = 0; }
void gtk_menu_item_toggle_size_allocate(GtkMenuItem *i, gint alloc) { (void)i; (void)alloc; }
gboolean gtk_check_menu_item_get_inconsistent(GtkCheckMenuItem *i) { return i ? mw(i)->menu_inconsistent != 0 : FALSE; }
GtkWidget *gtk_radio_menu_item_join_group(GtkRadioMenuItem *item, GtkRadioMenuItem *group) { (void)item; return (GtkWidget *)group; }
