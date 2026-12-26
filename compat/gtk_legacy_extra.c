/* GTK1/GTK2 legacy compatibility core: object/type/signal/data, CList, table, text, progress, combo, tooltips */
#include "gtk_internal.h"
#include "gtk/gtk_legacy_types.h"
#include "gtk/gtk_legacy_macros.h"
extern GtkWidget *gtk_table_new(guint rows, guint columns, gboolean homogeneous);
extern int gtk_clist_insert(GtkCList *clist, gint row, gchar *text[]);
extern void g_object_set_qdata(GObject *object, GQuark quark, gpointer data);
extern void g_object_set_qdata_full(GObject *object, GQuark quark, gpointer data, GDestroyNotify destroy);
#include <string.h>
#include <stdarg.h>
#include <stdio.h>
guint gtk_signal_lookup(const gchar *name, GtkType object_type);
void gtk_clist_set_row_data_full(GtkCList *c,gint row,gpointer data,GtkDestroyNotify destroy);

/* ---------------- legacy type registry ---------------- */
typedef struct OkLType { GtkType id; char *name; GtkType parent; gpointer klass; struct OkLType *next; } OkLType;
static OkLType *g_ltypes; static GtkType g_next_ltype = 0x1000;
static OkLType *ltype_find(GtkType id) { for (OkLType *t = g_ltypes; t; t = t->next) if (t->id == id) return t; return NULL; }
static OkLType *ltype_by_name(const char *name) { for (OkLType *t = g_ltypes; t; t = t->next) if (t->name && strcmp(t->name, name) == 0) return t; return NULL; }
GtkType gtk_type_unique(GtkType parent_type, const GtkTypeInfo *type_info) {
    (void)type_info; OkLType *t = g_new0(OkLType, 1); t->id = g_next_ltype++; t->parent = parent_type;
    char buf[32]; snprintf(buf, sizeof buf, "GtkLegacyType%u", (unsigned)t->id); t->name = g_strdup(buf);
    t->klass = g_new0(char, 64); t->next = g_ltypes; g_ltypes = t; return t->id;
}
GtkType gtk_type_register_enum(const gchar *name, GtkEnumValue *values) { (void)values; GtkType id = gtk_type_unique(0, NULL); OkLType *t = ltype_find(id); if (t) { g_free(t->name); t->name = g_strdup(name ? name : "GtkEnum"); } return id; }
GtkType gtk_type_register_flags(const gchar *name, GtkFlagValue *values) { (void)values; GtkType id = gtk_type_unique(0, NULL); OkLType *t = ltype_find(id); if (t) { g_free(t->name); t->name = g_strdup(name ? name : "GtkFlags"); } return id; }
GtkType gtk_type_from_name(const gchar *name) { if (!name) return 0; OkLType *t = ltype_by_name(name); return t ? t->id : 0; }
gchar *gtk_type_name(guint type) { OkLType *t = ltype_find((GtkType)type); return t ? g_strdup(t->name) : g_strdup("invalid"); }
GtkType gtk_type_parent(GtkType type) { OkLType *t = ltype_find(type); return t ? t->parent : 0; }
gboolean gtk_type_is_a(GtkType type, GtkType is_a_type) { for (GtkType cur = type; cur; ) { if (cur == is_a_type) return TRUE; OkLType *t = ltype_find(cur); cur = t ? t->parent : 0; } return is_a_type == 0; }
gpointer gtk_type_class(GtkType type) { OkLType *t = ltype_find(type); return t ? t->klass : NULL; }
gpointer gtk_type_parent_class(GtkType type) { OkLType *t = ltype_find(type); return t && t->parent ? gtk_type_class(t->parent) : NULL; }
GList *gtk_type_children_types(GtkType type) { GList *out = NULL; for (OkLType *t = g_ltypes; t; t = t->next) if (t->parent == type) out = g_list_append(out, (gpointer)(gsize)t->id); return out; }
GtkTypeClass *gtk_type_check_class_cast(GtkTypeClass *klass, GtkType cast_type) { (void)cast_type; return klass; }
GtkTypeObject *gtk_type_check_object_cast(GtkTypeObject *type_object, GtkType cast_type) { (void)cast_type; return type_object; }
void gtk_type_describe_heritage(GtkType type) { (void)type; }
void gtk_type_describe_tree(GtkType type, gboolean show_size) { (void)type; (void)show_size; }
GtkEnumValue *gtk_type_enum_find_value(GtkType enum_type, const gchar *value_name) { (void)enum_type; (void)value_name; return NULL; }
GtkEnumValue *gtk_type_enum_get_values(GtkType enum_type) { (void)enum_type; return NULL; }
GtkFlagValue *gtk_type_flags_find_value(GtkType flag_type, const gchar *value_name) { (void)flag_type; (void)value_name; return NULL; }
GtkFlagValue *gtk_type_flags_get_values(GtkType flags_type) { (void)flags_type; return NULL; }
void gtk_type_free(GtkType type, gpointer mem) { (void)type; g_free(mem); }
GtkType gtk_type_get_varargs_type(GtkType foreign_type) { return foreign_type; }
void gtk_type_set_varargs_type(GtkType foreign_type, GtkType varargs_type) { (void)foreign_type; (void)varargs_type; }
void gtk_type_init(void) { }
void gtk_type_set_chunk_alloc(GtkType type, guint n_chunks) { (void)type; (void)n_chunks; }
GtkTypeQuery *gtk_type_query(GtkType type) { (void)type; return NULL; }
static gpointer ltype_make_widget(GtkType type) {
    switch ((guint)type) {
    case 3: return gtk_window_new(GTK_WINDOW_TOPLEVEL);
    case 4: return gtk_button_new();
    case 5: return gtk_toggle_button_new();
    case 6: return gtk_check_button_new();
    case 7: return gtk_radio_button_new(NULL);
    case 8: return gtk_label_new("");
    case 9: return gtk_entry_new();
    case 10: return gtk_vbox_new(FALSE, 0);
    case 11: return gtk_table_new(2, 2, FALSE);
    case 12: return gtk_fixed_new();
    case 13: return gtk_menu_new();
    case 14: return gtk_menu_item_new();
    case 15: return gtk_notebook_new();
    case 21: return gtk_dialog_new();
    case 23: return gtk_scrolled_window_new(NULL, NULL);
    case 24: return gtk_viewport_new(NULL, NULL);
    case 25: return gtk_image_new();
    case 26: return gtk_progress_bar_new();
    case 27: return gtk_adjustment_new(0, 0, 100, 1, 10, 0);
    default: return gtk_fixed_new();
    }
}
gpointer gtk_type_new(GtkType type) { return ltype_make_widget(type); }
GtkObject *gtk_object_new(GtkType type, const gchar *first_arg_name, ...) { (void)first_arg_name; return (GtkObject *)ltype_make_widget(type); }
GtkObject *gtk_object_newv(GtkType object_type, guint n_args, GtkArg *args) { (void)n_args; (void)args; return (GtkObject *)ltype_make_widget(object_type); }
/* object data & lifetime */
void gtk_object_ref(GtkObject *object) { if (object) g_object_ref((GObject *)object); }
void gtk_object_unref(GtkObject *object) { if (object) g_object_unref((GObject *)object); }
void gtk_object_sink(GtkObject *object) { (void)object; }
void gtk_object_destroy(GtkObject *object) { if (!object) return; gtk_widget_destroy((GtkWidget *)object); }
void gtk_object_weakref(GtkObject *object, GtkDestroyNotify notify, gpointer data) { if (object && notify) g_object_weak_ref((GObject *)object, (void (*)(gpointer, GObject *))notify, data); }
void gtk_object_set_data(GtkObject *object, const gchar *key, gpointer data) { if (object && key) g_object_set_data((GObject *)object, key, data); }
gpointer gtk_object_get_data(GtkObject *object, const gchar *key) { return (object && key) ? g_object_get_data((GObject *)object, key) : NULL; }
gpointer gtk_object_get_data_by_id(GtkObject *object, GQuark data_id) { return object ? g_object_get_qdata((GObject *)object, data_id) : NULL; }
void gtk_object_remove_data(GtkObject *object, const gchar *key) { if (object && key) g_object_set_data((GObject *)object, key, NULL); }
void gtk_object_remove_no_notify(GtkObject *object, const gchar *key) { gtk_object_remove_data(object, key); }
void gtk_object_set_data_by_id(GtkObject *object, GQuark data_id, gpointer data) { if (object) g_object_set_qdata((GObject *)object, data_id, data); }
void gtk_object_set_data_by_id_full(GtkObject *object, GQuark data_id, gpointer data, GtkDestroyNotify destroy) { if (object) g_object_set_qdata_full((GObject *)object, data_id, data, destroy); }
void gtk_object_set_data_full(GtkObject *object, const gchar *key, gpointer data, GtkDestroyNotify destroy) { if (object && key) g_object_set_data_full((GObject *)object, key, data, destroy); }
void gtk_object_remove_data_by_id(GtkObject *object, GQuark data_id) { if (object) g_object_set_qdata((GObject *)object, data_id, NULL); }
void gtk_object_remove_no_notify_by_id(GtkObject *object, GQuark key_id) { gtk_object_remove_data_by_id(object, key_id); }
gpointer gtk_object_get_user_data(GtkObject *object) { return object ? g_object_get_data((GObject *)object, "__gtk_user_data") : NULL; }
void gtk_object_set_user_data(GtkObject *object, gpointer data) { if (object) g_object_set_data((GObject *)object, "__gtk_user_data", data); }
void gtk_object_getv(GtkObject *object, guint n_args, GtkArg *args) { (void)object; (void)n_args; (void)args; }
void gtk_object_get(GtkObject *object, const gchar *first_arg_name, ...) { (void)object; (void)first_arg_name; }
void gtk_object_setv(GtkObject *object, guint n_args, GtkArg *args) { (void)object; (void)n_args; (void)args; }
void gtk_object_set(GtkObject *object, const gchar *first_arg_name, ...) { (void)object; (void)first_arg_name; }
GtkArg *gtk_object_query_args(GtkType class_type, guint32 **arg_flags, guint *n_args) { (void)class_type; if (arg_flags) *arg_flags = NULL; if (n_args) *n_args = 0; return NULL; }
void gtk_object_add_arg_type(const gchar *arg_name, GtkType arg_type, guint arg_flags, guint arg_id) { (void)arg_name; (void)arg_type; (void)arg_flags; (void)arg_id; }
void gtk_object_args_collect(GtkObjectClass *object_class, GHashTable *arg_info_hash_table, GSList **arg_list_p, GSList **info_list_p, const gchar *first_arg_name, va_list var_args) { (void)object_class; (void)arg_info_hash_table; (void)arg_list_p; (void)info_list_p; (void)first_arg_name; (void)var_args; }
void gtk_object_class_add_signals(GtkObjectClass *klass, guint *signals, guint nsignals) { (void)klass; (void)signals; (void)nsignals; }
guint gtk_object_class_user_signal_new(GtkObjectClass *klass, const gchar *name, GtkSignalRunType flags, GtkSignalMarshaller marshaller, GtkType ret, guint nparams, ...) { (void)klass; (void)flags; (void)marshaller; (void)ret; (void)nparams; return gtk_signal_lookup(name, 0); }
guint gtk_object_class_user_signal_newv(GtkObjectClass *klass, const gchar *name, GtkSignalRunType flags, GtkSignalMarshaller marshaller, GtkType ret, guint nparams, GtkType *params) { (void)klass; (void)flags; (void)marshaller; (void)ret; (void)nparams; (void)params; return gtk_signal_lookup(name, 0); }

/* ---------------- legacy signal registry ---------------- */
typedef struct OkLSignal { guint id; char *name; GtkType type; GtkSignalRunType flags; struct OkLSignal *next; guint emissions; gpointer hook; guint hook_id; } OkLSignal;
static OkLSignal *g_lsignals; static guint g_next_lsignal = 1;
static OkLSignal *lsig_by_id(guint id) { for (OkLSignal *s = g_lsignals; s; s = s->next) if (s->id == id) return s; return NULL; }
static OkLSignal *lsig_by_name(const char *name) { if (!name) return NULL; for (OkLSignal *s = g_lsignals; s; s = s->next) if (strcmp(s->name, name) == 0) return s; return NULL; }
guint gtk_signal_lookup(const gchar *name, GtkType object_type) {
    if (!name) return 0; OkLSignal *s = lsig_by_name(name); if (s) return s->id;
    s = g_new0(OkLSignal, 1); s->id = ++g_next_lsignal; s->name = g_strdup(name); s->type = object_type; s->next = g_lsignals; g_lsignals = s; return s->id;
}
gchar *gtk_signal_name(guint signal_id) { OkLSignal *s = lsig_by_id(signal_id); return s ? g_strdup(s->name) : NULL; }
guint gtk_signal_new(const gchar *name, GtkSignalRunType flags, GtkType object_type, guint function_offset, GtkSignalMarshaller marshaller, GtkType return_val, guint nparams, ...) { (void)function_offset; (void)marshaller; (void)return_val; (void)nparams; guint id = gtk_signal_lookup(name, object_type); OkLSignal *s = lsig_by_id(id); if (s) s->flags = flags; return id; }
guint gtk_signal_newv(const gchar *name, GtkSignalRunType flags, GtkType object_type, guint function_offset, GtkSignalMarshaller marshaller, GtkType return_val, guint nparams, GtkType *params) { (void)function_offset; (void)marshaller; (void)return_val; (void)nparams; (void)params; guint id = gtk_signal_lookup(name, object_type); OkLSignal *s = lsig_by_id(id); if (s) s->flags = flags; return id; }
GtkSignalQuery *gtk_signal_query(guint signal_id) { (void)signal_id; return g_new0(GtkSignalQuery, 1); }
void gtk_signal_init(void) { }
void gtk_signal_set_funcs(GtkSignalMarshal marshal_func, GtkSignalDestroy destroy_func) { (void)marshal_func; (void)destroy_func; }
guint gtk_signal_connect_full(GtkObject *object, const gchar *name, GtkSignalFunc func, GtkCallbackMarshal marshal, gpointer data, GtkDestroyNotify destroy_func, gint object_signal, gint after) {
    (void)marshal; (void)object_signal; (void)after; if (!object || !name || !func) return 0;
    return (guint)g_signal_connect_data((gpointer)object, name, (GCallback)func, data, (GClosureNotify)destroy_func, 0);
}
guint gtk_signal_connect(GtkObject *object, const gchar *name, GtkSignalFunc func, gpointer func_data) { return gtk_signal_connect_full(object, name, func, NULL, func_data, NULL, 0, 0); }
guint gtk_signal_connect_after(GtkObject *object, const gchar *name, GtkSignalFunc func, gpointer func_data) { return gtk_signal_connect_full(object, name, func, NULL, func_data, NULL, 0, 1); }
guint gtk_signal_connect_object(GtkObject *object, const gchar *name, GtkSignalFunc func, GtkObject *slot_object) { return gtk_signal_connect_full(object, name, func, NULL, slot_object, NULL, 0, 0); }
guint gtk_signal_connect_object_after(GtkObject *object, const gchar *name, GtkSignalFunc func, GtkObject *slot_object) { return gtk_signal_connect_full(object, name, func, NULL, slot_object, NULL, 0, 1); }
void gtk_signal_connect_while_alive(GtkObject *object, const gchar *signal, GtkSignalFunc func, gpointer func_data, GtkObject *alive_object) { (void)alive_object; gtk_signal_connect(object, signal, func, func_data); }
void gtk_signal_connect_object_while_alive(GtkObject *object, const gchar *signal, GtkSignalFunc func, GtkObject *alive_object) { (void)alive_object; gtk_signal_connect(object, signal, func, alive_object); }
void gtk_signal_disconnect(GtkObject *object, guint handler_id) { if (object) g_signal_handler_disconnect((gpointer)object, handler_id); }
void gtk_signal_disconnect_by_data(GtkObject *object, gpointer data) { GObject *o = (GObject *)object; if (!o) return; for (int i = 0; i < o->n_handlers; ) { if (o->handlers[i].data == data) g_signal_handler_disconnect(o, o->handlers[i].id); else i++; } }
void gtk_signal_disconnect_by_func(GtkObject *object, GtkSignalFunc func, gpointer data) { GObject *o = (GObject *)object; if (!o) return; for (int i = 0; i < o->n_handlers; ) { if (o->handlers[i].data == data && (GtkSignalFunc)o->handlers[i].cb == func) g_signal_handler_disconnect(o, o->handlers[i].id); else i++; } }
static void lsig_emit_name(GtkObject *object, const char *name) { if (!object || !name) return; OkLSignal *s = lsig_by_name(name); if (s) s->emissions++; okgtk_emit_void((GObject *)object, name); }
void gtk_signal_emit(GtkObject *object, guint signal_id, ...) { OkLSignal *s = lsig_by_id(signal_id); if (s) lsig_emit_name(object, s->name); }
void gtk_signal_emit_by_name(GtkObject *object, const gchar *name, ...) { lsig_emit_name(object, name); }
void gtk_signal_emitv(GtkObject *object, guint signal_id, GtkArg *params) { (void)params; gtk_signal_emit(object, signal_id); }
void gtk_signal_emitv_by_name(GtkObject *object, const gchar *name, GtkArg *params) { (void)params; gtk_signal_emit_by_name(object, name); }
void gtk_signal_emit_stop(GtkObject *object, guint signal_id) { (void)object; (void)signal_id; }
void gtk_signal_emit_stop_by_name(GtkObject *object, const gchar *name) { (void)object; (void)name; }
void gtk_signal_handler_block(GtkObject *object, guint handler_id) { (void)object; (void)handler_id; }
void gtk_signal_handler_unblock(GtkObject *object, guint handler_id) { (void)object; (void)handler_id; }
void gtk_signal_handler_block_by_data(GtkObject *object, gpointer data) { (void)object; (void)data; }
void gtk_signal_handler_unblock_by_data(GtkObject *object, gpointer data) { (void)object; (void)data; }
void gtk_signal_handler_block_by_func(GtkObject *object, GtkSignalFunc func, gpointer data) { (void)object; (void)func; (void)data; }
void gtk_signal_handler_unblock_by_func(GtkObject *object, GtkSignalFunc func, gpointer data) { (void)object; (void)func; (void)data; }
guint gtk_signal_handler_pending(GtkObject *object, guint signal_id, gboolean may_be_blocked) { (void)may_be_blocked; OkLSignal *s = lsig_by_id(signal_id); GObject *o = (GObject *)object; if (!s || !o) return 0; guint n = 0; for (int i = 0; i < o->n_handlers; i++) if (strcmp(o->handlers[i].name, s->name) == 0) n++; return n; }
guint gtk_signal_handler_pending_by_func(GtkObject *object, guint signal_id, gboolean may_be_blocked, GtkSignalFunc func, gpointer data) { (void)may_be_blocked; OkLSignal *s = lsig_by_id(signal_id); GObject *o = (GObject *)object; if (!s || !o) return 0; for (int i = 0; i < o->n_handlers; i++) if (strcmp(o->handlers[i].name, s->name) == 0 && (GtkSignalFunc)o->handlers[i].cb == func && o->handlers[i].data == data) return 1; return 0; }
gint gtk_signal_handler_pending_by_id(GtkObject *object, guint handler_id, gboolean may_be_blocked) { (void)may_be_blocked; GObject *o = (GObject *)object; if (!o) return 0; for (int i = 0; i < o->n_handlers; i++) if (o->handlers[i].id == handler_id) return 1; return 0; }
void gtk_signal_handlers_destroy(GtkObject *object) { if (object) okgo_disconnect_handlers((GObject *)object); }
guint gtk_signal_n_emissions(GtkObject *object, guint signal_id) { (void)object; OkLSignal *s = lsig_by_id(signal_id); return s ? s->emissions : 0; }
guint gtk_signal_n_emissions_by_name(GtkObject *object, const gchar *name) { (void)object; OkLSignal *s = lsig_by_name(name); return s ? s->emissions : 0; }
guint gtk_signal_add_emission_hook(guint signal_id, GtkEmissionHook hook_func, gpointer data) { (void)hook_func; OkLSignal *s = lsig_by_id(signal_id); if (s) { s->hook = data; return ++s->hook_id; } return 0; }
guint gtk_signal_add_emission_hook_full(guint signal_id, GtkEmissionHook hook_func, gpointer data, GDestroyNotify destroy) { (void)destroy; return gtk_signal_add_emission_hook(signal_id, hook_func, data); }
void gtk_signal_remove_emission_hook(guint signal_id, guint hook_id) { (void)signal_id; (void)hook_id; }

/* ---------------- side tables for legacy widget instances ---------------- */
typedef struct OkLNode { gpointer widget; gpointer data; struct OkLNode *next; } OkLNode;
static OkLNode *g_clists, *g_ctrees, *g_lists, *g_ltexts, *g_tables, *g_progress, *g_combos, *g_tooltips;
static gpointer lget(OkLNode *n, gpointer w) { for (; n; n = n->next) if (n->widget == w) return n->data; return NULL; }
static void lset(OkLNode **head, gpointer w, gpointer d) { for (OkLNode *n = *head; n; n = n->next) if (n->widget == w) { n->data = d; return; } OkLNode *n = g_new0(OkLNode, 1); n->widget = w; n->data = d; n->next = *head; *head = n; }
static void ldel(OkLNode **head, gpointer w) { OkLNode **pp = head; while (*pp) { if ((*pp)->widget == w) { OkLNode *n = *pp; *pp = n->next; g_free(n); return; } pp = &(*pp)->next; } }

/* ---------------- GtkCList ---------------- */
typedef struct LcCell { char *text; GdkPixmap *pixmap; GdkBitmap *mask; guint8 spacing; int type; } LcCell;
typedef struct LcRow { LcCell *cells; gpointer data; GtkDestroyNotify destroy; int selectable, selected; } LcRow;
typedef struct LcCol { char *title; int width, min_width, max_width, visible, auto_resize, resizable; GtkJustification just; GtkWidget *widget; } LcCol;
typedef struct LcState { GtkWidget *w; int ncols; LcCol *cols; LcRow *rows; int nrows, cap_rows; int freeze, selection_mode, row_height, auto_sort, sort_col, sort_type; int titles_show; GtkCListCompareFunc cmp; GtkAdjustment *hadj, *vadj; int move_row, move_col; } LcState;
static LcState *lc_get(GtkCList *c) { return c ? lget(g_clists, c) : NULL; }
static LcState *lc_ensure(GtkWidget *w,int cols){ LcState *s=lc_get((GtkCList*)w); if(s) return s; s=g_new0(LcState,1); s->w=w; s->ncols=cols>0?cols:0; s->cols=g_new0(LcCol,s->ncols?s->ncols:1); for(int i=0;i<s->ncols;i++){s->cols[i].width=80;s->cols[i].visible=1;s->cols[i].resizable=1;} s->selection_mode=GTK_SELECTION_SINGLE;s->row_height=20;s->sort_type=GTK_SORT_ASCENDING;s->titles_show=1; lset(&g_clists,w,s); return s; }
static void lc_free_cell(LcCell *c){ g_free(c->text); c->text=NULL; }
static void lc_ensure_rows(LcState *s){ if(!s) return; for(int i=0;i<s->nrows;i++) if(!s->rows[i].cells){ s->rows[i].cells=g_new0(LcCell,s->ncols); for(int j=0;j<s->ncols;j++) s->rows[i].cells[j].type=GTK_CELL_EMPTY; } }
GtkWidget *gtk_clist_new(gint columns) { GtkWidget *w = gtk_drawing_area_new(); lc_ensure(w, columns); return w; }
void gtk_clist_construct(GtkCList *clist, gint columns, gchar *titles[]) { LcState *s=lc_ensure((GtkWidget*)clist,columns); if(titles) for(int i=0;i<columns && i<s->ncols;i++){g_free(s->cols[i].title);s->cols[i].title=g_strdup(titles[i]?titles[i]:"");} }
GtkWidget *gtk_clist_new_with_titles(gint columns, gchar *titles[]) { GtkWidget *w = gtk_clist_new(columns); gtk_clist_construct((GtkCList*)w, columns, titles); return w; }
GtkType gtk_clist_get_type(void) { return 0x1001; }
static int lc_row_ready(LcState *s,int row){ if(!s||row<0||row>=s->nrows) return 0; lc_ensure_rows(s); return 1; }
int gtk_clist_append(GtkCList *clist, gchar *text[]) { LcState *s=lc_get(clist); if(!s) return -1; return gtk_clist_insert(clist, s->nrows, text); }
int gtk_clist_prepend(GtkCList *clist, gchar *text[]) { return gtk_clist_insert(clist, 0, text); }
int gtk_clist_insert(GtkCList *clist, gint row, gchar *text[]) {
    LcState *s=lc_get(clist); if(!s||row<0||row>s->nrows) return -1;
    if(s->nrows==s->cap_rows){s->cap_rows=s->cap_rows?s->cap_rows*2:8;s->rows=g_renew(LcRow,s->rows,s->cap_rows);}
    for(int i=s->nrows;i>row;i--) s->rows[i]=s->rows[i-1];
    memset(&s->rows[row],0,sizeof(LcRow)); s->rows[row].selectable=1; s->nrows++; lc_ensure_rows(s);
    for(int j=0;j<s->ncols;j++){ s->rows[row].cells[j].type=GTK_CELL_TEXT; s->rows[row].cells[j].text=g_strdup(text&&text[j]?text[j]:""); }
    return row;
}
static void lc_clear_row(LcState *s,int row){ if(!lc_row_ready(s,row)) return; for(int j=0;j<s->ncols;j++) lc_free_cell(&s->rows[row].cells[j]); if(s->rows[row].destroy) ((GtkDestroyNotify)s->rows[row].destroy)(s->rows[row].data); g_free(s->rows[row].cells); s->rows[row].cells=NULL; }
void gtk_clist_clear(GtkCList *clist){ LcState*s=lc_get(clist); if(!s)return; for(int i=0;i<s->nrows;i++) lc_clear_row(s,i); g_free(s->rows); s->rows=NULL;s->nrows=s->cap_rows=0; }
void gtk_clist_remove(GtkCList *clist, gint row){ LcState*s=lc_get(clist); if(!lc_row_ready(s,row))return; lc_clear_row(s,row); for(int i=row;i<s->nrows-1;i++) s->rows[i]=s->rows[i+1]; s->nrows--; }
void gtk_clist_set_text(GtkCList *clist,gint row,gint column,const gchar *text){ LcState*s=lc_get(clist); if(!lc_row_ready(s,row)||column<0||column>=s->ncols)return; LcCell*c=&s->rows[row].cells[column]; g_free(c->text); c->text=g_strdup(text?text:""); c->type=GTK_CELL_TEXT; }
gint gtk_clist_get_text(GtkCList *clist,gint row,gint column,gchar **text){ LcState*s=lc_get(clist); if(text)*text=NULL; if(!lc_row_ready(s,row)||column<0||column>=s->ncols)return 0; LcCell*c=&s->rows[row].cells[column]; if(c->text){if(text)*text=c->text;return 1;} return 0; }
void gtk_clist_set_pixtext(GtkCList *clist,gint row,gint column,const gchar *text,guint8 spacing,GdkPixmap *pixmap,GdkBitmap *mask){ LcState*s=lc_get(clist); if(!lc_row_ready(s,row)||column<0||column>=s->ncols)return; LcCell*c=&s->rows[row].cells[column]; g_free(c->text); c->text=g_strdup(text?text:"");c->spacing=spacing;c->pixmap=pixmap;c->mask=mask;c->type=(pixmap?GTK_CELL_PIXTEXT:GTK_CELL_TEXT); }
gint gtk_clist_get_pixtext(GtkCList *clist,gint row,gint column,gchar **text,guint8 *spacing,GdkPixmap **pixmap,GdkBitmap **mask){ LcState*s=lc_get(clist); if(text)*text=NULL;if(pixmap)*pixmap=NULL;if(mask)*mask=NULL;if(!lc_row_ready(s,row)||column<0||column>=s->ncols)return 0; LcCell*c=&s->rows[row].cells[column]; if(c->type!=GTK_CELL_PIXTEXT)return 0; if(text)*text=c->text;if(spacing)*spacing=c->spacing;if(pixmap)*pixmap=c->pixmap;if(mask)*mask=c->mask;return 1; }
void gtk_clist_set_pixmap(GtkCList *clist,gint row,gint column,GdkPixmap *pixmap,GdkBitmap *mask){ LcState*s=lc_get(clist); if(!lc_row_ready(s,row)||column<0||column>=s->ncols)return; LcCell*c=&s->rows[row].cells[column]; g_free(c->text);c->text=NULL;c->pixmap=pixmap;c->mask=mask;c->type=pixmap?GTK_CELL_PIXMAP:GTK_CELL_EMPTY; }
gint gtk_clist_get_pixmap(GtkCList *clist,gint row,gint column,GdkPixmap **pixmap,GdkBitmap **mask){ LcState*s=lc_get(clist); if(pixmap)*pixmap=NULL;if(mask)*mask=NULL;if(!lc_row_ready(s,row)||column<0||column>=s->ncols)return 0; LcCell*c=&s->rows[row].cells[column];if(c->type!=GTK_CELL_PIXMAP)return 0;if(pixmap)*pixmap=c->pixmap;if(mask)*mask=c->mask;return 1; }
GtkCellType gtk_clist_get_cell_type(GtkCList *clist,gint row,gint column){ LcState*s=lc_get(clist); if(!lc_row_ready(s,row)||column<0||column>=s->ncols)return GTK_CELL_EMPTY; return (GtkCellType)s->rows[row].cells[column].type; }
void gtk_clist_set_column_title(GtkCList *clist,gint column,const gchar *title){ LcState*s=lc_get(clist); if(!s||column<0||column>=s->ncols)return; g_free(s->cols[column].title);s->cols[column].title=g_strdup(title?title:""); }
gchar *gtk_clist_get_column_title(GtkCList *clist,gint column){ LcState*s=lc_get(clist); if(!s||column<0||column>=s->ncols)return NULL; return s->cols[column].title; }
void gtk_clist_set_column_widget(GtkCList *clist,gint column,GtkWidget *widget){ LcState*s=lc_get(clist); if(s&&column>=0&&column<s->ncols)s->cols[column].widget=widget; }
GtkWidget *gtk_clist_get_column_widget(GtkCList *clist,gint column){ LcState*s=lc_get(clist); if(!s||column<0||column>=s->ncols)return NULL; return s->cols[column].widget; }
void gtk_clist_column_titles_show(GtkCList *c){LcState*s=lc_get(c);if(s)s->titles_show=1;}
void gtk_clist_column_titles_hide(GtkCList *c){LcState*s=lc_get(c);if(s)s->titles_show=0;}
void gtk_clist_set_column_width(GtkCList *c,gint col,gint width){LcState*s=lc_get(c);if(s&&col>=0&&col<s->ncols)s->cols[col].width=width;}
void gtk_clist_set_column_min_width(GtkCList *c,gint col,gint w){LcState*s=lc_get(c);if(s&&col>=0&&col<s->ncols)s->cols[col].min_width=w;if(w>s->cols[col].width)s->cols[col].width=w;}
void gtk_clist_set_column_max_width(GtkCList *c,gint col,gint w){LcState*s=lc_get(c);if(s&&col>=0&&col<s->ncols)s->cols[col].max_width=w;}
void gtk_clist_set_column_justification(GtkCList *c,gint col,GtkJustification j){LcState*s=lc_get(c);if(s&&col>=0&&col<s->ncols)s->cols[col].just=j;}
void gtk_clist_set_column_visibility(GtkCList *c,gint col,gboolean v){LcState*s=lc_get(c);if(s&&col>=0&&col<s->ncols)s->cols[col].visible=v;}
void gtk_clist_set_column_resizeable(GtkCList *c,gint col,gboolean v){LcState*s=lc_get(c);if(s&&col>=0&&col<s->ncols)s->cols[col].resizable=v;}
void gtk_clist_set_column_auto_resize(GtkCList *c,gint col,gboolean v){LcState*s=lc_get(c);if(s&&col>=0&&col<s->ncols)s->cols[col].auto_resize=v;}
void gtk_clist_column_title_active(GtkCList *c,gint col){LcState*s=lc_get(c);if(s)s->move_col=col;}
void gtk_clist_column_title_passive(GtkCList *c,gint col){(void)c;(void)col;}
void gtk_clist_column_titles_active(GtkCList *c){(void)c;}
void gtk_clist_column_titles_passive(GtkCList *c){(void)c;}
gint gtk_clist_columns_autosize(GtkCList *c){LcState*s=lc_get(c);if(!s)return 0;int total=0;for(int j=0;j<s->ncols;j++){int w=40;for(int i=0;i<s->nrows;i++){LcCell*cl=&s->rows[i].cells[j];if(cl->text){int l=(int)strlen(cl->text)*8+8;if(l>w)w=l;}}if(w>s->cols[j].width)s->cols[j].width=w;total+=s->cols[j].width;}return total;}
gint gtk_clist_optimal_column_width(GtkCList *c,gint col){LcState*s=lc_get(c);if(!s||col<0||col>=s->ncols)return 0;int w=40;for(int i=0;i<s->nrows;i++){LcCell*cl=&s->rows[i].cells[col];if(cl->text){int l=(int)strlen(cl->text)*8+8;if(l>w)w=l;}}return w;}
gboolean gtk_clist_get_selectable(GtkCList *c,gint row){LcState*s=lc_get(c);if(!lc_row_ready(s,row))return FALSE;return s->rows[row].selectable?TRUE:FALSE;}
void gtk_clist_set_selectable(GtkCList *c,gint row,gboolean v){LcState*s=lc_get(c);if(lc_row_ready(s,row))s->rows[row].selectable=v?1:0;}
gpointer gtk_clist_get_row_data(GtkCList *c,gint row){LcState*s=lc_get(c);if(!lc_row_ready(s,row))return NULL;return s->rows[row].data;}
void gtk_clist_set_row_data(GtkCList *c,gint row,gpointer data){gtk_clist_set_row_data_full(c,row,data,NULL);}
void gtk_clist_set_row_data_full(GtkCList *c,gint row,gpointer data,GtkDestroyNotify destroy){LcState*s=lc_get(c);if(!lc_row_ready(s,row))return;s->rows[row].data=data;s->rows[row].destroy=destroy;}
gint gtk_clist_find_row_from_data(GtkCList *c,gpointer data){LcState*s=lc_get(c);if(!s)return -1;for(int i=0;i<s->nrows;i++)if(s->rows[i].data==data)return i;return -1;}
void gtk_clist_select_row(GtkCList *c,gint row,gint column){(void)column;LcState*s=lc_get(c);if(!lc_row_ready(s,row)||!s->rows[row].selectable)return;if(s->selection_mode==GTK_SELECTION_SINGLE||s->selection_mode==GTK_SELECTION_BROWSE){for(int i=0;i<s->nrows;i++)s->rows[i].selected=0;}s->rows[row].selected=1;}
void gtk_clist_unselect_row(GtkCList *c,gint row,gint column){(void)column;LcState*s=lc_get(c);if(lc_row_ready(s,row))s->rows[row].selected=0;}
void gtk_clist_select_all(GtkCList *c){LcState*s=lc_get(c);if(!s)return;for(int i=0;i<s->nrows;i++)if(s->rows[i].selectable)s->rows[i].selected=1;}
void gtk_clist_unselect_all(GtkCList *c){LcState*s=lc_get(c);if(!s)return;for(int i=0;i<s->nrows;i++)s->rows[i].selected=0;}
void gtk_clist_swap_rows(GtkCList *c,gint a,gint b){LcState*s=lc_get(c);if(lc_row_ready(s,a)&&lc_row_ready(s,b)){LcRow t=s->rows[a];s->rows[a]=s->rows[b];s->rows[b]=t;}}
void gtk_clist_row_move(GtkCList *c,gint src,gint dest){LcState*s=lc_get(c);if(!lc_row_ready(s,src)||dest<0||dest>=s->nrows||src==dest)return;LcRow t=s->rows[src];if(src<dest){for(int i=src;i<dest;i++)s->rows[i]=s->rows[i+1];}else{for(int i=src;i>dest;i--)s->rows[i]=s->rows[i-1];}s->rows[dest]=t;}
void gtk_clist_clear_selection(GtkCList *c){gtk_clist_unselect_all(c);} /* not in header: harmless strong extra */
void gtk_clist_freeze(GtkCList *c){LcState*s=lc_get(c);if(s)s->freeze++;}
void gtk_clist_thaw(GtkCList *c){LcState*s=lc_get(c);if(s&&s->freeze>0)s->freeze--;}
void gtk_clist_set_row_height(GtkCList *c,guint h){LcState*s=lc_get(c);if(s)s->row_height=(int)h;}
void gtk_clist_set_selection_mode(GtkCList *c,GtkSelectionMode m){LcState*s=lc_get(c);if(s)s->selection_mode=(int)m;}
void gtk_clist_set_auto_sort(GtkCList *c,gboolean v){LcState*s=lc_get(c);if(s)s->auto_sort=v?1:0;}
void gtk_clist_set_compare_func(GtkCList *c,GtkCListCompareFunc f){LcState*s=lc_get(c);if(s)s->cmp=f;}
void gtk_clist_set_sort_column(GtkCList *c,gint col){LcState*s=lc_get(c);if(s)s->sort_col=col;}
void gtk_clist_set_sort_type(GtkCList *c,GtkSortType t){LcState*s=lc_get(c);if(s)s->sort_type=(int)t;}
void gtk_clist_sort(GtkCList *c){LcState*s=lc_get(c);if(!s||s->sort_col<0||s->sort_col>=s->ncols)return;for(int i=1;i<s->nrows;i++){LcRow key=s->rows[i];int j=i-1;while(j>=0){int cmpv;if(s->cmp)cmpv=(int)((GtkCListCompareFunc)s->cmp)(c,s->rows[j].cells[s->sort_col].text?s->rows[j].cells[s->sort_col].text:"",key.cells[s->sort_col].text?key.cells[s->sort_col].text:"");else cmpv=strcmp(s->rows[j].cells[s->sort_col].text?s->rows[j].cells[s->sort_col].text:"",key.cells[s->sort_col].text?key.cells[s->sort_col].text:"");if(s->sort_type==GTK_SORT_DESCENDING)cmpv=-cmpv;if(cmpv<=0)break;s->rows[j+1]=s->rows[j];j--;}s->rows[j+1]=key;}}
void gtk_clist_set_hadjustment(GtkCList *c,GtkAdjustment *a){LcState*s=lc_get(c);if(s)s->hadj=a;}
void gtk_clist_set_vadjustment(GtkCList *c,GtkAdjustment *a){LcState*s=lc_get(c);if(s)s->vadj=a;}
GtkAdjustment *gtk_clist_get_hadjustment(GtkCList *c){LcState*s=lc_get(c);return s?s->hadj:NULL;}
GtkAdjustment *gtk_clist_get_vadjustment(GtkCList *c){LcState*s=lc_get(c);return s?s->vadj:NULL;}
void gtk_clist_moveto(GtkCList *c,gint row,gint column,gfloat ra,gfloat ca){(void)column;(void)ra;(void)ca;LcState*s=lc_get(c);if(!s||!s->vadj)return;gtk_adjustment_set_value(s->vadj,row);}
GtkVisibility gtk_clist_row_is_visible(GtkCList *c,gint row){LcState*s=lc_get(c);if(!lc_row_ready(s,row))return GTK_VISIBILITY_NONE;return GTK_VISIBILITY_FULL;}
gint gtk_clist_get_selection_info(GtkCList *c,gint x,gint y,gint *row,gint *col){LcState*s=lc_get(c);if(!s)return 0;int r=y/s->row_height;int cc=0,acc=0;for(int i=0;i<s->ncols;i++){acc+=s->cols[i].width;if(x<acc){cc=i;break;}}if(row)*row=(r>=0&&r<s->nrows)?r:-1;if(col)*col=cc;(void)cc;return (r>=0&&r<s->nrows)?1:0;}
void gtk_clist_set_background(GtkCList *c,gint row,GdkColor *col){(void)c;(void)row;(void)col;}
void gtk_clist_set_foreground(GtkCList *c,gint row,GdkColor *col){(void)c;(void)row;(void)col;}
void gtk_clist_set_row_style(GtkCList *c,gint row,GtkStyle *st){(void)c;(void)row;(void)st;}
GtkStyle *gtk_clist_get_row_style(GtkCList *c,gint row){(void)c;(void)row;return NULL;}
void gtk_clist_set_cell_style(GtkCList *c,gint row,gint col,GtkStyle *st){(void)c;(void)row;(void)col;(void)st;}
GtkStyle *gtk_clist_get_cell_style(GtkCList *c,gint row,gint col){(void)c;(void)row;(void)col;return NULL;}
void gtk_clist_set_shadow_type(GtkCList *c,GtkShadowType t){(void)c;(void)t;}
void gtk_clist_set_reorderable(GtkCList *c,gboolean v){(void)c;(void)v;}
void gtk_clist_set_use_drag_icons(GtkCList *c,gboolean v){(void)c;(void)v;}
void gtk_clist_set_button_actions(GtkCList *c,guint b,guint8 a){(void)c;(void)b;(void)a;}
void gtk_clist_set_shift(GtkCList *c,gint r,gint col,gint v,gint h){(void)c;(void)r;(void)col;(void)v;(void)h;}
void gtk_clist_undo_selection(GtkCList *c){(void)c;}

/* ---------------- GtkTable (grid-backed) ---------------- */
typedef struct LTable { GtkWidget *w; guint rows, cols; int homogeneous; guint row_sp, col_sp; int n_att; } LTable;
static LTable *lt_get(GtkTable *t) { return t ? lget(g_tables, t) : NULL; }
GtkType gtk_table_get_type(void) { return 0x1002; }
GtkWidget *gtk_table_new(guint rows, guint columns, gboolean homogeneous) {
    GtkWidget *w = gtk_grid_new(); g_object_set_data((GObject *)w, "__ok_table_homog", GINT_TO_POINTER(homogeneous ? 1 : 0)); g_object_set_data((GObject *)w, "__ok_table_rows", GINT_TO_POINTER((int)(rows ? rows : 1))); g_object_set_data((GObject *)w, "__ok_table_cols", GINT_TO_POINTER((int)(columns ? columns : 1))); LTable *s = g_new0(LTable, 1); s->w = w; s->rows = rows ? rows : 1; s->cols = columns ? columns : 1; s->homogeneous = homogeneous ? 1 : 0; lset(&g_tables, w, s);
    if (homogeneous) gtk_grid_set_row_homogeneous((GtkGrid *)w, TRUE), gtk_grid_set_column_homogeneous((GtkGrid *)w, TRUE);
    return w;
}
void gtk_table_attach(GtkTable *table, GtkWidget *child, guint left, guint right, guint top, guint bottom, GtkAttachOptions xoptions, GtkAttachOptions yoptions, guint xpadding, guint ypadding) {
    (void)xoptions; (void)yoptions; LTable *s = lt_get(table); if (!s || !child) return; if (left >= s->cols) s->cols = left + 1; if (top >= s->rows) s->rows = top + 1;
    gtk_grid_attach((GtkGrid *)table, child, (gint)left, (gint)top, (gint)(right > left ? right - left : 1), (gint)(bottom > top ? bottom - top : 1));
    if (xpadding || ypadding) gtk_widget_set_margin_start(child, (gint)xpadding), gtk_widget_set_margin_top(child, (gint)ypadding);
    s->n_att++;
}
void gtk_table_attach_defaults(GtkTable *table, GtkWidget *child, guint left, guint right, guint top, guint bottom) { gtk_table_attach(table, child, left, right, top, bottom, GTK_EXPAND | GTK_FILL, GTK_EXPAND | GTK_FILL, 0, 0); }
void gtk_table_resize(GtkTable *table, guint rows, guint columns) { LTable *s = lt_get(table); if (s) { s->rows = rows ? rows : 1; s->cols = columns ? columns : 1; } }
void gtk_table_set_homogeneous(GtkTable *table, gboolean homogeneous) { LTable *s = lt_get(table); if (s) { s->homogeneous = homogeneous ? 1 : 0; gtk_grid_set_row_homogeneous((GtkGrid *)table, homogeneous); gtk_grid_set_column_homogeneous((GtkGrid *)table, homogeneous); } }
void gtk_table_set_row_spacing(GtkTable *table, guint row, guint spacing) { (void)row; LTable *s = lt_get(table); if (s) { s->row_sp = spacing; gtk_grid_set_row_spacing((GtkGrid *)table, (guint)spacing); } }
void gtk_table_set_col_spacing(GtkTable *table, guint col, guint spacing) { (void)col; LTable *s = lt_get(table); if (s) { s->col_sp = spacing; gtk_grid_set_column_spacing((GtkGrid *)table, (guint)spacing); } }
void gtk_table_set_row_spacings(GtkTable *table, guint spacing) { gtk_table_set_row_spacing(table, 0, spacing); }
void gtk_table_set_col_spacings(GtkTable *table, guint spacing) { gtk_table_set_col_spacing(table, 0, spacing); }
void gtk_table_set_row_spacing_legacy_dummy(void) { }

/* ---------------- GtkText (buffer-backed legacy widget) ---------------- */
typedef struct LText { GtkWidget *w; char *buf; int len, cap, point; int editable, wrap, word_wrap, freeze; GtkAdjustment *hadj, *vadj; } LText;
static LText *lt_text(GtkText *t) { return t ? lget(g_ltexts, t) : NULL; }
GtkType gtk_text_get_type(void) { return 0x1003; }
GtkWidget *gtk_text_new(GtkAdjustment *hadj, GtkAdjustment *vadj) { GtkWidget *w = gtk_drawing_area_new(); LText *s = g_new0(LText, 1); s->w = w; s->cap = 64; s->buf = g_malloc0((size_t)s->cap); s->editable = 1; s->hadj = hadj; s->vadj = vadj; lset(&g_ltexts, w, s); return w; }
static void lt_reserve(LText *s, int need) { if (need + 1 <= s->cap) return; while (s->cap < need + 1) s->cap *= 2; s->buf = g_realloc(s->buf, (size_t)s->cap); }
void gtk_text_insert(GtkText *text, GdkFont *font, GdkColor *fore, GdkColor *back, const char *chars, gint length) {
    (void)font; (void)fore; (void)back; LText *s = lt_text(text); if (!s || !chars) return; if (length < 0) length = (gint)strlen(chars); if (length == 0) return;
    if (s->point < 0) s->point = 0; if (s->point > s->len) s->point = s->len; lt_reserve(s, s->len + length);
    memmove(s->buf + s->point + length, s->buf + s->point, (size_t)(s->len - s->point)); memcpy(s->buf + s->point, chars, (size_t)length); s->len += length; s->point += length; s->buf[s->len] = 0;
}
guint gtk_text_get_length(GtkText *text) { LText *s = lt_text(text); return s ? (guint)s->len : 0; }
guint gtk_text_get_point(GtkText *text) { LText *s = lt_text(text); return s ? (guint)s->point : 0; }
void gtk_text_set_point(GtkText *text, guint index) { LText *s = lt_text(text); if (s) s->point = (int)(index > (guint)s->len ? (guint)s->len : index); }
gint gtk_text_forward_delete(GtkText *text, guint nchars) { LText *s = lt_text(text); if (!s || !s->editable) return FALSE; if (s->point >= s->len) return FALSE; guint n = nchars; if (n > (guint)(s->len - s->point)) n = (guint)(s->len - s->point); memmove(s->buf + s->point, s->buf + s->point + n, (size_t)(s->len - s->point - (int)n)); s->len -= (int)n; s->buf[s->len] = 0; return TRUE; }
gint gtk_text_backward_delete(GtkText *text, guint nchars) { LText *s = lt_text(text); if (!s || !s->editable || s->point <= 0) return FALSE; guint n = nchars; if (n > (guint)s->point) n = (guint)s->point; memmove(s->buf + s->point - n, s->buf + s->point, (size_t)(s->len - s->point)); s->point -= (int)n; s->len -= (int)n; s->buf[s->len] = 0; return TRUE; }
void gtk_text_freeze(GtkText *text) { LText *s = lt_text(text); if (s) s->freeze++; }
void gtk_text_thaw(GtkText *text) { LText *s = lt_text(text); if (s && s->freeze > 0) s->freeze--; }
void gtk_text_set_editable(GtkText *text, gboolean editable) { LText *s = lt_text(text); if (s) s->editable = editable ? 1 : 0; }
void gtk_text_set_line_wrap(GtkText *text, gint wrap) { LText *s = lt_text(text); if (s) s->wrap = wrap; }
void gtk_text_set_word_wrap(GtkText *text, gint wrap) { LText *s = lt_text(text); if (s) s->word_wrap = wrap; }
void gtk_text_set_adjustments(GtkText *text, GtkAdjustment *hadj, GtkAdjustment *vadj) { LText *s = lt_text(text); if (s) { s->hadj = hadj; s->vadj = vadj; } }

void gtk_progress_set_percentage(GtkProgress *progress, gfloat percentage);
/* ---------------- legacy progress ---------------- */
typedef struct LProg { float value, min, max, pct; int show_text, activity, blocks, step, style, orient; char *fmt; GtkAdjustment *adj; } LProg;
static LProg *lp_get(GtkProgress *p) { return p ? lget(g_progress, p) : NULL; }
static LProg *lp_ensure(GtkWidget *w) { LProg *s = lp_get((GtkProgress *)w); if (!s) { s = g_new0(LProg, 1); s->min = 0; s->max = 100; s->blocks = 10; s->step = 10; s->fmt = g_strdup("%p %%"); lset(&g_progress, w, s); } return s; }
GtkType gtk_progress_get_type(void) { return 0x1004; }
GtkWidget *gtk_progress_bar_new_with_adjustment(GtkAdjustment *adj) { GtkWidget *w = gtk_progress_bar_new(); LProg *s = lp_ensure(w); s->adj = adj; return w; }
void gtk_progress_set_adjustment(GtkProgress *p, GtkAdjustment *adj) { LProg *s = lp_ensure((GtkWidget *)p); s->adj = adj; }
void gtk_progress_configure(GtkProgress *p, gfloat value, gfloat min, gfloat max) { LProg *s = lp_ensure((GtkWidget *)p); s->min = min; s->max = max; s->value = value; if (max > min) s->pct = (value - min) * 100.0f / (max - min); gtk_progress_set_percentage(p, s->pct); }
void gtk_progress_set_value(GtkProgress *p, gfloat value) { LProg *s = lp_ensure((GtkWidget *)p); s->value = value; if (s->max > s->min) s->pct = (value - s->min) * 100.0f / (s->max - s->min); gtk_progress_set_percentage(p, s->pct); }
gfloat gtk_progress_get_value(GtkProgress *p) { LProg *s = lp_get(p); return s ? s->value : 0; }
gfloat gtk_progress_get_percentage_from_value(GtkProgress *p, gfloat value) { LProg *s = lp_ensure((GtkWidget *)p); return s->max > s->min ? (value - s->min) * 100.0f / (s->max - s->min) : 0; }
gfloat gtk_progress_get_current_percentage(GtkProgress *p) { LProg *s = lp_get(p); return s ? s->pct : 0; }
void gtk_progress_set_percentage(GtkProgress *p, gfloat percentage) { LProg *s = lp_ensure((GtkWidget *)p); if (percentage < 0) percentage = 0; if (percentage > 100) percentage = 100; s->pct = percentage; s->value = s->min + (s->max - s->min) * percentage / 100.0f; gtk_progress_bar_set_fraction((GtkProgressBar *)p, percentage / 100.0); }
void gtk_progress_bar_update(GtkProgressBar *pbar, gfloat percentage) { gtk_progress_set_percentage((GtkProgress *)pbar, percentage); }
gchar *gtk_progress_get_text_from_value(GtkProgress *p, gfloat value) { (void)p; char b[64]; snprintf(b, sizeof b, "%.0f%%", value); return g_strdup(b); }
gchar *gtk_progress_get_current_text(GtkProgress *p) { LProg *s = lp_get(p); return gtk_progress_get_text_from_value(p, s ? s->pct : 0); }
void gtk_progress_set_format_string(GtkProgress *p, const gchar *fmt) { LProg *s = lp_ensure((GtkWidget *)p); g_free(s->fmt); s->fmt = g_strdup(fmt ? fmt : "%p %%"); }
void gtk_progress_set_show_text(GtkProgress *p, gint show) { LProg *s = lp_ensure((GtkWidget *)p); s->show_text = show; gtk_progress_bar_set_show_text((GtkProgressBar *)p, show ? TRUE : FALSE); }
void gtk_progress_set_activity_mode(GtkProgress *p, guint activity) { LProg *s = lp_ensure((GtkWidget *)p); s->activity = activity ? 1 : 0; }
void gtk_progress_set_text_alignment(GtkProgress *p, gfloat x, gfloat y) { (void)p; (void)x; (void)y; }
void gtk_progress_bar_set_activity_blocks(GtkProgressBar *p, guint blocks) { lp_ensure((GtkWidget *)p)->blocks = (int)blocks; }
void gtk_progress_bar_set_activity_step(GtkProgressBar *p, guint step) { lp_ensure((GtkWidget *)p)->step = (int)step; }
void gtk_progress_bar_set_discrete_blocks(GtkProgressBar *p, guint blocks) { lp_ensure((GtkWidget *)p)->blocks = (int)blocks; }
void gtk_progress_bar_set_bar_style(GtkProgressBar *p, GtkProgressBarStyle style) { lp_ensure((GtkWidget *)p)->style = (int)style; }
void gtk_progress_bar_set_orientation(GtkProgressBar *p, GtkProgressBarOrientation o) { lp_ensure((GtkWidget *)p)->orient = (int)o; }

/* ---------------- GtkCombo & Tooltips ---------------- */
typedef struct LCombo { GtkWidget *w; GtkWidget *entry; GList *strings; int case_sensitive, use_arrows, use_arrows_always, value_in_list, ok_if_empty, activate; } LCombo;
GType gtk_combo_get_type(void) { return 0x1005; }
GtkWidget *gtk_combo_new(void) { GtkWidget *w = gtk_combo_box_text_new_with_entry(); LCombo *s = g_new0(LCombo, 1); s->w = w; s->case_sensitive = 1; s->activate = 1; lset(&g_combos, w, s); return w; }
void gtk_combo_set_popdown_strings(GtkCombo *combo, GList *strings) { LCombo *s = combo ? lget(g_combos, combo) : NULL; if (!s) return; for (GList *l = strings; l; l = l->next) gtk_combo_box_text_append_text((GtkComboBoxText *)s->w, (const char *)l->data); s->strings = g_list_copy(strings); }
void gtk_combo_disable_activate(GtkCombo *combo) { LCombo *s = combo ? lget(g_combos, combo) : NULL; if (s) s->activate = 0; }
void gtk_combo_set_case_sensitive(GtkCombo *combo, gint val) { LCombo *s = combo ? lget(g_combos, combo) : NULL; if (s) s->case_sensitive = val; }
void gtk_combo_set_use_arrows(GtkCombo *combo, gint val) { LCombo *s = combo ? lget(g_combos, combo) : NULL; if (s) s->use_arrows = val; }
void gtk_combo_set_use_arrows_always(GtkCombo *combo, gint val) { LCombo *s = combo ? lget(g_combos, combo) : NULL; if (s) s->use_arrows_always = val; }
void gtk_combo_set_value_in_list(GtkCombo *combo, gint val, gint ok_if_empty) { LCombo *s = combo ? lget(g_combos, combo) : NULL; if (s) { s->value_in_list = val; s->ok_if_empty = ok_if_empty; } }
void gtk_combo_set_item_string(GtkCombo *combo, GtkItem *item, const gchar *item_value) { (void)combo; if (item) g_object_set_data((GObject *)item, "__combo_item_string", (gpointer)item_value); }
typedef struct LTooltips { int enabled, delay, enabled_after; } LTooltips;
GType gtk_tooltips_get_type(void) { return 0x1006; }
GtkTooltips *gtk_tooltips_new(void) { LTooltips *s = g_new0(LTooltips, 1); s->enabled = 1; s->delay = 500; return (GtkTooltips *)s; }
void gtk_tooltips_enable(GtkTooltips *t) { if (t) ((LTooltips *)t)->enabled = 1; }
void gtk_tooltips_disable(GtkTooltips *t) { if (t) ((LTooltips *)t)->enabled = 0; }
void gtk_tooltips_set_delay(GtkTooltips *t, guint delay) { if (t) ((LTooltips *)t)->delay = (int)delay; }
void gtk_tooltips_set_colors(GtkTooltips *t, GdkColor *bg, GdkColor *fg) { (void)t; (void)bg; (void)fg; }
void gtk_tooltips_force_window(GtkTooltips *t) { (void)t; }
void gtk_tooltips_set_tip(GtkTooltips *t, GtkWidget *w, const gchar *tip_text, const gchar *tip_private) {
    if (!w) return; GtkTooltipsData *d = (GtkTooltipsData *)g_object_get_data((GObject *)w, "__legacy_tooltip");
    if (!d) { d = g_new0(GtkTooltipsData, 1); d->widget = w; g_object_set_data_full((GObject *)w, "__legacy_tooltip", d, NULL); }
    g_free(d->tip_text); g_free(d->tip_private); d->tip_text = g_strdup(tip_text); d->tip_private = g_strdup(tip_private); d->tooltips = t; g_object_set_data((GObject *)w, "__legacy_tooltip_text", d->tip_text);
}
GtkTooltipsData *gtk_tooltips_data_get(GtkWidget *w) { return w ? (GtkTooltipsData *)g_object_get_data((GObject *)w, "__legacy_tooltip") : NULL; }

/* ---------------- legacy widget/container/menu/toolbar helpers ---------------- */
extern GtkStyle *gtk_style_new(void);
extern GtkStyle *ok_legacy_widget_style_get(GtkWidget *w);
static GtkStyle *g_lstyle; static GdkColormap *g_lcmap; static GdkVisual *g_lvisual; static GList *g_lstyle_stack;
GdkColormap *gtk_widget_get_default_colormap(void) { return g_lcmap; }
void gtk_widget_set_default_colormap(GdkColormap *c) { g_lcmap = c; }
GdkColormap *gtk_widget_get_colormap(GtkWidget *w) { (void)w; return g_lcmap; }
GdkVisual *gtk_widget_get_default_visual(void) { return g_lvisual; }
extern GtkStyle *ok_legacy_style_default_get(void);
GtkStyle *gtk_widget_get_default_style(void) { return ok_legacy_style_default_get(); }
GtkStyle *gtk_widget_get_style(GtkWidget *w) { return ok_legacy_widget_style_get(w); }
void gtk_widget_ensure_style(GtkWidget *w) { (void)w; }
void gtk_widget_push_style(GtkStyle *s) { g_lstyle_stack = g_list_prepend(g_lstyle_stack, s); }
void gtk_widget_pop_style(void) { if (g_lstyle_stack) g_lstyle_stack = g_list_delete_link(g_lstyle_stack, g_lstyle_stack); }
void gtk_widget_push_colormap(GdkColormap *c) { g_lcmap = c; }
void gtk_widget_pop_colormap(void) { }
void gtk_widget_push_visual(GdkVisual *v) { g_lvisual = v; }
void gtk_widget_pop_visual(void) { }
GdkExtensionMode gtk_widget_get_extension_events(GtkWidget *w) { (void)w; return 0; }
void gtk_widget_queue_clear(GtkWidget *w) { if (w) gtk_widget_queue_draw(w); }
void gtk_widget_queue_clear_area(GtkWidget *w, gint x, gint y, gint width, gint height) { (void)x; (void)y; (void)width; (void)height; if (w) gtk_widget_queue_draw(w); }
void gtk_widget_draw_default(GtkWidget *w) { if (w) gtk_widget_queue_draw(w); }
void gtk_widget_draw_focus(GtkWidget *w) { if (w) gtk_widget_queue_draw(w); }
void gtk_widget_popup(GtkWidget *w, gint x, gint y) { (void)w; (void)x; (void)y; }
void gtk_widget_modify_style(GtkWidget *w, GtkRcStyle *s) { (void)w; (void)s; }
void gtk_widget_get(GtkWidget *w, GtkArg *a) { (void)w; if (a) a->d.pointer_data = NULL; }
void gtk_widget_getv(GtkWidget *w, guint n, GtkArg *a) { (void)w; (void)n; (void)a; }
GtkWidget *gtk_widget_newv(GtkType t, guint n, GtkArg *a) { (void)n; (void)a; return (GtkWidget *)gtk_type_new(t); }
void gtk_widget_path(GtkWidget *w, guint *len, gchar **path, gchar **rev) { (void)w; if (len) *len = 1; if (path) *path = g_strdup(""); if (rev) *rev = g_strdup(""); }
void gtk_widget_class_path(GtkWidget *w, guint *len, gchar **path, gchar **rev) { gtk_widget_path(w, len, path, rev); }
void gtk_widget_hide_all(GtkWidget *w) { if (!w) return; gtk_widget_hide(w); for (int i = 0; i < w->n_children; i++) gtk_widget_hide_all(w->children[i]); }
static int g_laccel_lock;
guint gtk_widget_accelerator_signal(GtkWidget *w, GtkAccelGroup *g, guint key, guint mods) { (void)w; (void)g; (void)key; (void)mods; return 0; }
gboolean gtk_widget_accelerators_locked(GtkWidget *w) { (void)w; return g_laccel_lock ? TRUE : FALSE; }
void gtk_widget_lock_accelerators(GtkWidget *w) { (void)w; g_laccel_lock++; }
void gtk_widget_unlock_accelerators(GtkWidget *w) { (void)w; if (g_laccel_lock > 0) g_laccel_lock--; }
void gtk_widget_set_usize(GtkWidget *w, gint width, gint height) { if (w) gtk_widget_set_size_request(w, width, height); }
void gtk_widget_set_default_colormap_legacy_dummy(void) { }
GList *gtk_container_children(GtkContainer *c) { return c ? gtk_container_get_children(c) : NULL; }
void gtk_container_add_with_args(GtkContainer *c, GtkWidget *w, const gchar *first, ...) { (void)first; if (c && w) gtk_container_add(c, w); }
void gtk_container_addv(GtkContainer *c, GtkWidget *w, guint n, GtkArg *a) { (void)n; (void)a; if (c && w) gtk_container_add(c, w); }
void gtk_container_foreach_full(GtkContainer *c, GtkCallback cb, GtkCallbackMarshal m, gpointer data, GtkDestroyNotify n) { (void)m; (void)n; if (!c || !cb) return; for (int i = 0; i < c->n_children; i++) cb(c->children[i], data); }
gchar *gtk_container_child_composite_name(GtkContainer *c, GtkWidget *w) { (void)c; (void)w; return NULL; }
gint gtk_container_focus(GtkContainer *c, GtkDirectionType d) { (void)c; (void)d; return FALSE; }
GList *gtk_container_get_toplevels(void) { return NULL; }
void gtk_container_queue_resize(GtkContainer *c) { (void)c; }
void gtk_container_clear_resize_widgets(GtkContainer *c) { (void)c; }
void gtk_container_dequeue_resize_handler(GtkContainer *c) { (void)c; }
void gtk_container_register_toplevel(GtkContainer *c) { (void)c; }
void gtk_container_unregister_toplevel(GtkContainer *c) { (void)c; }
void gtk_container_add_child_arg_type(const gchar *a, GtkType t, guint f, guint i) { (void)a; (void)t; (void)f; (void)i; }
gchar *gtk_container_child_arg_get_info(GtkType t, const gchar *a, GtkArgInfo **i) { (void)t; (void)a; if (i) *i = NULL; return NULL; }
gchar *gtk_container_child_args_collect(GtkType t, GSList **al, GSList **il, const gchar *f, va_list a) { (void)t; (void)al; (void)il; (void)f; (void)a; return NULL; }
void gtk_container_child_getv(GtkContainer *c, GtkWidget *w, guint n, GtkArg *a) { (void)c; (void)w; (void)n; (void)a; }
void gtk_container_child_setv(GtkContainer *c, GtkWidget *w, guint n, GtkArg *a) { (void)c; (void)w; (void)n; (void)a; }
void gtk_container_arg_get(GtkContainer *c, GtkWidget *w, GtkArg *a, GtkArgInfo *i) { (void)c; (void)w; (void)a; (void)i; }
void gtk_container_arg_set(GtkContainer *c, GtkWidget *w, GtkArg *a, GtkArgInfo *i) { (void)c; (void)w; (void)a; (void)i; }
GtkArg *gtk_container_query_child_args(GtkType t, guint32 **f, guint *n) { (void)t; if (f) *f = NULL; if (n) *n = 0; return NULL; }
void gtk_menu_append(GtkMenu *m, GtkWidget *c) { if (m && c) gtk_menu_shell_append((GtkMenuShell *)m, c); }
void gtk_menu_prepend(GtkMenu *m, GtkWidget *c) { if (m && c) gtk_menu_shell_prepend((GtkMenuShell *)m, c); }
void gtk_menu_insert(GtkMenu *m, GtkWidget *c, gint p) { if (m && c) gtk_menu_shell_insert((GtkMenuShell *)m, c, p); }
void gtk_menu_bar_append(GtkMenuBar *m, GtkWidget *c) { gtk_menu_append((GtkMenu *)m, c); }
void gtk_menu_bar_prepend(GtkMenuBar *m, GtkWidget *c) { gtk_menu_prepend((GtkMenu *)m, c); }
void gtk_menu_bar_insert(GtkMenuBar *m, GtkWidget *c, gint p) { gtk_menu_insert((GtkMenu *)m, c, p); }
void gtk_menu_bar_set_shadow_type(GtkMenuBar *m, GtkShadowType t) { (void)m; (void)t; }
GtkAccelGroup *gtk_menu_ensure_uline_accel_group(GtkMenu *m) { (void)m; return gtk_accel_group_new(); }
GtkAccelGroup *gtk_menu_get_uline_accel_group(GtkMenu *m) { (void)m; return NULL; }
void gtk_menu_item_configure(GtkMenuItem *m, gint a, gint b) { (void)m; (void)a; (void)b; }
void gtk_menu_item_remove_submenu(GtkMenuItem *m) { if (m) gtk_menu_item_set_submenu(m, NULL); }
void gtk_menu_item_right_justify(GtkMenuItem *m) { (void)m; }
void gtk_menu_item_set_placement(GtkMenuItem *m, GtkSubmenuPlacement p) { (void)m; (void)p; }
void gtk_item_select(GtkItem *i) { (void)i; }
void gtk_item_deselect(GtkItem *i) { (void)i; }
void gtk_item_toggle(GtkItem *i) { (void)i; }
GType gtk_item_get_type(void) { return 0x1007; }
/* Toolbar legacy API */
typedef struct LToolbar { GtkWidget *w; int relief, space_size, space_style, tooltips_enabled; } LToolbar;
GtkWidget *gtk_toolbar_append_element(GtkToolbar *tb, GtkToolbarChildType type, GtkWidget *widget, const char *text, const char *tip_text, const char *tip_private, GtkWidget *icon, GtkSignalFunc callback, gpointer user_data) {
    (void)tip_text; (void)tip_private; if (!tb) return NULL; GtkWidget *child = widget ? widget : gtk_button_new(); if (!widget) { if (text) gtk_button_set_label((GtkButton *)child, text); if (icon) { gtk_button_set_image((GtkButton *)child, icon); } }
    gtk_box_pack_start((GtkBox *)tb, child, FALSE, FALSE, 0); if (callback) g_signal_connect_data((gpointer)child, (type == GTK_TOOLBAR_CHILD_TOGGLEBUTTON || type == GTK_TOOLBAR_CHILD_RADIOBUTTON) ? "toggled" : "clicked", (GCallback)callback, user_data, NULL, 0); gtk_widget_show(child); return child;
}
GtkWidget *gtk_toolbar_append_item(GtkToolbar *tb, const char *text, const char *tip, const char *priv, GtkWidget *icon, GtkSignalFunc cb, gpointer data) { GtkWidget *w = gtk_toolbar_append_element(tb, GTK_TOOLBAR_CHILD_BUTTON, NULL, text, tip, priv, icon, cb, data); if (tip) g_object_set_data((GObject *)w, "__legacy_tooltip_text", (gpointer)tip); return w; }
void gtk_toolbar_append_widget(GtkToolbar *tb, GtkWidget *w, const char *tip, const char *priv) { (void)tip; (void)priv; if (tb && w) { gtk_box_pack_start((GtkBox *)tb, w, FALSE, FALSE, 0); gtk_widget_show(w); } }
void gtk_toolbar_append_space(GtkToolbar *tb) { if (tb) gtk_box_pack_start((GtkBox *)tb, gtk_label_new(" "), FALSE, FALSE, 0); }
static GtkWidget *tb_insert_common(GtkToolbar *tb, GtkToolbarChildType type, GtkWidget *widget, const char *text, const char *tip, const char *priv, GtkWidget *icon, GtkSignalFunc cb, gpointer data, gint pos) {
    GtkWidget *w = gtk_toolbar_append_element(tb, type, widget, text, tip, priv, icon, cb, data); if (tb && w) { gtk_box_reorder_child((GtkBox *)tb, w, pos); } return w;
}
GtkWidget *gtk_toolbar_insert_element(GtkToolbar *tb, GtkToolbarChildType t, GtkWidget *w, const char *text, const char *tip, const char *priv, GtkWidget *icon, GtkSignalFunc cb, gpointer data, gint pos) { return tb_insert_common(tb, t, w, text, tip, priv, icon, cb, data, pos); }
GtkWidget *gtk_toolbar_insert_item(GtkToolbar *tb, const char *text, const char *tip, const char *priv, GtkWidget *icon, GtkSignalFunc cb, gpointer data, gint pos) { return tb_insert_common(tb, GTK_TOOLBAR_CHILD_BUTTON, NULL, text, tip, priv, icon, cb, data, pos); }
GtkWidget *gtk_toolbar_prepend_element(GtkToolbar *tb, GtkToolbarChildType t, GtkWidget *w, const char *text, const char *tip, const char *priv, GtkWidget *icon, GtkSignalFunc cb, gpointer data) { return tb_insert_common(tb, t, w, text, tip, priv, icon, cb, data, 0); }
GtkWidget *gtk_toolbar_prepend_item(GtkToolbar *tb, const char *text, const char *tip, const char *priv, GtkWidget *icon, GtkSignalFunc cb, gpointer data) { return tb_insert_common(tb, GTK_TOOLBAR_CHILD_BUTTON, NULL, text, tip, priv, icon, cb, data, 0); }
void gtk_toolbar_prepend_widget(GtkToolbar *tb, GtkWidget *w, const char *tip, const char *priv) { (void)tip; (void)priv; if (tb && w) { gtk_box_pack_start((GtkBox *)tb, w, FALSE, FALSE, 0); gtk_box_reorder_child((GtkBox *)tb, w, 0); gtk_widget_show(w); } }
void gtk_toolbar_insert_widget(GtkToolbar *tb, GtkWidget *w, const char *tip, const char *priv, gint pos) { (void)tip; (void)priv; if (tb && w) { gtk_box_pack_start((GtkBox *)tb, w, FALSE, FALSE, 0); gtk_box_reorder_child((GtkBox *)tb, w, pos); gtk_widget_show(w); } }
void gtk_toolbar_insert_space(GtkToolbar *tb, gint pos) { if (tb) { GtkWidget *l = gtk_label_new(" "); gtk_box_pack_start((GtkBox *)tb, l, FALSE, FALSE, 0); gtk_box_reorder_child((GtkBox *)tb, l, pos); } }
void gtk_toolbar_prepend_space(GtkToolbar *tb) { gtk_toolbar_insert_space(tb, 0); }
GtkReliefStyle gtk_toolbar_get_button_relief(GtkToolbar *tb) { (void)tb; return GTK_RELIEF_NORMAL; }
void gtk_toolbar_set_button_relief(GtkToolbar *tb, GtkReliefStyle r) { (void)tb; (void)r; }
void gtk_toolbar_set_space_size(GtkToolbar *tb, gint s) { (void)tb; (void)s; }
void gtk_toolbar_set_space_style(GtkToolbar *tb, GtkToolbarSpaceStyle s) { (void)tb; (void)s; }
void gtk_toolbar_set_tooltips(GtkToolbar *tb, gint e) { (void)tb; (void)e; }
