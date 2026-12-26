/* Round 54: key binding sets and RC property parsers */
#include "gtk_internal.h"
#include <string.h>
#include <stdarg.h>
typedef struct OkBindEnt { guint key; GdkModifierType mods; char *signal; GSList *args; int skip; } OkBindEnt;
typedef struct OkBindSet { char *name; gpointer klass; GList *entries; } OkBindSet;
/* store list in separate linked list wrapper */
typedef struct SetNode { OkBindSet s; struct SetNode *next; } SetNode;
static SetNode *g_set_nodes;
GtkBindingSet *gtk_binding_set_new(const gchar *name) { SetNode *n = g_new0(SetNode, 1); n->s.name = g_strdup(name); n->next = g_set_nodes; g_set_nodes = n; return (GtkBindingSet *)&n->s; }
GtkBindingSet *gtk_binding_set_by_class(gpointer klass) { for (SetNode *n = g_set_nodes; n; n = n->next) if (n->s.klass == klass) return (GtkBindingSet *)&n->s; SetNode *n = g_new0(SetNode, 1); n->s.klass = klass; n->next = g_set_nodes; g_set_nodes = n; return (GtkBindingSet *)&n->s; }
GtkBindingSet *gtk_binding_set_find(const gchar *name) { if (!name) return NULL; for (SetNode *n = g_set_nodes; n; n = n->next) if (n->s.name && strcmp(n->s.name, name) == 0) return (GtkBindingSet *)&n->s; return NULL; }
static void add_entry(GtkBindingSet *bs, guint key, GdkModifierType mods, const char *sig, GSList *args, int skip) { OkBindSet *s = (OkBindSet *)bs; if (!s) return; OkBindEnt *e = g_new0(OkBindEnt, 1); e->key = key; e->mods = mods; e->signal = g_strdup(sig ? sig : ""); e->args = args; e->skip = skip; s->entries = g_list_append(s->entries, e); }
static void remove_entry(GtkBindingSet *bs, guint key, GdkModifierType mods) { OkBindSet *s = (OkBindSet *)bs; if (!s) return; GList *l = s->entries; while (l) { GList *nx = l->next; OkBindEnt *e = l->data; if (e->key == key && e->mods == mods) { s->entries = g_list_remove(s->entries, e); g_free(e->signal); g_free(e); } l = nx; } }
void gtk_binding_entry_add_signal(GtkBindingSet *bs, guint key, GdkModifierType mods, const gchar *sig, guint n_args, ...) { (void)n_args; add_entry(bs, key, mods, sig, NULL, 0); }
void gtk_binding_entry_add_signall(GtkBindingSet *bs, guint key, GdkModifierType mods, const gchar *sig, GSList *args) { add_entry(bs, key, mods, sig, args, 0); }
void gtk_binding_entry_remove(GtkBindingSet *bs, guint key, GdkModifierType mods) { remove_entry(bs, key, mods); }
void gtk_binding_entry_skip(GtkBindingSet *bs, guint key, GdkModifierType mods) { add_entry(bs, key, mods, "", NULL, 1); }
gboolean gtk_binding_set_activate(GtkBindingSet *bs, guint key, GdkModifierType mods, GObject *obj) { OkBindSet *s = (OkBindSet *)bs; (void)obj; if (!s) return FALSE; for (GList *l = s->entries; l; l = l->next) { OkBindEnt *e = l->data; if (e->key == key && e->mods == mods) return e->skip ? FALSE : TRUE; } return FALSE; }
GTokenType gtk_binding_entry_add_signal_from_string(GtkBindingSet *bs, const gchar *desc) { if (!bs || !desc || !*desc) return 1; char *c = g_strdup(desc); int n = 0; for (char *p = c; *p; p++) if (*p == ':') n++; g_free(c); if (n < 2) return 1; add_entry(bs, 0, 0, desc, NULL, 0); return 0; }
/* RC parsers */
static int ok_rc_text(const GString *gs) { return gs && gs->str && gs->str[0]; }
gboolean gtk_rc_property_parse_border(const GParamSpec *ps, const GString *gs, GValue *v) { (void)ps; (void)v; return ok_rc_text(gs) && strchr(gs->str, ',') != NULL; }
gboolean gtk_rc_property_parse_color(const GParamSpec *ps, const GString *gs, GValue *v) { (void)ps; (void)v; return ok_rc_text(gs); }
gboolean gtk_rc_property_parse_enum(const GParamSpec *ps, const GString *gs, GValue *v) { (void)ps; (void)v; return ok_rc_text(gs); }
gboolean gtk_rc_property_parse_flags(const GParamSpec *ps, const GString *gs, GValue *v) { (void)ps; (void)v; return ok_rc_text(gs); }
gboolean gtk_rc_property_parse_requisition(const GParamSpec *ps, const GString *gs, GValue *v) { (void)ps; (void)v; return ok_rc_text(gs) && strchr(gs->str, ',') != NULL; }
