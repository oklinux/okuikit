#ifndef OKGTK_GLIB_H
#define OKGTK_GLIB_H

#include <stdarg.h>
#include <stddef.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#ifdef __cplusplus
extern "C" {
#endif
#ifndef CLAMP
#define CLAMP(x, low, high) (((x) > (high)) ? (high) : (((x) < (low)) ? (low) : (x)))
#endif
#ifndef GINT_TO_POINTER
#define GINT_TO_POINTER(i) ((gpointer)(gintptr)(gint)(i))
#endif
#ifndef GPOINTER_TO_INT
#define GPOINTER_TO_INT(p) ((gint)(gintptr)(p))
#endif
#ifndef GUINT_TO_POINTER
#define GUINT_TO_POINTER(u) ((gpointer)(guintptr)(guint)(u))
#endif
#ifndef GPOINTER_TO_UINT
#define GPOINTER_TO_UINT(p) ((guint)(guintptr)(p))
#endif

typedef int gboolean;
typedef char gchar;
typedef unsigned char guchar;
typedef int gint;
typedef unsigned int guint;
typedef long glong;
typedef unsigned long gulong;
typedef short gshort;
typedef unsigned short gushort;
typedef int64_t gint64;
typedef uint64_t guint64;
typedef int8_t gint8;
typedef uint8_t guint8;
typedef int16_t gint16;
typedef uint16_t guint16;
typedef int32_t gint32;
typedef uint32_t guint32;
typedef float gfloat;
typedef double gdouble;
typedef size_t gsize;
typedef ptrdiff_t gssize;
typedef int64_t goffset;
typedef int64_t gintptr;
typedef uint64_t guintptr;
typedef void *gpointer;
typedef const void *gconstpointer;
typedef guint32 gunichar;
typedef guint16 gunichar2;
typedef guint32 GQuark;

#ifndef TRUE
#define TRUE 1
#endif
#ifndef FALSE
#define FALSE 0
#endif

#define G_MAXINT 2147483647
#define G_MININT (-2147483647 - 1)
#define G_MAXUINT 4294967295U
#define G_MAXFLOAT 3.40282347e+38F
#define G_MAXDOUBLE 1.7976931348623157e+308
#define G_MINDOUBLE 2.2250738585072014e-308
#define G_PI 3.14159265358979323846
#define G_GNUC_UNUSED __attribute__((unused))
#define G_N_ELEMENTS(arr) (sizeof(arr) / sizeof((arr)[0]))
#define G_STRFUNC __func__

typedef void (*GDestroyNotify)(gpointer data);
typedef gpointer (*GCopyFunc)(gconstpointer src, gpointer data);
typedef gboolean (*GEqualFunc)(gconstpointer a, gconstpointer b);
typedef guint (*GHashFunc)(gconstpointer key);
typedef void (*GFunc)(gpointer data, gpointer user_data);
typedef gint (*GCompareFunc)(gconstpointer a, gconstpointer b);
typedef void (*GHFunc)(gpointer key, gpointer value, gpointer user_data);

typedef struct _GList {
    gpointer data;
    struct _GList *next;
    struct _GList *prev;
} GList;

typedef struct _GSList {
    gpointer data;
    struct _GSList *next;
} GSList;

typedef struct _GHashTable GHashTable;
typedef struct _GPtrArray GPtrArray;
typedef struct _GByteArray GByteArray;

typedef struct _GString {
    gchar *str;
    gsize len;
    gsize allocated_len;
} GString;

typedef struct _GError {
    GQuark domain;
    gint code;
    gchar *message;
} GError;

/* memory */
gpointer g_malloc(gsize n);
gpointer g_malloc0(gsize n);
gpointer g_realloc(gpointer mem, gsize n);
void g_free(gpointer mem);
gpointer g_memdup(gconstpointer mem, guint n);
#define g_new(type, n) ((type *)g_malloc(sizeof(type) * (gsize)(n)))
#define g_new0(type, n) ((type *)g_malloc0(sizeof(type) * (gsize)(n)))
#define g_renew(type, mem, n) ((type *)g_realloc((mem), sizeof(type) * (gsize)(n)))
#define g_memmove(d, s, n) memmove((d), (s), (n))

/* strings */
gchar *g_strdup(const gchar *s);
gchar *g_strndup(const gchar *s, gsize n);
gchar *g_strdup_printf(const gchar *fmt, ...);
gchar *g_strdup_vprintf(const gchar *fmt, va_list ap);
gchar *g_strconcat(const gchar *first, ...);
gchar **g_strsplit(const gchar *str, const gchar *delimiter, gint max_tokens);
void g_strfreev(gchar **str_array);
gint g_strcmp0(const gchar *a, const gchar *b);
gdouble g_ascii_strtod(const gchar *nptr, gchar **endptr);
gint g_ascii_tolower(gint c);
gint g_ascii_strcasecmp(const gchar *s1, const gchar *s2);
gboolean g_file_get_contents(const gchar *filename, gchar **contents, gsize *length, void *error);
guint g_str_hash(gconstpointer key);
gboolean g_str_equal(gconstpointer a, gconstpointer b);
guint g_direct_hash(gconstpointer v);
gboolean g_direct_equal(gconstpointer a, gconstpointer b);
guint g_int_hash(gconstpointer v);
gboolean g_int_equal(gconstpointer a, gconstpointer b);
gchar *g_strstrip(gchar *str);
gchar *g_strup(gchar *str);
gchar *g_strdown(gchar *str);
gint g_snprintf(gchar *buf, gulong n, const gchar *fmt, ...);
gchar *g_strjoin(const gchar *sep, ...);
gchar *g_strjoinv(const gchar *sep, gchar **str_array);

/* logging */
void g_warning(const gchar *fmt, ...);
void g_message(const gchar *fmt, ...);
void g_critical(const gchar *fmt, ...);
void g_debug(const gchar *fmt, ...);
void g_printerr(const gchar *fmt, ...);
#define g_return_if_fail(expr) do { if (!(expr)) { g_warning("file %s: line %d: assertion failed: %s", __FILE__, __LINE__, #expr); return; } } while (0)
#define g_return_val_if_fail(expr, val) do { if (!(expr)) { g_warning("file %s: line %d: assertion failed: %s", __FILE__, __LINE__, #expr); return (val); } } while (0)

/* time */
gint64 g_get_monotonic_time(void);
gint64 g_get_real_time(void);
guint g_timeout_add(guint interval_ms, gboolean (*function)(gpointer), gpointer data);
guint g_timeout_add_seconds(guint interval, gboolean (*function)(gpointer), gpointer data);
guint g_idle_add(gboolean (*function)(gpointer), gpointer data);
gboolean g_source_remove(guint tag);

/* GList */
GList *g_list_append(GList *list, gpointer data);
GList *g_list_prepend(GList *list, gpointer data);
GList *g_list_insert(GList *list, gpointer data, gint position);
GList *g_list_insert_before(GList *list, GList *sibling, gpointer data);
GList *g_list_insert_sorted(GList *list, gpointer data, GCompareFunc func);
GList *g_list_remove(GList *list, gconstpointer data);
GList *g_list_remove_all(GList *list, gconstpointer data);
GList *g_list_remove_link(GList *list, GList *link);
GList *g_list_delete_link(GList *list, GList *link);
GList *g_list_find(GList *list, gconstpointer data);
GList *g_list_first(GList *list);
GList *g_list_last(GList *list);
GList *g_list_nth(GList *list, guint n);
gpointer g_list_nth_data(GList *list, guint n);
GList *g_list_copy(GList *list);
GList *g_list_reverse(GList *list);
guint g_list_length(GList *list);
gint g_list_index(GList *list, gconstpointer data);
void g_list_free(GList *list);
void g_list_free_full(GList *list, GDestroyNotify free_func);
void g_list_foreach(GList *list, GFunc func, gpointer user_data);

/* GSList */
GSList *g_slist_append(GSList *list, gpointer data);
GSList *g_slist_prepend(GSList *list, gpointer data);
GSList *g_slist_insert(GSList *list, gpointer data, gint position);
GSList *g_slist_remove(GSList *list, gconstpointer data);
GSList *g_slist_delete_link(GSList *list, GSList *link);
GSList *g_slist_find(GSList *list, gconstpointer data);
GSList *g_slist_nth(GSList *list, guint n);
gpointer g_slist_nth_data(GSList *list, guint n);
GSList *g_slist_copy(GSList *list);
GSList *g_slist_reverse(GSList *list);
guint g_slist_length(GSList *list);
void g_slist_free(GSList *list);
void g_slist_free_full(GSList *list, GDestroyNotify free_func);
void g_slist_foreach(GSList *list, GFunc func, gpointer user_data);

/* GHashTable (small linear-table implementation, good for tens of entries) */
GHashTable *g_hash_table_new(GHashFunc hash_func, GEqualFunc key_equal_func);
GHashTable *g_hash_table_new_full(GHashFunc hash_func, GEqualFunc key_equal_func,
                                  GDestroyNotify key_destroy_func,
                                  GDestroyNotify value_destroy_func);
void g_hash_table_destroy(GHashTable *hash_table);
void g_hash_table_insert(GHashTable *hash_table, gpointer key, gpointer value);
void g_hash_table_replace(GHashTable *hash_table, gpointer key, gpointer value);
gpointer g_hash_table_lookup(GHashTable *hash_table, gconstpointer key);
gboolean g_hash_table_contains(GHashTable *hash_table, gconstpointer key);
gboolean g_hash_table_remove(GHashTable *hash_table, gconstpointer key);
void g_hash_table_remove_all(GHashTable *hash_table);
guint g_hash_table_size(GHashTable *hash_table);
void g_hash_table_foreach(GHashTable *hash_table, GHFunc func, gpointer user_data);
GList *g_hash_table_get_keys(GHashTable *hash_table);

/* GString */
GString *g_string_new(const gchar *init);
GString *g_string_new_len(const gchar *init, gssize len);
GString *g_string_sized_new(gsize dfl_size);
GString *g_string_append(GString *string, const gchar *val);
GString *g_string_append_c(GString *string, gchar c);
GString *g_string_append_len(GString *string, const gchar *val, gssize len);
GString *g_string_append_printf(GString *string, const gchar *fmt, ...);
GString *g_string_append_unichar(GString *string, gunichar wc);
GString *g_string_prepend(GString *string, const gchar *val);
GString *g_string_assign(GString *string, const gchar *rval);
GString *g_string_truncate(GString *string, gsize len);
GString *g_string_printf(GString *string, const gchar *fmt, ...);
gchar *g_string_free(GString *string, gboolean free_segment);
void g_string_append_uri_escaped(GString *string, const gchar *escaped_string, const gchar *reserved_chars_allowed, gboolean allow_utf8);

/* GPtrArray minimal subset */
GPtrArray *g_ptr_array_new(void);
GPtrArray *g_ptr_array_new_with_free_func(GDestroyNotify element_free_func);
void g_ptr_array_add(GPtrArray *array, gpointer data);
void g_ptr_array_remove_index(GPtrArray *array, guint index);
gboolean g_ptr_array_remove(GPtrArray *array, gpointer data);
void g_ptr_array_free(GPtrArray *array, gboolean free_seg);
guint g_ptr_array_len(GPtrArray *array);
#define g_ptr_array_index(array, index) (((gpointer *)(array)->pdata)[index])
struct _GPtrArray {
    gpointer *pdata;
    guint len;
    guint cap;
    GDestroyNotify free_func;
};

/* UTF-8 helpers */
gint g_utf8_strlen(const gchar *p, gssize max);
gchar *g_utf8_strdown(const gchar *str, gssize len);
gchar *g_utf8_strup(const gchar *str, gssize len);
gboolean g_utf8_validate(const gchar *str, gssize max_len, const gchar **end);

#ifdef __cplusplus
}
#endif
#endif