/* gobject_compat.c — small GObject / signal subset for the okuikit GTK3 compatibility layer */
#include "gtk_internal.h"

void okgo_object_init(GObject *obj, int type_tag, void (*finalize)(GObject *)) {
    if (!obj) return;
    obj->ref_count = 1;
    obj->type_tag = type_tag;
    obj->handlers = NULL;
    obj->n_handlers = obj->cap_handlers = 0;
    obj->next_handler_id = 1;
    obj->qdata = NULL;
    obj->n_qdata = obj->cap_qdata = 0;
    obj->finalize = finalize;
}

OkGtkHandler *okgo_get_handlers(GObject *obj, int *n_handlers) {
    if (n_handlers) *n_handlers = obj ? obj->n_handlers : 0;
    return obj ? obj->handlers : NULL;
}
OkGtkHandler *okgo_handlers_begin(GObject *obj, int *count) {
    if (count) *count = obj ? obj->n_handlers : 0;
    return obj ? obj->handlers : NULL;
}

void okgo_disconnect_handlers(GObject *obj) {
    if (!obj) return;
    for (int i = 0; i < obj->n_handlers; i++) {
        OkGtkHandler *h = &obj->handlers[i];
        if (h->destroy) h->destroy(h->data, NULL);
        g_free(h->name);
    }
    g_free(obj->handlers);
    obj->handlers = NULL;
    obj->n_handlers = obj->cap_handlers = 0;
}

/* weak references */
typedef struct OkGoWeakRef {
    GObject *obj;
    void (*notify)(gpointer, GObject *);
    gpointer data;
} OkGoWeakRef;
static OkGoWeakRef *g_weak_refs = NULL;
static int g_n_weak = 0, g_cap_weak = 0;

static void weak_refs_call(GObject *obj) {
    for (int i = 0; i < g_n_weak; ) {
        if (g_weak_refs[i].obj == obj) {
            OkGoWeakRef w = g_weak_refs[i];
            g_weak_refs[i] = g_weak_refs[--g_n_weak];
            if (w.notify) w.notify(w.data, obj);
        } else {
            i++;
        }
    }
}

void g_object_weak_ref(GObject *object, void (*notify)(gpointer, GObject *), gpointer data) {
    if (!object) return;
    if (g_n_weak == g_cap_weak) {
        g_cap_weak = g_cap_weak ? g_cap_weak * 2 : 8;
        g_weak_refs = g_realloc(g_weak_refs, sizeof(OkGoWeakRef) * (size_t)g_cap_weak);
    }
    g_weak_refs[g_n_weak].obj = object;
    g_weak_refs[g_n_weak].notify = notify;
    g_weak_refs[g_n_weak].data = data;
    g_n_weak++;
}

void g_object_weak_unref(GObject *object, void (*notify)(gpointer, GObject *), gpointer data) {
    if (!object) return;
    for (int i = 0; i < g_n_weak; i++) {
        if (g_weak_refs[i].obj == object && g_weak_refs[i].notify == notify && g_weak_refs[i].data == data) {
            g_weak_refs[i] = g_weak_refs[--g_n_weak];
            return;
        }
    }
}

gpointer g_object_ref(gpointer object) {
    GObject *o = object;
    if (o) o->ref_count++;
    return object;
}
gpointer g_object_ref_sink(gpointer object) { return g_object_ref(object); }
void g_object_unref(gpointer object) {
    GObject *o = object;
    if (!o) return;
    if (o->ref_count > 1) { o->ref_count--; return; }
    o->ref_count = 0;
    weak_refs_call(o);
    okgo_disconnect_handlers(o);
    for (int i = 0; i < o->n_qdata; i++) {
        g_free(o->qdata[i].key);
        if (o->qdata[i].destroy) o->qdata[i].destroy(o->qdata[i].data);
    }
    g_free(o->qdata);
    o->qdata = NULL;
    o->n_qdata = 0;
    if (o->finalize) {
        void (*fin)(GObject *) = o->finalize;
        o->finalize = NULL;
        fin(o);
    } else {
        g_free(o);
    }
}

/* properties are delegated to gtk_compat.c which knows about widget fields */
gpointer g_object_new(GType object_type, const gchar *first_property_name, ...) {
    va_list ap;
    va_start(ap, first_property_name);
    gpointer obj = okgtk_object_new(object_type, first_property_name, ap);
    va_end(ap);
    return obj;
}
void g_object_set(gpointer object, const gchar *first_property_name, ...) {
    va_list ap;
    va_start(ap, first_property_name);
    okgtk_object_set((GObject *)object, first_property_name, ap);
    va_end(ap);
    if (object) okgtk_request_redraw((GtkWidget *)object);
}
void g_object_get(gpointer object, const gchar *first_property_name, ...) {
    va_list ap;
    va_start(ap, first_property_name);
    okgtk_object_get((GObject *)object, first_property_name, ap);
    va_end(ap);
}
void g_object_set_property(GObject *object, const gchar *property_name, const GValue *value) {
    (void)object; (void)property_name; (void)value;
}
void g_object_get_property(GObject *object, const gchar *property_name, GValue *value) {
    (void)object; (void)property_name; (void)value;
}

/* ------------------------------------------------------------------ */
/* GValue                                                              */
/* ------------------------------------------------------------------ */
GValue *g_value_init(GValue *value, GType g_type) {
    if (!value) return NULL;
    value->g_type = g_type;
    value->data.v_pointer = NULL;
    return value;
}
void g_value_unset(GValue *value) {
    if (!value) return;
    if (value->g_type == G_TYPE_STRING) g_free(value->data.v_pointer);
    value->data.v_pointer = NULL;
    value->g_type = G_TYPE_INVALID;
}
void g_value_reset(GValue *value) { g_value_unset(value); }
void g_value_copy(const GValue *src_value, GValue *dest_value) {
    if (!src_value || !dest_value) return;
    g_value_init(dest_value, src_value->g_type);
    if (src_value->g_type == G_TYPE_STRING) {
        dest_value->data.v_pointer = g_strdup((const char *)src_value->data.v_pointer);
    } else {
        dest_value->data = src_value->data;
    }
}
gboolean g_value_type_compatible(GType src_type, GType dest_type) {
    if (src_type == dest_type) return TRUE;
    if (src_type >= G_TYPE_INT && src_type <= G_TYPE_DOUBLE &&
        dest_type >= G_TYPE_INT && dest_type <= G_TYPE_DOUBLE) return TRUE;
    return FALSE;
}
void g_value_set_boolean(GValue *v, gboolean x) { if (v) { v->g_type = G_TYPE_BOOLEAN; v->data.v_bool = x ? TRUE : FALSE; } }
gboolean g_value_get_boolean(const GValue *v) { return v ? v->data.v_bool : FALSE; }
void g_value_set_int(GValue *v, gint x) { if (v) { v->g_type = G_TYPE_INT; v->data.v_int = x; } }
gint g_value_get_int(const GValue *v) { return v ? v->data.v_int : 0; }
void g_value_set_uint(GValue *v, guint x) { if (v) { v->g_type = G_TYPE_UINT; v->data.v_uint = x; } }
guint g_value_get_uint(const GValue *v) { return v ? v->data.v_uint : 0; }
void g_value_set_long(GValue *v, glong x) { if (v) { v->g_type = G_TYPE_LONG; v->data.v_long = x; } }
glong g_value_get_long(const GValue *v) { return v ? v->data.v_long : 0; }
void g_value_set_ulong(GValue *v, gulong x) { if (v) { v->g_type = G_TYPE_ULONG; v->data.v_ulong = x; } }
gulong g_value_get_ulong(const GValue *v) { return v ? v->data.v_ulong : 0; }
void g_value_set_int64(GValue *v, gint64 x) { if (v) { v->g_type = G_TYPE_INT64; v->data.v_int64 = x; } }
gint64 g_value_get_int64(const GValue *v) { return v ? v->data.v_int64 : 0; }
void g_value_set_uint64(GValue *v, guint64 x) { if (v) { v->g_type = G_TYPE_UINT64; v->data.v_uint64 = x; } }
guint64 g_value_get_uint64(const GValue *v) { return v ? v->data.v_uint64 : 0; }
void g_value_set_float(GValue *v, gfloat x) { if (v) { v->g_type = G_TYPE_FLOAT; v->data.v_float = x; } }
gfloat g_value_get_float(const GValue *v) { return v ? v->data.v_float : 0; }
void g_value_set_double(GValue *v, gdouble x) { if (v) { v->g_type = G_TYPE_DOUBLE; v->data.v_double = x; } }
gdouble g_value_get_double(const GValue *v) { return v ? v->data.v_double : 0; }
void g_value_set_string(GValue *v, const gchar *s) {
    if (!v) return;
    if (v->g_type == G_TYPE_STRING) g_free(v->data.v_pointer);
    v->g_type = G_TYPE_STRING;
    v->data.v_pointer = g_strdup(s);
}
void g_value_set_static_string(GValue *v, const gchar *s) { g_value_set_string(v, s); }
const gchar *g_value_get_string(const GValue *v) {
    return (v && v->g_type == G_TYPE_STRING) ? (const gchar *)v->data.v_pointer : NULL;
}
gchar *g_value_dup_string(const GValue *v) { return g_strdup(g_value_get_string(v)); }
void g_value_set_pointer(GValue *v, gpointer p) { if (v) { v->g_type = G_TYPE_POINTER; v->data.v_pointer = p; } }
gpointer g_value_get_pointer(const GValue *v) { return v ? v->data.v_pointer : NULL; }

void g_object_set_data_full(GObject *object, const gchar *key, gpointer data, GDestroyNotify destroy) {
    if (!object || !key) return;
    for (int i = 0; i < object->n_qdata; i++) {
        if (g_strcmp0(object->qdata[i].key, key) == 0) {
            if (object->qdata[i].destroy) object->qdata[i].destroy(object->qdata[i].data);
            object->qdata[i].data = data;
            object->qdata[i].destroy = destroy;
            return;
        }
    }
    if (object->n_qdata == object->cap_qdata) {
        object->cap_qdata = object->cap_qdata ? object->cap_qdata * 2 : 4;
        object->qdata = g_realloc(object->qdata, sizeof(OkGtkQData) * (size_t)object->cap_qdata);
    }
    OkGtkQData *q = &object->qdata[object->n_qdata++];
    q->key = g_strdup(key);
    q->data = data;
    q->destroy = destroy;
}
void g_object_set_data(GObject *object, const gchar *key, gpointer data) {
    g_object_set_data_full(object, key, data, NULL);
}
gpointer g_object_get_data(GObject *object, const gchar *key) {
    if (!object || !key) return NULL;
    for (int i = 0; i < object->n_qdata; i++)
        if (g_strcmp0(object->qdata[i].key, key) == 0) return object->qdata[i].data;
    return NULL;
}
void g_object_notify(GObject *object, const gchar *property_name) {
    if (object && property_name) okgtk_emit_notify(object, property_name);
}

/* quarks: stable string -> incremental integer mapping */
typedef struct OkQuarkEntry { GQuark id; char *str; } OkQuarkEntry;
static OkQuarkEntry *g_quarks = NULL;
static int g_n_quarks = 0, g_cap_quarks = 0;
static GQuark g_next_quark = 1;
GQuark g_quark_from_string(const gchar *string) {
    if (!string) return 0;
    for (int i = 0; i < g_n_quarks; i++)
        if (strcmp(g_quarks[i].str, string) == 0) return g_quarks[i].id;
    if (g_n_quarks == g_cap_quarks) {
        g_cap_quarks = g_cap_quarks ? g_cap_quarks * 2 : 16;
        g_quarks = g_realloc(g_quarks, sizeof(OkQuarkEntry) * (size_t)g_cap_quarks);
    }
    GQuark id = g_next_quark++;
    g_quarks[g_n_quarks].id = id;
    g_quarks[g_n_quarks].str = g_strdup(string);
    g_n_quarks++;
    return id;
}
GQuark g_quark_from_static_string(const gchar *string) { return g_quark_from_string(string); }
const gchar *g_quark_to_string(GQuark quark) {
    for (int i = 0; i < g_n_quarks; i++) if (g_quarks[i].id == quark) return g_quarks[i].str;
    return NULL;
}
gpointer g_object_get_qdata(GObject *object, GQuark quark) {
    const gchar *key = g_quark_to_string(quark);
    return key ? g_object_get_data(object, key) : NULL;
}
void g_object_set_qdata(GObject *object, GQuark quark, gpointer data) {
    const gchar *key = g_quark_to_string(quark);
    if (key) g_object_set_data(object, key, data);
}
void g_object_set_qdata_full(GObject *object, GQuark quark, gpointer data, GDestroyNotify destroy) {
    const gchar *key = g_quark_to_string(quark);
    if (key) g_object_set_data_full(object, key, data, destroy);
}

/* signals */
gulong g_signal_connect_data(gpointer instance, const gchar *detailed_signal, GCallback c_handler,
                             gpointer data, GClosureNotify destroy_data, guint connect_flags) {
    GObject *obj = (GObject *)instance;
    if (!obj || !detailed_signal || !c_handler) return 0;
    if (obj->n_handlers == obj->cap_handlers) {
        obj->cap_handlers = obj->cap_handlers ? obj->cap_handlers * 2 : 4;
        obj->handlers = g_realloc(obj->handlers, sizeof(OkGtkHandler) * (size_t)obj->cap_handlers);
    }
    OkGtkHandler *h = &obj->handlers[obj->n_handlers++];
    h->id = obj->next_handler_id++;
    h->name = g_strdup(detailed_signal);
    h->cb = c_handler;
    h->data = data;
    h->destroy = destroy_data;
    h->swapped = (connect_flags & G_CONNECT_SWAPPED) != 0;
    return h->id;
}
gulong g_signal_connect(gpointer instance, const gchar *detailed_signal, GCallback c_handler, gpointer data) {
    return g_signal_connect_data(instance, detailed_signal, c_handler, data, NULL, 0);
}
gulong g_signal_connect_swapped(gpointer instance, const gchar *detailed_signal, GCallback c_handler, gpointer data) {
    return g_signal_connect_data(instance, detailed_signal, c_handler, data, NULL, G_CONNECT_SWAPPED);
}
void g_signal_handler_disconnect(gpointer instance, gulong handler_id) {
    GObject *obj = (GObject *)instance;
    if (!obj || handler_id == 0) return;
    for (int i = 0; i < obj->n_handlers; i++) {
        if (obj->handlers[i].id == handler_id) {
            if (obj->handlers[i].destroy) obj->handlers[i].destroy(obj->handlers[i].data, NULL);
            g_free(obj->handlers[i].name);
            obj->handlers[i] = obj->handlers[--obj->n_handlers];
            return;
        }
    }
}
gboolean g_signal_handler_is_connected(gpointer instance, gulong handler_id) {
    GObject *obj = (GObject *)instance;
    if (!obj) return FALSE;
    for (int i = 0; i < obj->n_handlers; i++)
        if (obj->handlers[i].id == handler_id) return TRUE;
    return FALSE;
}
void g_signal_emit_by_name(gpointer instance, const gchar *detailed_signal, ...) {
    if (!instance || !detailed_signal) return;
    va_list ap;
    va_start(ap, detailed_signal);
    okgtk_emit_by_name((GObject *)instance, detailed_signal, ap);
    va_end(ap);
}
void g_signal_emit(gpointer instance, guint signal_id, GQuark detail, ...) {
    (void)instance; (void)signal_id; (void)detail;
}