/* gtk_style.c — GtkWidgetPath, GtkBorder, GtkStyleContext (state/classes/
 * regions/providers/colors) and GtkCssProvider text holder.
 * CSS files are stored but not applied to okuikit's core renderer yet. */
#include "gtk_internal.h"
#include <string.h>
#include <stdio.h>
#include <stdlib.h>

static GSList *slist_unlink(GSList *list, GSList *link) {
    if (list == link) return link->next;
    for (GSList *p = list; p; p = p->next) {
        if (p->next == link) { p->next = link->next; return list; }
    }
    return list;
}

/* ---------------- helper: type <-> name ---------------- */
static const char *style_type_name(GType t) {
    switch (t) {
        case GTK_TYPE_WINDOW: return "GtkWindow";
        case GTK_TYPE_BOX: return "GtkBox";
        case GTK_TYPE_BUTTON: return "GtkButton";
        case GTK_TYPE_LABEL: return "GtkLabel";
        case GTK_TYPE_ENTRY: return "GtkEntry";
        case GTK_TYPE_GRID: return "GtkGrid";
        case GTK_TYPE_FIXED: return "GtkFixed";
        case GTK_TYPE_SCROLLED_WINDOW: return "GtkScrolledWindow";
        case GTK_TYPE_FRAME: return "GtkFrame";
        case GTK_TYPE_NOTEBOOK: return "GtkNotebook";
        case GTK_TYPE_TOGGLE_BUTTON: return "GtkToggleButton";
        case GTK_TYPE_CHECK_BUTTON: return "GtkCheckButton";
        case GTK_TYPE_RADIO_BUTTON: return "GtkRadioButton";
        case GTK_TYPE_SWITCH: return "GtkSwitch";
        case GTK_TYPE_PROGRESS_BAR: return "GtkProgressBar";
        case GTK_TYPE_SCALE: return "GtkScale";
        case GTK_TYPE_SEPARATOR: return "GtkSeparator";
        case GTK_TYPE_COMBO_BOX_TEXT: return "GtkComboBoxText";
        case GTK_TYPE_IMAGE: return "GtkImage";
        case GTK_TYPE_DIALOG: return "GtkDialog";
        case GTK_TYPE_TEXT_VIEW: return "GtkTextView";
        case GTK_TYPE_TREE_VIEW: return "GtkTreeView";
        case GTK_TYPE_MENU_BAR: return "GtkMenuBar";
        case GTK_TYPE_MENU: return "GtkMenu";
        case GTK_TYPE_MENU_ITEM: return "GtkMenuItem";
        case GTK_TYPE_MENU_BUTTON: return "GtkMenuButton";
        case GTK_TYPE_TOOLBAR: return "GtkToolbar";
        case GTK_TYPE_DRAWING_AREA: return "GtkDrawingArea";
        case GTK_TYPE_POPOVER: return "GtkPopover";
        case GTK_TYPE_CALENDAR: return "GtkCalendar";
        case GTK_TYPE_COLOR_BUTTON: return "GtkColorButton";
        case GTK_TYPE_FONT_BUTTON: return "GtkFontButton";
        case GTK_TYPE_LINK_BUTTON: return "GtkLinkButton";
        case GTK_TYPE_EVENT_BOX: return "GtkEventBox";
        case GTK_TYPE_VIEWPORT: return "GtkViewport";
        case GTK_TYPE_ARROW: return "GtkArrow";
        case GTK_TYPE_SCALE_BUTTON: return "GtkScaleButton";
        case GTK_TYPE_VOLUME_BUTTON: return "GtkVolumeButton";
        case GTK_TYPE_ABOUT_DIALOG: return "GtkAboutDialog";
        case GTK_TYPE_FILE_CHOOSER_BUTTON: return "GtkFileChooserButton";
        case GTK_TYPE_WIDGET: return "GtkWidget";
        default: return "GtkWidget";
    }
}
static GType style_widget_type(GtkWidget *w) {
    if (!w) return GTK_TYPE_WIDGET;
    switch (w->kind) {
        case OKGTK_KIND_WINDOW: return GTK_TYPE_WINDOW;
        case OKGTK_KIND_BOX: return GTK_TYPE_BOX;
        case OKGTK_KIND_BUTTON: return GTK_TYPE_BUTTON;
        case OKGTK_KIND_LABEL: return GTK_TYPE_LABEL;
        case OKGTK_KIND_ENTRY: return GTK_TYPE_ENTRY;
        case OKGTK_KIND_GRID: return GTK_TYPE_GRID;
        case OKGTK_KIND_FIXED: return GTK_TYPE_FIXED;
        case OKGTK_KIND_SCROLLED_WINDOW: return GTK_TYPE_SCROLLED_WINDOW;
        case OKGTK_KIND_FRAME: return GTK_TYPE_FRAME;
        case OKGTK_KIND_NOTEBOOK: return GTK_TYPE_NOTEBOOK;
        case OKGTK_KIND_TOGGLE_BUTTON: return GTK_TYPE_TOGGLE_BUTTON;
        case OKGTK_KIND_CHECK_BUTTON: return GTK_TYPE_CHECK_BUTTON;
        case OKGTK_KIND_RADIO_BUTTON: return GTK_TYPE_RADIO_BUTTON;
        case OKGTK_KIND_SWITCH: return GTK_TYPE_SWITCH;
        case OKGTK_KIND_PROGRESS_BAR: return GTK_TYPE_PROGRESS_BAR;
        case OKGTK_KIND_SCALE: return GTK_TYPE_SCALE;
        case OKGTK_KIND_SEPARATOR: return GTK_TYPE_SEPARATOR;
        case OKGTK_KIND_COMBO_BOX_TEXT: return GTK_TYPE_COMBO_BOX_TEXT;
        case OKGTK_KIND_IMAGE: return GTK_TYPE_IMAGE;
        case OKGTK_KIND_DIALOG: return GTK_TYPE_DIALOG;
        case OKGTK_KIND_TEXT_VIEW: return GTK_TYPE_TEXT_VIEW;
        case OKGTK_KIND_TREE_VIEW: return GTK_TYPE_TREE_VIEW;
        case OKGTK_KIND_MENU_BAR: return GTK_TYPE_MENU_BAR;
        case OKGTK_KIND_MENU: return GTK_TYPE_MENU;
        case OKGTK_KIND_MENU_ITEM: return GTK_TYPE_MENU_ITEM;
        case OKGTK_KIND_MENU_BUTTON: return GTK_TYPE_MENU_BUTTON;
        case OKGTK_KIND_TOOLBAR: return GTK_TYPE_TOOLBAR;
        case OKGTK_KIND_DRAWING_AREA: return GTK_TYPE_DRAWING_AREA;
        case OKGTK_KIND_POPOVER: return GTK_TYPE_POPOVER;
        case OKGTK_KIND_CALENDAR: return GTK_TYPE_CALENDAR;
        case OKGTK_KIND_COLOR_BUTTON: return GTK_TYPE_COLOR_BUTTON;
        case OKGTK_KIND_FONT_BUTTON: return GTK_TYPE_FONT_BUTTON;
        case OKGTK_KIND_LINK_BUTTON: return GTK_TYPE_LINK_BUTTON;
        case OKGTK_KIND_EVENT_BOX: return GTK_TYPE_EVENT_BOX;
        case OKGTK_KIND_VIEWPORT: return GTK_TYPE_VIEWPORT;
        case OKGTK_KIND_ARROW: return GTK_TYPE_ARROW;
        case OKGTK_KIND_SCALE_BUTTON: return GTK_TYPE_SCALE_BUTTON;
        case OKGTK_KIND_VOLUME_BUTTON: return GTK_TYPE_VOLUME_BUTTON;
        case OKGTK_KIND_FILE_CHOOSER_BUTTON: return GTK_TYPE_FILE_CHOOSER_BUTTON;
        default: return GTK_TYPE_WIDGET;
    }
}

/* ---------------- GtkBorder ---------------- */
GType gtk_border_get_type(void) { return G_TYPE_GTK_BORDER; }
GtkBorder *gtk_border_new(void) { return g_malloc0(sizeof(GtkBorder)); }
GtkBorder *gtk_border_copy(const GtkBorder *b) {
    GtkBorder *cp = g_malloc0(sizeof(GtkBorder));
    if (b) *cp = *b;
    return cp;
}
void gtk_border_free(GtkBorder *b) { g_free(b); }

/* ---------------- GtkWidgetPath ---------------- */
typedef struct PathRegion { char *name; guint flags; } PathRegion;
typedef struct PathNode {
    GType object_type;
    char *object_name;
    char *name;
    GSList *classes;   /* char* */
    GSList *regions;   /* PathRegion* */
    guint state;
    guint sibling_index;
    GtkWidgetPath *siblings;
} PathNode;
struct _GtkWidgetPath {
    int ref_count;
    PathNode *nodes;
    int n, cap;
};

static void path_node_clear(PathNode *nd) {
    g_free(nd->object_name);
    g_free(nd->name);
    for (GSList *l = nd->classes; l; l = l->next) g_free(l->data);
    g_slist_free(nd->classes);
    for (GSList *l = nd->regions; l; l = l->next) {
        PathRegion *r = l->data;
        g_free(r->name); g_free(r);
    }
    g_slist_free(nd->regions);
    if (nd->siblings) gtk_widget_path_unref(nd->siblings);
    memset(nd, 0, sizeof(*nd));
}
static PathNode path_node_copy(const PathNode *src) {
    PathNode nd = *src;
    nd.object_name = src->object_name ? g_strdup(src->object_name) : NULL;
    nd.name = src->name ? g_strdup(src->name) : NULL;
    nd.classes = NULL;
    for (GSList *l = src->classes; l; l = l->next) nd.classes = g_slist_append(nd.classes, g_strdup(l->data));
    nd.regions = NULL;
    for (GSList *l = src->regions; l; l = l->next) {
        PathRegion *r = g_malloc0(sizeof(PathRegion));
        r->name = g_strdup(((PathRegion *)l->data)->name);
        r->flags = ((PathRegion *)l->data)->flags;
        nd.regions = g_slist_append(nd.regions, r);
    }
    nd.siblings = src->siblings ? gtk_widget_path_ref(src->siblings) : NULL;
    return nd;
}
static void path_ensure(GtkWidgetPath *p, int extra) {
    if (p->n + extra <= p->cap) return;
    int nc = p->cap ? p->cap : 4;
    while (nc < p->n + extra) nc *= 2;
    p->nodes = g_realloc(p->nodes, sizeof(PathNode) * (size_t)nc);
    memset(p->nodes + p->cap, 0, sizeof(PathNode) * (size_t)(nc - p->cap));
    p->cap = nc;
}
static PathNode *path_node_at(const GtkWidgetPath *p, gint pos) {
    if (!p || p->n <= 0) return NULL;
    if (pos < 0) pos += p->n;
    if (pos < 0 || pos >= p->n) return NULL;
    return (PathNode *)&p->nodes[pos];
}
GType gtk_widget_path_get_type(void) { return G_TYPE_GTK_WIDGET_PATH; }
GtkWidgetPath *gtk_widget_path_new(void) {
    GtkWidgetPath *p = g_malloc0(sizeof(GtkWidgetPath));
    p->ref_count = 1;
    return p;
}
GtkWidgetPath *gtk_widget_path_ref(GtkWidgetPath *p) { if (p) p->ref_count++; return p; }
void gtk_widget_path_unref(GtkWidgetPath *p) {
    if (!p) return;
    if (--p->ref_count > 0) return;
    for (int i = 0; i < p->n; i++) path_node_clear(&p->nodes[i]);
    g_free(p->nodes);
    g_free(p);
}
GtkWidgetPath *gtk_widget_path_copy(const GtkWidgetPath *p) {
    GtkWidgetPath *cp = gtk_widget_path_new();
    if (!p) return cp;
    path_ensure(cp, p->n);
    for (int i = 0; i < p->n; i++) cp->nodes[i] = path_node_copy(&p->nodes[i]);
    cp->n = p->n;
    return cp;
}
gint gtk_widget_path_length(const GtkWidgetPath *p) { return p ? p->n : 0; }
void gtk_widget_path_prepend_type(GtkWidgetPath *p, GType type) {
    if (!p) return;
    path_ensure(p, 1);
    memmove(p->nodes + 1, p->nodes, sizeof(PathNode) * (size_t)p->n);
    memset(&p->nodes[0], 0, sizeof(PathNode));
    p->nodes[0].object_type = type;
    p->nodes[0].object_name = g_strdup(style_type_name(type));
    p->n++;
}
gint gtk_widget_path_append_type(GtkWidgetPath *p, GType type) {
    if (!p) return -1;
    path_ensure(p, 1);
    PathNode *nd = &p->nodes[p->n];
    memset(nd, 0, sizeof(*nd));
    nd->object_type = type;
    nd->object_name = g_strdup(style_type_name(type));
    nd->sibling_index = 0;
    return p->n++;
}
gint gtk_widget_path_append_for_widget(GtkWidgetPath *p, GtkWidget *w) {
    if (!p || !w) return -1;
    int idx = gtk_widget_path_append_type(p, style_widget_type(w));
    PathNode *nd = &p->nodes[idx];
    g_free(nd->object_name);
    const char *wn = gtk_widget_get_name(w);
    nd->object_name = g_strdup(wn ? wn : style_type_name(style_widget_type(w)));
    nd->state = (guint)gtk_widget_get_state_flags(w);
    GtkStyleContext *sc = gtk_widget_get_style_context(w);
    if (sc) {
        for (GSList *l = sc->classes; l; l = l->next)
            nd->classes = g_slist_append(nd->classes, g_strdup(l->data));
    }
    return idx;
}
gint gtk_widget_path_append_with_siblings(GtkWidgetPath *p, GtkWidgetPath *siblings, guint sibling_index) {
    if (!p || !siblings || siblings->n <= 0) return -1;
    guint idx = sibling_index;
    const PathNode *src = NULL;
    if (idx < (guint)siblings->n) src = &siblings->nodes[siblings->n - 1 - (int)idx];
    else src = &siblings->nodes[siblings->n - 1];
    path_ensure(p, 1);
    PathNode nd = path_node_copy(src);
    nd.sibling_index = sibling_index;
    if (nd.siblings) { gtk_widget_path_unref(nd.siblings); nd.siblings = NULL; }
    nd.siblings = gtk_widget_path_ref(siblings);
    p->nodes[p->n] = nd;
    return p->n++;
}
gboolean gtk_widget_path_has_parent(const GtkWidgetPath *p, GType type) {
    if (!p) return FALSE;
    for (int i = 0; i < p->n - 1; i++) if (p->nodes[i].object_type == type) return TRUE;
    return FALSE;
}
gboolean gtk_widget_path_is_type(const GtkWidgetPath *p, GType type) {
    if (!p || p->n <= 0) return FALSE;
    return p->nodes[p->n - 1].object_type == type;
}
GType gtk_widget_path_get_object_type(const GtkWidgetPath *p) {
    return (p && p->n > 0) ? p->nodes[p->n - 1].object_type : G_TYPE_INVALID;
}
gchar *gtk_widget_path_to_string(const GtkWidgetPath *p) {
    GString *s = g_string_new("widget-path");
    if (p) {
        for (int i = 0; i < p->n; i++) {
            PathNode *nd = &p->nodes[i];
            g_string_append_c(s, ' ');
            g_string_append(s, nd->object_name ? nd->object_name : style_type_name(nd->object_type));
            if (nd->name) { g_string_append_c(s, '#'); g_string_append(s, nd->name); }
            for (GSList *l = nd->classes; l; l = l->next) { g_string_append_c(s, '.'); g_string_append(s, l->data); }
            for (GSList *l = nd->regions; l; l = l->next) { g_string_append(s, ":"); g_string_append(s, ((PathRegion *)l->data)->name); }
            if (nd->state) g_string_append_printf(s, "[state=%u]", nd->state);
        }
    }
    char *out = g_strdup(s->str ? s->str : "");
    g_string_free(s, TRUE);
    return out;
}
gboolean gtk_widget_path_iter_has_name(const GtkWidgetPath *p, gint pos, const gchar *name) {
    PathNode *nd = path_node_at(p, pos);
    return nd && nd->name && name && strcmp(nd->name, name) == 0;
}
gboolean gtk_widget_path_iter_has_qname(const GtkWidgetPath *p, gint pos, GQuark qname) {
    PathNode *nd = path_node_at(p, pos);
    if (!nd || !nd->name) return FALSE;
    return g_quark_from_string(nd->name) == qname;
}
static gboolean node_has_class(PathNode *nd, const char *name) {
    if (!nd || !name) return FALSE;
    for (GSList *l = nd->classes; l; l = l->next) if (strcmp(l->data, name) == 0) return TRUE;
    return FALSE;
}
gboolean gtk_widget_path_iter_has_class(const GtkWidgetPath *p, gint pos, const gchar *name) {
    return node_has_class(path_node_at(p, pos), name);
}
gboolean gtk_widget_path_iter_has_qclass(const GtkWidgetPath *p, gint pos, GQuark qname) {
    const char *s = g_quark_to_string(qname);
    return s ? node_has_class(path_node_at(p, pos), s) : FALSE;
}
static PathRegion *node_region(PathNode *nd, const char *name) {
    if (!nd || !name) return NULL;
    for (GSList *l = nd->regions; l; l = l->next) {
        PathRegion *r = l->data;
        if (strcmp(r->name, name) == 0) return r;
    }
    return NULL;
}
gboolean gtk_widget_path_iter_has_region(const GtkWidgetPath *p, gint pos, const gchar *name, GtkRegionFlags *flags) {
    PathRegion *r = node_region(path_node_at(p, pos), name);
    if (!r) return FALSE;
    if (flags) *flags = (GtkRegionFlags)r->flags;
    return TRUE;
}
gboolean gtk_widget_path_iter_has_qregion(const GtkWidgetPath *p, gint pos, GQuark qname, GtkRegionFlags *flags) {
    const char *s = g_quark_to_string(qname);
    return s ? gtk_widget_path_iter_has_region(p, pos, s, flags) : FALSE;
}
GType gtk_widget_path_iter_get_object_type(const GtkWidgetPath *p, gint pos) {
    PathNode *nd = path_node_at(p, pos);
    return nd ? nd->object_type : G_TYPE_INVALID;
}
void gtk_widget_path_iter_set_object_type(GtkWidgetPath *p, gint pos, GType type) {
    PathNode *nd = path_node_at(p, pos);
    if (!nd) return;
    nd->object_type = type;
    g_free(nd->object_name);
    nd->object_name = g_strdup(style_type_name(type));
}
const gchar *gtk_widget_path_iter_get_object_name(const GtkWidgetPath *p, gint pos) {
    PathNode *nd = path_node_at(p, pos);
    return nd ? nd->object_name : NULL;
}
void gtk_widget_path_iter_set_object_name(GtkWidgetPath *p, gint pos, const gchar *name) {
    PathNode *nd = path_node_at(p, pos);
    if (!nd) return;
    g_free(nd->object_name);
    nd->object_name = g_strdup(name);
}
const gchar *gtk_widget_path_iter_get_name(const GtkWidgetPath *p, gint pos) {
    PathNode *nd = path_node_at(p, pos);
    return nd ? nd->name : NULL;
}
void gtk_widget_path_iter_set_name(GtkWidgetPath *p, gint pos, const gchar *name) {
    PathNode *nd = path_node_at(p, pos);
    if (!nd) return;
    g_free(nd->name);
    nd->name = g_strdup(name);
}
GtkStateFlags gtk_widget_path_iter_get_state(const GtkWidgetPath *p, gint pos) {
    PathNode *nd = path_node_at(p, pos);
    return nd ? (GtkStateFlags)nd->state : GTK_STATE_FLAG_NORMAL;
}
void gtk_widget_path_iter_set_state(GtkWidgetPath *p, gint pos, GtkStateFlags state) {
    PathNode *nd = path_node_at(p, pos);
    if (nd) nd->state = (guint)state;
}
guint gtk_widget_path_iter_get_sibling_index(const GtkWidgetPath *p, gint pos) {
    PathNode *nd = path_node_at(p, pos);
    return nd ? nd->sibling_index : 0;
}
const GtkWidgetPath *gtk_widget_path_iter_get_siblings(const GtkWidgetPath *p, gint pos) {
    PathNode *nd = path_node_at(p, pos);
    return nd ? nd->siblings : NULL;
}
void gtk_widget_path_iter_add_class(GtkWidgetPath *p, gint pos, const gchar *name) {
    PathNode *nd = path_node_at(p, pos);
    if (!nd || !name || node_has_class(nd, name)) return;
    nd->classes = g_slist_append(nd->classes, g_strdup(name));
}
void gtk_widget_path_iter_remove_class(GtkWidgetPath *p, gint pos, const gchar *name) {
    PathNode *nd = path_node_at(p, pos);
    if (!nd || !name) return;
    for (GSList *l = nd->classes; l; l = l->next) {
        if (strcmp(l->data, name) == 0) {
            g_free(l->data);
            nd->classes = slist_unlink(nd->classes, l);
            g_free(l);
            break;
        }
    }
}
void gtk_widget_path_iter_clear_classes(GtkWidgetPath *p, gint pos) {
    PathNode *nd = path_node_at(p, pos);
    if (!nd) return;
    for (GSList *l = nd->classes; l; l = l->next) g_free(l->data);
    g_slist_free(nd->classes);
    nd->classes = NULL;
}
GList *gtk_widget_path_iter_list_classes(const GtkWidgetPath *p, gint pos) {
    PathNode *nd = path_node_at(p, pos);
    GList *out = NULL;
    if (nd) for (GSList *l = nd->classes; l; l = l->next) out = g_list_append(out, l->data);
    return out;
}
void gtk_widget_path_iter_add_region(GtkWidgetPath *p, gint pos, const gchar *name, GtkRegionFlags flags) {
    PathNode *nd = path_node_at(p, pos);
    if (!nd || !name) return;
    PathRegion *r = node_region(nd, name);
    if (r) { r->flags = (guint)flags; return; }
    r = g_malloc0(sizeof(PathRegion));
    r->name = g_strdup(name);
    r->flags = (guint)flags;
    nd->regions = g_slist_append(nd->regions, r);
}
void gtk_widget_path_iter_remove_region(GtkWidgetPath *p, gint pos, const gchar *name) {
    PathNode *nd = path_node_at(p, pos);
    if (!nd || !name) return;
    for (GSList *l = nd->regions; l; l = l->next) {
        PathRegion *r = l->data;
        if (strcmp(r->name, name) == 0) {
            g_free(r->name); g_free(r);
            nd->regions = slist_unlink(nd->regions, l);
            g_free(l);
            break;
        }
    }
}
void gtk_widget_path_iter_clear_regions(GtkWidgetPath *p, gint pos) {
    PathNode *nd = path_node_at(p, pos);
    if (!nd) return;
    for (GSList *l = nd->regions; l; l = l->next) { PathRegion *r = l->data; g_free(r->name); g_free(r); }
    g_slist_free(nd->regions);
    nd->regions = NULL;
}
GList *gtk_widget_path_iter_list_regions(const GtkWidgetPath *p, gint pos) {
    PathNode *nd = path_node_at(p, pos);
    GList *out = NULL;
    if (nd) for (GSList *l = nd->regions; l; l = l->next) out = g_list_append(out, ((PathRegion *)l->data)->name);
    return out;
}


/* ---------------- GtkStyleContext ---------------- */
typedef struct StyleRegion { char *name; guint flags; } StyleRegion;
typedef struct StyleProviderEntry { gpointer provider; guint priority; } StyleProviderEntry;
typedef struct StyleSnapshot {
    guint state; gint scale; gint direction; gint junction_sides;
    GSList *classes; GSList *regions;
} StyleSnapshot;
static GSList *g_screen_providers = NULL;

static void style_region_free(gpointer p) { StyleRegion *r = p; g_free(r->name); g_free(r); }
static GSList *slist_copy_strings(GSList *src) {
    GSList *out = NULL;
    for (GSList *l = src; l; l = l->next) out = g_slist_append(out, g_strdup(l->data));
    return out;
}
static GSList *slist_copy_regions(GSList *src) {
    GSList *out = NULL;
    for (GSList *l = src; l; l = l->next) {
        StyleRegion *r = l->data, *cp = g_malloc0(sizeof(StyleRegion));
        cp->name = g_strdup(r->name); cp->flags = r->flags;
        out = g_slist_append(out, cp);
    }
    return out;
}
GtkStyleContext *gtk_widget_get_style_context(GtkWidget *widget) {
    if (!widget) return NULL;
    GtkStyleContext *c = &widget->style;
    if (!c->owner_widget) {
        c->owner_widget = widget;
        if (c->scale == 0) c->scale = 1;
        if (c->direction == 0) c->direction = GTK_TEXT_DIR_LTR;
    }
    return c;
}
GType gtk_style_context_get_type(void) { return G_TYPE_GTK_STYLE_CONTEXT; }
GtkStyleContext *gtk_style_context_new(void) {
    GtkStyleContext *c = g_malloc0(sizeof(GtkStyleContext));
    c->scale = 1;
    c->direction = GTK_TEXT_DIR_LTR;
    c->path = gtk_widget_path_new();
    return c;
}
void gtk_style_context_add_provider_for_screen(GdkScreen *screen, GtkStyleProvider *provider, guint priority) {
    (void)screen;
    if (!provider) return;
    StyleProviderEntry *e = g_malloc0(sizeof(StyleProviderEntry));
    e->provider = provider; e->priority = priority;
    g_screen_providers = g_slist_append(g_screen_providers, e);
}
void gtk_style_context_remove_provider_for_screen(GdkScreen *screen, GtkStyleProvider *provider) {
    (void)screen;
    for (GSList *l = g_screen_providers; l; l = l->next) {
        StyleProviderEntry *e = l->data;
        if (e->provider == provider) {
            g_screen_providers = slist_unlink(g_screen_providers, l);
            g_free(l); g_free(e);
            return;
        }
    }
}
void gtk_style_context_add_provider(GtkStyleContext *c, GtkStyleProvider *provider, guint priority) {
    if (!c || !provider) return;
    StyleProviderEntry *e = g_malloc0(sizeof(StyleProviderEntry));
    e->provider = provider; e->priority = priority;
    c->providers = g_slist_append(c->providers, e);
}
void gtk_style_context_remove_provider(GtkStyleContext *c, GtkStyleProvider *provider) {
    if (!c) return;
    for (GSList *l = c->providers; l; l = l->next) {
        StyleProviderEntry *e = l->data;
        if (e->provider == provider) {
            c->providers = slist_unlink(c->providers, l);
            g_free(l); g_free(e);
            return;
        }
    }
}
void gtk_style_context_save(GtkStyleContext *c) {
    if (!c) return;
    StyleSnapshot *sn = g_malloc0(sizeof(StyleSnapshot));
    sn->state = c->state; sn->scale = c->scale; sn->direction = c->direction;
    sn->junction_sides = c->junction_sides;
    sn->classes = slist_copy_strings(c->classes);
    sn->regions = slist_copy_regions(c->regions);
    c->saved = g_slist_prepend(c->saved, sn);
}
void gtk_style_context_restore(GtkStyleContext *c) {
    if (!c || !c->saved) return;
    StyleSnapshot *sn = c->saved->data;
    GSList *head = c->saved;
    c->saved = slist_unlink(c->saved, head);
    g_free(head);
    c->state = sn->state; c->scale = sn->scale; c->direction = sn->direction;
    c->junction_sides = sn->junction_sides;
    for (GSList *l = c->classes; l; l = l->next) g_free(l->data);
    g_slist_free(c->classes);
    c->classes = sn->classes;
    for (GSList *l = c->regions; l; l = l->next) style_region_free(l->data);
    g_slist_free(c->regions);
    c->regions = sn->regions;
    g_free(sn);
}
GtkCssSection *gtk_style_context_get_section(GtkStyleContext *c, const gchar *property) {
    (void)c; (void)property; return NULL;
}
static void gvalue_set_string(GValue *v, const char *s) {
    if (!v) return;
    v->g_type = G_TYPE_STRING;
    v->data.v_pointer = (gpointer)g_strdup(s ? s : "");
}
void gtk_style_context_get_property(GtkStyleContext *c, const gchar *property, GtkStateFlags state, GValue *value) {
    (void)c; (void)state;
    if (!value) return;
    if (!property) { gvalue_set_string(value, ""); return; }
    if (strcmp(property, "color") == 0) gvalue_set_string(value, "rgb(30,30,30)");
    else if (strcmp(property, "background-color") == 0) gvalue_set_string(value, "rgb(245,245,245)");
    else if (strcmp(property, "border-color") == 0) gvalue_set_string(value, "rgb(190,190,190)");
    else gvalue_set_string(value, "");
}
void gtk_style_context_get_valist(GtkStyleContext *c, GtkStateFlags state, va_list args) {
    for (;;) {
        const gchar *prop = va_arg(args, const gchar *);
        if (!prop) break;
        GValue *val = va_arg(args, GValue *);
        gtk_style_context_get_property(c, prop, state, val);
    }
}
void gtk_style_context_get(GtkStyleContext *c, GtkStateFlags state, ...) {
    va_list args; va_start(args, state);
    gtk_style_context_get_valist(c, state, args);
    va_end(args);
}
GtkStateFlags gtk_style_context_get_state(GtkStyleContext *c) {
    if (!c) return GTK_STATE_FLAG_NORMAL;
    guint st = c->state;
    if (c->owner_widget) st |= gtk_widget_get_state_flags(c->owner_widget);
    return (GtkStateFlags)st;
}
void gtk_style_context_set_state(GtkStyleContext *c, guint flags) { if (c) c->state = flags; }
void gtk_style_context_set_scale(GtkStyleContext *c, gint scale) { if (c) c->scale = scale > 0 ? scale : 1; }
gint gtk_style_context_get_scale(GtkStyleContext *c) { return c ? c->scale : 1; }
gboolean gtk_style_context_state_is_running(GtkStyleContext *c, GtkStateType state, gdouble *progress) {
    (void)c; (void)state; if (progress) *progress = 1.0; return FALSE;
}
void gtk_style_context_set_path(GtkStyleContext *c, GtkWidgetPath *path) {
    if (!c) return;
    if (c->path) gtk_widget_path_unref(c->path);
    c->path = path ? gtk_widget_path_ref(path) : NULL;
}
const GtkWidgetPath *gtk_style_context_get_path(GtkStyleContext *c) {
    return c ? c->path : NULL;
}
void gtk_style_context_set_parent(GtkStyleContext *c, GtkStyleContext *parent) {
    if (c) c->parent = parent;
}
GtkStyleContext *gtk_style_context_get_parent(GtkStyleContext *c) { return c ? c->parent : NULL; }
static gboolean str_in_slist(GSList *l, const char *s) {
    if (!s) return FALSE;
    for (; l; l = l->next) if (strcmp(l->data, s) == 0) return TRUE;
    return FALSE;
}
void gtk_style_context_add_class(GtkStyleContext *c, const gchar *name) {
    if (!c || !name || str_in_slist(c->classes, name)) return;
    c->classes = g_slist_append(c->classes, g_strdup(name));
}
void gtk_style_context_remove_class(GtkStyleContext *c, const gchar *name) {
    if (!c || !name) return;
    for (GSList *l = c->classes; l; l = l->next) {
        if (strcmp(l->data, name) == 0) {
            g_free(l->data); c->classes = slist_unlink(c->classes, l); g_free(l); return;
        }
    }
}
gboolean gtk_style_context_has_class(GtkStyleContext *c, const gchar *name) {
    return c && str_in_slist(c->classes, name);
}
GList *gtk_style_context_list_classes(GtkStyleContext *c) {
    GList *out = NULL;
    if (c) for (GSList *l = c->classes; l; l = l->next) out = g_list_append(out, l->data);
    return out;
}
static StyleRegion *style_region_find(GtkStyleContext *c, const char *name) {
    if (!c || !name) return NULL;
    for (GSList *l = c->regions; l; l = l->next) {
        StyleRegion *r = l->data;
        if (strcmp(r->name, name) == 0) return r;
    }
    return NULL;
}
void gtk_style_context_add_region(GtkStyleContext *c, const gchar *name, GtkRegionFlags flags) {
    if (!c || !name) return;
    StyleRegion *r = style_region_find(c, name);
    if (!r) {
        r = g_malloc0(sizeof(StyleRegion));
        r->name = g_strdup(name);
        c->regions = g_slist_append(c->regions, r);
    }
    r->flags = (guint)flags;
}
void gtk_style_context_remove_region(GtkStyleContext *c, const gchar *name) {
    if (!c || !name) return;
    for (GSList *l = c->regions; l; l = l->next) {
        if (strcmp(((StyleRegion *)l->data)->name, name) == 0) {
            style_region_free(l->data);
            c->regions = slist_unlink(c->regions, l);
            g_free(l);
            return;
        }
    }
}
gboolean gtk_style_context_has_region(GtkStyleContext *c, const gchar *name, GtkRegionFlags *flags) {
    StyleRegion *r = style_region_find(c, name);
    if (!r) return FALSE;
    if (flags) *flags = (GtkRegionFlags)r->flags;
    return TRUE;
}
GList *gtk_style_context_list_regions(GtkStyleContext *c) {
    GList *out = NULL;
    if (c) for (GSList *l = c->regions; l; l = l->next) out = g_list_append(out, ((StyleRegion *)l->data)->name);
    return out;
}
void gtk_style_context_get_style_property(GtkStyleContext *c, const gchar *name, GValue *value) {
    gtk_style_context_get_property(c, name, gtk_style_context_get_state(c), value);
}
void gtk_style_context_get_style_valist(GtkStyleContext *c, va_list args) {
    (void)c; (void)args;
}
void gtk_style_context_get_style(GtkStyleContext *c, ...) { (void)c; }
GtkIconSet *gtk_style_context_lookup_icon_set(GtkStyleContext *c, const gchar *stock_id) {
    (void)c; (void)stock_id; return NULL;
}
void gtk_style_context_set_screen(GtkStyleContext *c, GdkScreen *screen) { if (c) c->screen = screen; }
GdkScreen *gtk_style_context_get_screen(GtkStyleContext *c) { return c ? c->screen : NULL; }
void gtk_style_context_set_frame_clock(GtkStyleContext *c, GdkFrameClock *fc) { if (c) c->frame_clock = fc; }
GdkFrameClock *gtk_style_context_get_frame_clock(GtkStyleContext *c) { return c ? c->frame_clock : NULL; }
void gtk_style_context_set_direction(GtkStyleContext *c, GtkTextDirection dir) { if (c) c->direction = (gint)dir; }
GtkTextDirection gtk_style_context_get_direction(GtkStyleContext *c) {
    return c ? (GtkTextDirection)c->direction : GTK_TEXT_DIR_LTR;
}
void gtk_style_context_set_junction_sides(GtkStyleContext *c, GtkJunctionSides sides) { if (c) c->junction_sides = (gint)sides; }
GtkJunctionSides gtk_style_context_get_junction_sides(GtkStyleContext *c) {
    return c ? (GtkJunctionSides)c->junction_sides : GTK_JUNCTION_NONE;
}
static int hexval(char ch) {
    if (ch >= '0' && ch <= '9') return ch - '0';
    if (ch >= 'a' && ch <= 'f') return ch - 'a' + 10;
    if (ch >= 'A' && ch <= 'F') return ch - 'A' + 10;
    return -1;
}
static gboolean parse_hex_rgba(const char *s, GdkRGBA *out) {
    if (!s || s[0] != '#') return FALSE;
    size_t n = strlen(s + 1);
    int v[8];
    if (n == 3 || n == 4) {
        for (size_t i = 0; i < n; i++) {
            int h = hexval(s[1 + i]);
            if (h < 0) return FALSE;
            v[i] = h * 17;
        }
        out->red = v[0] / 255.0; out->green = v[1] / 255.0; out->blue = v[2] / 255.0;
        out->alpha = (n == 4) ? v[3] / 255.0 : 1.0;
        return TRUE;
    }
    if (n != 6 && n != 8) return FALSE;
    for (size_t i = 0; i < n; i++) {
        int h = hexval(s[1 + i]);
        if (h < 0) return FALSE;
        v[i] = h;
    }
    out->red = (v[0] * 16 + v[1]) / 255.0;
    out->green = (v[2] * 16 + v[3]) / 255.0;
    out->blue = (v[4] * 16 + v[5]) / 255.0;
    out->alpha = (n == 8) ? (v[6] * 16 + v[7]) / 255.0 : 1.0;
    return TRUE;
}
gboolean gtk_style_context_lookup_color(GtkStyleContext *c, const gchar *name, GdkRGBA *color) {
    (void)c;
    if (!name || !color) return FALSE;
    if (parse_hex_rgba(name, color)) return TRUE;
    if (strcmp(name, "theme_fg_color") == 0) { color->red = 0.12; color->green = 0.12; color->blue = 0.12; color->alpha = 1; return TRUE; }
    if (strcmp(name, "theme_bg_color") == 0) { color->red = 0.94; color->green = 0.94; color->blue = 0.94; color->alpha = 1; return TRUE; }
    if (strcmp(name, "theme_base_color") == 0) { color->red = 1; color->green = 1; color->blue = 1; color->alpha = 1; return TRUE; }
    if (strcmp(name, "theme_selected_bg_color") == 0) { color->red = 0.20; color->green = 0.45; color->blue = 0.75; color->alpha = 1; return TRUE; }
    if (strcmp(name, "theme_selected_fg_color") == 0) { color->red = 1; color->green = 1; color->blue = 1; color->alpha = 1; return TRUE; }
    if (strcmp(name, "insensitive_fg_color") == 0) { color->red = 0.55; color->green = 0.55; color->blue = 0.55; color->alpha = 1; return TRUE; }
    if (strcmp(name, "error_color") == 0) { color->red = 0.85; color->green = 0.20; color->blue = 0.20; color->alpha = 1; return TRUE; }
    if (strcmp(name, "warning_color") == 0) { color->red = 0.90; color->green = 0.60; color->blue = 0.10; color->alpha = 1; return TRUE; }
    if (strcmp(name, "success_color") == 0) { color->red = 0.25; color->green = 0.65; color->blue = 0.30; color->alpha = 1; return TRUE; }
    if (strcmp(name, "white") == 0) { color->red = color->green = color->blue = 1; color->alpha = 1; return TRUE; }
    if (strcmp(name, "black") == 0) { color->red = color->green = color->blue = 0; color->alpha = 1; return TRUE; }
    if (strcmp(name, "red") == 0) { color->red = 1; color->green = color->blue = 0; color->alpha = 1; return TRUE; }
    if (strcmp(name, "green") == 0) { color->red = color->blue = 0; color->green = 1; color->alpha = 1; return TRUE; }
    if (strcmp(name, "blue") == 0) { color->red = color->green = 0; color->blue = 1; color->alpha = 1; return TRUE; }
    if (strcmp(name, "transparent") == 0) { color->red = color->green = color->blue = 0; color->alpha = 0; return TRUE; }
    return FALSE;
}
void gtk_style_context_notify_state_change(GtkStyleContext *c, GdkWindow *w, gpointer region_id, GtkStateType st, gboolean val) {
    (void)c; (void)w; (void)region_id; (void)st; (void)val;
}
void gtk_style_context_cancel_animations(GtkStyleContext *c, gpointer region_id) { (void)c; (void)region_id; }
void gtk_style_context_scroll_animations(GtkStyleContext *c, GdkWindow *w, gint dx, gint dy) { (void)c; (void)w; (void)dx; (void)dy; }
void gtk_style_context_push_animatable_region(GtkStyleContext *c, gpointer region_id) { (void)c; (void)region_id; }
void gtk_style_context_pop_animatable_region(GtkStyleContext *c) { (void)c; }
static void style_color_for(GtkStyleContext *c, GtkStateFlags state, GdkRGBA *color, int which) {
    if (!color) return;
    if (c && c->owner_widget) state |= gtk_widget_get_state_flags(c->owner_widget);
    if (which == 0) { /* fg */
        if (state & GTK_STATE_FLAG_INSENSITIVE) { color->red = color->green = color->blue = 0.55; color->alpha = 1; }
        else if (state & GTK_STATE_FLAG_LINK) { color->red = 0.10; color->green = 0.45; color->blue = 0.80; color->alpha = 1; }
        else { color->red = 0.12; color->green = 0.12; color->blue = 0.12; color->alpha = 1; }
    } else if (which == 1) { /* bg */
        if (state & GTK_STATE_FLAG_SELECTED) { color->red = 0.20; color->green = 0.45; color->blue = 0.75; color->alpha = 1; }
        else { color->red = 0.94; color->green = 0.94; color->blue = 0.94; color->alpha = 1; }
    } else { /* border */
        if (state & GTK_STATE_FLAG_FOCUSED) { color->red = 0.20; color->green = 0.45; color->blue = 0.75; color->alpha = 1; }
        else { color->red = 0.75; color->green = 0.75; color->blue = 0.75; color->alpha = 1; }
    }
}
void gtk_style_context_get_color(GtkStyleContext *c, GtkStateFlags state, GdkRGBA *color) {
    style_color_for(c, state, color, 0);
}
void gtk_style_context_get_background_color(GtkStyleContext *c, GtkStateFlags state, GdkRGBA *color) {
    style_color_for(c, state, color, 1);
}
void gtk_style_context_get_border_color(GtkStyleContext *c, GtkStateFlags state, GdkRGBA *color) {
    style_color_for(c, state, color, 2);
}
PangoFontDescription *gtk_style_context_get_font(GtkStyleContext *c, GtkStateFlags state) {
    (void)c; (void)state; return NULL;
}
void gtk_style_context_get_border(GtkStyleContext *c, GtkStateFlags state, GtkBorder *b) {
    (void)c; (void)state;
    if (b) { b->left = 1; b->top = 1; b->right = 1; b->bottom = 1; }
}
void gtk_style_context_get_padding(GtkStyleContext *c, GtkStateFlags state, GtkBorder *b) {
    (void)c; (void)state;
    if (b) { b->left = 6; b->top = 4; b->right = 6; b->bottom = 4; }
}
void gtk_style_context_get_margin(GtkStyleContext *c, GtkStateFlags state, GtkBorder *b) {
    (void)c; (void)state;
    if (b) { b->left = b->top = b->right = b->bottom = 0; }
}
void gtk_style_context_invalidate(GtkStyleContext *c) { (void)c; }
void gtk_style_context_reset_widgets(GdkScreen *screen) { (void)screen; }
void gtk_style_context_set_background(GtkStyleContext *c, GdkWindow *w) { (void)c; (void)w; }
char *gtk_style_context_to_string(GtkStyleContext *c, GtkStyleContextPrintFlags flags) {
    (void)flags;
    GString *s = g_string_new("GtkStyleContext(");
    if (!c) { g_string_append(s, "null)"); }
    else {
        g_string_append_printf(s, "state=%u scale=%d direction=%d classes=[", (unsigned)gtk_style_context_get_state(c), c->scale, c->direction);
        gboolean first = TRUE;
        for (GSList *l = c->classes; l; l = l->next) {
            if (!first) g_string_append_c(s, ',');
            g_string_append(s, l->data); first = FALSE;
        }
        g_string_append(s, "] regions=[");
        first = TRUE;
        for (GSList *l = c->regions; l; l = l->next) {
            if (!first) g_string_append_c(s, ',');
            g_string_append(s, ((StyleRegion *)l->data)->name); first = FALSE;
        }
        g_string_append_printf(s, "] providers=%u)", g_slist_length(c->providers));
    }
    char *out = g_strdup(s->str ? s->str : "");
    g_string_free(s, TRUE);
    return out;
}

/* ---------------- GtkCssProvider ---------------- */
struct _GtkCssProvider { char *css; char *origin; };
GQuark gtk_css_provider_error_quark(void) { return 7; }
GType gtk_css_provider_get_type(void) { return G_TYPE_GTK_CSS_PROVIDER; }
GtkCssProvider *gtk_css_provider_new(void) {
    GtkCssProvider *p = g_malloc0(sizeof(GtkCssProvider));
    p->css = g_strdup("");
    return p;
}
char *gtk_css_provider_to_string(GtkCssProvider *p) { return g_strdup(p && p->css ? p->css : ""); }
gboolean gtk_css_provider_load_from_data(GtkCssProvider *p, const gchar *data, gssize length, GError **error) {
    if (!p) return FALSE;
    g_free(p->css);
    if (!data) { p->css = g_strdup(""); return TRUE; }
    size_t n = length < 0 ? strlen(data) : (size_t)length;
    char *buf = g_malloc(n + 1);
    memcpy(buf, data, n); buf[n] = '\0';
    p->css = buf;
    if (error) *error = NULL;
    return TRUE;
}
static char *read_whole_file(const char *path, gssize *len_out) {
    FILE *f = fopen(path, "rb");
    if (!f) return NULL;
    fseek(f, 0, SEEK_END);
    long n = ftell(f);
    fseek(f, 0, SEEK_SET);
    if (n < 0) { fclose(f); return NULL; }
    char *buf = g_malloc((size_t)n + 1);
    size_t got = fread(buf, 1, (size_t)n, f);
    fclose(f);
    buf[got] = '\0';
    if (len_out) *len_out = (gssize)got;
    return buf;
}
gboolean gtk_css_provider_load_from_file(GtkCssProvider *p, GFile *file, GError **error) {
    (void)p; (void)file;
    if (error) *error = NULL;
    return FALSE;
}
gboolean gtk_css_provider_load_from_path(GtkCssProvider *p, const gchar *path, GError **error) {
    if (!p || !path) return FALSE;
    gssize len = 0;
    char *buf = read_whole_file(path, &len);
    if (!buf) {
        char *joined = g_strdup_printf("%s/gtk.css", path);
        buf = read_whole_file(joined, &len);
        g_free(joined);
    }
    if (!buf) {
        if (error) *error = NULL;
        return FALSE;
    }
    gboolean ok = gtk_css_provider_load_from_data(p, buf, len, error);
    g_free(buf);
    return ok;
}
void gtk_css_provider_load_from_resource(GtkCssProvider *p, const gchar *resource_path) {
    if (!p) return;
    if (resource_path) {
        const char *rel = resource_path;
        if (strncmp(rel, "/org/", 5) == 0 || strncmp(rel, "/com/", 5) == 0) {
            /* map /org/name/... style resource paths under ./data or ./resources if present */
            char *cand = g_strdup_printf("data%s", rel);
            gssize len = 0;
            char *buf = read_whole_file(cand, &len);
            if (buf) { gtk_css_provider_load_from_data(p, buf, len, NULL); g_free(buf); g_free(cand); return; }
            g_free(cand);
        }
    }
    g_free(p->css);
    p->css = g_strdup("");
}
static GtkCssProvider *g_default_provider = NULL;
GtkCssProvider *gtk_css_provider_get_default(void) {
    if (!g_default_provider) g_default_provider = gtk_css_provider_new();
    return g_default_provider;
}
GtkCssProvider *gtk_css_provider_get_named(const gchar *name, const gchar *variant) {
    (void)variant;
    GtkCssProvider *p = gtk_css_provider_new();
    if (name) {
        g_free(p->origin);
        p->origin = g_strdup(name);
    }
    return p;
}
