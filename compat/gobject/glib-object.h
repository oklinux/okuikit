#ifndef OKGTK_GLIB_OBJECT_H
#define OKGTK_GLIB_OBJECT_H

#include <glib.h>

#ifdef __cplusplus
extern "C" {
#endif

typedef struct _GObject GObject;
typedef GObject GInitiallyUnowned;
typedef struct _GParamSpec GParamSpec;
typedef struct _GValue GValue;
typedef struct _GClosure GClosure;
typedef gsize GType;

typedef union _GValueData {
    gboolean v_bool;
    gint v_int;
    guint v_uint;
    glong v_long;
    gulong v_ulong;
    gint64 v_int64;
    guint64 v_uint64;
    gfloat v_float;
    gdouble v_double;
    gpointer v_pointer;
} GValueData;

struct _GValue {
    GType g_type;
    GValueData data;
};

typedef void (*GCallback)(void);
typedef void (*GClosureNotify)(gpointer data, GClosure *closure);

/* Minimal type tags: this is a source-level simulation, not a full GType system. */
#define G_TYPE_INVALID   0
#define G_TYPE_NONE      4
#define G_TYPE_BOOLEAN   5
#define G_TYPE_INT       6
#define G_TYPE_UINT      7
#define G_TYPE_LONG      8
#define G_TYPE_ULONG     9
#define G_TYPE_INT64     10
#define G_TYPE_UINT64    11
#define G_TYPE_FLOAT     12
#define G_TYPE_DOUBLE    13
#define G_TYPE_STRING    16
#define G_TYPE_POINTER   17
#define G_TYPE_OBJECT    80
#define G_TYPE_PARAM     81

#define G_OBJECT(obj) ((GObject *)(obj))
#define G_IS_OBJECT(obj) ((obj) != NULL)
#define G_TYPE_CHECK_INSTANCE_TYPE(instance, type) ((void)(instance), (void)(type), TRUE)
#define G_TYPE_CHECK_INSTANCE_CAST(instance, type, cast_type) ((cast_type *)(instance))

#ifndef G_CALLBACK
#define G_CALLBACK(f) ((GCallback)(f))
#endif

gpointer g_object_ref(gpointer object);
void g_object_unref(gpointer object);
gpointer g_object_ref_sink(gpointer object);
gpointer g_object_new(GType object_type, const gchar *first_property_name, ...);

void g_object_set(gpointer object, const gchar *first_property_name, ...);
void g_object_get(gpointer object, const gchar *first_property_name, ...);
void g_object_set_property(GObject *object, const gchar *property_name, const GValue *value);
void g_object_get_property(GObject *object, const gchar *property_name, GValue *value);

/* minimal GValue support used by tree models and cell renderers */
GValue *g_value_init(GValue *value, GType g_type);
void g_value_unset(GValue *value);
void g_value_reset(GValue *value);
void g_value_copy(const GValue *src_value, GValue *dest_value);
gboolean g_value_type_compatible(GType src_type, GType dest_type);
void g_value_set_boolean(GValue *value, gboolean v);
gboolean g_value_get_boolean(const GValue *value);
void g_value_set_int(GValue *value, gint v);
gint g_value_get_int(const GValue *value);
void g_value_set_uint(GValue *value, guint v);
guint g_value_get_uint(const GValue *value);
void g_value_set_long(GValue *value, glong v);
glong g_value_get_long(const GValue *value);
void g_value_set_ulong(GValue *value, gulong v);
gulong g_value_get_ulong(const GValue *value);
void g_value_set_int64(GValue *value, gint64 v);
gint64 g_value_get_int64(const GValue *value);
void g_value_set_uint64(GValue *value, guint64 v);
guint64 g_value_get_uint64(const GValue *value);
void g_value_set_float(GValue *value, gfloat v);
gfloat g_value_get_float(const GValue *value);
void g_value_set_double(GValue *value, gdouble v);
gdouble g_value_get_double(const GValue *value);
void g_value_set_string(GValue *value, const gchar *v);
void g_value_set_static_string(GValue *value, const gchar *v);
const gchar *g_value_get_string(const GValue *value);
gchar *g_value_dup_string(const GValue *value);
void g_value_set_pointer(GValue *value, gpointer v);
gpointer g_value_get_pointer(const GValue *value);
void g_object_set_data(GObject *object, const gchar *key, gpointer data);
gpointer g_object_get_data(GObject *object, const gchar *key);
void g_object_set_data_full(GObject *object, const gchar *key, gpointer data, GDestroyNotify destroy);
void g_object_weak_ref(GObject *object, void (*notify)(gpointer, GObject *), gpointer data);
void g_object_weak_unref(GObject *object, void (*notify)(gpointer, GObject *), gpointer data);
void g_object_notify(GObject *object, const gchar *property_name);
gpointer g_object_get_qdata(GObject *object, GQuark quark);
void g_object_set_qdata(GObject *object, GQuark quark, gpointer data);
void g_object_set_qdata_full(GObject *object, GQuark quark, gpointer data, GDestroyNotify destroy);

gulong g_signal_connect(gpointer instance, const gchar *detailed_signal, GCallback c_handler, gpointer data);
gulong g_signal_connect_swapped(gpointer instance, const gchar *detailed_signal, GCallback c_handler, gpointer data);
gulong g_signal_connect_data(gpointer instance, const gchar *detailed_signal, GCallback c_handler,
                             gpointer data, GClosureNotify destroy_data, guint connect_flags);
void g_signal_handler_disconnect(gpointer instance, gulong handler_id);
gboolean g_signal_handler_is_connected(gpointer instance, gulong handler_id);
void g_signal_emit_by_name(gpointer instance, const gchar *detailed_signal, ...);
void g_signal_emit(gpointer instance, guint signal_id, GQuark detail, ...);

#define G_CONNECT_AFTER 1
#define G_CONNECT_SWAPPED 2

GQuark g_quark_from_string(const gchar *string);
GQuark g_quark_from_static_string(const gchar *string);
const gchar *g_quark_to_string(GQuark quark);

#ifdef __cplusplus
}
#endif
#endif