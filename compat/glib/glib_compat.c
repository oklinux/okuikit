/* glib_compat.c — minimal GLib subset for the okuikit GTK3 compatibility layer */
#include "gtk_internal.h"
#include <time.h>
#include <ctype.h>

gpointer g_malloc(gsize n) {
    if (n == 0) n = 1;
    gpointer p = malloc(n);
    if (!p) { fprintf(stderr, "okuikit-gtk: out of memory\n"); abort(); }
    return p;
}
gpointer g_malloc0(gsize n) {
    if (n == 0) n = 1;
    gpointer p = calloc(1, n);
    if (!p) { fprintf(stderr, "okuikit-gtk: out of memory\n"); abort(); }
    return p;
}
gpointer g_realloc(gpointer mem, gsize n) {
    if (n == 0) n = 1;
    gpointer p = realloc(mem, n);
    if (!p) { fprintf(stderr, "okuikit-gtk: out of memory\n"); abort(); }
    return p;
}
void g_free(gpointer mem) { free(mem); }
gpointer g_memdup(gconstpointer mem, guint n) {
    gpointer p = g_malloc(n ? n : 1);
    if (mem && n) memcpy(p, mem, n);
    return p;
}

gchar *g_strdup(const gchar *s) {
    if (!s) return NULL;
    size_t n = strlen(s) + 1;
    gchar *p = g_malloc(n);
    memcpy(p, s, n);
    return p;
}
gchar *g_strndup(const gchar *s, gsize n) {
    if (!s) return NULL;
    size_t len = strnlen(s, n);
    gchar *p = g_malloc(len + 1);
    memcpy(p, s, len);
    p[len] = 0;
    return p;
}
gchar *g_strdup_vprintf(const gchar *fmt, va_list ap) {
    va_list cp;
    va_copy(cp, ap);
    int n = vsnprintf(NULL, 0, fmt, cp);
    va_end(cp);
    if (n < 0) n = 0;
    gchar *buf = g_malloc((gsize)n + 1);
    vsnprintf(buf, (size_t)n + 1, fmt, ap);
    return buf;
}
gchar *g_strdup_printf(const gchar *fmt, ...) {
    va_list ap;
    va_start(ap, fmt);
    gchar *s = g_strdup_vprintf(fmt, ap);
    va_end(ap);
    return s;
}
gchar *g_strconcat(const gchar *first, ...) {
    GString *gs = g_string_new(first ? first : "");
    va_list ap;
    va_start(ap, first);
    const gchar *p;
    while ((p = va_arg(ap, const gchar *)) != NULL) g_string_append(gs, p);
    va_end(ap);
    gsize len = gs->len;
    gchar *out = gs->str;
    gs->str = NULL;
    (void)len;
    g_string_free(gs, FALSE);
    return out;
}
gchar **g_strsplit(const gchar *str, const gchar *delimiter, gint max_tokens) {
    if (!str) {
        gchar **empty = g_malloc(sizeof(gchar *));
        empty[0] = NULL;
        return empty;
    }
    if (!delimiter || !*delimiter) {
        gchar **out = g_malloc(sizeof(gchar *) * 2);
        out[0] = g_strdup(str);
        out[1] = NULL;
        return out;
    }
    gsize dlen = strlen(delimiter);
    gchar **parts = NULL;
    guint n = 0, cap = 0;
    const gchar *p = str;
    while (1) {
        if (max_tokens > 0 && (gint)n == max_tokens - 1) {
            if (n == cap) { cap = cap ? cap * 2 : 4; parts = g_realloc(parts, sizeof(gchar *) * cap); }
            parts[n++] = g_strdup(p);
            break;
        }
        const gchar *hit = strstr(p, delimiter);
        if (n == cap) { cap = cap ? cap * 2 : 4; parts = g_realloc(parts, sizeof(gchar *) * cap); }
        if (!hit) {
            parts[n++] = g_strdup(p);
            break;
        }
        parts[n++] = g_strndup(p, (gsize)(hit - p));
        p = hit + dlen;
    }
    parts = g_realloc(parts, sizeof(gchar *) * (n + 1));
    parts[n] = NULL;
    return parts;
}
void g_strfreev(gchar **str_array) {
    if (!str_array) return;
    for (int i = 0; str_array[i]; i++) g_free(str_array[i]);
    g_free(str_array);
}
gint g_strcmp0(const gchar *a, const gchar *b) {
    if (a == b) return 0;
    if (!a) return -1;
    if (!b) return 1;
    return strcmp(a, b);
}
guint g_str_hash(gconstpointer key) {
    const unsigned char *p = key;
    guint h = 5381;
    if (!p) return 0;
    while (*p) h = (h << 5) + h + *p++;
    return h;
}
gboolean g_str_equal(gconstpointer a, gconstpointer b) { return g_strcmp0(a, b) == 0; }
guint g_direct_hash(gconstpointer v) { return (guint)(guintptr)v * 2654435761u; }
gboolean g_direct_equal(gconstpointer a, gconstpointer b) { return a == b; }
guint g_int_hash(gconstpointer v) { return v ? *(const guint *)v : 0; }
gboolean g_int_equal(gconstpointer a, gconstpointer b) {
    if (!a || !b) return a == b;
    return *(const guint *)a == *(const guint *)b;
}
gchar *g_strstrip(gchar *str) {
    if (!str) return NULL;
    gchar *s = str;
    while (*s && isspace((unsigned char)*s)) s++;
    if (s != str) memmove(str, s, strlen(s) + 1);
    size_t n = strlen(str);
    while (n > 0 && isspace((unsigned char)str[n - 1])) str[--n] = 0;
    return str;
}
gchar *g_strup(gchar *str) {
    if (str) for (gchar *p = str; *p; p++) *p = (gchar)toupper((unsigned char)*p);
    return str;
}
gchar *g_strdown(gchar *str) {
    if (str) for (gchar *p = str; *p; p++) *p = (gchar)tolower((unsigned char)*p);
    return str;
}
gint g_snprintf(gchar *buf, gulong n, const gchar *fmt, ...) {
    va_list ap;
    va_start(ap, fmt);
    int r = vsnprintf(buf, n, fmt, ap);
    va_end(ap);
    return r;
}
gchar *g_strjoin(const gchar *sep, ...) {
    GString *gs = g_string_new("");
    va_list ap;
    va_start(ap, sep);
    const gchar *p;
    int first = 1;
    while ((p = va_arg(ap, const gchar *)) != NULL) {
        if (!first && sep) g_string_append(gs, sep);
        g_string_append(gs, p);
        first = 0;
    }
    va_end(ap);
    gchar *out = gs->str;
    gs->str = NULL;
    g_string_free(gs, FALSE);
    return out;
}
gchar *g_strjoinv(const gchar *sep, gchar **str_array) {
    GString *gs = g_string_new("");
    if (str_array) {
        for (int i = 0; str_array[i]; i++) {
            if (i > 0 && sep) g_string_append(gs, sep);
            g_string_append(gs, str_array[i]);
        }
    }
    gchar *out = gs->str;
    gs->str = NULL;
    g_string_free(gs, FALSE);
    return out;
}

static void log_v(const char *prefix, const char *fmt, va_list ap) {
    fprintf(stderr, "okuikit-gtk %s: ", prefix);
    vfprintf(stderr, fmt, ap);
    fputc('\n', stderr);
}
void g_warning(const gchar *fmt, ...) { va_list ap; va_start(ap, fmt); log_v("WARNING", fmt, ap); va_end(ap); }
void g_message(const gchar *fmt, ...) { va_list ap; va_start(ap, fmt); log_v("MESSAGE", fmt, ap); va_end(ap); }
void g_critical(const gchar *fmt, ...) { va_list ap; va_start(ap, fmt); log_v("CRITICAL", fmt, ap); va_end(ap); }
void g_debug(const gchar *fmt, ...) {
    if (getenv("OKGTK_DEBUG")) { va_list ap; va_start(ap, fmt); log_v("DEBUG", fmt, ap); va_end(ap); }
}
void g_printerr(const gchar *fmt, ...) { va_list ap; va_start(ap, fmt); vfprintf(stderr, fmt, ap); va_end(ap); }

/* ---------------------------- timers ---------------------------- */
typedef struct OkGtkTimer {
    guint id;
    guint interval_ms;
    gint64 due_us;
    gboolean (*fn)(gpointer);
    gpointer data;
    int active;
} OkGtkTimer;

static OkGtkTimer *g_timers;
static int g_n_timers, g_cap_timers;
static guint g_next_timer_id = 1;

gint64 g_get_monotonic_time(void) {
    struct timespec ts;
    clock_gettime(CLOCK_MONOTONIC, &ts);
    return (gint64)ts.tv_sec * 1000000LL + ts.tv_nsec / 1000LL;
}
gint64 g_get_real_time(void) {
    struct timespec ts;
    clock_gettime(CLOCK_REALTIME, &ts);
    return (gint64)ts.tv_sec * 1000000LL + ts.tv_nsec / 1000LL;
}
static guint timer_add(guint interval_ms, gboolean (*fn)(gpointer), gpointer data, int immediate) {
    if (!fn) return 0;
    if (g_n_timers == g_cap_timers) {
        g_cap_timers = g_cap_timers ? g_cap_timers * 2 : 8;
        g_timers = g_realloc(g_timers, sizeof(OkGtkTimer) * (size_t)g_cap_timers);
    }
    OkGtkTimer *t = &g_timers[g_n_timers++];
    t->id = g_next_timer_id++;
    t->interval_ms = interval_ms;
    t->due_us = g_get_monotonic_time() + (immediate ? 0 : (gint64)interval_ms * 1000LL);
    t->fn = fn;
    t->data = data;
    t->active = 1;
    return t->id;
}
guint g_timeout_add(guint interval_ms, gboolean (*function)(gpointer), gpointer data) {
    return timer_add(interval_ms, function, data, 0);
}
guint g_timeout_add_seconds(guint interval, gboolean (*function)(gpointer), gpointer data) {
    return timer_add(interval * 1000u, function, data, 0);
}
guint g_idle_add(gboolean (*function)(gpointer), gpointer data) {
    return timer_add(0, function, data, 1);
}
gboolean g_source_remove(guint tag) {
    for (int i = 0; i < g_n_timers; i++) {
        if (g_timers[i].id == tag && g_timers[i].active) {
            g_timers[i].active = 0;
            return TRUE;
        }
    }
    return FALSE;
}
static void timer_compact(void) {
    int n = 0;
    for (int i = 0; i < g_n_timers; i++)
        if (g_timers[i].active) g_timers[n++] = g_timers[i];
    g_n_timers = n;
}
gboolean okgtk_timers_pending(void) {
    gint64 now = g_get_monotonic_time();
    for (int i = 0; i < g_n_timers; i++)
        if (g_timers[i].active && g_timers[i].due_us <= now) return TRUE;
    return FALSE;
}
int okgtk_next_timer_ms(void) {
    gint64 now = g_get_monotonic_time();
    gint64 best = -1;
    for (int i = 0; i < g_n_timers; i++) {
        if (!g_timers[i].active) continue;
        gint64 d = g_timers[i].due_us - now;
        if (d <= 0) return 0;
        if (best < 0 || d < best) best = d;
    }
    if (best < 0) return -1;
    gint64 ms = (best + 999) / 1000;
    return ms > 1000 ? 1000 : (int)ms;
}
void okgtk_run_timers(void) {
    gint64 now = g_get_monotonic_time();
    /* collect due timers; callbacks may add/remove timers */
    guint due_ids[64];
    int n_due = 0;
    for (int i = 0; i < g_n_timers && n_due < 64; i++)
        if (g_timers[i].active && g_timers[i].due_us <= now) due_ids[n_due++] = g_timers[i].id;
    for (int k = 0; k < n_due; k++) {
        guint id = due_ids[k];
        int idx = -1;
        for (int i = 0; i < g_n_timers; i++)
            if (g_timers[i].id == id && g_timers[i].active) { idx = i; break; }
        if (idx < 0) continue;
        gboolean (*fn)(gpointer) = g_timers[idx].fn;
        gpointer data = g_timers[idx].data;
        guint interval = g_timers[idx].interval_ms;
        gboolean keep = fn(data);
        /* timer array may have been reallocated by the callback: find by id again */
        idx = -1;
        for (int i = 0; i < g_n_timers; i++)
            if (g_timers[i].id == id && g_timers[i].active) { idx = i; break; }
        if (idx < 0) continue;
        if (keep) {
            g_timers[idx].due_us = g_get_monotonic_time() + (interval > 0 ? (gint64)interval * 1000LL : 0);
        } else {
            g_timers[idx].active = 0;
        }
    }
    timer_compact();
}

/* ---------------------------- GList ---------------------------- */
guint g_list_length(GList *list) {
    guint n = 0;
    while (list) { n++; list = list->next; }
    return n;
}
GList *g_list_append(GList *list, gpointer data) {
    GList *node = g_malloc0(sizeof(GList));
    node->data = data;
    if (!list) return node;
    GList *t = list;
    while (t->next) t = t->next;
    t->next = node;
    node->prev = t;
    return list;
}
GList *g_list_prepend(GList *list, gpointer data) {
    GList *node = g_malloc0(sizeof(GList));
    node->data = data;
    node->next = list;
    if (list) list->prev = node;
    return node;
}
GList *g_list_insert(GList *list, gpointer data, gint position) {
    if (position < 0) return g_list_append(list, data);
    if (position == 0 || !list) return g_list_prepend(list, data);
    GList *t = list;
    for (int i = 0; i < position - 1 && t->next; i++) t = t->next;
    GList *node = g_malloc0(sizeof(GList));
    node->data = data;
    node->next = t->next;
    if (t->next) t->next->prev = node;
    node->prev = t;
    t->next = node;
    return list;
}
GList *g_list_insert_before(GList *list, GList *sibling, gpointer data) {
    if (!sibling) return g_list_append(list, data);
    GList *node = g_new0(GList, 1);
    node->data = data;
    node->next = sibling;
    node->prev = sibling->prev;
    if (sibling->prev) sibling->prev->next = node; else list = node;
    sibling->prev = node;
    return list;
}
GList *g_list_insert_sorted(GList *list, gpointer data, GCompareFunc func) {
    if (!func || !list) return g_list_append(list, data);
    GList *node = g_malloc0(sizeof(GList));
    node->data = data;
    if (func(data, list->data) <= 0) {
        node->next = list;
        list->prev = node;
        return node;
    }
    GList *t = list;
    while (t->next && func(data, t->next->data) > 0) t = t->next;
    node->next = t->next;
    if (t->next) t->next->prev = node;
    node->prev = t;
    t->next = node;
    return list;
}
GList *g_list_remove_link(GList *list, GList *link) {
    if (!link) return list;
    if (link->prev) link->prev->next = link->next;
    else list = link->next;
    if (link->next) link->next->prev = link->prev;
    link->prev = link->next = NULL;
    return list;
}
GList *g_list_remove(GList *list, gconstpointer data) {
    for (GList *t = list; t; t = t->next) {
        if (t->data == data) {
            list = g_list_remove_link(list, t);
            g_free(t);
            return list;
        }
    }
    return list;
}
GList *g_list_remove_all(GList *list, gconstpointer data) {
    GList *l = list;
    while (l) {
        GList *next = l->next;
        if (l->data == data) { list = g_list_remove_link(list, l); g_free(l); }
        l = next;
    }
    return list;
}
GList *g_list_delete_link(GList *list, GList *link) {
    list = g_list_remove_link(list, link);
    g_free(link);
    return list;
}
GList *g_list_find(GList *list, gconstpointer data) {
    while (list) { if (list->data == data) return list; list = list->next; }
    return NULL;
}
GList *g_list_first(GList *list) {
    if (!list) return NULL;
    while (list->prev) list = list->prev;
    return list;
}
GList *g_list_last(GList *list) {
    if (!list) return NULL;
    while (list->next) list = list->next;
    return list;
}
GList *g_list_nth(GList *list, guint n) {
    while (list && n > 0) { list = list->next; n--; }
    return list;
}
gpointer g_list_nth_data(GList *list, guint n) {
    GList *l = g_list_nth(list, n);
    return l ? l->data : NULL;
}
GList *g_list_copy(GList *list) {
    GList *out = NULL;
    for (GList *t = list; t; t = t->next) out = g_list_append(out, t->data);
    return out;
}
GList *g_list_reverse(GList *list) {
    GList *out = NULL;
    for (GList *t = list; t; t = t->next) out = g_list_prepend(out, t->data);
    return out;
}
gint g_list_index(GList *list, gconstpointer data) {
    gint i = 0;
    for (GList *t = list; t; t = t->next, i++) if (t->data == data) return i;
    return -1;
}
void g_list_free(GList *list) {
    while (list) { GList *n = list->next; g_free(list); list = n; }
}
void g_list_free_full(GList *list, GDestroyNotify free_func) {
    while (list) {
        GList *n = list->next;
        if (free_func) free_func(list->data);
        g_free(list);
        list = n;
    }
}
void g_list_foreach(GList *list, GFunc func, gpointer user_data) {
    if (!func) return;
    while (list) { GList *n = list->next; func(list->data, user_data); list = n; }
}

/* ---------------------------- GSList ---------------------------- */
guint g_slist_length(GSList *list) {
    guint n = 0;
    while (list) { n++; list = list->next; }
    return n;
}
GSList *g_slist_append(GSList *list, gpointer data) {
    GSList *node = g_malloc0(sizeof(GSList));
    node->data = data;
    if (!list) return node;
    GSList *t = list;
    while (t->next) t = t->next;
    t->next = node;
    return list;
}
GSList *g_slist_prepend(GSList *list, gpointer data) {
    GSList *node = g_malloc0(sizeof(GSList));
    node->data = data;
    node->next = list;
    return node;
}
GSList *g_slist_insert(GSList *list, gpointer data, gint position) {
    if (position <= 0 || !list) return g_slist_prepend(list, data);
    GSList *t = list;
    for (int i = 0; i < position - 1 && t->next; i++) t = t->next;
    GSList *node = g_malloc0(sizeof(GSList));
    node->data = data;
    node->next = t->next;
    t->next = node;
    return list;
}
GSList *g_slist_remove(GSList *list, gconstpointer data) {
    GSList *prev = NULL, *t = list;
    while (t) {
        if (t->data == data) {
            if (prev) prev->next = t->next;
            else list = t->next;
            g_free(t);
            return list;
        }
        prev = t;
        t = t->next;
    }
    return list;
}
GSList *g_slist_delete_link(GSList *list, GSList *link) {
    if (!link) return list;
    if (list == link) {
        GSList *n = link->next;
        g_free(link);
        return n;
    }
    for (GSList *t = list; t; t = t->next) {
        if (t->next == link) {
            t->next = link->next;
            g_free(link);
            return list;
        }
    }
    return list;
}
GSList *g_slist_find(GSList *list, gconstpointer data) {
    while (list) { if (list->data == data) return list; list = list->next; }
    return NULL;
}
GSList *g_slist_nth(GSList *list, guint n) {
    while (list && n > 0) { list = list->next; n--; }
    return list;
}
gpointer g_slist_nth_data(GSList *list, guint n) {
    GSList *l = g_slist_nth(list, n);
    return l ? l->data : NULL;
}
GSList *g_slist_copy(GSList *list) {
    GSList *out = NULL;
    for (GSList *t = list; t; t = t->next) out = g_slist_append(out, t->data);
    return out;
}
GSList *g_slist_reverse(GSList *list) {
    GSList *out = NULL;
    for (GSList *t = list; t; t = t->next) out = g_slist_prepend(out, t->data);
    return out;
}
void g_slist_free(GSList *list) {
    while (list) { GSList *n = list->next; g_free(list); list = n; }
}
void g_slist_free_full(GSList *list, GDestroyNotify free_func) {
    while (list) {
        GSList *n = list->next;
        if (free_func) free_func(list->data);
        g_free(list);
        list = n;
    }
}
void g_slist_foreach(GSList *list, GFunc func, gpointer user_data) {
    if (!func) return;
    while (list) { GSList *n = list->next; func(list->data, user_data); list = n; }
}

/* ---------------------------- GHashTable ---------------------------- */
typedef struct HashSlot { gpointer key, value; } HashSlot;
struct _GHashTable {
    HashSlot *slots;
    int n, cap;
    GHashFunc hash;
    GEqualFunc equal;
    GDestroyNotify key_destroy, value_destroy;
};
GHashTable *g_hash_table_new_full(GHashFunc hash_func, GEqualFunc key_equal_func,
                                  GDestroyNotify key_destroy_func, GDestroyNotify value_destroy_func) {
    GHashTable *h = g_malloc0(sizeof(GHashTable));
    h->hash = hash_func ? hash_func : g_str_hash;
    h->equal = key_equal_func ? key_equal_func : g_str_equal;
    h->key_destroy = key_destroy_func;
    h->value_destroy = value_destroy_func;
    return h;
}
GHashTable *g_hash_table_new(GHashFunc hash_func, GEqualFunc key_equal_func) {
    return g_hash_table_new_full(hash_func, key_equal_func, NULL, NULL);
}
void g_hash_table_destroy(GHashTable *h) {
    if (!h) return;
    g_hash_table_remove_all(h);
    g_free(h->slots);
    g_free(h);
}
static int hash_find(GHashTable *h, gconstpointer key) {
    for (int i = 0; i < h->n; i++)
        if (h->equal(h->slots[i].key, key)) return i;
    return -1;
}
gpointer g_hash_table_lookup(GHashTable *h, gconstpointer key) {
    if (!h) return NULL;
    int i = hash_find(h, key);
    return i >= 0 ? h->slots[i].value : NULL;
}
gboolean g_hash_table_contains(GHashTable *h, gconstpointer key) {
    return h && hash_find(h, key) >= 0;
}
void g_hash_table_insert(GHashTable *h, gpointer key, gpointer value) {
    if (!h) return;
    int i = hash_find(h, key);
    if (i >= 0) {
        if (h->key_destroy) h->key_destroy(h->slots[i].key);
        if (h->value_destroy) h->value_destroy(h->slots[i].value);
        h->slots[i].key = key;
        h->slots[i].value = value;
        return;
    }
    if (h->n == h->cap) {
        h->cap = h->cap ? h->cap * 2 : 8;
        h->slots = g_realloc(h->slots, sizeof(HashSlot) * (size_t)h->cap);
    }
    h->slots[h->n].key = key;
    h->slots[h->n].value = value;
    h->n++;
}
void g_hash_table_replace(GHashTable *h, gpointer key, gpointer value) {
    g_hash_table_insert(h, key, value);
}
gboolean g_hash_table_remove(GHashTable *h, gconstpointer key) {
    if (!h) return FALSE;
    int i = hash_find(h, key);
    if (i < 0) return FALSE;
    if (h->key_destroy) h->key_destroy(h->slots[i].key);
    if (h->value_destroy) h->value_destroy(h->slots[i].value);
    h->slots[i] = h->slots[--h->n];
    return TRUE;
}
void g_hash_table_remove_all(GHashTable *h) {
    if (!h) return;
    for (int i = 0; i < h->n; i++) {
        if (h->key_destroy) h->key_destroy(h->slots[i].key);
        if (h->value_destroy) h->value_destroy(h->slots[i].value);
    }
    h->n = 0;
}
guint g_hash_table_size(GHashTable *h) { return h ? (guint)h->n : 0; }
void g_hash_table_foreach(GHashTable *h, GHFunc func, gpointer user_data) {
    if (!h || !func) return;
    for (int i = 0; i < h->n; i++) func(h->slots[i].key, h->slots[i].value, user_data);
}
GList *g_hash_table_get_keys(GHashTable *h) {
    GList *out = NULL;
    if (h) for (int i = 0; i < h->n; i++) out = g_list_append(out, h->slots[i].key);
    return out;
}

/* ---------------------------- GString ---------------------------- */
static void gstring_ensure(GString *s, gsize need) {
    if (need + 1 <= s->allocated_len) return;
    gsize cap = s->allocated_len ? s->allocated_len : 16;
    while (cap < need + 1) cap *= 2;
    s->str = g_realloc(s->str, cap);
    s->allocated_len = cap;
}
GString *g_string_sized_new(gsize dfl_size) {
    GString *s = g_malloc0(sizeof(GString));
    s->allocated_len = dfl_size < 16 ? 16 : dfl_size;
    s->str = g_malloc0(s->allocated_len);
    s->len = 0;
    return s;
}
GString *g_string_new(const gchar *init) {
    GString *s = g_string_sized_new(init ? strlen(init) + 1 : 16);
    if (init) g_string_append(s, init);
    return s;
}
GString *g_string_new_len(const gchar *init, gssize len) {
    GString *s = g_string_sized_new(len > 0 ? (gsize)len + 1 : 16);
    if (init && len > 0) g_string_append_len(s, init, len);
    return s;
}
GString *g_string_append_len(GString *s, const gchar *val, gssize len) {
    if (!s || !val || len == 0) return s;
    gsize n = len < 0 ? strlen(val) : (gsize)len;
    gstring_ensure(s, s->len + n);
    memcpy(s->str + s->len, val, n);
    s->len += n;
    s->str[s->len] = 0;
    return s;
}
GString *g_string_append(GString *s, const gchar *val) {
    return val ? g_string_append_len(s, val, -1) : s;
}
GString *g_string_append_c(GString *s, gchar c) {
    gstring_ensure(s, s->len + 1);
    s->str[s->len++] = c;
    s->str[s->len] = 0;
    return s;
}
GString *g_string_append_printf(GString *s, const gchar *fmt, ...) {
    va_list ap;
    va_start(ap, fmt);
    gchar *part = g_strdup_vprintf(fmt, ap);
    va_end(ap);
    g_string_append(s, part);
    g_free(part);
    return s;
}
GString *g_string_append_unichar(GString *s, gunichar wc) {
    gchar b[5];
    int n = 0;
    if (wc < 0x80) b[n++] = (gchar)wc;
    else if (wc < 0x800) { b[n++] = (gchar)(0xC0 | (wc >> 6)); b[n++] = (gchar)(0x80 | (wc & 0x3F)); }
    else if (wc < 0x10000) { b[n++] = (gchar)(0xE0 | (wc >> 12)); b[n++] = (gchar)(0x80 | ((wc >> 6) & 0x3F)); b[n++] = (gchar)(0x80 | (wc & 0x3F)); }
    else { b[n++] = (gchar)(0xF0 | (wc >> 18)); b[n++] = (gchar)(0x80 | ((wc >> 12) & 0x3F)); b[n++] = (gchar)(0x80 | ((wc >> 6) & 0x3F)); b[n++] = (gchar)(0x80 | (wc & 0x3F)); }
    return g_string_append_len(s, b, n);
}
GString *g_string_prepend(GString *s, const gchar *val) {
    if (!s || !val) return s;
    gsize n = strlen(val);
    gstring_ensure(s, s->len + n);
    memmove(s->str + n, s->str, s->len + 1);
    memcpy(s->str, val, n);
    s->len += n;
    return s;
}
GString *g_string_assign(GString *s, const gchar *rval) {
    s->len = 0;
    if (s->str) s->str[0] = 0;
    return rval ? g_string_append(s, rval) : s;
}
GString *g_string_truncate(GString *s, gsize len) {
    if (len < s->len) { s->len = len; s->str[len] = 0; }
    return s;
}
GString *g_string_printf(GString *s, const gchar *fmt, ...) {
    va_list ap;
    va_start(ap, fmt);
    gchar *part = g_strdup_vprintf(fmt, ap);
    va_end(ap);
    g_string_assign(s, part);
    g_free(part);
    return s;
}
gchar *g_string_free(GString *s, gboolean free_segment) {
    if (!s) return NULL;
    gchar *ret = NULL;
    if (!free_segment) ret = s->str;
    else g_free(s->str);
    g_free(s);
    return ret;
}
void g_string_append_uri_escaped(GString *s, const gchar *str, const gchar *reserved, gboolean allow_utf8) {
    (void)reserved;
    if (!s || !str) return;
    for (const unsigned char *p = (const unsigned char *)str; *p; p++) {
        if (isalnum(*p) || *p == '-' || *p == '_' || *p == '.' || *p == '~' ||
            (allow_utf8 && *p >= 0x80)) g_string_append_c(s, (gchar)*p);
        else g_string_append_printf(s, "%%%02X", *p);
    }
}

/* ---------------------------- GPtrArray ---------------------------- */
GPtrArray *g_ptr_array_new(void) { return g_malloc0(sizeof(GPtrArray)); }
GPtrArray *g_ptr_array_new_with_free_func(GDestroyNotify fn) {
    GPtrArray *a = g_ptr_array_new();
    a->free_func = fn;
    return a;
}
void g_ptr_array_add(GPtrArray *a, gpointer data) {
    if (!a) return;
    if (a->len == a->cap) {
        a->cap = a->cap ? a->cap * 2 : 8;
        a->pdata = g_realloc(a->pdata, sizeof(gpointer) * a->cap);
    }
    a->pdata[a->len++] = data;
}
void g_ptr_array_remove_index(GPtrArray *a, guint index) {
    if (!a || index >= a->len) return;
    if (a->free_func) a->free_func(a->pdata[index]);
    memmove(a->pdata + index, a->pdata + index + 1, sizeof(gpointer) * (a->len - index - 1));
    a->len--;
}
gboolean g_ptr_array_remove(GPtrArray *a, gpointer data) {
    if (!a) return FALSE;
    for (guint i = 0; i < a->len; i++) {
        if (a->pdata[i] == data) { g_ptr_array_remove_index(a, i); return TRUE; }
    }
    return FALSE;
}
void g_ptr_array_free(GPtrArray *a, gboolean free_seg) {
    if (!a) return;
    if (free_seg) {
        if (a->free_func) for (guint i = 0; i < a->len; i++) a->free_func(a->pdata[i]);
        g_free(a->pdata);
    }
    g_free(a);
}
guint g_ptr_array_len(GPtrArray *a) { return a ? a->len : 0; }

/* ---------------------------- UTF-8 helpers ---------------------------- */
gint g_utf8_strlen(const gchar *p, gssize max) {
    if (!p) return 0;
    gint n = 0;
    const unsigned char *s = (const unsigned char *)p;
    if (max < 0) {
        while (*s) { if ((*s & 0xC0) != 0x80) n++; s++; }
    } else {
        const unsigned char *end = s + max;
        while (s < end && *s) { if ((*s & 0xC0) != 0x80) n++; s++; }
    }
    return n;
}
gboolean g_utf8_validate(const gchar *str, gssize max_len, const gchar **end) {
    if (!str) return FALSE;
    size_t len = max_len < 0 ? strlen(str) : (size_t)max_len;
    if (end) *end = str + len;
    return TRUE;
}
gchar *g_utf8_strup(const gchar *str, gssize len) {
    gchar *s = len < 0 ? g_strdup(str) : g_strndup(str, (gsize)len);
    for (gchar *p = s; p && *p; p++) *p = (gchar)toupper((unsigned char)*p);
    return s;
}
gchar *g_utf8_strdown(const gchar *str, gssize len) {
    gchar *s = len < 0 ? g_strdup(str) : g_strndup(str, (gsize)len);
    for (gchar *p = s; p && *p; p++) *p = (gchar)tolower((unsigned char)*p);
    return s;
}
/* ASCII string to double compatibility helper. */
gint g_ascii_tolower(gint c) { return (c >= 'A' && c <= 'Z') ? c + ('a' - 'A') : c; }
gint g_ascii_strcasecmp(const gchar *s1, const gchar *s2) {
    if (!s1 || !s2) return (s1 == s2) ? 0 : (s1 ? 1 : -1);
    while (*s1 && *s2) { gint a = g_ascii_tolower((guchar)*s1), b = g_ascii_tolower((guchar)*s2); if (a != b) return a - b; s1++; s2++; }
    return g_ascii_tolower((guchar)*s1) - g_ascii_tolower((guchar)*s2);
}
gboolean g_file_get_contents(const gchar *filename, gchar **contents, gsize *length, void *error) {
    (void)error; if (!filename || !contents) return FALSE;
    FILE *f = fopen(filename, "rb"); if (!f) return FALSE;
    if (fseek(f, 0, SEEK_END) != 0) { fclose(f); return FALSE; }
    long n = ftell(f); if (n < 0) { fclose(f); return FALSE; }
    rewind(f); gchar *buf = g_malloc((gsize)n + 1);
    size_t got = fread(buf, 1, (size_t)n, f); fclose(f); buf[got] = 0;
    if (length) *length = (gsize)got; *contents = buf; return TRUE;
}
gdouble g_ascii_strtod(const gchar *nptr, gchar **endptr) {
    if (!nptr) { if (endptr) *endptr = NULL; return 0.0; }
    return strtod(nptr, endptr);
}
