/* Round 15: printing settings, context, operation, preview */
#include "gtk_internal.h"
#include <stdio.h>
#include <string.h>
#include <stdlib.h>

struct _GtkPrintSettings { GHashTable *map; gint refs; };
struct _GtkPageSetup { gdouble w, h; GtkPageOrientation orient; gdouble l, r, t, b; };
struct _GtkPaperSize { gchar *name; gdouble w, h; };
struct _GtkPrintContext {
    GObject parent_instance;
    cairo_t *cr;
    gdouble width, height, dpi_x, dpi_y;
    GtkPageSetup *setup;
};
struct _GtkPrintOperation {
    GObject parent_instance;
    GtkPageSetup *setup;
    GtkPrintSettings *settings;
    GtkPrintStatus status;
    GtkPrintOperationResult result;
    char *job_name, *export_file;
    int n_pages, current_page, n_pages_to_print;
    gboolean finished, cancelled, use_full_page, track, progress, allow_async;
    gboolean support_selection, has_selection, embed_page_setup, defer;
    GtkUnit unit;
};
struct _GtkPrintOperationPreview { GObject parent_instance; GtkPrintOperation *op; gboolean selected; };

GType gtk_print_settings_get_type(void) { return 0x1501; }
GType gtk_print_context_get_type(void) { return 0x1502; }
GType gtk_print_operation_get_type(void) { return 0x1503; }
GType gtk_print_operation_preview_get_type(void) { return 0x1504; }
GType gtk_page_setup_get_type(void) { return 0x1505; }
guint gtk_print_error_quark(void) { return 0x4f4b50; }

static GtkPrintSettings *ps_new0(void) { GtkPrintSettings *s = g_new0(GtkPrintSettings, 1); s->map = g_hash_table_new_full(g_str_hash, g_str_equal, g_free, g_free); s->refs = 1; return s; }
static void ps_put_int(GtkPrintSettings *s, const char *k, int v) { char b[32]; snprintf(b, sizeof b, "%d", v); g_hash_table_insert(s->map, g_strdup(k), g_strdup(b)); }
static void ps_put_dbl(GtkPrintSettings *s, const char *k, double v) { char b[64]; snprintf(b, sizeof b, "%.10g", v); g_hash_table_insert(s->map, g_strdup(k), g_strdup(b)); }
static const char *ps_get(GtkPrintSettings *s, const char *k) { return (s && k) ? g_hash_table_lookup(s->map, k) : NULL; }
static int ps_get_int(GtkPrintSettings *s, const char *k, int def) { const char *v = ps_get(s, k); return v ? atoi(v) : def; }
static double ps_get_dbl(GtkPrintSettings *s, const char *k, double def) { const char *v = ps_get(s, k); return v ? atof(v) : def; }

GtkPrintSettings *gtk_print_settings_new(void) { return ps_new0(); }
typedef struct { GtkPrintSettings *dst; } PsCopyCtx;
static void ps_copy_cb(gpointer k, gpointer v, gpointer d) { PsCopyCtx *c = d; g_hash_table_insert(c->dst->map, g_strdup(k), g_strdup(v)); }
GtkPrintSettings *gtk_print_settings_copy(GtkPrintSettings *other) {
    GtkPrintSettings *s = ps_new0(); if (!other) return s;
    PsCopyCtx c = { s }; g_hash_table_foreach(other->map, ps_copy_cb, &c); return s;
}
GtkPrintSettings *gtk_print_settings_new_from_file(const gchar *f, GError **e) { (void)f; if (e) *e = NULL; return ps_new0(); }
gboolean gtk_print_settings_load_file(GtkPrintSettings *s, const gchar *f, GError **e) { (void)s; (void)f; if (e) *e = NULL; return FALSE; }
gboolean gtk_print_settings_to_file(GtkPrintSettings *s, const gchar *f, GError **e) { (void)f; if (e) *e = NULL; return FALSE; }
GtkPrintSettings *gtk_print_settings_new_from_key_file(gpointer kf, const gchar *g, GError **e) { (void)kf; (void)g; if (e) *e = NULL; return ps_new0(); }
gboolean gtk_print_settings_load_key_file(GtkPrintSettings *s, gpointer kf, const gchar *g, GError **e) { (void)s; (void)kf; (void)g; if (e) *e = NULL; return FALSE; }
void gtk_print_settings_to_key_file(GtkPrintSettings *s, gpointer kf, const gchar *g) { (void)s; (void)kf; (void)g; }
gboolean gtk_print_settings_has_key(GtkPrintSettings *s, const gchar *k) { return ps_get(s, k) != NULL; }
const gchar *gtk_print_settings_get(GtkPrintSettings *s, const gchar *k) { return ps_get(s, k); }
void gtk_print_settings_set(GtkPrintSettings *s, const gchar *k, const gchar *v) { if (!s || !k) return; if (v) g_hash_table_insert(s->map, g_strdup(k), g_strdup(v)); else g_hash_table_remove(s->map, k); }
void gtk_print_settings_unset(GtkPrintSettings *s, const gchar *k) { if (s && k) g_hash_table_remove(s->map, k); }
typedef struct { gpointer fn; gpointer data; } PsForeachCtx;
static void ps_foreach_cb(gpointer k, gpointer v, gpointer d) {
    PsForeachCtx *c = d; typedef void (*P)(const gchar *, const gchar *, gpointer); ((P)c->fn)(k, v, c->data);
}
void gtk_print_settings_foreach(GtkPrintSettings *s, gpointer fn, gpointer data) {
    if (!s || !fn) return; PsForeachCtx c = { fn, data }; g_hash_table_foreach(s->map, ps_foreach_cb, &c);
}
gboolean gtk_print_settings_get_bool(GtkPrintSettings *s, const gchar *k) { return ps_get_int(s, k, 0) != 0; }
void gtk_print_settings_set_bool(GtkPrintSettings *s, const gchar *k, gboolean v) { ps_put_int(s, k, v ? 1 : 0); }
gdouble gtk_print_settings_get_double(GtkPrintSettings *s, const gchar *k) { return ps_get_dbl(s, k, 0.0); }
gdouble gtk_print_settings_get_double_with_default(GtkPrintSettings *s, const gchar *k, gdouble d) { return ps_get_dbl(s, k, d); }
void gtk_print_settings_set_double(GtkPrintSettings *s, const gchar *k, gdouble v) { ps_put_dbl(s, k, v); }
gdouble gtk_print_settings_get_length(GtkPrintSettings *s, const gchar *k, GtkUnit u) {
    double v = ps_get_dbl(s, k, 0.0); if (u == GTK_UNIT_MM) return v * 25.4 / 72.0; if (u == GTK_UNIT_INCH) return v / 72.0; return v;
}
void gtk_print_settings_set_length(GtkPrintSettings *s, const gchar *k, gdouble v, GtkUnit u) {
    if (u == GTK_UNIT_MM) v *= 72.0 / 25.4; else if (u == GTK_UNIT_INCH) v *= 72.0; ps_put_dbl(s, k, v);
}
gint gtk_print_settings_get_int(GtkPrintSettings *s, const gchar *k) { return ps_get_int(s, k, 0); }
gint gtk_print_settings_get_int_with_default(GtkPrintSettings *s, const gchar *k, gint d) { return ps_get_int(s, k, d); }
void gtk_print_settings_set_int(GtkPrintSettings *s, const gchar *k, gint v) { ps_put_int(s, k, v); }
#define PS_STR_PAIR(name, key, defv) \
const gchar *gtk_print_settings_get_##name(GtkPrintSettings *s) { const char *v = ps_get(s, key); return v ? v : defv; } \
void gtk_print_settings_set_##name(GtkPrintSettings *s, const gchar *v) { gtk_print_settings_set(s, key, v); }
PS_STR_PAIR(printer, "printer", NULL)
PS_STR_PAIR(default_source, "default-source", NULL)
PS_STR_PAIR(media_type, "media-type", NULL)
PS_STR_PAIR(dither, "dither", NULL)
PS_STR_PAIR(finishings, "finishings", NULL)
PS_STR_PAIR(output_bin, "output-bin", NULL)
#define PS_INT_PAIR(name, key, defv, type) \
type gtk_print_settings_get_##name(GtkPrintSettings *s) { return (type)ps_get_int(s, key, defv); } \
void gtk_print_settings_set_##name(GtkPrintSettings *s, type v) { ps_put_int(s, key, (int)v); }
PS_INT_PAIR(orientation, "orientation", 0, GtkPageOrientation)
PS_INT_PAIR(duplex, "duplex", 0, GtkPrintDuplex)
PS_INT_PAIR(quality, "quality", 0, GtkPrintQuality)
PS_INT_PAIR(n_copies, "n-copies", 1, gint)
PS_INT_PAIR(number_up, "number-up", 1, gint)
PS_INT_PAIR(number_up_layout, "number-up-layout", 0, GtkNumberUpLayout)
PS_INT_PAIR(resolution, "resolution", 300, gint)
PS_INT_PAIR(resolution_x, "resolution-x", 300, gint)
PS_INT_PAIR(resolution_y, "resolution-y", 300, gint)
PS_INT_PAIR(print_pages, "print-pages", 0, GtkPrintPages)
PS_INT_PAIR(page_set, "page-set", 0, GtkPageSet)
gboolean gtk_print_settings_get_use_color(GtkPrintSettings *s) { return ps_get_int(s, "use-color", 1) != 0; }
void gtk_print_settings_set_use_color(GtkPrintSettings *s, gboolean v) { ps_put_int(s, "use-color", v ? 1 : 0); }
gboolean gtk_print_settings_get_collate(GtkPrintSettings *s) { return ps_get_int(s, "collate", 0) != 0; }
void gtk_print_settings_set_collate(GtkPrintSettings *s, gboolean v) { ps_put_int(s, "collate", v ? 1 : 0); }
gboolean gtk_print_settings_get_reverse(GtkPrintSettings *s) { return ps_get_int(s, "reverse", 0) != 0; }
void gtk_print_settings_set_reverse(GtkPrintSettings *s, gboolean v) { ps_put_int(s, "reverse", v ? 1 : 0); }
void gtk_print_settings_set_resolution_xy(GtkPrintSettings *s, gint x, gint y) { ps_put_int(s, "resolution-x", x); ps_put_int(s, "resolution-y", y); ps_put_int(s, "resolution", x); }
gdouble gtk_print_settings_get_printer_lpi(GtkPrintSettings *s) { return ps_get_dbl(s, "printer-lpi", 300.0); }
void gtk_print_settings_set_printer_lpi(GtkPrintSettings *s, gdouble v) { ps_put_dbl(s, "printer-lpi", v); }
gdouble gtk_print_settings_get_scale(GtkPrintSettings *s) { return ps_get_dbl(s, "scale", 100.0); }
void gtk_print_settings_set_scale(GtkPrintSettings *s, gdouble v) { ps_put_dbl(s, "scale", v); }
gdouble gtk_print_settings_get_paper_width(GtkPrintSettings *s, GtkUnit u) { (void)s; (void)u; return 0; }
void gtk_print_settings_set_paper_width(GtkPrintSettings *s, gdouble v, GtkUnit u) { (void)s; (void)v; (void)u; }
gdouble gtk_print_settings_get_paper_height(GtkPrintSettings *s, GtkUnit u) { (void)s; (void)u; return 0; }
void gtk_print_settings_set_paper_height(GtkPrintSettings *s, gdouble v, GtkUnit u) { (void)s; (void)v; (void)u; }
GtkPaperSize *gtk_print_settings_get_paper_size(GtkPrintSettings *s) { (void)s; return NULL; }
void gtk_print_settings_set_paper_size(GtkPrintSettings *s, GtkPaperSize *p) { (void)s; (void)p; }
GtkPageRange *gtk_print_settings_get_page_ranges(GtkPrintSettings *s, gint *n) {
    const char *v = ps_get(s, "page-ranges"); int cnt = 0; GtkPageRange *r = NULL;
    if (v) { for (const char *p = v; *p; p++) if (*p == ';') cnt++; cnt++; }
    if (n) *n = cnt; if (!cnt) return NULL;
    r = g_new0(GtkPageRange, cnt); int i = 0; const char *p = v;
    while (p && *p && i < cnt) { int a = 0, b = 0; sscanf(p, "%d-%d", &a, &b); r[i].start = a; r[i].end = b; i++; p = strchr(p, ';'); if (p) p++; }
    return r;
}
void gtk_print_settings_set_page_ranges(GtkPrintSettings *s, GtkPageRange *r, gint n) {
    char *buf = g_new0(char, n * 24 + 1);
    for (int i = 0; i < n; i++) { char t[32]; snprintf(t, sizeof t, "%s%d-%d", i ? ";" : "", r[i].start, r[i].end); strcat(buf, t); }
    if (n > 0) g_hash_table_insert(s->map, g_strdup("page-ranges"), buf); else { g_free(buf); g_hash_table_remove(s->map, "page-ranges"); }
}
gpointer gtk_print_settings_to_gvariant(GtkPrintSettings *s) { (void)s; return NULL; }
GtkPrintSettings *gtk_print_settings_new_from_gvariant(gpointer v) { (void)v; return ps_new0(); }

cairo_t *gtk_print_context_get_cairo_context(GtkPrintContext *c) { return c ? c->cr : NULL; }
gdouble gtk_print_context_get_dpi_x(GtkPrintContext *c) { return c ? c->dpi_x : 72.0; }
gdouble gtk_print_context_get_dpi_y(GtkPrintContext *c) { return c ? c->dpi_y : 72.0; }
gdouble gtk_print_context_get_width(GtkPrintContext *c) { return c ? c->width : 0; }
gdouble gtk_print_context_get_height(GtkPrintContext *c) { return c ? c->height : 0; }
GtkPageSetup *gtk_print_context_get_page_setup(GtkPrintContext *c) { return c ? c->setup : NULL; }
gpointer gtk_print_context_get_pango_fontmap(GtkPrintContext *c) { (void)c; return NULL; }
gpointer gtk_print_context_create_pango_context(GtkPrintContext *c) { (void)c; return NULL; }
gpointer gtk_print_context_create_pango_layout(GtkPrintContext *c) { (void)c; return NULL; }
gboolean gtk_print_context_get_hard_margins(GtkPrintContext *c, gdouble *top, gdouble *bottom, gdouble *left, gdouble *right) { (void)c; if (top) *top = 0; if (bottom) *bottom = 0; if (left) *left = 0; if (right) *right = 0; return FALSE; }
void gtk_print_context_set_cairo_context(GtkPrintContext *c, cairo_t *cr, gdouble dx, gdouble dy) { (void)dx; (void)dy; if (c) c->cr = cr; }

static void print_op_finalize(GObject *o) { GtkPrintOperation *op = (GtkPrintOperation *)o; g_free(op->job_name); g_free(op->export_file); }
GtkPrintOperation *gtk_print_operation_new(void) { GtkPrintOperation *op = g_malloc0(sizeof(GtkPrintOperation)); okgo_object_init(&op->parent_instance, 0, print_op_finalize); op->status = GTK_PRINT_STATUS_INITIAL; op->unit = GTK_UNIT_POINTS; return op; }
void gtk_print_operation_set_default_page_setup(GtkPrintOperation *op, GtkPageSetup *s) { if (op) op->setup = s; }
GtkPageSetup *gtk_print_operation_get_default_page_setup(GtkPrintOperation *op) { return op ? op->setup : NULL; }
void gtk_print_operation_set_print_settings(GtkPrintOperation *op, GtkPrintSettings *s) { if (op) op->settings = s; }
GtkPrintSettings *gtk_print_operation_get_print_settings(GtkPrintOperation *op) { return op ? op->settings : NULL; }
void gtk_print_operation_set_job_name(GtkPrintOperation *op, const gchar *n) { if (op) { g_free(op->job_name); op->job_name = g_strdup(n); } }
void gtk_print_operation_set_n_pages(GtkPrintOperation *op, gint n) { if (op) op->n_pages = n; }
void gtk_print_operation_set_current_page(GtkPrintOperation *op, gint n) { if (op) op->current_page = n; }
void gtk_print_operation_set_use_full_page(GtkPrintOperation *op, gboolean v) { if (op) op->use_full_page = v; }
void gtk_print_operation_set_unit(GtkPrintOperation *op, GtkUnit u) { if (op) op->unit = u; }
void gtk_print_operation_set_export_filename(GtkPrintOperation *op, const gchar *f) { if (op) { g_free(op->export_file); op->export_file = g_strdup(f); } }
void gtk_print_operation_set_track_print_status(GtkPrintOperation *op, gboolean v) { if (op) op->track = v; }
void gtk_print_operation_set_show_progress(GtkPrintOperation *op, gboolean v) { if (op) op->progress = v; }
void gtk_print_operation_set_allow_async(GtkPrintOperation *op, gboolean v) { if (op) op->allow_async = v; }
void gtk_print_operation_set_custom_tab_label(GtkPrintOperation *op, const gchar *l) { (void)op; (void)l; }
GtkPrintOperationResult gtk_print_operation_run(GtkPrintOperation *op, GtkPrintOperationAction a, GtkWindow *parent, GError **err) {
    (void)a; (void)parent; if (err) *err = NULL; if (!op) return GTK_PRINT_OPERATION_RESULT_ERROR;
    if (op->cancelled) { op->status = GTK_PRINT_STATUS_FINISHED_ABORTED; op->result = GTK_PRINT_OPERATION_RESULT_CANCEL; }
    else { op->status = GTK_PRINT_STATUS_FINISHED; op->result = GTK_PRINT_OPERATION_RESULT_APPLY; }
    op->finished = TRUE; return op->result;
}
void gtk_print_operation_get_error(GtkPrintOperation *op, GError **e) { (void)op; if (e) *e = NULL; }
GtkPrintStatus gtk_print_operation_get_status(GtkPrintOperation *op) { return op ? op->status : GTK_PRINT_STATUS_INITIAL; }
const gchar *gtk_print_operation_get_status_string(GtkPrintOperation *op) {
    switch (gtk_print_operation_get_status(op)) { case 1: return "Preparing"; case 2: return "Generating data"; case 3: return "Sending data"; case 4: return "Pending"; case 5: return "Pending issue"; case 6: return "Printing"; case 7: return "Finished"; case 8: return "Finished aborted"; default: return "Initial"; }
}
gboolean gtk_print_operation_is_finished(GtkPrintOperation *op) { return op ? op->finished : TRUE; }
void gtk_print_operation_cancel(GtkPrintOperation *op) { if (op) { op->cancelled = TRUE; op->status = GTK_PRINT_STATUS_FINISHED_ABORTED; } }
void gtk_print_operation_draw_page_finish(GtkPrintOperation *op) { (void)op; }
void gtk_print_operation_set_defer_drawing(GtkPrintOperation *op) { if (op) op->defer = TRUE; }
void gtk_print_operation_set_support_selection(GtkPrintOperation *op, gboolean v) { if (op) op->support_selection = v; }
gboolean gtk_print_operation_get_support_selection(GtkPrintOperation *op) { return op ? op->support_selection : FALSE; }
void gtk_print_operation_set_has_selection(GtkPrintOperation *op, gboolean v) { if (op) op->has_selection = v; }
gboolean gtk_print_operation_get_has_selection(GtkPrintOperation *op) { return op ? op->has_selection : FALSE; }
void gtk_print_operation_set_embed_page_setup(GtkPrintOperation *op, gboolean v) { if (op) op->embed_page_setup = v; }
gboolean gtk_print_operation_get_embed_page_setup(GtkPrintOperation *op) { return op ? op->embed_page_setup : FALSE; }
gint gtk_print_operation_get_n_pages_to_print(GtkPrintOperation *op) { return op ? (op->n_pages_to_print ? op->n_pages_to_print : op->n_pages) : 0; }
void gtk_print_operation_preview_render_page(GtkPrintOperationPreview *p, gint n) { (void)p; (void)n; }
gboolean gtk_print_operation_preview_is_selected(GtkPrintOperationPreview *p, gint n) { (void)p; (void)n; return FALSE; }
void gtk_print_operation_preview_end_preview(GtkPrintOperationPreview *p) { (void)p; }
void gtk_print_job_set_page_set(gpointer j, GtkPageSet s) { (void)j; (void)s; }
void gtk_print_job_set_pages(gpointer j, gint a, gint b) { (void)j; (void)a; (void)b; }
GtkPageSetup *gtk_run_page_setup_dialog(GtkWindow *parent, GtkPageSetup *setup, GtkPrintSettings *s) { (void)parent; (void)s; return setup; }
void gtk_run_page_setup_dialog_async(GtkWindow *parent, GtkPageSetup *setup, GtkPrintSettings *s, gpointer done, gpointer data) {
    typedef void (*D)(GtkPageSetup *, gpointer); (void)parent; (void)s; if (done) ((D)done)(setup, data);
}
