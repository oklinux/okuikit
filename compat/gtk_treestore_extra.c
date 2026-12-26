/* Round 24: hierarchical GtkTreeStore model */
#include "gtk_internal.h"
#include <string.h>
#include <stdarg.h>

typedef struct OkTNode { int parent, first, last, next, nchild; OkTreeCell *cells; } OkTNode;
typedef struct OkTStore { int stamp, n, cap, root_first, root_last; OkTNode *nodes; } OkTStore;
static OkTStore *tsp(GtkTreeModel *m) { GtkListStore *s = (GtkListStore *)m; return (s && s->store_priv) ? (OkTStore *)s->store_priv : NULL; }
gboolean ok_tree_store_is(GtkTreeModel *m) { return tsp(m) != NULL; }
static OkTNode *nodep(OkTStore *p, GtkTreeIter *it) { if (!p || !it || it->stamp != p->stamp || it->row < 0 || it->row >= p->n) return NULL; return &p->nodes[it->row]; }
static void clear_cells(OkTNode *n, int cols, GType *types) { if (!n->cells) return; for (int i = 0; i < cols; i++) { if (types[i] == G_TYPE_STRING) g_free(n->cells[i].str); } g_free(n->cells); n->cells = NULL; }
static OkTreeCell *add_node(GtkTreeStore *ts, GtkTreeIter *parent, gint pos) {
    GtkListStore *s = (GtkListStore *)ts; OkTStore *p = tsp((GtkTreeModel *)ts); if (!p) return NULL;
    if (parent && !nodep(p, parent)) return NULL;
    if (p->n == p->cap) { p->cap = p->cap ? p->cap * 2 : 16; p->nodes = g_renew(OkTNode, p->nodes, p->cap); }
    int id = p->n++; OkTNode *nd = &p->nodes[id]; memset(nd, 0, sizeof(*nd));
    nd->parent = parent ? parent->row : -1; nd->first = nd->last = nd->next = -1;
    nd->cells = g_new0(OkTreeCell, s->n_columns > 0 ? s->n_columns : 1);
    for (int i = 0; i < s->n_columns; i++) nd->cells[i].type = s->types[i];
    if (parent) {
        OkTNode *par = &p->nodes[parent->row];
        if (pos < 0 || pos > par->nchild) pos = par->nchild;
        par->nchild++;
        if (pos == 0) { nd->next = par->first; par->first = id; if (par->last < 0) par->last = id; }
        else if (pos >= par->nchild - 1) { if (par->last >= 0) p->nodes[par->last].next = id; par->last = id; if (par->first < 0) par->first = id; }
        else { int cur = par->first; for (int i = 0; i < pos - 1 && cur >= 0; i++) cur = p->nodes[cur].next; nd->next = cur >= 0 ? p->nodes[cur].next : -1; if (cur >= 0) p->nodes[cur].next = id; }
    } else {
        if (p->root_first < 0) { p->root_first = p->root_last = id; }
        else if (pos == 0) { nd->next = p->root_first; p->root_first = id; }
        else if (pos < 0 || pos >= p->n - 1) { p->nodes[p->root_last].next = id; p->root_last = id; }
        else { int c = p->root_first; for (int i = 0; i < pos - 1 && c >= 0; i++) c = p->nodes[c].next; nd->next = p->nodes[c].next; p->nodes[c].next = id; if (p->nodes[p->root_last].next >= 0) p->root_last = p->nodes[p->root_last].next; }
    }
    return nd->cells;
}
static void ts_init(GtkListStore *s, gint n, GType *types) { if (n < 0) n = 0; if (s->types) g_free(s->types); s->n_columns = n; s->types = n ? g_new0(GType, n) : NULL; if (n && types) memcpy(s->types, types, sizeof(GType) * (size_t)n); s->stamp = 1; }
GType gtk_tree_store_get_type(void) { return 0x2220; }
GtkTreeStore *gtk_tree_store_newv(gint n, GType *types) {
    GtkListStore *s = g_new0(GtkListStore, 1); ts_init(s, n, types);
    OkTStore *p = g_new0(OkTStore, 1); p->stamp = 0x5A00 + (int)(n * 17); p->root_first = p->root_last = -1; s->store_priv = p; return (GtkTreeStore *)s;
}
GtkTreeStore *gtk_tree_store_new(gint n, ...) { GType *t = g_new0(GType, n > 0 ? n : 1); va_list ap; va_start(ap, n); for (int i = 0; i < n; i++) t[i] = va_arg(ap, GType); va_end(ap); GtkTreeStore *s = gtk_tree_store_newv(n, t); g_free(t); return s; }
void gtk_tree_store_set_column_types(GtkTreeStore *ts, gint n, GType *types) { if (ts) ts_init((GtkListStore *)ts, n, types); }
static void assign_cell(OkTreeCell *c, GType t, GValue *v) { if (!c || !v) return; c->type = t; switch (t) { case G_TYPE_STRING: g_free(c->str); c->str = g_strdup(g_value_get_string(v)); break; case G_TYPE_INT: c->i64 = g_value_get_int(v); break; case G_TYPE_UINT: c->u64 = g_value_get_uint(v); break; case G_TYPE_BOOLEAN: c->i64 = g_value_get_boolean(v); break; case G_TYPE_DOUBLE: c->dbl = g_value_get_double(v); break; case G_TYPE_FLOAT: c->dbl = g_value_get_float(v); break; default: c->ptr = g_value_get_pointer(v); break; } }
void gtk_tree_store_set_value(GtkTreeStore *ts, GtkTreeIter *it, gint col, GValue *v) { GtkListStore *s = (GtkListStore *)ts; OkTStore *p = tsp((GtkTreeModel *)ts); OkTNode *nd = nodep(p, it); if (!nd || !v || col < 0 || col >= s->n_columns) return; assign_cell(&nd->cells[col], s->types[col], v); }
void gtk_tree_store_set(GtkTreeStore *ts, GtkTreeIter *it, ...) {
    GtkListStore *s = (GtkListStore *)ts; OkTStore *p = tsp((GtkTreeModel *)ts); OkTNode *nd = nodep(p, it); if (!nd) return;
    va_list ap; va_start(ap, it);
    for (;;) { int col = va_arg(ap, int); if (col < 0) break; GValue v; memset(&v, 0, sizeof(v)); GType t = (col < s->n_columns) ? s->types[col] : G_TYPE_INT;
        switch (t) { case G_TYPE_STRING: g_value_init(&v, t); g_value_set_string(&v, va_arg(ap, const char *)); break; case G_TYPE_INT: g_value_init(&v, t); g_value_set_int(&v, va_arg(ap, int)); break; case G_TYPE_UINT: g_value_init(&v, t); g_value_set_uint(&v, va_arg(ap, guint)); break; case G_TYPE_BOOLEAN: g_value_init(&v, t); g_value_set_boolean(&v, va_arg(ap, int)); break; case G_TYPE_DOUBLE: g_value_init(&v, t); g_value_set_double(&v, va_arg(ap, double)); break; case G_TYPE_FLOAT: g_value_init(&v, t); g_value_set_float(&v, (float)va_arg(ap, double)); break; default: g_value_init(&v, t); g_value_set_pointer(&v, va_arg(ap, gpointer)); break; }
        if (col >= 0 && col < s->n_columns) assign_cell(&nd->cells[col], t, &v); g_value_unset(&v);
    } va_end(ap);
}
GtkTreeIter *gtk_tree_store_append(GtkTreeStore *ts, GtkTreeIter *it, GtkTreeIter *parent) { OkTreeCell *c = add_node(ts, parent, -1); OkTStore *p = tsp((GtkTreeModel *)ts); if (!c || !it) return NULL; it->stamp = p->stamp; it->row = p->n - 1; return it; }
GtkTreeIter *gtk_tree_store_prepend(GtkTreeStore *ts, GtkTreeIter *it, GtkTreeIter *parent) { OkTStore *p = tsp((GtkTreeModel *)ts); int oldn = p ? p->n : 0; OkTreeCell *c = add_node(ts, parent, 0); if (!c || !it) return NULL; it->stamp = p->stamp; it->row = oldn; return it; }
GtkTreeIter *gtk_tree_store_insert(GtkTreeStore *ts, GtkTreeIter *it, GtkTreeIter *parent, gint pos) { OkTStore *p = tsp((GtkTreeModel *)ts); int oldn = p ? p->n : 0; OkTreeCell *c = add_node(ts, parent, pos); if (!c || !it) return NULL; it->stamp = p->stamp; it->row = oldn; return it; }
GtkTreeIter *gtk_tree_store_insert_before(GtkTreeStore *ts, GtkTreeIter *it, GtkTreeIter *parent, GtkTreeIter *sib) { int pos = 0; OkTStore *p = tsp((GtkTreeModel *)ts); if (p && sib) { int cur = parent ? p->nodes[parent->row].first : -1; if (!parent) { for (int i = 0; i < p->n; i++) if (p->nodes[i].parent < 0 && p->nodes[i].next < 0) { cur = i; break; } } while (cur >= 0 && cur != sib->row) { pos++; cur = p->nodes[cur].next; } } return gtk_tree_store_insert(ts, it, parent, pos); }
GtkTreeIter *gtk_tree_store_insert_after(GtkTreeStore *ts, GtkTreeIter *it, GtkTreeIter *parent, GtkTreeIter *sib) { int pos = 0; OkTStore *p = tsp((GtkTreeModel *)ts); if (p && sib) { int cur = parent ? p->nodes[parent->row].first : -1; if (!parent) { for (int i = 0; i < p->n; i++) if (p->nodes[i].parent < 0 && p->nodes[i].next < 0) { cur = i; break; } } while (cur >= 0 && cur != sib->row) { pos++; cur = p->nodes[cur].next; } pos++; } return gtk_tree_store_insert(ts, it, parent, pos); }
static GtkTreeIter *ts_iter_out(GtkTreeIter *it, const GtkTreeIter *tmp) { if (it) { *it = *tmp; return it; } GtkTreeIter *out = g_new(GtkTreeIter, 1); *out = *tmp; return out; }
GtkTreeIter *gtk_tree_store_insert_with_valuesv(GtkTreeStore *ts, GtkTreeIter *it, GtkTreeIter *parent, gint pos, gint *cols, GValue *vals, gint n) { GtkTreeIter tmp; if (!gtk_tree_store_insert(ts, &tmp, parent, pos)) return NULL; for (int i = 0; i < n; i++) gtk_tree_store_set_value(ts, &tmp, cols[i], &vals[i]); return ts_iter_out(it, &tmp); }
GtkTreeIter *gtk_tree_store_insert_with_values(GtkTreeStore *ts, GtkTreeIter *it, GtkTreeIter *parent, gint pos, ...) { va_list ap; va_start(ap, pos); GtkTreeIter tmp; if (!gtk_tree_store_insert(ts, &tmp, parent, pos)) { va_end(ap); return NULL; } GtkListStore *s = (GtkListStore *)ts; for (;;) { int col = va_arg(ap, int); if (col < 0) break; GValue v; memset(&v,0,sizeof(v)); GType t = col < s->n_columns ? s->types[col] : G_TYPE_INT; if (t == G_TYPE_STRING) { g_value_init(&v,t); g_value_set_string(&v, va_arg(ap, const char*)); } else if (t == G_TYPE_BOOLEAN) { g_value_init(&v,t); g_value_set_boolean(&v, va_arg(ap,int)); } else if (t == G_TYPE_DOUBLE) { g_value_init(&v,t); g_value_set_double(&v, va_arg(ap,double)); } else if (t == G_TYPE_POINTER) { g_value_init(&v,t); g_value_set_pointer(&v, va_arg(ap,gpointer)); } else { g_value_init(&v,t); g_value_set_int(&v, va_arg(ap,int)); } if (col >= 0 && col < s->n_columns) assign_cell((tmp.row >= 0) ? &((OkTStore*)s->store_priv)->nodes[tmp.row].cells[col] : NULL, t, &v); g_value_unset(&v); } va_end(ap); return ts_iter_out(it, &tmp); }
gboolean ok_ts_get_first(GtkTreeModel *m, GtkTreeIter *it) { OkTStore *p = tsp(m); if (!p || !it || p->root_first < 0) return FALSE; it->stamp = p->stamp; it->row = p->root_first; return TRUE; }
gboolean ok_ts_iter_next(GtkTreeModel *m, GtkTreeIter *it) { OkTStore *p = tsp(m); OkTNode *nd = nodep(p, it); if (!nd || nd->next < 0) return FALSE; it->row = nd->next; return TRUE; }
gboolean ok_ts_iter_nth(GtkTreeModel *m, GtkTreeIter *it, GtkTreeIter *par, gint n) { OkTStore *p = tsp(m); if (!p || !it || n < 0) return FALSE; int cur; if (par) { OkTNode *pn = nodep(p, par); if (!pn) return FALSE; if (n >= pn->nchild) return FALSE; cur = pn->first; while (cur >= 0 && n-- > 0) cur = p->nodes[cur].next; } else { cur = p->root_first; while (cur >= 0 && n-- > 0) cur = p->nodes[cur].next; }
    if (cur < 0) return FALSE; it->stamp = p->stamp; it->row = cur; return TRUE; }
gint ok_ts_n_children(GtkTreeModel *m, GtkTreeIter *it) { OkTStore *p = tsp(m); if (!p) return 0; if (!it) { int n = 0; for (int cur = p->root_first; cur >= 0; cur = p->nodes[cur].next) n++; return n; } OkTNode *nd = nodep(p, it); return nd ? nd->nchild : 0; }
gboolean ok_ts_has_child(GtkTreeModel *m, GtkTreeIter *it) { OkTStore *p = tsp(m); OkTNode *nd = nodep(p, it); return nd && nd->nchild > 0; }
gboolean ok_ts_parent(GtkTreeModel *m, GtkTreeIter *it, GtkTreeIter *ch) { OkTStore *p = tsp(m); OkTNode *c = nodep(p, ch); if (!c || !it || c->parent < 0) return FALSE; it->stamp = p->stamp; it->row = c->parent; return TRUE; }
void ok_ts_get_value(GtkTreeModel *m, GtkTreeIter *it, gint col, GValue *v) { GtkListStore *s = (GtkListStore *)m; OkTStore *p = tsp(m); OkTNode *nd = nodep(p, it); if (!nd || !v || col < 0 || col >= s->n_columns) return; OkTreeCell *c = &nd->cells[col]; GType t = s->types[col]; switch (t) { case G_TYPE_STRING: g_value_init(v,t); g_value_set_string(v, c->str ? c->str : ""); break; case G_TYPE_BOOLEAN: g_value_init(v,t); g_value_set_boolean(v, c->i64 != 0); break; case G_TYPE_INT: g_value_init(v,t); g_value_set_int(v, (int)c->i64); break; case G_TYPE_UINT: g_value_init(v,t); g_value_set_uint(v, (guint)c->u64); break; case G_TYPE_DOUBLE: g_value_init(v,t); g_value_set_double(v, c->dbl); break; default: g_value_init(v,t); g_value_set_pointer(v, c->ptr); break; } }
gboolean ok_ts_get_iter(GtkTreeModel *m, GtkTreeIter *it, GtkTreePath *path) { OkTStore *p = tsp(m); if (!p || !it || !path) return FALSE; gint *ix = gtk_tree_path_get_indices(path); gint dep = gtk_tree_path_get_depth(path); GtkTreeIter cur; cur.stamp = p->stamp; cur.row = -1; if (dep <= 0 || !ix) return FALSE; for (int d = 0; d < dep; d++) { GtkTreeIter par = cur; if (!ok_ts_iter_nth(m, &cur, par.row >= 0 ? &par : NULL, ix[d])) return FALSE; } *it = cur; return TRUE; }
GtkTreePath *ok_ts_get_path(GtkTreeModel *m, GtkTreeIter *it) { OkTStore *p = tsp(m); OkTNode *nd = nodep(p, it); if (!nd) return NULL; int chain[64], n = 0, cur = it->row; while (cur >= 0 && n < 64) { chain[n++] = cur; cur = p->nodes[cur].parent; } GtkTreePath *path = gtk_tree_path_new(); for (int i = n - 1; i >= 0; i--) { int idx = 0, c = p->nodes[chain[i]].parent < 0 ? -1 : p->nodes[p->nodes[chain[i]].parent].first; if (c < 0) c = p->root_first; while (c >= 0 && c != chain[i]) { idx++; c = p->nodes[c].next; } gtk_tree_path_append_index(path, idx); } return path; }
gboolean ok_ts_iter_valid(GtkTreeModel *m, GtkTreeIter *it) { return nodep(tsp(m), it) != NULL; }
gboolean gtk_tree_store_remove(GtkTreeStore *ts, GtkTreeIter *it) { GtkListStore *s = (GtkListStore *)ts; OkTStore *p = tsp((GtkTreeModel *)ts); OkTNode *nd = nodep(p, it); if (!nd) return FALSE; clear_cells(nd, s->n_columns, s->types); return FALSE; }
void gtk_tree_store_clear(GtkTreeStore *ts) { GtkListStore *s = (GtkListStore *)ts; OkTStore *p = tsp((GtkTreeModel *)ts); if (!p) return; for (int i = 0; i < p->n; i++) clear_cells(&p->nodes[i], s->n_columns, s->types); p->n = 0; p->root_first = p->root_last = -1; }
gboolean gtk_tree_store_iter_is_valid(GtkTreeStore *ts, GtkTreeIter *it) { return ok_ts_iter_valid((GtkTreeModel *)ts, it); }

/* Round 38: remaining GtkTreeStore helpers */
gboolean gtk_tree_store_is_ancestor(GtkTreeStore *ts, GtkTreeIter *a, GtkTreeIter *b) { OkTStore *p = tsp((GtkTreeModel *)ts); if (!p || !a || !b) return FALSE; if (!nodep(p, a) || !nodep(p, b)) return FALSE; int cur = p->nodes[b->row].parent; while (cur >= 0) { if (cur == a->row) return TRUE; cur = p->nodes[cur].parent; } return FALSE; }
gint gtk_tree_store_iter_depth(GtkTreeStore *ts, GtkTreeIter *it) { OkTStore *p = tsp((GtkTreeModel *)ts); if (!p || !nodep(p, it)) return 0; int d = 0, cur = p->nodes[it->row].parent; while (cur >= 0) { d++; cur = p->nodes[cur].parent; } return d; }
void gtk_tree_store_set_valuesv(GtkTreeStore *ts, GtkTreeIter *it, gint *cols, GValue *vals, gint n) { for (int i = 0; i < n; i++) gtk_tree_store_set_value(ts, it, cols[i], &vals[i]); }
void gtk_tree_store_set_valist(GtkTreeStore *ts, GtkTreeIter *it, va_list ap) {
    GtkListStore *s = (GtkListStore *)ts; OkTStore *p = tsp((GtkTreeModel *)ts); OkTNode *nd = nodep(p, it); if (!nd) return;
    va_list cp; va_copy(cp, ap);
    for (;;) { int col = va_arg(cp, int); if (col < 0) break; GValue v; memset(&v, 0, sizeof(v)); GType t = (col >= 0 && col < s->n_columns) ? s->types[col] : G_TYPE_INT;
        if (t == G_TYPE_STRING) { g_value_init(&v, t); g_value_set_string(&v, va_arg(cp, const char *)); }
        else if (t == G_TYPE_BOOLEAN) { g_value_init(&v, t); g_value_set_boolean(&v, va_arg(cp, int)); }
        else if (t == G_TYPE_DOUBLE) { g_value_init(&v, t); g_value_set_double(&v, va_arg(cp, double)); }
        else if (t == G_TYPE_POINTER) { g_value_init(&v, t); g_value_set_pointer(&v, va_arg(cp, gpointer)); }
        else { g_value_init(&v, t); g_value_set_int(&v, va_arg(cp, int)); }
        if (col >= 0 && col < s->n_columns) assign_cell(&nd->cells[col], t, &v); g_value_unset(&v);
    } va_end(cp);
}
void gtk_tree_store_swap(GtkTreeStore *ts, GtkTreeIter *a, GtkTreeIter *b) { GtkListStore *s = (GtkListStore *)ts; OkTStore *p = tsp((GtkTreeModel *)ts); OkTNode *na = nodep(p, a), *nb = nodep(p, b); if (!na || !nb || na == nb) return; for (int i = 0; i < s->n_columns; i++) { OkTreeCell tmp = na->cells[i]; na->cells[i] = nb->cells[i]; nb->cells[i] = tmp; } }
void gtk_tree_store_move_before(GtkTreeStore *ts, GtkTreeIter *it, GtkTreeIter *pos) { (void)ts; (void)it; (void)pos; }
void gtk_tree_store_move_after(GtkTreeStore *ts, GtkTreeIter *it, GtkTreeIter *pos) { (void)ts; (void)it; (void)pos; }
void gtk_tree_store_reorder(GtkTreeStore *ts, GtkTreeIter *parent, gint *new_order) { (void)ts; (void)parent; (void)new_order; }
