/* Round 19: toolbar / tool item / tooltip extras */
#include "gtk_internal.h"
#include <string.h>

typedef struct _GtkTooltip { GtkWidget *widget; GdkWindow *window; GdkRectangle area; gint has_area; } GtkTooltip;
GType gtk_tool_item_get_type(void) { return 0x1901; }
GType gtk_tool_button_get_type(void) { return 0x1902; }
GType gtk_toggle_tool_button_get_type(void) { return 0x1903; }
GType gtk_radio_tool_button_get_type(void) { return 0x1904; }
GType gtk_menu_tool_button_get_type(void) { return 0x1905; }
GType gtk_toolbar_get_type(void) { return 0x1906; }
GType gtk_tool_shell_get_type(void) { return 0x1907; }
GType gtk_tool_item_group_get_type(void) { return 0x1908; }
GType gtk_tool_palette_get_type(void) { return 0x1909; }
GType gtk_tooltip_get_type(void) { return 0x190a; }
static GtkWidget *tw(gpointer p) { return (GtkWidget *)p; }
GtkWidget *gtk_tool_button_get_icon_widget(GtkToolButton *b) { return b ? tw(b)->tool_icon_widget : NULL; }
GtkWidget *gtk_tool_button_get_label_widget(GtkToolButton *b) { return b ? tw(b)->tool_label_widget : NULL; }
void gtk_tool_button_set_label_widget(GtkToolButton *b, GtkWidget *w) { if (b) tw(b)->tool_label_widget = w; }
gboolean gtk_tool_button_get_use_underline(GtkToolButton *b) { return b && tw(b)->tool_use_underline; }
void gtk_radio_tool_button_set_arrow_tooltip_markup(GtkMenuToolButton *b, const gchar *m) { (void)b; (void)m; }
void gtk_menu_tool_button_set_arrow_tooltip_markup(GtkMenuToolButton *b, const gchar *m) { (void)b; (void)m; }
GtkToolItem *gtk_radio_tool_button_new_from_stock(gpointer group, const gchar *stock) { GtkWidget *b = gtk_radio_tool_button_new((GSList *)group); if (b && stock) { gtk_tool_button_set_stock_id((GtkToolButton *)b, stock); gtk_tool_button_set_label((GtkToolButton *)b, stock); } return (GtkToolItem *)b; }
GtkToolItem *gtk_radio_tool_button_new_with_stock_from_widget(gpointer group, const gchar *stock) { GtkWidget *b = gtk_radio_tool_button_new_from_widget((GtkRadioToolButton *)group); if (b && stock) { gtk_tool_button_set_stock_id((GtkToolButton *)b, stock); gtk_tool_button_set_label((GtkToolButton *)b, stock); } return (GtkToolItem *)b; }
gint gtk_tool_item_get_ellipsize_mode(GtkToolItem *i) { return i ? (gint)tw(i)->tool_ellipsize : 0; }
gint gtk_tool_item_get_icon_size(GtkToolItem *i) { return i ? tw(i)->tool_icon_size : 0; }
GtkOrientation gtk_tool_item_get_orientation(GtkToolItem *i) { return i ? (GtkOrientation)tw(i)->tool_orientation : GTK_ORIENTATION_HORIZONTAL; }
GtkWidget *gtk_tool_item_get_proxy_menu_item(GtkToolItem *i, const gchar *id) { (void)id; return i ? tw(i)->tool_proxy : NULL; }
GtkReliefStyle gtk_tool_item_get_relief_style(GtkToolItem *i) { return i ? (GtkReliefStyle)tw(i)->tool_relief : GTK_RELIEF_NORMAL; }
gfloat gtk_tool_item_get_text_alignment(GtkToolItem *i) { return i ? (gfloat)tw(i)->tool_text_align / 100.0f : 0.5f; }
GtkOrientation gtk_tool_item_get_text_orientation(GtkToolItem *i) { return i ? (GtkOrientation)tw(i)->tool_text_orientation : GTK_ORIENTATION_HORIZONTAL; }
gpointer gtk_tool_item_get_text_size_group(GtkToolItem *i) { return i ? tw(i)->tool_text_size_group : NULL; }
GtkToolbarStyle gtk_tool_item_get_toolbar_style(GtkToolItem *i) { return i ? (GtkToolbarStyle)tw(i)->tool_style : GTK_TOOLBAR_ICONS; }
gboolean gtk_tool_item_get_use_drag_window(GtkToolItem *i) { return i && tw(i)->tool_use_drag; }
void gtk_tool_item_set_use_drag_window(GtkToolItem *i, gboolean v) { if (i) tw(i)->tool_use_drag = v; }
gboolean gtk_tool_item_get_visible_horizontal(GtkToolItem *i) { return !i || tw(i)->tool_visible_h; }
gboolean gtk_tool_item_get_visible_vertical(GtkToolItem *i) { return !i || tw(i)->tool_visible_v; }
void gtk_tool_item_rebuild_menu(GtkToolItem *i) { (void)i; }
GtkWidget *gtk_tool_item_retrieve_proxy_menu_item(GtkToolItem *i) { return i ? tw(i)->tool_proxy : NULL; }
void gtk_tool_item_set_proxy_menu_item(GtkToolItem *i, const gchar *id, GtkWidget *item) { (void)id; if (i) tw(i)->tool_proxy = item; }
void gtk_tool_item_toolbar_reconfigured(GtkToolItem *i) { (void)i; }
gint gtk_toolbar_get_item_index(GtkToolbar *tb, GtkToolItem *item) { GtkWidget *w = tw(tb); if (!w || !item) return -1; for (gint x = 0; x < w->n_children; x++) if (w->children[x] == (GtkWidget *)item) return x; return -1; }
gint gtk_toolbar_get_drop_index(GtkToolbar *tb, gint x, gint y) { (void)x; (void)y; GtkWidget *w = tw(tb); return w ? w->n_children : 0; }
GtkReliefStyle gtk_toolbar_get_relief_style(GtkToolbar *tb) { return tb ? (GtkReliefStyle)tw(tb)->tool_relief : GTK_RELIEF_NORMAL; }
void gtk_toolbar_set_drop_highlight_item(GtkToolbar *tb, GtkToolItem *item, gint index) { (void)tb; (void)item; (void)index; }
void gtk_toolbar_unset_icon_size(GtkToolbar *tb) { if (tb) tw(tb)->tool_icon_size = 0; }
GtkIconSize gtk_toolbar_get_icon_size(GtkToolbar *tb) { return tb ? (GtkIconSize)tw(tb)->tool_icon_size : (GtkIconSize)0; }
GtkOrientation gtk_tool_shell_get_orientation(gpointer shell) { return shell ? (GtkOrientation)tw(shell)->orientation : GTK_ORIENTATION_HORIZONTAL; }
GtkToolbarStyle gtk_tool_shell_get_style(gpointer shell) { return shell ? (GtkToolbarStyle)tw(shell)->tool_style : GTK_TOOLBAR_ICONS; }
GtkIconSize gtk_tool_shell_get_icon_size(gpointer shell) { return shell ? (GtkIconSize)tw(shell)->tool_icon_size : (GtkIconSize)0; }
GtkReliefStyle gtk_tool_shell_get_relief_style(gpointer shell) { return shell ? (GtkReliefStyle)tw(shell)->tool_relief : GTK_RELIEF_NORMAL; }
gfloat gtk_tool_shell_get_text_alignment(gpointer shell) { return shell ? (gfloat)tw(shell)->tool_text_align / 100.0f : 0.5f; }
GtkOrientation gtk_tool_shell_get_text_orientation(gpointer shell) { return shell ? (GtkOrientation)tw(shell)->tool_text_orientation : GTK_ORIENTATION_HORIZONTAL; }
gint gtk_tool_shell_get_ellipsize_mode(gpointer shell) { return shell ? (gint)tw(shell)->tool_ellipsize : 0; }
gpointer gtk_tool_shell_get_text_size_group(gpointer shell) { return shell ? tw(shell)->tool_text_size_group : NULL; }
void gtk_tool_shell_rebuild_menu(gpointer shell) { (void)shell; }

/* ToolItemGroup / ToolPalette light objects */
typedef struct _GtkToolItemGroup {
    GObject parent_instance; GtkWidget *label_widget; GtkWidget **items; gint n_items, cap; char *label;
    gint collapsed; gpointer ellipsize; gint header_relief;
} GtkToolItemGroup;
typedef struct _GtkToolPalette {
    GObject parent_instance; GtkAdjustment *hadj, *vadj; gint icon_size, style, exclusive, expand;
    gpointer drag_target_group, drag_target_item;
} GtkToolPalette;
static void tig_finalize(GObject *o) { GtkToolItemGroup *g = (GtkToolItemGroup *)o; g_free(g->items); g_free(g->label); }
GtkToolItemGroup *gtk_tool_item_group_new(const gchar *label) { GtkToolItemGroup *g = g_malloc0(sizeof(GtkToolItemGroup)); okgo_object_init(&g->parent_instance, 0, tig_finalize); g->label = g_strdup(label); g->collapsed = 0; g->header_relief = 0; return g; }
gboolean gtk_tool_item_group_get_collapsed(GtkToolItemGroup *g) { return g && g->collapsed; }
void gtk_tool_item_group_set_collapsed(GtkToolItemGroup *g, gboolean v) { if (g) g->collapsed = v; }
gpointer gtk_tool_item_group_get_drop_item(GtkToolItemGroup *g, gint x, gint y) { (void)g; (void)x; (void)y; return NULL; }
gint gtk_tool_item_group_get_ellipsize(GtkToolItemGroup *g) { return g ? (gint)(long)g->ellipsize : 0; }
void gtk_tool_item_group_set_ellipsize(GtkToolItemGroup *g, gint e) { if (g) g->ellipsize = (gpointer)(long)e; }
gint gtk_tool_item_group_get_header_relief(GtkToolItemGroup *g) { return g ? g->header_relief : 0; }
void gtk_tool_item_group_set_header_relief(GtkToolItemGroup *g, gint r) { if (g) g->header_relief = r; }
gint gtk_tool_item_group_get_item_position(GtkToolItemGroup *g, GtkToolItem *i) { if (!g || !i) return -1; for (gint x = 0; x < g->n_items; x++) if (g->items[x] == (GtkWidget *)i) return x; return -1; }
void gtk_tool_item_group_set_item_position(GtkToolItemGroup *g, GtkToolItem *i, gint pos) {
    if (!g || !i) return; gint old = gtk_tool_item_group_get_item_position(g, i); if (old < 0) return; if (pos < 0) pos = 0; if (pos >= g->n_items) pos = g->n_items - 1;
    GtkWidget *v = g->items[old]; if (old < pos) memmove(&g->items[old], &g->items[old+1], sizeof(*g->items) * (pos - old)); else memmove(&g->items[pos+1], &g->items[pos], sizeof(*g->items) * (old - pos)); g->items[pos] = v;
}
void gtk_tool_item_group_insert(GtkToolItemGroup *g, GtkToolItem *i, gint pos) {
    if (!g || !i) return; if (g->n_items == g->cap) { g->cap = g->cap ? g->cap * 2 : 4; g->items = g_realloc(g->items, sizeof(*g->items) * g->cap); }
    if (pos < 0 || pos > g->n_items) pos = g->n_items; memmove(&g->items[pos+1], &g->items[pos], sizeof(*g->items) * (g->n_items - pos)); g->items[pos] = (GtkWidget *)i; g->n_items++;
}
const gchar *gtk_tool_item_group_get_label(GtkToolItemGroup *g) { return g ? g->label : NULL; }
void gtk_tool_item_group_set_label(GtkToolItemGroup *g, const gchar *l) { if (g) { g_free(g->label); g->label = g_strdup(l); } }
GtkWidget *gtk_tool_item_group_get_label_widget(GtkToolItemGroup *g) { return g ? g->label_widget : NULL; }
void gtk_tool_item_group_set_label_widget(GtkToolItemGroup *g, GtkWidget *w) { if (g) g->label_widget = w; }
guint gtk_tool_item_group_get_n_items(GtkToolItemGroup *g) { return g ? (guint)g->n_items : 0; }
GtkToolItem *gtk_tool_item_group_get_nth_item(GtkToolItemGroup *g, guint n) { return (g && n < (guint)g->n_items) ? (GtkToolItem *)g->items[n] : NULL; }

GtkWidget *gtk_tool_palette_new(void) { GtkToolPalette *p = g_malloc0(sizeof(GtkToolPalette)); okgo_object_init(&p->parent_instance, 0, NULL); p->icon_size = 16; p->style = 0; return (GtkWidget *)p; }
void gtk_tool_palette_add_drag_dest(GtkWidget *pal, GtkWidget *w, gint flags, gint targets, gint actions) { (void)pal; (void)w; (void)flags; (void)targets; (void)actions; }
GtkToolItem *gtk_tool_palette_get_drag_item(GtkWidget *pal, gpointer data) { (void)pal; (void)data; return NULL; }
const GtkTargetEntry *gtk_tool_palette_get_drag_target_group(void) { return NULL; }
const GtkTargetEntry *gtk_tool_palette_get_drag_target_item(void) { return NULL; }
GtkToolItemGroup *gtk_tool_palette_get_drop_group(GtkWidget *pal, gint x, gint y) { (void)pal; (void)x; (void)y; return NULL; }
GtkToolItem *gtk_tool_palette_get_drop_item(GtkWidget *pal, gint x, gint y) { (void)pal; (void)x; (void)y; return NULL; }
gboolean gtk_tool_palette_get_exclusive(GtkWidget *pal) { GtkToolPalette *p = (GtkToolPalette *)pal; return p && p->exclusive; }
gboolean gtk_tool_palette_get_expand(GtkWidget *pal) { GtkToolPalette *p = (GtkToolPalette *)pal; return p && p->expand; }
gint gtk_tool_palette_get_group_position(GtkWidget *pal, gpointer group) { (void)pal; (void)group; return 0; }
GtkAdjustment *gtk_tool_palette_get_hadjustment(GtkWidget *pal) { GtkToolPalette *p = (GtkToolPalette *)pal; return p ? p->hadj : NULL; }
GtkIconSize gtk_tool_palette_get_icon_size(GtkWidget *pal) { GtkToolPalette *p = (GtkToolPalette *)pal; return p ? (GtkIconSize)p->icon_size : (GtkIconSize)0; }
GtkToolbarStyle gtk_tool_palette_get_style(GtkWidget *pal) { GtkToolPalette *p = (GtkToolPalette *)pal; return p ? (GtkToolbarStyle)p->style : GTK_TOOLBAR_ICONS; }
GtkAdjustment *gtk_tool_palette_get_vadjustment(GtkWidget *pal) { GtkToolPalette *p = (GtkToolPalette *)pal; return p ? p->vadj : NULL; }
void gtk_tool_palette_set_drag_source(GtkWidget *pal, gint flags, gint targets) { (void)pal; (void)flags; (void)targets; }
void gtk_tool_palette_set_exclusive(GtkWidget *pal, gboolean v) { GtkToolPalette *p = (GtkToolPalette *)pal; if (p) p->exclusive = v; }
void gtk_tool_palette_set_expand(GtkWidget *pal, gboolean v) { GtkToolPalette *p = (GtkToolPalette *)pal; if (p) p->expand = v; }
void gtk_tool_palette_set_group_position(GtkWidget *pal, gpointer group, gint pos) { (void)pal; (void)group; (void)pos; }
void gtk_tool_palette_set_icon_size(GtkWidget *pal, GtkIconSize s) { GtkToolPalette *p = (GtkToolPalette *)pal; if (p) p->icon_size = (gint)s; }
void gtk_tool_palette_set_style(GtkWidget *pal, GtkToolbarStyle s) { GtkToolPalette *p = (GtkToolPalette *)pal; if (p) p->style = (gint)s; }
void gtk_tool_palette_unset_icon_size(GtkWidget *pal) { gtk_tool_palette_set_icon_size(pal, 0); }
void gtk_tool_palette_unset_style(GtkWidget *pal) { gtk_tool_palette_set_style(pal, 0); }

/* tooltip */
void gtk_tooltip_set_markup(GtkTooltip *t, const gchar *m) { (void)t; (void)m; }
void gtk_tooltip_set_text(GtkTooltip *t, const gchar *s) { (void)t; (void)s; }
void gtk_tooltip_set_icon(GtkTooltip *t, GdkPixbuf *p) { (void)t; (void)p; }
void gtk_tooltip_set_icon_from_gicon(GtkTooltip *t, gpointer icon) { (void)t; (void)icon; }
void gtk_tooltip_set_icon_from_icon_name(GtkTooltip *t, const gchar *n, GtkIconSize s) { (void)t; (void)n; (void)s; }
void gtk_tooltip_set_icon_from_stock(GtkTooltip *t, const gchar *s, GtkIconSize z) { (void)t; (void)s; (void)z; }
void gtk_tooltip_set_custom(GtkTooltip *t, GtkWidget *w) { (void)t; (void)w; }
void gtk_tooltip_set_tip_area(GtkTooltip *t, const GdkRectangle *r) { if (!t) return; if (r) { t->area = *r; t->has_area = 1; } else t->has_area = 0; }
void gtk_tooltip_trigger_tooltip_query(gpointer display) { (void)display; }
