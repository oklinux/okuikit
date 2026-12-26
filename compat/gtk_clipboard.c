/* gtk_clipboard.c — in-process clipboard, selection data, target lists,
 * GDK atoms and a minimal in-memory GdkPixbuf. Zero external dependencies. */
#include "gtk_internal.h"
#include <string.h>
#include <stdlib.h>

struct _GdkDisplay { int dummy; };

/* ---------------- GdkPixbuf (in-memory subset) ---------------- */
struct _GdkPixbuf {
    int ref_count;
    int width, height;
    int n_channels;
    int rowstride;
    int bits_per_sample;
    gboolean has_alpha;
    guchar *pixels;
    GDestroyNotify destroy_fn;
    gpointer destroy_data;
    gboolean owns_pixels;
};

static GdkPixbuf *pixbuf_alloc(int width, int height, gboolean has_alpha, int bits_per_sample) {
    if (width <= 0 || height <= 0 || (bits_per_sample != 8 && bits_per_sample != 16)) return NULL;
    int n_channels = has_alpha ? 4 : 3;
    int stride = width * n_channels * (bits_per_sample / 8);
    GdkPixbuf *pb = g_malloc0(sizeof(GdkPixbuf));
    pb->ref_count = 1;
    pb->width = width; pb->height = height;
    pb->has_alpha = has_alpha;
    pb->bits_per_sample = bits_per_sample;
    pb->n_channels = n_channels;
    pb->rowstride = stride;
    pb->pixels = g_malloc0((size_t)stride * (size_t)height);
    pb->owns_pixels = TRUE;
    return pb;
}
GdkPixbuf *gdk_pixbuf_new(GdkColorspace colorspace, gboolean has_alpha, int bits_per_sample, int width, int height) {
    (void)colorspace;
    return pixbuf_alloc(width, height, has_alpha, bits_per_sample);
}
GdkPixbuf *gdk_pixbuf_new_from_data(const guchar *data, GdkColorspace colorspace, gboolean has_alpha,
                                    int bits_per_sample, int width, int height, int rowstride,
                                    GDestroyNotify destroy_fn, gpointer destroy_data) {
    (void)colorspace;
    if (!data || width <= 0 || height <= 0) return NULL;
    int n_channels = has_alpha ? 4 : 3;
    GdkPixbuf *pb = g_malloc0(sizeof(GdkPixbuf));
    pb->ref_count = 1;
    pb->width = width; pb->height = height;
    pb->has_alpha = has_alpha;
    pb->bits_per_sample = bits_per_sample > 0 ? bits_per_sample : 8;
    pb->n_channels = n_channels;
    pb->rowstride = rowstride > 0 ? rowstride : width * n_channels;
    pb->pixels = (guchar *)data;
    pb->destroy_fn = destroy_fn;
    pb->destroy_data = destroy_data;
    pb->owns_pixels = FALSE;
    return pb;
}
GdkPixbuf *gdk_pixbuf_new_from_file(const gchar *filename, GError **error) {
    (void)filename;
    if (error) {
        GError *e = g_malloc0(sizeof(GError));
        e->domain = 1; e->code = 1;
        e->message = g_strdup("gdk_pixbuf_new_from_file: image decoding is not available in okuikit");
        *error = e;
    }
    return NULL;
}
GdkPixbuf *gdk_pixbuf_ref(GdkPixbuf *pixbuf) {
    if (pixbuf) pixbuf->ref_count++;
    return pixbuf;
}
void gdk_pixbuf_unref(GdkPixbuf *pixbuf) {
    if (!pixbuf) return;
    if (--pixbuf->ref_count > 0) return;
    if (pixbuf->owns_pixels) g_free(pixbuf->pixels);
    else if (pixbuf->destroy_fn) pixbuf->destroy_fn(pixbuf->destroy_data);
    g_free(pixbuf);
}
GdkPixbuf *gdk_pixbuf_copy(const GdkPixbuf *pixbuf) {
    if (!pixbuf) return NULL;
    GdkPixbuf *pb = pixbuf_alloc(pixbuf->width, pixbuf->height, pixbuf->has_alpha, pixbuf->bits_per_sample);
    if (!pb) return NULL;
    size_t sz = (size_t)pixbuf->rowstride * (size_t)pixbuf->height;
    memcpy(pb->pixels, pixbuf->pixels, sz);
    return pb;
}
int gdk_pixbuf_get_width(const GdkPixbuf *p) { return p ? p->width : 0; }
int gdk_pixbuf_get_height(const GdkPixbuf *p) { return p ? p->height : 0; }
int gdk_pixbuf_get_n_channels(const GdkPixbuf *p) { return p ? p->n_channels : 0; }
int gdk_pixbuf_get_rowstride(const GdkPixbuf *p) { return p ? p->rowstride : 0; }
int gdk_pixbuf_get_bits_per_sample(const GdkPixbuf *p) { return p ? p->bits_per_sample : 0; }
gboolean gdk_pixbuf_get_has_alpha(const GdkPixbuf *p) { return p ? p->has_alpha : FALSE; }
guchar *gdk_pixbuf_get_pixels(const GdkPixbuf *p) { return p ? p->pixels : NULL; }
gsize gdk_pixbuf_get_byte_length(const GdkPixbuf *p) { return p ? (gsize)p->rowstride * (gsize)p->height : 0; }

/* ---------------- GDK atoms (interned strings) ---------------- */
static GSList *g_atoms = NULL;
gchar *gdk_atom_name(GdkAtom atom) {
    if (!atom) return NULL;
    return g_strdup((const char *)atom);
}
GdkAtom gdk_atom_intern(const gchar *atom_string, gboolean only_if_exists) {
    (void)only_if_exists;
    if (!atom_string) return NULL;
    for (GSList *l = g_atoms; l; l = l->next) {
        char *s = l->data;
        if (strcmp(s, atom_string) == 0) return (GdkAtom)s;
    }
    char *copy = g_strdup(atom_string);
    g_atoms = g_slist_append(g_atoms, copy);
    return (GdkAtom)copy;
}
GdkAtom gdk_atom_intern_static_string(const gchar *atom_string) {
    return gdk_atom_intern(atom_string, TRUE);
}
static gboolean atom_is(GdkAtom a, const char *name) {
    return a && strcmp((const char *)a, name) == 0;
}

/* ---------------- GtkTargetEntry / GtkTargetList ---------------- */
typedef struct TargetPair { GdkAtom target; guint flags; guint info; } TargetPair;
struct _GtkTargetList {
    GList *list; /* TargetPair* */
    guint ref_count;
};
GType gtk_target_entry_get_type(void) { return G_TYPE_GTK_TARGET_ENTRY; }
GType gtk_target_list_get_type(void) { return G_TYPE_GTK_TARGET_LIST; }
GType gtk_selection_data_get_type(void) { return G_TYPE_GTK_SELECTION_DATA; }
GType gtk_clipboard_get_type(void) { return G_TYPE_GTK_CLIPBOARD; }

GtkTargetEntry *gtk_target_entry_new(const gchar *target, guint flags, guint info) {
    GtkTargetEntry *e = g_malloc0(sizeof(GtkTargetEntry));
    e->target = g_strdup(target ? target : "");
    e->flags = flags; e->info = info;
    return e;
}
GtkTargetEntry *gtk_target_entry_copy(GtkTargetEntry *data) {
    return data ? gtk_target_entry_new(data->target, data->flags, data->info) : NULL;
}
void gtk_target_entry_free(GtkTargetEntry *data) {
    if (!data) return;
    g_free(data->target);
    g_free(data);
}

GtkTargetList *gtk_target_list_new(const GtkTargetEntry *targets, guint ntargets) {
    GtkTargetList *l = g_malloc0(sizeof(GtkTargetList));
    l->ref_count = 1;
    if (targets && ntargets) gtk_target_list_add_table(l, targets, ntargets);
    return l;
}
GtkTargetList *gtk_target_list_ref(GtkTargetList *list) {
    if (list) list->ref_count++;
    return list;
}
void gtk_target_list_unref(GtkTargetList *list) {
    if (!list) return;
    if (--list->ref_count > 0) return;
    for (GList *it = list->list; it; it = it->next) g_free(it->data);
    g_list_free(list->list);
    g_free(list);
}
void gtk_target_list_add(GtkTargetList *list, GdkAtom target, guint flags, guint info) {
    if (!list || !target) return;
    TargetPair *p = g_malloc0(sizeof(TargetPair));
    p->target = target; p->flags = flags; p->info = info;
    list->list = g_list_append(list->list, p);
}
void gtk_target_list_add_text_targets(GtkTargetList *list, guint info) {
    if (!list) return;
    const char *names[] = { "UTF8_STRING", "STRING", "TEXT", "text/plain;charset=utf-8", "text/plain" };
    for (int i = 0; i < 5; i++) gtk_target_list_add(list, gdk_atom_intern_static_string(names[i]), 0, info);
}
void gtk_target_list_add_rich_text_targets(GtkTargetList *list, guint info, gboolean deserializable, GtkTextBuffer *buffer) {
    (void)deserializable; (void)buffer;
    if (!list) return;
    gtk_target_list_add(list, gdk_atom_intern_static_string("text/html"), 0, info);
    gtk_target_list_add(list, gdk_atom_intern_static_string("text/rtf"), 0, info);
}
void gtk_target_list_add_image_targets(GtkTargetList *list, guint info, gboolean writable) {
    (void)writable;
    if (!list) return;
    const char *names[] = { "image/png", "image/jpeg", "image/bmp", "image/x-okuikit-pixbuf" };
    for (int i = 0; i < 4; i++) gtk_target_list_add(list, gdk_atom_intern_static_string(names[i]), 0, info);
}
void gtk_target_list_add_uri_targets(GtkTargetList *list, guint info) {
    if (!list) return;
    gtk_target_list_add(list, gdk_atom_intern_static_string("text/uri-list"), 0, info);
}
void gtk_target_list_add_table(GtkTargetList *list, const GtkTargetEntry *targets, guint ntargets) {
    if (!list || !targets) return;
    for (guint i = 0; i < ntargets; i++)
        gtk_target_list_add(list, gdk_atom_intern_static_string(targets[i].target), targets[i].flags, targets[i].info);
}
void gtk_target_list_remove(GtkTargetList *list, GdkAtom target) {
    if (!list) return;
    for (GList *it = list->list; it;) {
        GList *nx = it->next;
        TargetPair *p = it->data;
        if (p->target == target || atom_is(p->target, target ? (const char *)target : "")) {
            list->list = g_list_remove_link(list->list, it);
            g_free(p); g_free(it);
        }
        it = nx;
    }
}
gboolean gtk_target_list_find(GtkTargetList *list, GdkAtom target, guint *info) {
    if (!list || !target) return FALSE;
    for (GList *it = list->list; it; it = it->next) {
        TargetPair *p = it->data;
        if (p->target == target || atom_is(p->target, (const char *)target)) {
            if (info) *info = p->info;
            return TRUE;
        }
    }
    return FALSE;
}
GtkTargetEntry *gtk_target_table_new_from_list(GtkTargetList *list, gint *n_targets) {
    int n = list ? g_list_length(list->list) : 0;
    if (n_targets) *n_targets = n;
    if (n == 0) return NULL;
    GtkTargetEntry *arr = g_malloc0(sizeof(GtkTargetEntry) * (size_t)n);
    int i = 0;
    for (GList *it = list->list; it; it = it->next, i++) {
        TargetPair *p = it->data;
        arr[i].target = g_strdup((const char *)p->target);
        arr[i].flags = p->flags;
        arr[i].info = p->info;
    }
    return arr;
}
void gtk_target_table_free(GtkTargetEntry *targets, gint n_targets) {
    if (!targets) return;
    for (gint i = 0; i < n_targets; i++) g_free(targets[i].target);
    g_free(targets);
}

/* ---------------- GtkSelectionData ---------------- */
struct _GtkSelectionData {
    GdkAtom selection;
    GdkAtom target;
    GdkAtom type;
    gint format;
    guchar *data;
    gint length;
    GdkDisplay *display;
    GdkPixbuf *pixbuf;
    GdkAtom *targets;
    gint n_targets;
};

static gboolean atom_is_text(GdkAtom a) {
    if (!a) return FALSE;
    const char *s = (const char *)a;
    return strcmp(s, "UTF8_STRING") == 0 || strcmp(s, "STRING") == 0 || strcmp(s, "TEXT") == 0 ||
           strncmp(s, "text/plain", 10) == 0;
}
static gboolean atom_is_rich(GdkAtom a) {
    if (!a) return FALSE;
    const char *s = (const char *)a;
    return strcmp(s, "text/html") == 0 || strcmp(s, "text/rtf") == 0 || strcmp(s, "TEXT/HTML") == 0 ||
           strcmp(s, "application/xhtml+xml") == 0;
}
static gboolean atom_is_image(GdkAtom a) {
    if (!a) return FALSE;
    const char *s = (const char *)a;
    return strncmp(s, "image/", 6) == 0;
}
static gboolean atom_is_uri(GdkAtom a) {
    return atom_is(a, "text/uri-list");
}

static void selection_data_clear_payload(GtkSelectionData *sd) {
    if (!sd) return;
    if (sd->pixbuf) { gdk_pixbuf_unref(sd->pixbuf); sd->pixbuf = NULL; }
    g_free(sd->targets); sd->targets = NULL; sd->n_targets = 0;
    g_free(sd->data); sd->data = NULL; sd->length = 0;
}
static GtkSelectionData *sd_alloc(GdkAtom selection, GdkAtom target) {
    GtkSelectionData *sd = g_malloc0(sizeof(GtkSelectionData));
    sd->selection = selection;
    sd->target = target;
    sd->type = GDK_NONE;
    sd->format = 8;
    sd->length = -1;
    return sd;
}
void gtk_selection_data_free(GtkSelectionData *data) {
    if (!data) return;
    selection_data_clear_payload(data);
    g_free(data);
}
GtkSelectionData *gtk_selection_data_copy(const GtkSelectionData *data) {
    if (!data) return NULL;
    GtkSelectionData *cp = sd_alloc(data->selection, data->target);
    cp->type = data->type;
    cp->format = data->format;
    cp->display = data->display;
    if (data->length >= 0 && data->data) {
        cp->data = g_malloc((size_t)data->length + 1);
        memcpy(cp->data, data->data, (size_t)data->length);
        cp->data[data->length] = 0;
        cp->length = data->length;
    }
    if (data->pixbuf) cp->pixbuf = gdk_pixbuf_ref(data->pixbuf);
    if (data->n_targets > 0 && data->targets) {
        cp->n_targets = data->n_targets;
        cp->targets = g_malloc(sizeof(GdkAtom) * (size_t)data->n_targets);
        memcpy(cp->targets, data->targets, sizeof(GdkAtom) * (size_t)data->n_targets);
    }
    return cp;
}
GdkAtom gtk_selection_data_get_selection(const GtkSelectionData *d) { return d ? d->selection : NULL; }
GdkAtom gtk_selection_data_get_target(const GtkSelectionData *d) { return d ? d->target : NULL; }
GdkAtom gtk_selection_data_get_data_type(const GtkSelectionData *d) { return d ? d->type : NULL; }
gint gtk_selection_data_get_format(const GtkSelectionData *d) { return d ? d->format : 0; }
const guchar *gtk_selection_data_get_data(const GtkSelectionData *d) { return d ? d->data : NULL; }
gint gtk_selection_data_get_length(const GtkSelectionData *d) { return d ? d->length : -1; }
const guchar *gtk_selection_data_get_data_with_length(const GtkSelectionData *d, gint *length) {
    if (!d) { if (length) *length = -1; return NULL; }
    if (length) *length = d->length;
    return d->data;
}
GdkDisplay *gtk_selection_data_get_display(const GtkSelectionData *d) { return d ? d->display : NULL; }

void gtk_selection_data_set(GtkSelectionData *sd, GdkAtom type, gint format, const guchar *data, gint length) {
    if (!sd) return;
    GdkPixbuf *keep_pb = sd->pixbuf; sd->pixbuf = NULL;
    g_free(sd->targets); sd->targets = NULL; sd->n_targets = 0;
    g_free(sd->data); sd->data = NULL;
    sd->type = type;
    sd->format = format;
    if (length >= 0 && data) {
        sd->data = g_malloc((size_t)length + 1);
        memcpy(sd->data, data, (size_t)length);
        sd->data[length] = 0;
        sd->length = length;
    } else {
        sd->length = 0;
    }
    if (sd->format == 32 && sd->data && sd->length >= 4 && sd->length % 4 == 0 && atom_is(type, "ATOM_PAIR")) {
        int n = sd->length / 4;
        sd->targets = g_malloc(sizeof(GdkAtom) * (size_t)n);
        for (int i = 0; i < n; i++) {
            guint32 v = 0;
            memcpy(&v, sd->data + i * 4, 4);
            sd->targets[i] = GDK_ATOM_TO_POINTER((gpointer)(gsize)v);
        }
        sd->n_targets = n;
    }
    if (keep_pb) gdk_pixbuf_unref(keep_pb);
}
gboolean gtk_selection_data_set_text(GtkSelectionData *sd, const gchar *str, gint len) {
    if (!sd || !str) return FALSE;
    gint n = len < 0 ? (gint)strlen(str) : len;
    gtk_selection_data_set(sd, GDK_TARGET_UTF8_STRING, 8, (const guchar *)str, n);
    return TRUE;
}
guchar *gtk_selection_data_get_text(const GtkSelectionData *sd) {
    if (!sd || !sd->data || sd->length < 0) return NULL;
    if (!(atom_is_text(sd->type) || atom_is_text(sd->target))) return NULL;
    guchar *out = g_malloc((size_t)sd->length + 1);
    memcpy(out, sd->data, (size_t)sd->length);
    out[sd->length] = 0;
    return out;
}
gboolean gtk_selection_data_set_pixbuf(GtkSelectionData *sd, GdkPixbuf *pixbuf) {
    if (!sd || !pixbuf) return FALSE;
    gtk_selection_data_set(sd, GDK_TARGET_IMAGE_PNG, 8, (const guchar *)"pixbuf", 0);
    sd->pixbuf = gdk_pixbuf_ref(pixbuf);
    return TRUE;
}
GdkPixbuf *gtk_selection_data_get_pixbuf(const GtkSelectionData *sd) {
    if (!sd) return NULL;
    if (sd->pixbuf) return gdk_pixbuf_ref(sd->pixbuf);
    return NULL;
}
gboolean gtk_selection_data_set_uris(GtkSelectionData *sd, gchar **uris) {
    if (!sd || !uris) return FALSE;
    GString *gs = g_string_new(NULL);
    for (int i = 0; uris[i]; i++) {
        if (i) g_string_append(gs, "\r\n");
        g_string_append(gs, uris[i]);
    }
    gtk_selection_data_set(sd, GDK_TARGET_TEXT_URI_LIST, 8, (const guchar *)gs->str, (gint)gs->len);
    g_string_free(gs, TRUE);
    return TRUE;
}
gchar **gtk_selection_data_get_uris(const GtkSelectionData *sd) {
    if (!sd || !sd->data || sd->length <= 0) return NULL;
    if (!atom_is_uri(sd->type) && !atom_is_uri(sd->target)) return NULL;
    char *tmp = g_malloc((size_t)sd->length + 1);
    memcpy(tmp, sd->data, (size_t)sd->length);
    tmp[sd->length] = 0;
    int cap = 4, n = 0;
    gchar **out = g_malloc0(sizeof(gchar *) * (size_t)cap);
    char *p = tmp;
    while (*p) {
        char *nl = strstr(p, "\r\n");
        char *nn = strchr(p, '\n');
        char *end = NULL;
        if (nl && (!nn || nl < nn)) end = nl;
        else end = nn;
        if (end) *end = 0;
        if (*p) {
            if (n + 1 >= cap) { cap *= 2; out = g_realloc(out, sizeof(gchar *) * (size_t)cap); }
            out[n++] = g_strdup(p);
        }
        if (!end) break;
        p = end + 1;
        if (end == nl && *p == '\n') p++;
    }
    g_free(tmp);
    out[n] = NULL;
    return out;
}
gboolean gtk_selection_data_get_targets(const GtkSelectionData *sd, GdkAtom **targets, gint *n_atoms) {
    if (!sd) return FALSE;
    if ((atom_is(sd->target, "TARGETS") || atom_is(sd->type, "TARGETS") || atom_is(sd->type, "ATOM_PAIR") || atom_is(sd->type, "ATOM")) &&
        sd->targets && sd->n_targets > 0) {
        if (targets) {
            GdkAtom *arr = g_malloc(sizeof(GdkAtom) * (size_t)sd->n_targets);
            memcpy(arr, sd->targets, sizeof(GdkAtom) * (size_t)sd->n_targets);
            *targets = arr;
        } else if (targets) *targets = NULL;
        if (n_atoms) *n_atoms = sd->n_targets;
        return TRUE;
    }
    return FALSE;
}
static gboolean atoms_include_pred(GdkAtom *atoms, gint n, gboolean (*pred)(GdkAtom)) {
    if (!atoms || n <= 0) return FALSE;
    for (gint i = 0; i < n; i++) if (pred(atoms[i])) return TRUE;
    return FALSE;
}
gboolean gtk_selection_data_targets_include_text(const GtkSelectionData *sd) {
    if (!sd) return FALSE;
    if (sd->targets && sd->n_targets > 0) return atoms_include_pred(sd->targets, sd->n_targets, atom_is_text);
    return atom_is_text(sd->type);
}
gboolean gtk_selection_data_targets_include_rich_text(const GtkSelectionData *sd, GtkTextBuffer *buffer) {
    (void)buffer;
    if (!sd) return FALSE;
    if (sd->targets && sd->n_targets > 0) return atoms_include_pred(sd->targets, sd->n_targets, atom_is_rich);
    return atom_is_rich(sd->type);
}
gboolean gtk_selection_data_targets_include_image(const GtkSelectionData *sd, gboolean writable) {
    (void)writable;
    if (!sd) return FALSE;
    if (sd->targets && sd->n_targets > 0) return atoms_include_pred(sd->targets, sd->n_targets, atom_is_image);
    return atom_is_image(sd->type) || (sd->pixbuf != NULL);
}
gboolean gtk_selection_data_targets_include_uri(const GtkSelectionData *sd) {
    if (!sd) return FALSE;
    if (sd->targets && sd->n_targets > 0) return atoms_include_pred(sd->targets, sd->n_targets, atom_is_uri);
    return atom_is_uri(sd->type);
}
gboolean gtk_targets_include_text(GdkAtom *targets, gint n_targets) {
    return atoms_include_pred(targets, n_targets, atom_is_text);
}
gboolean gtk_targets_include_rich_text(GdkAtom *targets, gint n_targets, GtkTextBuffer *buffer) {
    (void)buffer;
    return atoms_include_pred(targets, n_targets, atom_is_rich);
}
gboolean gtk_targets_include_image(GdkAtom *targets, gint n_targets, gboolean writable) {
    (void)writable;
    return atoms_include_pred(targets, n_targets, atom_is_image);
}
gboolean gtk_targets_include_uri(GdkAtom *targets, gint n_targets) {
    return atoms_include_pred(targets, n_targets, atom_is_uri);
}

/* ---------------- GtkClipboard ---------------- */
struct _GtkClipboard {
    GdkAtom selection;
    GdkDisplay *display;
    gchar *text;
    gsize text_len;
    guint8 *rich;
    gsize rich_len;
    GdkAtom rich_format;
    GdkPixbuf *image;
    gchar **uris;
    GtkTargetEntry *targets;
    guint n_targets;
    GtkClipboardGetFunc get_func;
    GtkClipboardClearFunc clear_func;
    gpointer user_data;
    GObject *owner;
    GtkTargetEntry *can_store;
    gint n_can_store;
};
static GdkDisplay g_default_display;
static GtkClipboard **g_clipboards = NULL;
static int g_n_clipboards = 0, g_cap_clipboards = 0;

static void clipboard_free_uris(gchar **uris) {
    if (!uris) return;
    for (int i = 0; uris[i]; i++) g_free(uris[i]);
    g_free(uris);
}
static void clipboard_free_targets(GtkTargetEntry *t, guint n) {
    if (!t) return;
    for (guint i = 0; i < n; i++) g_free(t[i].target);
    g_free(t);
}
static void clipboard_drop_owner(GtkClipboard *c, gboolean notify) {
    if (!c) return;
    if (notify && c->clear_func) {
        GtkClipboardClearFunc cf = c->clear_func;
        gpointer ud = c->user_data;
        c->clear_func = NULL; c->get_func = NULL; c->user_data = NULL;
        cf(c, ud);
    }
    if (c->owner) { g_object_unref(c->owner); c->owner = NULL; }
    c->get_func = NULL; c->clear_func = NULL; c->user_data = NULL;
    g_free(c->text); c->text = NULL; c->text_len = 0;
    g_free(c->rich); c->rich = NULL; c->rich_len = 0; c->rich_format = GDK_NONE;
    if (c->image) { gdk_pixbuf_unref(c->image); c->image = NULL; }
    clipboard_free_uris(c->uris); c->uris = NULL;
    clipboard_free_targets(c->targets, c->n_targets); c->targets = NULL; c->n_targets = 0;
}
static GtkClipboard *clipboard_get_or_create(GdkAtom selection) {
    if (!selection) return NULL;
    for (int i = 0; i < g_n_clipboards; i++)
        if (g_clipboards[i]->selection == selection || atom_is(g_clipboards[i]->selection, (const char *)selection))
            return g_clipboards[i];
    if (g_n_clipboards == g_cap_clipboards) {
        g_cap_clipboards = g_cap_clipboards ? g_cap_clipboards * 2 : 4;
        g_clipboards = g_realloc(g_clipboards, sizeof(GtkClipboard *) * (size_t)g_cap_clipboards);
    }
    GtkClipboard *c = g_malloc0(sizeof(GtkClipboard));
    c->selection = selection;
    c->display = &g_default_display;
    g_clipboards[g_n_clipboards++] = c;
    return c;
}
GtkClipboard *gtk_clipboard_get(GdkAtom selection) { return clipboard_get_or_create(selection); }
GtkClipboard *gtk_clipboard_get_for_display(GdkDisplay *display, GdkAtom selection) {
    (void)display;
    return clipboard_get_or_create(selection);
}
GtkClipboard *gtk_clipboard_get_default(GdkDisplay *display) {
    (void)display;
    return clipboard_get_or_create(GDK_SELECTION_CLIPBOARD);
}
GdkDisplay *gtk_clipboard_get_display(GtkClipboard *clipboard) {
    return clipboard ? (clipboard->display ? clipboard->display : &g_default_display) : &g_default_display;
}
GdkAtom gtk_clipboard_get_selection(GtkClipboard *clipboard) { return clipboard ? clipboard->selection : NULL; }

static void clipboard_set_plain_targets(GtkClipboard *c, const char *const *names, guint n, guint info) {
    clipboard_free_targets(c->targets, c->n_targets);
    c->targets = g_malloc0(sizeof(GtkTargetEntry) * n);
    c->n_targets = n;
    for (guint i = 0; i < n; i++) {
        c->targets[i].target = g_strdup(names[i]);
        c->targets[i].flags = 0;
        c->targets[i].info = info;
    }
}
void gtk_clipboard_set_text(GtkClipboard *c, const gchar *text, gint len) {
    if (!c || !text) return;
    clipboard_drop_owner(c, TRUE);
    gsize n = len < 0 ? strlen(text) : (gsize)len;
    c->text = g_malloc(n + 1);
    memcpy(c->text, text, n);
    c->text[n] = 0;
    c->text_len = n;
    static const char *names[] = { "UTF8_STRING", "STRING", "TEXT", "text/plain;charset=utf-8", "text/plain" };
    clipboard_set_plain_targets(c, names, 5, 0);
}
void gtk_clipboard_set_image(GtkClipboard *c, GdkPixbuf *pixbuf) {
    if (!c) return;
    clipboard_drop_owner(c, TRUE);
    if (!pixbuf) return;
    c->image = gdk_pixbuf_ref(pixbuf);
    static const char *names[] = { "image/png", "image/jpeg", "image/bmp", "image/x-okuikit-pixbuf" };
    clipboard_set_plain_targets(c, names, 4, 0);
}
static GtkClipboard *clipboard_from_owner(gpointer owner, gboolean text_only) {
    (void)owner; (void)text_only;
    return NULL;
}
gboolean gtk_clipboard_set_with_data(GtkClipboard *c, const GtkTargetEntry *targets, guint n_targets,
                                     GtkClipboardGetFunc get_func, GtkClipboardClearFunc clear_func, gpointer user_data) {
    (void)clipboard_from_owner;
    if (!c || !targets || n_targets == 0 || !get_func) return FALSE;
    clipboard_drop_owner(c, TRUE);
    c->targets = g_malloc0(sizeof(GtkTargetEntry) * n_targets);
    c->n_targets = n_targets;
    for (guint i = 0; i < n_targets; i++) {
        c->targets[i].target = g_strdup(targets[i].target ? targets[i].target : "");
        c->targets[i].flags = targets[i].flags;
        c->targets[i].info = targets[i].info;
    }
    c->get_func = get_func;
    c->clear_func = clear_func;
    c->user_data = user_data;
    c->owner = NULL;
    return TRUE;
}
gboolean gtk_clipboard_set_with_owner(GtkClipboard *c, const GtkTargetEntry *targets, guint n_targets,
                                      GtkClipboardGetFunc get_func, GtkClipboardClearFunc clear_func, GObject *owner) {
    if (!owner) return FALSE;
    if (!gtk_clipboard_set_with_data(c, targets, n_targets, get_func, clear_func, owner)) return FALSE;
    c->owner = owner;
    g_object_ref(owner);
    return TRUE;
}
GObject *gtk_clipboard_get_owner(GtkClipboard *c) { return c ? c->owner : NULL; }
void gtk_clipboard_clear(GtkClipboard *c) {
    if (c) clipboard_drop_owner(c, TRUE);
}
void gtk_clipboard_set_can_store(GtkClipboard *c, const GtkTargetEntry *targets, gint n_targets) {
    if (!c) return;
    clipboard_free_targets(c->can_store, (guint)(c->n_can_store > 0 ? c->n_can_store : 0));
    c->can_store = NULL; c->n_can_store = 0;
    if (targets && n_targets > 0) {
        c->can_store = g_malloc0(sizeof(GtkTargetEntry) * (size_t)n_targets);
        c->n_can_store = n_targets;
        for (gint i = 0; i < n_targets; i++) {
            c->can_store[i].target = g_strdup(targets[i].target ? targets[i].target : "");
            c->can_store[i].flags = targets[i].flags;
            c->can_store[i].info = targets[i].info;
        }
    }
}
void gtk_clipboard_store(GtkClipboard *c) {
    (void)c; /* clipboard is in-process and persists for the process lifetime */
}

/* Build the target atom list currently available on a clipboard. */
static GdkAtom *clipboard_list_targets(GtkClipboard *c, gint *n_out) {
    if (n_out) *n_out = 0;
    if (!c) return NULL;
    if (c->targets && c->n_targets > 0) {
        GdkAtom *arr = g_malloc(sizeof(GdkAtom) * (size_t)c->n_targets);
        for (guint i = 0; i < c->n_targets; i++)
            arr[i] = gdk_atom_intern_static_string(c->targets[i].target);
        if (n_out) *n_out = (gint)c->n_targets;
        return arr;
    }
    if (c->text) {
        GdkAtom *arr = g_malloc(sizeof(GdkAtom) * 4);
        arr[0] = GDK_TARGET_UTF8_STRING; arr[1] = GDK_TARGET_STRING;
        arr[2] = GDK_TARGET_TEXT; arr[3] = GDK_TARGET_TEXT_PLAIN;
        if (n_out) *n_out = 4;
        return arr;
    }
    if (c->image) {
        GdkAtom *arr = g_malloc(sizeof(GdkAtom) * 2);
        arr[0] = GDK_TARGET_IMAGE_PNG; arr[1] = gdk_atom_intern_static_string("image/x-okuikit-pixbuf");
        if (n_out) *n_out = 2;
        return arr;
    }
    return NULL;
}
static gboolean clipboard_has_target(GtkClipboard *c, GdkAtom target) {
    if (!c || !target) return FALSE;
    if (c->targets) {
        for (guint i = 0; i < c->n_targets; i++)
            if (atom_is(target, c->targets[i].target)) return TRUE;
    }
    if (c->text && atom_is_text(target)) return TRUE;
    if (c->image && atom_is_image(target)) return TRUE;
    return FALSE;
}
static guint clipboard_target_info(GtkClipboard *c, GdkAtom target) {
    if (c && c->targets) {
        for (guint i = 0; i < c->n_targets; i++)
            if (atom_is(target, c->targets[i].target)) return c->targets[i].info;
    }
    return 0;
}
/* Produce selection data for target, invoking get_func if needed. */
static GtkSelectionData *clipboard_obtain(GtkClipboard *c, GdkAtom target) {
    if (!c || !target) return NULL;
    GtkSelectionData *sd = sd_alloc(c->selection, target);
    sd->display = &g_default_display;
    if (atom_is(target, "TARGETS")) {
        gint n = 0;
        GdkAtom *arr = clipboard_list_targets(c, &n);
        if (!arr) { sd->length = -1; return sd; }
        GdkAtom *all = g_malloc(sizeof(GdkAtom) * (size_t)(n + 1));
        all[0] = gdk_atom_intern_static_string("TARGETS");
        memcpy(all + 1, arr, sizeof(GdkAtom) * (size_t)n);
        g_free(arr);
        sd->targets = all;
        sd->n_targets = n + 1;
        sd->type = gdk_atom_intern_static_string("ATOM");
        sd->format = 32;
        guint32 *raw = g_malloc0(sizeof(guint32) * (size_t)sd->n_targets);
        for (gint i = 0; i < sd->n_targets; i++) raw[i] = (guint32)(gsize)all[i];
        g_free(sd->data);
        sd->data = (guchar *)raw;
        sd->length = (gint)(sizeof(guint32) * (guint)sd->n_targets);
        return sd;
    }
    if (!clipboard_has_target(c, target)) { sd->length = -1; return sd; }
    if (c->get_func) {
        c->get_func(c, sd, clipboard_target_info(c, target), c->user_data);
        return sd;
    }
    if (c->text && atom_is_text(target)) {
        gtk_selection_data_set(sd, target, 8, (const guchar *)c->text, (gint)c->text_len);
    } else if (c->image && atom_is_image(target)) {
        gtk_selection_data_set_pixbuf(sd, c->image);
    }
    return sd;
}
GtkSelectionData *gtk_clipboard_wait_for_contents(GtkClipboard *c, GdkAtom target) {
    return clipboard_obtain(c, target);
}
gchar *gtk_clipboard_wait_for_text(GtkClipboard *c) {
    if (!c) return NULL;
    if (c->text) return g_strdup(c->text);
    if (!c->get_func) return NULL;
    const char *names[] = { "UTF8_STRING", "text/plain;charset=utf-8", "STRING", "TEXT", "text/plain" };
    for (int i = 0; i < 5; i++) {
        GdkAtom a = gdk_atom_intern_static_string(names[i]);
        if (!clipboard_has_target(c, a)) continue;
        GtkSelectionData *sd = clipboard_obtain(c, a);
        guchar *t = gtk_selection_data_get_text(sd);
        gtk_selection_data_free(sd);
        if (t) return (gchar *)t;
    }
    return NULL;
}
guint8 *gtk_clipboard_wait_for_rich_text(GtkClipboard *c, GtkTextBuffer *buffer, GdkAtom *format, gsize *length) {
    (void)buffer;
    if (format) *format = GDK_NONE;
    if (length) *length = 0;
    if (!c) return NULL;
    if (c->rich) {
        guint8 *out = g_malloc(c->rich_len + 1);
        memcpy(out, c->rich, c->rich_len); out[c->rich_len] = 0;
        if (format) *format = c->rich_format ? c->rich_format : gdk_atom_intern_static_string("text/html");
        if (length) *length = c->rich_len;
        return out;
    }
    if (!c->get_func) return NULL;
    const char *names[] = { "text/html", "text/rtf" };
    for (int i = 0; i < 2; i++) {
        GdkAtom a = gdk_atom_intern_static_string(names[i]);
        if (!clipboard_has_target(c, a)) continue;
        GtkSelectionData *sd = clipboard_obtain(c, a);
        if (sd && sd->length > 0 && sd->data) {
            guint8 *out = g_malloc((size_t)sd->length + 1);
            memcpy(out, sd->data, (size_t)sd->length); out[sd->length] = 0;
            if (format) *format = sd->type ? sd->type : a;
            if (length) *length = (gsize)sd->length;
            gtk_selection_data_free(sd);
            return out;
        }
        gtk_selection_data_free(sd);
    }
    return NULL;
}
GdkPixbuf *gtk_clipboard_wait_for_image(GtkClipboard *c) {
    if (!c) return NULL;
    if (c->image) return gdk_pixbuf_copy(c->image);
    if (!c->get_func) return NULL;
    const char *names[] = { "image/png", "image/x-okuikit-pixbuf", "image/jpeg", "image/bmp" };
    for (int i = 0; i < 4; i++) {
        GdkAtom a = gdk_atom_intern_static_string(names[i]);
        if (!clipboard_has_target(c, a)) continue;
        GtkSelectionData *sd = clipboard_obtain(c, a);
        GdkPixbuf *pb = gtk_selection_data_get_pixbuf(sd);
        gtk_selection_data_free(sd);
        if (pb) return pb;
    }
    return NULL;
}
gchar **gtk_clipboard_wait_for_uris(GtkClipboard *c) {
    if (!c) return NULL;
    if (c->uris) {
        int n = 0; while (c->uris[n]) n++;
        gchar **out = g_malloc0(sizeof(gchar *) * (size_t)(n + 1));
        for (int i = 0; i < n; i++) out[i] = g_strdup(c->uris[i]);
        return out;
    }
    GdkAtom a = GDK_TARGET_TEXT_URI_LIST;
    if (!clipboard_has_target(c, a)) return NULL;
    GtkSelectionData *sd = clipboard_obtain(c, a);
    gchar **uris = gtk_selection_data_get_uris(sd);
    gtk_selection_data_free(sd);
    return uris;
}
gboolean gtk_clipboard_wait_for_targets(GtkClipboard *c, GdkAtom **targets, gint *n_targets) {
    if (targets) *targets = NULL;
    if (n_targets) *n_targets = 0;
    if (!c) return FALSE;
    gint n = 0;
    GdkAtom *arr = clipboard_list_targets(c, &n);
    if (!arr || n <= 0) { g_free(arr); return FALSE; }
    if (targets) *targets = arr; else g_free(arr);
    if (n_targets) *n_targets = n;
    return TRUE;
}
gboolean gtk_clipboard_wait_is_text_available(GtkClipboard *c) {
    if (!c) return FALSE;
    if (c->text) return TRUE;
    if (!c->get_func) return FALSE;
    return clipboard_has_target(c, GDK_TARGET_UTF8_STRING) || clipboard_has_target(c, GDK_TARGET_STRING) ||
           clipboard_has_target(c, GDK_TARGET_TEXT) || clipboard_has_target(c, GDK_TARGET_TEXT_PLAIN);
}
gboolean gtk_clipboard_wait_is_rich_text_available(GtkClipboard *c, GtkTextBuffer *buffer) {
    (void)buffer;
    if (!c) return FALSE;
    if (c->rich) return TRUE;
    if (!c->get_func) return FALSE;
    return clipboard_has_target(c, gdk_atom_intern_static_string("text/html")) ||
           clipboard_has_target(c, gdk_atom_intern_static_string("text/rtf")) ||
           clipboard_has_target(c, gdk_atom_intern_static_string("TEXT/HTML"));
}
gboolean gtk_clipboard_wait_is_image_available(GtkClipboard *c) {
    if (!c) return FALSE;
    if (c->image) return TRUE;
    if (!c->get_func) return FALSE;
    return clipboard_has_target(c, GDK_TARGET_IMAGE_PNG) ||
           clipboard_has_target(c, gdk_atom_intern_static_string("image/x-okuikit-pixbuf")) ||
           clipboard_has_target(c, gdk_atom_intern_static_string("image/jpeg")) ||
           clipboard_has_target(c, gdk_atom_intern_static_string("image/bmp"));
}
gboolean gtk_clipboard_wait_is_uris_available(GtkClipboard *c) {
    if (!c) return FALSE;
    if (c->uris) return TRUE;
    if (!c->get_func) return FALSE;
    return clipboard_has_target(c, GDK_TARGET_TEXT_URI_LIST);
}
gboolean gtk_clipboard_wait_is_target_available(GtkClipboard *c, GdkAtom target) {
    if (!c || !target) return FALSE;
    if (atom_is(target, "TARGETS")) {
        if (c->text || c->image || c->rich) return TRUE;
        return c->targets && c->n_targets > 0;
    }
    return clipboard_has_target(c, target);
}

void gtk_clipboard_request_contents(GtkClipboard *c, GdkAtom target, GtkClipboardReceivedFunc callback, gpointer data) {
    if (!callback) return;
    GtkSelectionData *sd = clipboard_obtain(c, target);
    callback(c, sd, data);
    if (sd) gtk_selection_data_free(sd);
}
void gtk_clipboard_request_text(GtkClipboard *c, GtkClipboardTextReceivedFunc callback, gpointer data) {
    if (!callback) return;
    gchar *t = gtk_clipboard_wait_for_text(c);
    callback(c, t, data);
    g_free(t);
}
void gtk_clipboard_request_rich_text(GtkClipboard *c, GtkTextBuffer *buffer, GtkClipboardRichTextReceivedFunc callback, gpointer data) {
    if (!callback) return;
    GdkAtom fmt = GDK_NONE; gsize len = 0;
    guint8 *t = gtk_clipboard_wait_for_rich_text(c, buffer, &fmt, &len);
    callback(c, fmt, t, len, data);
    g_free(t);
}
void gtk_clipboard_request_image(GtkClipboard *c, GtkClipboardImageReceivedFunc callback, gpointer data) {
    if (!callback) return;
    GdkPixbuf *pb = gtk_clipboard_wait_for_image(c);
    callback(c, pb, data);
    if (pb) gdk_pixbuf_unref(pb);
}
void gtk_clipboard_request_uris(GtkClipboard *c, GtkClipboardURIReceivedFunc callback, gpointer data) {
    if (!callback) return;
    gchar **uris = gtk_clipboard_wait_for_uris(c);
    callback(c, uris, data);
    clipboard_free_uris(uris);
}
void gtk_clipboard_request_targets(GtkClipboard *c, GtkClipboardTargetsReceivedFunc callback, gpointer data) {
    if (!callback) return;
    GdkAtom *atoms = NULL; gint n = 0;
    if (!gtk_clipboard_wait_for_targets(c, &atoms, &n)) atoms = NULL;
    callback(c, atoms, n, data);
    g_free(atoms);
}

/* ---------------- legacy selection ownership helpers ---------------- */
static GtkWidget *g_selection_owners[16];
static GdkAtom g_owner_selections[16];
static int g_n_selection_owners = 0;
gboolean gtk_selection_owner_set(GtkWidget *widget, GdkAtom selection, guint32 time_) {
    (void)time_;
    if (!selection) return FALSE;
    if (!widget) {
        GtkClipboard *c = gtk_clipboard_get(selection);
        if (c) gtk_clipboard_clear(c);
    }
    for (int i = 0; i < g_n_selection_owners; i++) {
        if (g_selection_owners[i] == widget && atom_is(g_owner_selections[i], (const char *)selection)) return TRUE;
    }
    if (g_n_selection_owners < 16) {
        g_selection_owners[g_n_selection_owners] = widget;
        g_owner_selections[g_n_selection_owners] = selection;
        g_n_selection_owners++;
    }
    return TRUE;
}
gboolean gtk_selection_owner_set_for_display(GdkDisplay *display, GtkWidget *widget, GdkAtom selection, guint32 time_) {
    (void)display;
    return gtk_selection_owner_set(widget, selection, time_);
}
static void selection_target_store(GtkWidget *w, GdkAtom selection, GdkAtom target, guint info) {
    if (!w || !selection || !target) return;
    GtkTargetEntry *e = gtk_target_entry_new((const char *)target, 0, info);
    gpointer key = g_strdup_printf("%s|%p", (const char *)selection, (void *)w);
    GSList *items = (GSList *)g_object_get_data((GObject *)w, key);
    items = g_slist_append(items, e);
    g_object_set_data((GObject *)w, key, items);
    g_free(key);
}
void gtk_selection_add_target(GtkWidget *widget, GdkAtom selection, GdkAtom target, guint info) {
    selection_target_store(widget, selection, target, info);
}
void gtk_selection_add_targets(GtkWidget *widget, GdkAtom selection, const GtkTargetEntry *targets, guint ntargets) {
    if (!widget || !targets) return;
    for (guint i = 0; i < ntargets; i++)
        selection_target_store(widget, selection, gdk_atom_intern_static_string(targets[i].target), targets[i].info);
}
void gtk_selection_clear_targets(GtkWidget *widget, GdkAtom selection) {
    if (!widget || !selection) return;
    gpointer key = g_strdup_printf("%s|%p", (const char *)selection, (void *)widget);
    GSList *items = (GSList *)g_object_get_data((GObject *)widget, key);
    for (GSList *l = items; l; l = l->next) gtk_target_entry_free(l->data);
    g_slist_free(items);
    g_object_set_data((GObject *)widget, key, NULL);
    g_free(key);
}
gboolean gtk_selection_convert(GtkWidget *widget, GdkAtom selection, GdkAtom target, guint32 time_) {
    (void)widget; (void)time_;
    GtkClipboard *c = gtk_clipboard_get(selection);
    return c && gtk_clipboard_wait_is_target_available(c, target);
}
void gtk_selection_remove_all(GtkWidget *widget) {
    for (int i = 0; i < g_n_selection_owners; i++) {
        if (g_selection_owners[i] == widget) {
            g_selection_owners[i] = g_selection_owners[g_n_selection_owners - 1];
            g_owner_selections[i] = g_owner_selections[g_n_selection_owners - 1];
            g_n_selection_owners--; i--;
        }
    }
}
