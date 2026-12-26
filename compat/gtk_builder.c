/* gtk_builder.c — self-contained lightweight GtkBuilder (.ui XML) subset.
 * Zero external XML dependency: a small recursive-descent parser builds
 * widgets through the public GTK3 compat API and records id / signal maps. */
#include "gtk_internal.h"
#include <string.h>
#include <stdlib.h>
#include <stdio.h>
#include <ctype.h>

typedef struct BuilderSignal {
    char *object_id;
    char *signal_name;
    char *handler_name;
    char *connect_object_id;
    int after;
    int swapped;
} BuilderSignal;

typedef struct BuilderObject {
    char *id;
    GtkWidget *widget;
} BuilderObject;

typedef struct BuilderSymbol {
    char *name;
    GCallback callback;
} BuilderSymbol;

struct _GtkBuilder {
    GObject parent_instance;
    BuilderObject *objects;
    int n_objects, cap_objects;
    BuilderSignal *signals;
    int n_signals, cap_signals;
    BuilderSymbol *symbols;
    int n_symbols, cap_symbols;
    char *translation_domain;
    GtkApplication *app;
};

static void builder_finalize(GObject *obj) {
    GtkBuilder *b = (GtkBuilder *)obj;
    for (int i = 0; i < b->n_objects; i++) { g_free(b->objects[i].id); }
    g_free(b->objects);
    for (int i = 0; i < b->n_signals; i++) {
        g_free(b->signals[i].object_id);
        g_free(b->signals[i].signal_name);
        g_free(b->signals[i].handler_name);
        g_free(b->signals[i].connect_object_id);
    }
    g_free(b->signals);
    for (int i = 0; i < b->n_symbols; i++) g_free(b->symbols[i].name);
    g_free(b->symbols);
    g_free(b->translation_domain);
    g_free(b);
}

static GtkBuilder *builder_alloc(void) {
    GtkBuilder *b = g_malloc0(sizeof(GtkBuilder));
    okgo_object_init(&b->parent_instance, 0, builder_finalize);
    return b;
}

static void builder_add_object(GtkBuilder *b, const char *id, GtkWidget *w) {
    if (b->n_objects == b->cap_objects) {
        b->cap_objects = b->cap_objects ? b->cap_objects * 2 : 8;
        b->objects = g_realloc(b->objects, sizeof(BuilderObject) * (size_t)b->cap_objects);
    }
    b->objects[b->n_objects].id = g_strdup(id ? id : "");
    b->objects[b->n_objects].widget = w;
    b->n_objects++;
    if (id && id[0]) g_object_set_data((GObject *)w, "builder-id", (gpointer)id);
}

static void builder_add_signal(GtkBuilder *b, const char *object_id, const char *sig,
                               const char *handler, const char *connect_object,
                               int after, int swapped) {
    if (!handler) return;
    if (b->n_signals == b->cap_signals) {
        b->cap_signals = b->cap_signals ? b->cap_signals * 2 : 8;
        b->signals = g_realloc(b->signals, sizeof(BuilderSignal) * (size_t)b->cap_signals);
    }
    BuilderSignal *s = &b->signals[b->n_signals++];
    s->object_id = g_strdup(object_id ? object_id : "");
    s->signal_name = g_strdup(sig ? sig : "");
    s->handler_name = g_strdup(handler);
    s->connect_object_id = g_strdup(connect_object ? connect_object : "");
    s->after = after;
    s->swapped = swapped;
}

static void builder_record_pending(GtkBuilder *b, GtkWidget *w, const char *cls, const char *id) { (void)b; (void)w; (void)cls; (void)id; }
static void bset_str(char **dst, const char *v) {
    if (!dst) return;
    g_free(*dst);
    *dst = v ? g_strdup(v) : NULL;
}

/* ---------------- micro XML helpers ---------------- */
typedef struct { const char *s; size_t i, n; } BP;

static void bp_skip_ws(BP *p) {
    while (p->i < p->n) {
        char c = p->s[p->i];
        if (isspace((unsigned char)c)) { p->i++; continue; }
        if (c == '<' && p->i + 3 < p->n && strncmp(p->s + p->i, "<!--", 4) == 0) {
            const char *e = strstr(p->s + p->i + 4, "-->");
            p->i = e ? (size_t)(e - p->s) + 3 : p->n;
            continue;
        }
        break;
    }
}
static int bp_starts(BP *p, const char *lit) {
    size_t l = strlen(lit);
    return p->i + l <= p->n && strncmp(p->s + p->i, lit, l) == 0;
}
/* read one tag: returns malloc'd content between < and > (empty on EOF), sets closing/selfclose */
static char *bp_read_tag(BP *p, int *closing, int *selfclose) {
    if (closing) *closing = 0;
    if (selfclose) *selfclose = 0;
    bp_skip_ws(p);
    if (p->i >= p->n || p->s[p->i] != '<') return NULL;
    size_t st = p->i + 1;
    int q = 0;
    size_t j = st;
    while (j < p->n) {
        char c = p->s[j];
        if (q) { if (c == q) q = 0; }
        else if (c == '"' || c == '\'') q = c;
        else if (c == '>') break;
        j++;
    }
    if (j >= p->n) { p->i = p->n; return NULL; }
    size_t en = j;
    p->i = j + 1;
    if (st < en && p->s[st] == '?') { return g_strdup(""); }
    if (st < en && p->s[st] == '!') { return g_strdup(""); }
    if (st < en && p->s[st] == '/') {
        if (closing) *closing = 1;
        st++;
        while (st < en && isspace((unsigned char)p->s[st])) st++;
    }
    if (en > st && p->s[en - 1] == '/') {
        if (selfclose) *selfclose = 1;
        en--;
    }
    while (en > st && isspace((unsigned char)p->s[en - 1])) en--;
    char *out = g_malloc(en - st + 1);
    memcpy(out, p->s + st, en - st);
    out[en - st] = 0;
    return out;
}
static char *tag_name(const char *tag) {
    size_t i = 0;
    while (tag[i] && !isspace((unsigned char)tag[i])) i++;
    char *out = g_malloc(i + 1);
    memcpy(out, tag, i);
    out[i] = 0;
    return out;
}
static int tag_attr(const char *tag, const char *name, char *out, size_t outsz) {
    size_t nl = strlen(name);
    const char *q = tag;
    while (*q && !isspace((unsigned char)*q)) q++;
    while (*q) {
        while (*q && isspace((unsigned char)*q)) q++;
        if (!*q) break;
        const char *ks = q;
        while (*q && !isspace((unsigned char)*q) && *q != '=') q++;
        size_t kl = (size_t)(q - ks);
        while (*q && isspace((unsigned char)*q)) q++;
        if (*q != '=') continue;
        q++;
        while (*q && isspace((unsigned char)*q)) q++;
        if (*q != '"' && *q != '\'') { while (*q && !isspace((unsigned char)*q)) q++; continue; }
        char quote = *q++;
        const char *vs = q;
        while (*q && *q != quote) q++;
        size_t vl = (size_t)(q - vs);
        if (*q == quote) q++;
        if (kl == nl && strncmp(ks, name, nl) == 0) {
            if (outsz) {
                size_t cp = vl < outsz - 1 ? vl : outsz - 1;
                memcpy(out, vs, cp); out[cp] = 0;
            }
            return 1;
        }
    }
    return 0;
}
static void xml_decode_append(GString *gs, const char *s, size_t n) {
    for (size_t i = 0; i < n; i++) {
        if (s[i] == '&') {
            if (i + 4 <= n && strncmp(s + i, "&amp;", 5) == 0) { g_string_append_c(gs, '&'); i += 4; continue; }
            if (i + 3 <= n && strncmp(s + i, "&lt;", 4) == 0) { g_string_append_c(gs, '<'); i += 3; continue; }
            if (i + 3 <= n && strncmp(s + i, "&gt;", 4) == 0) { g_string_append_c(gs, '>'); i += 3; continue; }
            if (i + 5 <= n && strncmp(s + i, "&quot;", 6) == 0) { g_string_append_c(gs, '"'); i += 5; continue; }
            if (i + 5 <= n && strncmp(s + i, "&apos;", 6) == 0) { g_string_append_c(gs, '\''); i += 5; continue; }
            if (i + 2 < n && s[i + 1] == '#') {
                char *end = NULL;
                long cp = strtol(s + i + 2, &end, 10);
                if (end && *end == ';' && cp > 0) {
                    char u[8]; int ul = 0;
                    if (cp < 0x80) u[ul++] = (char)cp;
                    else if (cp < 0x800) { u[ul++] = (char)(0xC0 | (cp >> 6)); u[ul++] = (char)(0x80 | (cp & 0x3F)); }
                    else if (cp < 0x10000) { u[ul++] = (char)(0xE0 | (cp >> 12)); u[ul++] = (char)(0x80 | ((cp >> 6) & 0x3F)); u[ul++] = (char)(0x80 | (cp & 0x3F)); }
                    else { u[ul++] = (char)(0xF0 | (cp >> 18)); u[ul++] = (char)(0x80 | ((cp >> 12) & 0x3F)); u[ul++] = (char)(0x80 | ((cp >> 6) & 0x3F)); u[ul++] = (char)(0x80 | (cp & 0x3F)); }
                    g_string_append_len(gs, u, ul);
                    i = (size_t)(end - s);
                    continue;
                }
            }
        }
        g_string_append_c(gs, s[i]);
    }
}
/* read text until closing tag </name>, consume closing tag; decode entities */
static char *bp_read_text_until(BP *p, const char *close_name) {
    char close[96];
    g_snprintf(close, sizeof(close), "</%s", close_name);
    size_t start = p->i;
    char *found = NULL;
    while (p->i < p->n) {
        const char *lt = strchr(p->s + p->i, '<');
        if (!lt) break;
        if (strncmp(lt, close, strlen(close)) == 0) { found = (char *)lt; break; }
        if (strncmp(lt, "<![CDATA[", 9) == 0) {
            const char *ce = strstr(lt + 9, "]]>");
            if (!ce) break;
            p->i = (size_t)(ce - p->s) + 3;
            continue;
        }
        p->i = (size_t)(lt - p->s) + 1;
    }
    size_t end = found ? (size_t)(found - p->s) : p->i;
    GString *gs = g_string_new(NULL);
    xml_decode_append(gs, p->s + start, end - start);
    if (found) {
        p->i = (size_t)(found - p->s);
        int cl = 0, sc = 0;
        char *t = bp_read_tag(p, &cl, &sc);
        g_free(t);
    }
    char *out = gs->str;
    g_string_free(gs, FALSE);
    return out;
}
static int parse_bool(const char *s) {
    if (!s) return 0;
    return (strcmp(s, "True") == 0 || strcmp(s, "true") == 0 || strcmp(s, "1") == 0 || strcmp(s, "yes") == 0);
}
static double parse_double(const char *s) { return s ? atof(s) : 0.0; }
static int parse_enum_align(const char *s) {
    if (!s) return GTK_ALIGN_FILL;
    if (strcmp(s, "start") == 0) return GTK_ALIGN_START;
    if (strcmp(s, "center") == 0) return GTK_ALIGN_CENTER;
    if (strcmp(s, "end") == 0) return GTK_ALIGN_END;
    if (strcmp(s, "baseline") == 0) return GTK_ALIGN_BASELINE;
    return GTK_ALIGN_FILL;
}
static int parse_enum_orient(const char *s) {
    return (s && (strcmp(s, "vertical") == 0 || strcmp(s, "GTK_ORIENTATION_VERTICAL") == 0))
        ? GTK_ORIENTATION_VERTICAL : GTK_ORIENTATION_HORIZONTAL;
}

/* ---------------- widget instantiation ---------------- */
static GtkWidget *builder_create_widget(const char *cls) {
    if (!cls) return NULL;
    if (strcmp(cls, "GtkWindow") == 0 || strcmp(cls, "GtkApplicationWindow") == 0) return gtk_window_new(GTK_WINDOW_TOPLEVEL);
    if (strcmp(cls, "GtkDialog") == 0) return gtk_dialog_new();
    if (strcmp(cls, "GtkMessageDialog") == 0) return gtk_message_dialog_new(NULL, 0, GTK_MESSAGE_INFO, GTK_BUTTONS_OK, "");
    if (strcmp(cls, "GtkAboutDialog") == 0) return gtk_about_dialog_new();
    if (strcmp(cls, "GtkFileChooserDialog") == 0) return gtk_file_chooser_dialog_new("选择文件", NULL, GTK_FILE_CHOOSER_ACTION_OPEN, NULL);
    if (strcmp(cls, "GtkBox") == 0) return gtk_box_new(GTK_ORIENTATION_VERTICAL, 0);
    if (strcmp(cls, "GtkHBox") == 0) return gtk_hbox_new(FALSE, 0);
    if (strcmp(cls, "GtkVBox") == 0) return gtk_vbox_new(FALSE, 0);
    if (strcmp(cls, "GtkButtonBox") == 0) return gtk_button_box_new(GTK_ORIENTATION_HORIZONTAL);
    if (strcmp(cls, "GtkHButtonBox") == 0) return gtk_hbutton_box_new();
    if (strcmp(cls, "GtkVButtonBox") == 0) return gtk_vbutton_box_new();
    if (strcmp(cls, "GtkButton") == 0) return gtk_button_new();
    if (strcmp(cls, "GtkToggleButton") == 0) return gtk_toggle_button_new();
    if (strcmp(cls, "GtkCheckButton") == 0) return gtk_check_button_new();
    if (strcmp(cls, "GtkRadioButton") == 0) return gtk_radio_button_new(NULL);
    if (strcmp(cls, "GtkLabel") == 0) return gtk_label_new("");
    if (strcmp(cls, "GtkEntry") == 0) return gtk_entry_new();
    if (strcmp(cls, "GtkSearchEntry") == 0) return gtk_search_entry_new();
    if (strcmp(cls, "GtkGrid") == 0) return gtk_grid_new();
    if (strcmp(cls, "GtkFixed") == 0) return gtk_fixed_new();
    if (strcmp(cls, "GtkLayout") == 0) return gtk_layout_new(NULL, NULL);
    if (strcmp(cls, "GtkFrame") == 0) return gtk_frame_new(NULL);
    if (strcmp(cls, "GtkAspectFrame") == 0) return gtk_aspect_frame_new(NULL, 0.5f, 0.5f, 1.0f, TRUE);
    if (strcmp(cls, "GtkScrolledWindow") == 0) return gtk_scrolled_window_new(NULL, NULL);
    if (strcmp(cls, "GtkViewport") == 0) return gtk_viewport_new(NULL, NULL);
    if (strcmp(cls, "GtkEventBox") == 0) return gtk_event_box_new();
    if (strcmp(cls, "GtkOverlay") == 0) return gtk_overlay_new();
    if (strcmp(cls, "GtkPaned") == 0) return gtk_paned_new(GTK_ORIENTATION_HORIZONTAL);
    if (strcmp(cls, "GtkNotebook") == 0) return gtk_notebook_new();
    if (strcmp(cls, "GtkStack") == 0) return gtk_stack_new();
    if (strcmp(cls, "GtkStackSwitcher") == 0) return gtk_stack_switcher_new();
    if (strcmp(cls, "GtkExpander") == 0) return gtk_expander_new(NULL);
    if (strcmp(cls, "GtkRevealer") == 0) return gtk_revealer_new();
    if (strcmp(cls, "GtkHeaderBar") == 0) return gtk_header_bar_new();
    if (strcmp(cls, "GtkActionBar") == 0) return gtk_action_bar_new();
    if (strcmp(cls, "GtkInfoBar") == 0) return gtk_info_bar_new();
    if (strcmp(cls, "GtkSearchBar") == 0) return gtk_search_bar_new();
    if (strcmp(cls, "GtkSpinner") == 0) return gtk_spinner_new();
    if (strcmp(cls, "GtkLevelBar") == 0) return gtk_level_bar_new();
    if (strcmp(cls, "GtkStatusbar") == 0) return gtk_statusbar_new();
    if (strcmp(cls, "GtkListBox") == 0) return gtk_list_box_new();
    if (strcmp(cls, "GtkFlowBox") == 0) return gtk_flow_box_new();
    if (strcmp(cls, "GtkComboBoxText") == 0) return gtk_combo_box_text_new();
    if (strcmp(cls, "GtkSwitch") == 0) return gtk_switch_new();
    if (strcmp(cls, "GtkProgressBar") == 0) return gtk_progress_bar_new();
    if (strcmp(cls, "GtkScale") == 0) return gtk_scale_new_with_range(GTK_ORIENTATION_HORIZONTAL, 0, 100, 1);
    if (strcmp(cls, "GtkSpinButton") == 0) return gtk_spin_button_new_with_range(0, 100, 1);
    if (strcmp(cls, "GtkSeparator") == 0) return gtk_separator_new(GTK_ORIENTATION_HORIZONTAL);
    if (strcmp(cls, "GtkHSeparator") == 0) return gtk_hseparator_new();
    if (strcmp(cls, "GtkVSeparator") == 0) return gtk_vseparator_new();
    if (strcmp(cls, "GtkImage") == 0) return gtk_image_new();
    if (strcmp(cls, "GtkArrow") == 0) return gtk_arrow_new(GTK_ARROW_RIGHT, GTK_SHADOW_NONE);
    if (strcmp(cls, "GtkDrawingArea") == 0) return gtk_drawing_area_new();
    if (strcmp(cls, "GtkTextView") == 0) return gtk_text_view_new();
    if (strcmp(cls, "GtkTreeView") == 0) return gtk_tree_view_new();
    if (strcmp(cls, "GtkCalendar") == 0) return gtk_calendar_new();
    if (strcmp(cls, "GtkColorButton") == 0) return gtk_color_button_new();
    if (strcmp(cls, "GtkFontButton") == 0) return gtk_font_button_new();
    if (strcmp(cls, "GtkLinkButton") == 0) return gtk_link_button_new("");
    if (strcmp(cls, "GtkScaleButton") == 0) return gtk_scale_button_new(GTK_ICON_SIZE_BUTTON, 0, 100, 1, NULL);
    if (strcmp(cls, "GtkVolumeButton") == 0) return gtk_volume_button_new();
    if (strcmp(cls, "GtkMenuBar") == 0) return gtk_menu_bar_new();
    if (strcmp(cls, "GtkMenu") == 0) return gtk_menu_new();
    if (strcmp(cls, "GtkMenuItem") == 0) return gtk_menu_item_new();
    if (strcmp(cls, "GtkCheckMenuItem") == 0) return gtk_check_menu_item_new();
    if (strcmp(cls, "GtkRadioMenuItem") == 0) return gtk_radio_menu_item_new(NULL);
    if (strcmp(cls, "GtkSeparatorMenuItem") == 0) return gtk_separator_menu_item_new();
    if (strcmp(cls, "GtkMenuButton") == 0) return gtk_menu_button_new();
    if (strcmp(cls, "GtkToolbar") == 0) return gtk_toolbar_new();
    if (strcmp(cls, "GtkToolButton") == 0) return gtk_tool_button_new(NULL, NULL);
    if (strcmp(cls, "GtkToggleToolButton") == 0) return gtk_toggle_tool_button_new();
    if (strcmp(cls, "GtkRadioToolButton") == 0) return gtk_radio_tool_button_new(NULL);
    if (strcmp(cls, "GtkSeparatorToolItem") == 0) return gtk_separator_tool_item_new();
    if (strcmp(cls, "GtkPopover") == 0) return gtk_popover_new(NULL);
    if (strcmp(cls, "GtkPopoverMenu") == 0) return gtk_popover_menu_new();
    if (strcmp(cls, "GtkFileChooserButton") == 0) return gtk_file_chooser_button_new("选择文件", GTK_FILE_CHOOSER_ACTION_OPEN);
    if (strcmp(cls, "GtkFileFilter") == 0) return NULL;
    return NULL;
}

/* ---------------- property application ---------------- */
static void builder_apply_property(GtkWidget *w, const char *name, const char *val) {
    if (!w || !name) return;
    if (strcmp(name, "title") == 0) {
        if (w->kind == OKGTK_KIND_WINDOW || w->kind == OKGTK_KIND_DIALOG) gtk_window_set_title((GtkWindow *)w, val);
    } else if (strcmp(name, "label") == 0) {
        if (w->kind == OKGTK_KIND_LABEL) gtk_label_set_text((GtkLabel *)w, val);
        else if (w->kind == OKGTK_KIND_BUTTON || w->kind == OKGTK_KIND_TOGGLE_BUTTON ||
                 w->kind == OKGTK_KIND_CHECK_BUTTON || w->kind == OKGTK_KIND_RADIO_BUTTON)
            gtk_button_set_label((GtkButton *)w, val);
        else if (w->kind == OKGTK_KIND_FRAME) gtk_frame_set_label((GtkFrame *)w, val);
        else if (w->kind == OKGTK_KIND_MENU_ITEM || w->kind == OKGTK_KIND_CHECK_MENU_ITEM ||
                 w->kind == OKGTK_KIND_RADIO_MENU_ITEM) {
            bset_str(&w->text, val);
            okgtk_request_redraw(w);
        } else if (w->kind == OKGTK_KIND_TOOL_BUTTON || w->kind == OKGTK_KIND_TOGGLE_TOOL_BUTTON ||
                   w->kind == OKGTK_KIND_MENU_TOOL_BUTTON || w->kind == OKGTK_KIND_TOGGLE_TOOL_BUTTON) {
            bset_str(&w->text, val);
        } else if (w->kind == OKGTK_KIND_EXPANDER) { bset_str(&w->text, val); }
        else if (w->kind == OKGTK_KIND_LINK_BUTTON) {
            /* GtkLinkButton label is the displayed text; uri set separately */
            bset_str(&w->text, val);
        } else {
            bset_str(&w->text, val);
        }
    } else if (strcmp(name, "text") == 0) {
        if (w->kind == OKGTK_KIND_ENTRY) gtk_entry_set_text((GtkEntry *)w, val);
        else if (w->kind == OKGTK_KIND_LABEL) gtk_label_set_text((GtkLabel *)w, val);
        else if (w->kind == OKGTK_KIND_BUTTON || w->kind == OKGTK_KIND_TOGGLE_BUTTON) gtk_button_set_label((GtkButton *)w, val);
        else if (w->kind == OKGTK_KIND_PROGRESS_BAR) gtk_progress_bar_set_text((GtkProgressBar *)w, val);
        else if (w->kind == OKGTK_KIND_TEXT_VIEW) {
            GtkTextBuffer *buf = gtk_text_view_get_buffer((GtkTextView *)w);
            if (buf) gtk_text_buffer_set_text(buf, val, -1);
        } else bset_str(&w->text, val);
    } else if (strcmp(name, "icon-name") == 0) {
        if (w->kind == OKGTK_KIND_IMAGE) gtk_image_set_from_icon_name((GtkImage *)w, val, GTK_ICON_SIZE_BUTTON);
        else if (w->kind == OKGTK_KIND_ENTRY) gtk_entry_set_icon_from_icon_name((GtkEntry *)w, GTK_ENTRY_ICON_PRIMARY, val);
        else bset_str(&w->icon_name, val);
    } else if (strcmp(name, "placeholder-text") == 0) {
        if (w->kind == OKGTK_KIND_ENTRY) gtk_entry_set_placeholder_text((GtkEntry *)w, val);
    } else if (strcmp(name, "default-width") == 0 || strcmp(name, "width-request") == 0) {
        int v = atoi(val);
        if (strcmp(name, "default-width") == 0) {
            if (w->kind == OKGTK_KIND_WINDOW || w->kind == OKGTK_KIND_DIALOG) w->default_w = v;
            else w->width_req = v;
        } else gtk_widget_set_size_request(w, v, w->height_req);
    } else if (strcmp(name, "default-height") == 0 || strcmp(name, "height-request") == 0) {
        int v = atoi(val);
        if (strcmp(name, "default-height") == 0) {
            if (w->kind == OKGTK_KIND_WINDOW || w->kind == OKGTK_KIND_DIALOG) w->default_h = v;
            else w->height_req = v;
        } else gtk_widget_set_size_request(w, w->width_req, v);
    } else if (strcmp(name, "margin-start") == 0) gtk_widget_set_margin_start(w, atoi(val));
    else if (strcmp(name, "margin-end") == 0) gtk_widget_set_margin_end(w, atoi(val));
    else if (strcmp(name, "margin-top") == 0) gtk_widget_set_margin_top(w, atoi(val));
    else if (strcmp(name, "margin-bottom") == 0) gtk_widget_set_margin_bottom(w, atoi(val));
    else if (strcmp(name, "margin") == 0) gtk_widget_set_margin_start(w, atoi(val)), gtk_widget_set_margin_end(w, atoi(val)),
             gtk_widget_set_margin_top(w, atoi(val)), gtk_widget_set_margin_bottom(w, atoi(val));
    else if (strcmp(name, "spacing") == 0) {
        if (w->kind == OKGTK_KIND_BOX) gtk_box_set_spacing((GtkBox *)w, atoi(val));
        else if (w->kind == OKGTK_KIND_GRID) gtk_grid_set_row_spacing((GtkGrid *)w, (guint)atoi(val));
        else if (w->kind == OKGTK_KIND_TOOLBAR) gtk_toolbar_set_style((GtkToolbar *)w, GTK_TOOLBAR_ICONS);
        else w->spacing = atoi(val);
    } else if (strcmp(name, "orientation") == 0) {
        w->orientation = (GtkOrientation)parse_enum_orient(val);
        if (w->kind == OKGTK_KIND_BOX) { /* box layout reads orientation */ }
        if (w->kind == OKGTK_KIND_SEPARATOR) { bset_str(&w->icon_name, val); }
        okgtk_request_redraw(w);
    } else if (strcmp(name, "active") == 0) {
        if (w->kind == OKGTK_KIND_TOGGLE_BUTTON || w->kind == OKGTK_KIND_CHECK_BUTTON || w->kind == OKGTK_KIND_RADIO_BUTTON)
            gtk_toggle_button_set_active((GtkToggleButton *)w, parse_bool(val));
        else if (w->kind == OKGTK_KIND_SWITCH) gtk_switch_set_active((GtkSwitch *)w, parse_bool(val));
        else if (w->kind == OKGTK_KIND_CHECK_MENU_ITEM) gtk_check_menu_item_set_active((GtkCheckMenuItem *)w, parse_bool(val));
        else if (w->kind == OKGTK_KIND_RADIO_MENU_ITEM) gtk_check_menu_item_set_active((GtkCheckMenuItem *)w, parse_bool(val));
        else w->active_flag = parse_bool(val);
    } else if (strcmp(name, "visible") == 0) gtk_widget_set_visible(w, parse_bool(val));
    else if (strcmp(name, "sensitive") == 0) gtk_widget_set_sensitive(w, parse_bool(val));
    else if (strcmp(name, "can-focus") == 0) gtk_widget_set_can_focus(w, parse_bool(val));
    else if (strcmp(name, "hexpand") == 0) w->hexpand = parse_bool(val);
    else if (strcmp(name, "vexpand") == 0) w->vexpand = parse_bool(val);
    else if (strcmp(name, "halign") == 0) w->halign = (GtkAlign)parse_enum_align(val);
    else if (strcmp(name, "valign") == 0) w->valign = (GtkAlign)parse_enum_align(val);
    else if (strcmp(name, "resizable") == 0) w->resizable = parse_bool(val);
    else if (strcmp(name, "decorated") == 0) w->decorated = parse_bool(val);
    else if (strcmp(name, "width-chars") == 0) { if (w->kind == OKGTK_KIND_ENTRY) gtk_entry_set_width_chars((GtkEntry *)w, atoi(val)); }
    else if (strcmp(name, "max-width-chars") == 0) { if (w->kind == OKGTK_KIND_LABEL) gtk_label_set_max_width_chars((GtkLabel *)w, atoi(val)); }
    else if (strcmp(name, "pixel-size") == 0) { if (w->kind == OKGTK_KIND_IMAGE) gtk_image_set_pixel_size((GtkImage *)w, atoi(val)); }
    else if (strcmp(name, "value") == 0) {
        if (w->kind == OKGTK_KIND_SCALE) gtk_range_set_value((GtkRange *)w, parse_double(val));
        else if (w->kind == OKGTK_KIND_SCALE_BUTTON || w->kind == OKGTK_KIND_VOLUME_BUTTON) gtk_scale_button_set_value((GtkScaleButton *)w, parse_double(val));
        else if (w->kind == OKGTK_KIND_SPIN_BUTTON) gtk_spin_button_set_value((GtkSpinButton *)w, parse_double(val));
        else w->fraction = parse_double(val);
    } else if (strcmp(name, "fraction") == 0) { if (w->kind == OKGTK_KIND_PROGRESS_BAR) gtk_progress_bar_set_fraction((GtkProgressBar *)w, parse_double(val)); }
    else if (strcmp(name, "xalign") == 0) { if (w->kind == OKGTK_KIND_LABEL) w->label_xalign = (float)parse_double(val); }
    else if (strcmp(name, "show-text") == 0) { if (w->kind == OKGTK_KIND_PROGRESS_BAR) w->show_text = parse_bool(val); }
    else if (strcmp(name, "use-underline") == 0) { w->active_flag = w->active_flag; }
    else if (strcmp(name, "homogeneous") == 0) { if (w->kind == OKGTK_KIND_BOX) gtk_box_set_homogeneous((GtkBox *)w, parse_bool(val)); }
    else if (strcmp(name, "column-spacing") == 0) { if (w->kind == OKGTK_KIND_GRID) gtk_grid_set_column_spacing((GtkGrid *)w, (guint)atoi(val)); }
    else if (strcmp(name, "row-spacing") == 0) { if (w->kind == OKGTK_KIND_GRID) gtk_grid_set_row_spacing((GtkGrid *)w, (guint)atoi(val)); }
    else if (strcmp(name, "column-homogeneous") == 0) { if (w->kind == OKGTK_KIND_GRID) gtk_grid_set_column_homogeneous((GtkGrid *)w, parse_bool(val)); }
    else if (strcmp(name, "row-homogeneous") == 0) { if (w->kind == OKGTK_KIND_GRID) gtk_grid_set_row_homogeneous((GtkGrid *)w, parse_bool(val)); }
    else if (strcmp(name, "position") == 0) {
        if (w->kind == OKGTK_KIND_PANED) gtk_paned_set_position((GtkPaned *)w, atoi(val));
        else if (w->kind == OKGTK_KIND_NOTEBOOK) gtk_notebook_set_current_page((GtkNotebook *)w, atoi(val));
    } else if (strcmp(name, "uris") == 0 || strcmp(name, "uri") == 0) {
        if (w->kind == OKGTK_KIND_LINK_BUTTON) gtk_link_button_set_uri((GtkLinkButton *)w, val);
    } else if (strcmp(name, "font") == 0) {
        if (w->kind == OKGTK_KIND_FONT_BUTTON) gtk_font_button_set_font_name((GtkFontButton *)w, val);
    } else if (strcmp(name, "adjustment") == 0 || strcmp(name, "has-tooltip") == 0 ||
               strcmp(name, "can-default") == 0 || strcmp(name, "receives-default") == 0 ||
               strcmp(name, "focus-on-click") == 0 || strcmp(name, "relief") == 0 ||
               strcmp(name, "shadow-type") == 0 || strcmp(name, "border-width") == 0) {
        /* accepted and ignored */
    } else if (strcmp(name, "tooltip-text") == 0) {
        gtk_widget_set_tooltip_text(w, val);
    } else if (strcmp(name, "wrap") == 0) {
        if (w->kind == OKGTK_KIND_LABEL) gtk_label_set_line_wrap((GtkLabel *)w, parse_bool(val));
    } else if (strcmp(name, "selectable") == 0) {
        if (w->kind == OKGTK_KIND_LABEL) gtk_label_set_selectable((GtkLabel *)w, parse_bool(val));
    } else if (strcmp(name, "justify") == 0) {
        if (w->kind == OKGTK_KIND_LABEL) {
            int j = GTK_JUSTIFY_LEFT;
            if (strcmp(val, "center") == 0) j = GTK_JUSTIFY_CENTER;
            else if (strcmp(val, "right") == 0) j = GTK_JUSTIFY_RIGHT;
            gtk_label_set_justify((GtkLabel *)w, (GtkJustification)j);
        }
    } else if (strcmp(name, "editable") == 0) {
        if (w->kind == OKGTK_KIND_ENTRY) gtk_editable_set_editable((GtkEditable *)w, parse_bool(val));
        else if (w->kind == OKGTK_KIND_TEXT_VIEW) gtk_text_view_set_editable((GtkTextView *)w, parse_bool(val));
    } else if (strcmp(name, "name") == 0) {
        if (w->kind == OKGTK_KIND_STACK) gtk_widget_set_name(w, val);
    } else if (strcmp(name, "transition-type") == 0) {
        /* accepted and ignored */
    } else {
        /* unknown property is ignored in this lightweight subset */
    }
}

static void builder_apply_packing(GtkWidget *parent, GtkWidget *child,
                                  int expand, int fill, int padding, int pack_type,
                                  int left, int top, int width, int height) {
    if (!parent || !child) return;
    if (parent->kind == OKGTK_KIND_BOX) {
        if (pack_type == 2) gtk_box_pack_end((GtkBox *)parent, child, expand, fill, (guint)padding);
        else gtk_box_pack_start((GtkBox *)parent, child, expand, fill, (guint)padding);
    } else if (parent->kind == OKGTK_KIND_GRID) {
        gtk_grid_attach((GtkGrid *)parent, child, left, top, width > 0 ? width : 1, height > 0 ? height : 1);
    } else if (parent->kind == OKGTK_KIND_PANED) {
        if (pack_type == 2) gtk_paned_pack2((GtkPaned *)parent, child, TRUE, TRUE);
        else gtk_paned_pack1((GtkPaned *)parent, child, TRUE, TRUE);
    } else if (parent->kind == OKGTK_KIND_NOTEBOOK) {
        gtk_notebook_append_page((GtkNotebook *)parent, child, NULL);
        g_object_set_data((GObject *)parent, "__builder_last_page", child);
    } else if (parent->kind == OKGTK_KIND_HEADERBAR) {
        if (pack_type == 2) gtk_header_bar_pack_end((GtkHeaderBar *)parent, child);
        else gtk_header_bar_pack_start((GtkHeaderBar *)parent, child);
    } else if (parent->kind == OKGTK_KIND_STACK) {
        const char *nm = g_object_get_data((GObject *)child, "builder-id");
        gtk_stack_add_named((GtkStack *)parent, child, nm ? nm : "page");
    } else if (parent->kind == OKGTK_KIND_TOOLBAR) {
        if (child->kind == OKGTK_KIND_TOOL_BUTTON || child->kind == OKGTK_KIND_TOGGLE_TOOL_BUTTON ||
            child->kind == OKGTK_KIND_SEPARATOR_TOOL_ITEM || child->kind == OKGTK_KIND_TOOL_ITEM) {
            gtk_toolbar_insert((GtkToolbar *)parent, (GtkToolItem *)child, -1);
        } else {
            gtk_toolbar_insert((GtkToolbar *)parent, gtk_tool_item_new(), -1);
        }
    } else if (parent->kind == OKGTK_KIND_COMBO_BOX_TEXT && child->kind == OKGTK_KIND_LABEL) {
        gtk_combo_box_text_append_text(GTK_COMBO_BOX_TEXT(parent), child->text ? child->text : "");
    } else if (parent->kind == OKGTK_KIND_FLOW_BOX) {
        gtk_container_add(GTK_CONTAINER(parent), child);
    } else {
        gtk_container_add(GTK_CONTAINER(parent), child);
    }
}

static GtkWidget *parse_object(BP *p, GtkBuilder *b, const char *tag);

/* parse <child ...> ... </child> and attach to parent */
static void parse_child(BP *p, GtkBuilder *b, GtkWidget *parent, const char *child_type_open) {
    int selfclose = 0;
    (void)child_type_open;
    char ctype[64] = "";
    tag_attr(child_type_open, "type", ctype, sizeof(ctype));
    GtkWidget *child = NULL;
    int expand = 0, fill = 1, padding = 0, pack_type = 0;
    int left = 0, top = 0, width = 1, height = 1;
    for (;;) {
        bp_skip_ws(p);
        if (p->i >= p->n) break;
        if (bp_starts(p, "</child")) {
            char *t = bp_read_tag(p, &selfclose, &selfclose); g_free(t); break;
        }
        char *tag = bp_read_tag(p, &selfclose, &selfclose);
        (void)selfclose;
        if (!tag) break;
        char *nm = tag_name(tag);
        if (strcmp(nm, "object") == 0) {
            child = parse_object(p, b, tag);
        } else if (strcmp(nm, "packing") == 0) {
            /* parse property list until </packing> */
            for (;;) {
                bp_skip_ws(p);
                if (bp_starts(p, "</packing")) { char *t = bp_read_tag(p, &selfclose, &selfclose); g_free(t); break; }
                char *pt = bp_read_tag(p, &selfclose, &selfclose);
                if (!pt) break;
                char *pn = tag_name(pt);
                if (strcmp(pn, "property") == 0) {
                    char pname[64] = "";
                    tag_attr(pt, "name", pname, sizeof(pname));
                    char *pval = bp_read_text_until(p, "property");
                    if (strcmp(pname, "expand") == 0) expand = parse_bool(pval);
                    else if (strcmp(pname, "fill") == 0) fill = parse_bool(pval);
                    else if (strcmp(pname, "padding") == 0) padding = atoi(pval);
                    else if (strcmp(pname, "pack-type") == 0) pack_type = (strcmp(pval, "end") == 0) ? 2 : 0;
                    else if (strcmp(pname, "position") == 0) pack_type = (strcmp(pval, "end") == 0) ? 2 : 0;
                    else if (strcmp(pname, "left-attach") == 0) left = atoi(pval);
                    else if (strcmp(pname, "top-attach") == 0) top = atoi(pval);
                    else if (strcmp(pname, "width") == 0) width = atoi(pval);
                    else if (strcmp(pname, "height") == 0) height = atoi(pval);
                    else if (strcmp(pname, "type") == 0) { /* packing type */ }
                    g_free(pval);
                }
                g_free(pn);
                g_free(pt);
            }
        } else if (strcmp(nm, "placeholder") == 0) {
            /* skip until </placeholder> */
            for (;;) {
                bp_skip_ws(p);
                if (bp_starts(p, "</placeholder")) { char *t = bp_read_tag(p, &selfclose, &selfclose); g_free(t); break; }
                char *st = bp_read_tag(p, &selfclose, &selfclose);
                if (!st) break;
                char *sn = tag_name(st);
                if (strcmp(sn, "object") == 0) {
                    GtkWidget *dummy = parse_object(p, b, st);
                    (void)dummy;
                }
                g_free(sn); g_free(st);
            }
        }
        g_free(nm);
        g_free(tag);
    }
    if (!child) return;
    if (parent->kind == OKGTK_KIND_NOTEBOOK && strcmp(ctype, "tab") == 0) {
        GtkWidget *last = g_object_get_data((GObject *)parent, "__builder_last_page");
        const char *lab = child->text;
        if (lab && last) gtk_notebook_set_tab_label_text((GtkNotebook *)parent, last, lab);
        return;
    }
    if (parent->kind == OKGTK_KIND_STACK && strcmp(ctype, "title") == 0) return;
    if (parent->kind == OKGTK_KIND_COMBO_BOX_TEXT) {
        if (child->kind == OKGTK_KIND_LABEL) {
            gtk_combo_box_text_append_text(GTK_COMBO_BOX_TEXT(parent), child->text ? child->text : "");
            return;
        }
    }
    builder_apply_packing(parent, child, expand, fill, padding, pack_type, left, top, width, height);
}

static GtkWidget *parse_object(BP *p, GtkBuilder *b, const char *open_tag) {
    char cls[128] = "", id[128] = "";
    tag_attr(open_tag, "class", cls, sizeof(cls));
    tag_attr(open_tag, "id", id, sizeof(id));
    GtkWidget *w = builder_create_widget(cls);
    if (!w) return NULL;
    if (id[0]) builder_add_object(b, id, w);
    builder_record_pending(b, w, cls, id);
    for (;;) {
        bp_skip_ws(p);
        if (p->i >= p->n) break;
        if (bp_starts(p, "</object")) {
            int cl = 0, sc = 0;
            char *t = bp_read_tag(p, &cl, &sc);
            g_free(t);
            break;
        }
        int selfclose = 0;
        char *tag = bp_read_tag(p, &selfclose, &selfclose);
        if (!tag) break;
        if (tag[0] == 0) { g_free(tag); continue; }
        char *nm = tag_name(tag);
        if (strcmp(nm, "property") == 0) {
            char pname[96] = "";
            tag_attr(tag, "name", pname, sizeof(pname));
            char *val = bp_read_text_until(p, "property");
            builder_apply_property(w, pname, val);
            g_free(val);
        } else if (strcmp(nm, "child") == 0) {
            parse_child(p, b, w, tag);
        } else if (strcmp(nm, "signal") == 0) {
            char sname[96] = "", handler[128] = "", obj[128] = "";
            char after[16] = "", swapped[16] = "";
            tag_attr(tag, "name", sname, sizeof(sname));
            tag_attr(tag, "handler", handler, sizeof(handler));
            tag_attr(tag, "object", obj, sizeof(obj));
            tag_attr(tag, "after", after, sizeof(after));
            tag_attr(tag, "swapped", swapped, sizeof(swapped));
            builder_add_signal(b, id, sname, handler, obj, parse_bool(after), parse_bool(swapped));
        } else if (strcmp(nm, "items") == 0) {
            /* GtkComboBoxText <items><item>text</item></items> */
            if (w->kind == OKGTK_KIND_COMBO_BOX_TEXT) {
                for (;;) {
                    bp_skip_ws(p);
                    if (bp_starts(p, "</items")) { int cl=0,sc=0; char *t=bp_read_tag(p,&cl,&sc); g_free(t); break; }
                    char *it = bp_read_tag(p, &selfclose, &selfclose);
                    if (!it) break;
                    char *in = tag_name(it);
                    if (strcmp(in, "item") == 0) {
                        char *txt = bp_read_text_until(p, "item");
                        if (txt[0]) gtk_combo_box_text_append_text(GTK_COMBO_BOX_TEXT(w), txt);
                        g_free(txt);
                    }
                    g_free(in); g_free(it);
                }
            }
        } else if (strcmp(nm, "accessibility") == 0 || strcmp(nm, "attributes") == 0) {
            /* skip block */
            char close[96];
            g_snprintf(close, sizeof(close), "</%s", nm);
            while (p->i < p->n && !bp_starts(p, close)) {
                char *t = bp_read_tag(p, &selfclose, &selfclose);
                if (!t) break;
                g_free(t);
            }
            if (bp_starts(p, close)) { int cl=0,sc=0; char *t=bp_read_tag(p,&cl,&sc); g_free(t); }
        } else if (strcmp(nm, "style") == 0) {
            /* <style><class name="..."/></style> or <class name="..."/> */
            if (!(tag[strlen(tag) - 1] == '/')) {
                while (p->i < p->n && !bp_starts(p, "</style")) {
                    char *t = bp_read_tag(p, &selfclose, &selfclose);
                    if (!t) break;
                    g_free(t);
                }
                if (bp_starts(p, "</style")) { int cl=0,sc=0; char *t=bp_read_tag(p,&cl,&sc); g_free(t); }
            }
            char cname[64] = "";
            if (tag_attr(tag, "name", cname, sizeof(cname)) && cname[0]) gtk_style_context_add_class(gtk_widget_get_style_context(w), cname);
        } else if (strcmp(nm, "class") == 0) {
            char cname[64] = "";
            if (tag_attr(tag, "name", cname, sizeof(cname)) && cname[0]) gtk_style_context_add_class(gtk_widget_get_style_context(w), cname);
        }
        g_free(nm);
        g_free(tag);
    }
    return w;
}

static int builder_parse(GtkBuilder *b, const char *data, size_t len) {
    if (!b || !data) return 0;
    BP p = { data, 0, len };
    int selfclose = 0;
    for (;;) {
        bp_skip_ws(&p);
        if (p.i >= p.n) break;
        if (!bp_starts(&p, "<")) { p.i++; continue; }
        int closing = 0;
        char *tag = bp_read_tag(&p, &closing, &selfclose);
        if (!tag) break;
        if (closing || tag[0] == 0) { g_free(tag); continue; }
        char *nm = tag_name(tag);
        if (strcmp(nm, "object") == 0) {
            if (selfclose) { /* empty object */ }
            else parse_object(&p, b, tag);
        } else if (strcmp(nm, "interface") == 0 || strcmp(nm, "template") == 0 || strcmp(nm, "requires") == 0) {
            /* opening wrapper, keep scanning */
        }
        g_free(nm);
        g_free(tag);
    }
    return b->n_objects;
}

static char *read_whole_file(const char *path, size_t *out_len) {
    FILE *f = fopen(path, "rb");
    if (!f) return NULL;
    fseek(f, 0, SEEK_END);
    long sz = ftell(f);
    fseek(f, 0, SEEK_SET);
    if (sz < 0) { fclose(f); return NULL; }
    char *buf = g_malloc((size_t)sz + 1);
    size_t rd = fread(buf, 1, (size_t)sz, f);
    buf[rd] = 0;
    fclose(f);
    if (out_len) *out_len = rd;
    return buf;
}

static void builder_set_error(GError **error, const char *msg) {
    if (!error) return;
    GError *e = g_malloc0(sizeof(GError));
    e->domain = 1;
    e->code = 4;
    e->message = g_strdup(msg ? msg : "builder parse error");
    *error = e;
}

/* ---------------- public API ---------------- */
GType gtk_builder_get_type(void) { return GTK_TYPE_BUILDER; }
GQuark gtk_builder_error_quark(void) { return 1; }
GtkBuilder *gtk_builder_new(void) { return builder_alloc(); }

guint gtk_builder_add_from_string(GtkBuilder *builder, const gchar *buffer, gssize length, GError **error) {
    (void)error;
    if (!builder || !buffer) return 0;
    size_t len = length < 0 ? strlen(buffer) : (size_t)length;
    int before = builder->n_objects;
    builder_parse(builder, buffer, len);
    return (guint)(builder->n_objects - before);
}
guint gtk_builder_add_from_file(GtkBuilder *builder, const gchar *filename, GError **error) {
    if (!builder || !filename) return 0;
    size_t len = 0;
    char *buf = read_whole_file(filename, &len);
    if (!buf) { builder_set_error(error, "cannot open builder file"); return 0; }
    guint r = gtk_builder_add_from_string(builder, buf, (gssize)len, error);
    g_free(buf);
    return r;
}
guint gtk_builder_add_from_resource(GtkBuilder *builder, const gchar *resource_path, GError **error) {
    if (!builder || !resource_path) return 0;
    const char *p = strstr(resource_path, "/ui/");
    if (p) p++;
    else p = resource_path;
    return gtk_builder_add_from_file(builder, p, error);
}
guint gtk_builder_add_objects_from_string(GtkBuilder *builder, const gchar *buffer, gssize length,
                                          const gchar **object_ids, GError **error) {
    (void)object_ids;
    return gtk_builder_add_from_string(builder, buffer, length, error);
}
guint gtk_builder_add_objects_from_file(GtkBuilder *builder, const gchar *filename,
                                        const gchar **object_ids, GError **error) {
    (void)object_ids;
    return gtk_builder_add_from_file(builder, filename, error);
}
guint gtk_builder_add_objects_from_resource(GtkBuilder *builder, const gchar *resource_path,
                                            const gchar **object_ids, GError **error) {
    (void)object_ids;
    return gtk_builder_add_from_resource(builder, resource_path, error);
}
GtkBuilder *gtk_builder_new_from_string(const gchar *string, gssize length) {
    GtkBuilder *b = gtk_builder_new();
    gtk_builder_add_from_string(b, string, length, NULL);
    return b;
}
GtkBuilder *gtk_builder_new_from_file(const gchar *filename) {
    GtkBuilder *b = gtk_builder_new();
    gtk_builder_add_from_file(b, filename, NULL);
    return b;
}
GtkBuilder *gtk_builder_new_from_resource(const gchar *resource_path) {
    GtkBuilder *b = gtk_builder_new();
    gtk_builder_add_from_resource(b, resource_path, NULL);
    return b;
}
GObject *gtk_builder_get_object(GtkBuilder *builder, const gchar *name) {
    if (!builder || !name) return NULL;
    for (int i = 0; i < builder->n_objects; i++)
        if (strcmp(builder->objects[i].id, name) == 0) return (GObject *)builder->objects[i].widget;
    return NULL;
}
GSList *gtk_builder_get_objects(GtkBuilder *builder) {
    GSList *l = NULL;
    if (!builder) return NULL;
    for (int i = 0; i < builder->n_objects; i++)
        l = g_slist_append(l, builder->objects[i].widget);
    return l;
}
void gtk_builder_expose_object(GtkBuilder *builder, const gchar *name, GObject *object) {
    if (builder && object) builder_add_object(builder, name, (GtkWidget *)object);
}
void gtk_builder_set_translation_domain(GtkBuilder *builder, const gchar *domain) {
    if (builder) bset_str(&builder->translation_domain, domain ? domain : "");
}
const gchar *gtk_builder_get_translation_domain(GtkBuilder *builder) {
    return (builder && builder->translation_domain) ? builder->translation_domain : NULL;
}
void gtk_builder_set_application(GtkBuilder *builder, GtkApplication *application) {
    if (builder) builder->app = application;
}
GtkApplication *gtk_builder_get_application(GtkBuilder *builder) {
    return builder ? builder->app : NULL;
}

GType gtk_builder_get_type_from_name(GtkBuilder *builder, const char *type_name) {
    (void)builder;
    if (!type_name) return 0;
    if (strcmp(type_name, "GtkWindow") == 0 || strcmp(type_name, "GtkApplicationWindow") == 0) return GTK_TYPE_WINDOW;
    if (strcmp(type_name, "GtkButton") == 0) return GTK_TYPE_BUTTON;
    if (strcmp(type_name, "GtkToggleButton") == 0) return GTK_TYPE_TOGGLE_BUTTON;
    if (strcmp(type_name, "GtkCheckButton") == 0) return GTK_TYPE_CHECK_BUTTON;
    if (strcmp(type_name, "GtkRadioButton") == 0) return GTK_TYPE_RADIO_BUTTON;
    if (strcmp(type_name, "GtkLabel") == 0) return GTK_TYPE_LABEL;
    if (strcmp(type_name, "GtkEntry") == 0) return GTK_TYPE_ENTRY;
    if (strcmp(type_name, "GtkBox") == 0 || strcmp(type_name, "GtkHBox") == 0 || strcmp(type_name, "GtkVBox") == 0) return GTK_TYPE_BOX;
    if (strcmp(type_name, "GtkGrid") == 0) return GTK_TYPE_GRID;
    if (strcmp(type_name, "GtkFixed") == 0 || strcmp(type_name, "GtkLayout") == 0) return GTK_TYPE_FIXED;
    if (strcmp(type_name, "GtkFrame") == 0) return GTK_TYPE_FRAME;
    if (strcmp(type_name, "GtkSeparator") == 0) return GTK_TYPE_SEPARATOR;
    if (strcmp(type_name, "GtkSwitch") == 0) return GTK_TYPE_SWITCH;
    if (strcmp(type_name, "GtkProgressBar") == 0) return GTK_TYPE_PROGRESS_BAR;
    if (strcmp(type_name, "GtkScale") == 0) return GTK_TYPE_SCALE;
    if (strcmp(type_name, "GtkNotebook") == 0) return GTK_TYPE_NOTEBOOK;
    if (strcmp(type_name, "GtkComboBoxText") == 0) return GTK_TYPE_COMBO_BOX_TEXT;
    if (strcmp(type_name, "GtkScrolledWindow") == 0) return GTK_TYPE_SCROLLED_WINDOW;
    if (strcmp(type_name, "GtkImage") == 0) return GTK_TYPE_IMAGE;
    if (strcmp(type_name, "GtkDialog") == 0) return GTK_TYPE_DIALOG;
    if (strcmp(type_name, "GtkTextView") == 0) return GTK_TYPE_TEXT_VIEW;
    if (strcmp(type_name, "GtkTreeView") == 0) return GTK_TYPE_TREE_VIEW;
    if (strcmp(type_name, "GtkMenuBar") == 0) return GTK_TYPE_MENU_BAR;
    if (strcmp(type_name, "GtkMenu") == 0) return GTK_TYPE_MENU;
    if (strcmp(type_name, "GtkMenuItem") == 0) return GTK_TYPE_MENU_ITEM;
    if (strcmp(type_name, "GtkMenuButton") == 0) return GTK_TYPE_MENU_BUTTON;
    if (strcmp(type_name, "GtkToolbar") == 0) return GTK_TYPE_TOOLBAR;
    if (strcmp(type_name, "GtkDrawingArea") == 0) return GTK_TYPE_DRAWING_AREA;
    if (strcmp(type_name, "GtkPopover") == 0) return GTK_TYPE_POPOVER;
    if (strcmp(type_name, "GtkCalendar") == 0) return GTK_TYPE_CALENDAR;
    if (strcmp(type_name, "GtkColorButton") == 0) return GTK_TYPE_COLOR_BUTTON;
    if (strcmp(type_name, "GtkFontButton") == 0) return GTK_TYPE_FONT_BUTTON;
    if (strcmp(type_name, "GtkLinkButton") == 0) return GTK_TYPE_LINK_BUTTON;
    if (strcmp(type_name, "GtkEventBox") == 0) return GTK_TYPE_EVENT_BOX;
    if (strcmp(type_name, "GtkViewport") == 0) return GTK_TYPE_VIEWPORT;
    if (strcmp(type_name, "GtkArrow") == 0) return GTK_TYPE_ARROW;
    if (strcmp(type_name, "GtkScaleButton") == 0) return GTK_TYPE_SCALE_BUTTON;
    if (strcmp(type_name, "GtkVolumeButton") == 0) return GTK_TYPE_VOLUME_BUTTON;
    if (strcmp(type_name, "GtkAboutDialog") == 0) return GTK_TYPE_ABOUT_DIALOG;
    if (strcmp(type_name, "GtkFileChooserButton") == 0) return GTK_TYPE_FILE_CHOOSER_BUTTON;
    return 0;
}

void gtk_builder_add_callback_symbol(GtkBuilder *builder, const gchar *callback_name, GCallback callback_symbol) {
    if (!builder || !callback_name) return;
    for (int i = 0; i < builder->n_symbols; i++) {
        if (strcmp(builder->symbols[i].name, callback_name) == 0) {
            builder->symbols[i].callback = callback_symbol;
            return;
        }
    }
    if (builder->n_symbols == builder->cap_symbols) {
        builder->cap_symbols = builder->cap_symbols ? builder->cap_symbols * 2 : 8;
        builder->symbols = g_realloc(builder->symbols, sizeof(BuilderSymbol) * (size_t)builder->cap_symbols);
    }
    builder->symbols[builder->n_symbols].name = g_strdup(callback_name);
    builder->symbols[builder->n_symbols].callback = callback_symbol;
    builder->n_symbols++;
}
void gtk_builder_add_callback_symbols(GtkBuilder *builder, const gchar *first_callback_name,
                                      GCallback first_callback_symbol, ...) {
    va_list ap;
    va_start(ap, first_callback_symbol);
    const char *name = first_callback_name;
    GCallback cb = first_callback_symbol;
    while (name) {
        gtk_builder_add_callback_symbol(builder, name, cb);
        name = va_arg(ap, const char *);
        if (!name) break;
        cb = va_arg(ap, GCallback);
    }
    va_end(ap);
}
GCallback gtk_builder_lookup_callback_symbol(GtkBuilder *builder, const gchar *callback_name) {
    if (!builder || !callback_name) return NULL;
    for (int i = 0; i < builder->n_symbols; i++)
        if (strcmp(builder->symbols[i].name, callback_name) == 0) return builder->symbols[i].callback;
    return NULL;
}
void gtk_builder_connect_signals_full(GtkBuilder *builder, GtkBuilderConnectFunc func, gpointer user_data) {
    if (!builder || !func) return;
    for (int i = 0; i < builder->n_signals; i++) {
        BuilderSignal *s = &builder->signals[i];
        GtkWidget *obj = (GtkWidget *)gtk_builder_get_object(builder, s->object_id);
        if (!obj) continue;
        GObject *co = NULL;
        if (s->connect_object_id[0]) co = gtk_builder_get_object(builder, s->connect_object_id);
        GConnectFlags flags = 0;
        if (s->after) flags |= G_CONNECT_AFTER;
        if (s->swapped) flags |= G_CONNECT_SWAPPED;
        func(builder, (GObject *)obj, s->signal_name, s->handler_name, co, flags, user_data);
    }
}

void gtk_builder_connect_signals(GtkBuilder *builder, gpointer user_data) {
    if (!builder) return;
    for (int i = 0; i < builder->n_signals; i++) {
        BuilderSignal *s = &builder->signals[i];
        GtkWidget *obj = (GtkWidget *)gtk_builder_get_object(builder, s->object_id);
        if (!obj) continue;
        GObject *co = NULL;
        if (s->connect_object_id[0]) co = gtk_builder_get_object(builder, s->connect_object_id);
        GCallback cb = gtk_builder_lookup_callback_symbol(builder, s->handler_name);
        if (!cb) continue;
        g_signal_connect_data((GObject *)obj, s->signal_name, cb, co ? (gpointer)co : user_data, NULL,
                              (GConnectFlags)((s->after ? G_CONNECT_AFTER : 0) | (s->swapped ? G_CONNECT_SWAPPED : 0)));
    }
}
gboolean gtk_builder_value_from_string(GtkBuilder *builder, GParamSpec *pspec, const gchar *string, GValue *value, GError **error) {
    (void)builder; (void)pspec; (void)string; (void)value; (void)error;
    return FALSE;
}
gboolean gtk_builder_value_from_string_type(GtkBuilder *builder, GType type, const gchar *string, GValue *value, GError **error) {
    (void)builder; (void)type; (void)string; (void)error;
    if (value) value->g_type = G_TYPE_STRING;
    return FALSE;
}
guint gtk_builder_extend_with_template(GtkBuilder *builder, GtkWidget *widget, GType template_type,
                                       const gchar *buffer, gssize length, GError **error) {
    (void)widget; (void)template_type;
    return gtk_builder_add_from_string(builder, buffer, length, error);
}
