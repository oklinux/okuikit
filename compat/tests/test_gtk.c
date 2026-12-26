/* test_gtk.c — headless unit tests for the okuikit GTK3 compatibility layer */
#include "gtk_internal.h"
#include <stdio.h>
#include <string.h>
#include <math.h>

static int g_checks = 0;
static int g_fail = 0;
#define CHECK(cond, msg) do { \
    g_checks++; \
    if (!(cond)) { g_fail++; fprintf(stderr, "FAIL: %s (%s:%d)\n", msg, __FILE__, __LINE__); } \
} while (0)

static void test_glib_basics(void) {
    gchar *s = g_strdup_printf("okuikit-%d-%s", 3, "gtk");
    CHECK(strcmp(s, "okuikit-3-gtk") == 0, "g_strdup_printf");
    g_free(s);

    gchar *raw = g_strdup("  hello world  ");
    gchar *stripped = g_strstrip(raw);
    CHECK(strcmp(stripped, "hello world") == 0, "g_strstrip");
    g_free(raw);

    gchar **parts = g_strsplit("a,b,,c", ",", -1);
    CHECK(parts && parts[0] && strcmp(parts[0], "a") == 0, "g_strsplit[0]");
    CHECK(parts[1] && strcmp(parts[1], "b") == 0, "g_strsplit[1]");
    CHECK(parts[2] && parts[2][0] == 0, "g_strsplit[2] empty");
    CHECK(parts[3] && strcmp(parts[3], "c") == 0, "g_strsplit[3]");
    CHECK(parts[4] == NULL, "g_strsplit terminator");
    gchar *joined = g_strjoinv("|", parts);
    CHECK(strcmp(joined, "a|b||c") == 0, "g_strjoinv");
    g_free(joined);
    g_strfreev(parts);

    GString *gs = g_string_new("x");
    g_string_append(gs, "yz");
    g_string_append_printf(gs, "%d", 7);
    g_string_append_unichar(gs, 0x4E2D);
    CHECK(gs->len == 4 + 3, "GString length with unicode");
    CHECK(strncmp(gs->str, "xyz7", 4) == 0, "GString content");
    gchar *gsout = g_string_free(gs, FALSE);
    g_free(gsout);

    GList *list = NULL;
    list = g_list_append(list, (gpointer)"one");
    list = g_list_append(list, (gpointer)"two");
    list = g_list_prepend(list, (gpointer)"zero");
    CHECK(g_list_length(list) == 3, "GList length");
    CHECK(strcmp((char *)g_list_nth_data(list, 1), "one") == 0, "GList nth_data");
    list = g_list_reverse(list);
    CHECK(strcmp((char *)g_list_nth_data(list, 0), "two") == 0, "GList reverse");
    list = g_list_remove(list, "one");
    CHECK(g_list_length(list) == 2, "GList remove");
    g_list_free(list);

    GHashTable *ht = g_hash_table_new_full(g_str_hash, g_str_equal, g_free, g_free);
    g_hash_table_insert(ht, g_strdup("k1"), g_strdup("v1"));
    g_hash_table_insert(ht, g_strdup("k2"), g_strdup("v2"));
    CHECK(g_hash_table_size(ht) == 2, "GHashTable size");
    CHECK(strcmp((char *)g_hash_table_lookup(ht, "k2"), "v2") == 0, "GHashTable lookup");
    CHECK(g_hash_table_contains(ht, "k1"), "GHashTable contains");
    g_hash_table_remove(ht, "k1");
    CHECK(!g_hash_table_contains(ht, "k1"), "GHashTable remove");
    g_hash_table_destroy(ht);

    GPtrArray *pa = g_ptr_array_new();
    g_ptr_array_add(pa, (gpointer)"a");
    g_ptr_array_add(pa, (gpointer)"b");
    CHECK(g_ptr_array_len(pa) == 2, "GPtrArray len");
    CHECK(strcmp((char *)g_ptr_array_index(pa, 1), "b") == 0, "GPtrArray index");
    g_ptr_array_free(pa, TRUE);

    CHECK(g_utf8_strlen("中文ab", -1) == 4, "g_utf8_strlen");
}

static int g_idle_hits = 0;
static gboolean idle_cb(gpointer data) {
    (void)data;
    g_idle_hits++;
    return g_idle_hits < 2 ? TRUE : FALSE;
}
static void test_glib_timers(void) {
    g_idle_hits = 0;
    guint id = g_idle_add(idle_cb, NULL);
    CHECK(id != 0, "g_idle_add returns id");
    okgtk_run_timers();
    CHECK(g_idle_hits == 1, "idle first run");
    okgtk_run_timers();
    CHECK(g_idle_hits == 2, "idle second run");
    okgtk_run_timers();
    CHECK(g_idle_hits == 2, "idle removed after FALSE");
    CHECK(!g_source_remove(id), "g_source_remove on removed id returns FALSE");
}

static int g_click_count = 0;
static int g_notify_count = 0;
static int g_toggled_count = 0;
static void on_click(GtkButton *b, gpointer data) { (void)b; (void)data; g_click_count++; }
static void on_swapped(gpointer data) { (*(int *)data)++; }
static void on_toggled(GtkToggleButton *b, gpointer data) { (void)b; (void)data; g_toggled_count++; }
static void on_notify_active(GObject *o, GParamSpec *ps, gpointer data) {
    (void)o; (void)ps; (void)data; g_notify_count++;
}
static void test_gobject_signals(void) {
    GtkWidget *label = g_object_new(GTK_TYPE_LABEL, "label", "hello", NULL);
    CHECK(label != NULL && label->kind == OKGTK_KIND_LABEL, "g_object_new label");
    gchar *txt = NULL;
    g_object_get(label, "label", &txt, NULL);
    CHECK(txt && strcmp(txt, "hello") == 0, "g_object_get label");
    g_free(txt);
    g_object_set(label, "label", "world", NULL);
    CHECK(strcmp(gtk_label_get_text(GTK_LABEL(label)), "world") == 0, "g_object_set label");
    g_object_unref(label);

    GtkWidget *btn = gtk_button_new_with_label("ok");
    g_click_count = 0;
    gulong id = g_signal_connect(btn, "clicked", G_CALLBACK(on_click), NULL);
    g_signal_emit_by_name(btn, "clicked");
    CHECK(g_click_count == 1, "clicked signal normal");
    g_signal_handler_disconnect(btn, id);
    g_signal_emit_by_name(btn, "clicked");
    CHECK(g_click_count == 1, "clicked signal disconnected");
    CHECK(!g_signal_handler_is_connected(btn, id), "handler_is_connected false");
    int swapped_hits = 0;
    g_signal_connect_swapped(btn, "clicked", G_CALLBACK(on_swapped), &swapped_hits);
    g_signal_emit_by_name(btn, "clicked");
    CHECK(swapped_hits == 1, "clicked signal swapped");
    g_object_unref(btn);

    GtkWidget *tb = gtk_toggle_button_new_with_label("t");
    g_toggled_count = g_notify_count = 0;
    g_signal_connect(tb, "toggled", G_CALLBACK(on_toggled), NULL);
    g_signal_connect(tb, "notify::active", G_CALLBACK(on_notify_active), NULL);
    gtk_toggle_button_set_active(GTK_TOGGLE_BUTTON(tb), TRUE);
    CHECK(g_toggled_count == 1 && g_notify_count == 1, "toggle emits toggled + notify::active");
    CHECK(gtk_toggle_button_get_active(GTK_TOGGLE_BUTTON(tb)), "toggle active TRUE");
    gtk_toggle_button_set_active(GTK_TOGGLE_BUTTON(tb), TRUE);
    CHECK(g_toggled_count == 1, "toggle set same value is no-op");
    g_object_unref(tb);
}

static void test_widgets_basic(void) {
    GtkWidget *win = gtk_window_new(GTK_WINDOW_TOPLEVEL);
    gtk_window_set_title(GTK_WINDOW(win), "Test Window");
    gtk_window_set_default_size(GTK_WINDOW(win), 640, 480);
    CHECK(strcmp(gtk_window_get_title(GTK_WINDOW(win)), "Test Window") == 0, "window title");
    CHECK(win->default_w == 640 && win->default_h == 480, "window default size");

    /* radio group */
    GtkWidget *r1 = gtk_radio_button_new_with_label(NULL, "r1");
    GtkWidget *r2 = gtk_radio_button_new_with_label_from_widget(GTK_RADIO_BUTTON(r1), "r2");
    GtkWidget *r3 = gtk_radio_button_new_with_label_from_widget(GTK_RADIO_BUTTON(r1), "r3");
    CHECK(gtk_radio_button_get_group(GTK_RADIO_BUTTON(r1)) &&
          g_slist_length(gtk_radio_button_get_group(GTK_RADIO_BUTTON(r1))) == 3, "radio group length");
    gtk_toggle_button_set_active(GTK_TOGGLE_BUTTON(r2), TRUE);
    CHECK(!gtk_toggle_button_get_active(GTK_TOGGLE_BUTTON(r1)), "radio r1 inactive");
    CHECK(gtk_toggle_button_get_active(GTK_TOGGLE_BUTTON(r2)), "radio r2 active");
    CHECK(!gtk_toggle_button_get_active(GTK_TOGGLE_BUTTON(r3)), "radio r3 inactive");

    /* entry */
    GtkWidget *entry = gtk_entry_new();
    gtk_entry_set_placeholder_text(GTK_ENTRY(entry), "type here");
    gtk_entry_set_text(GTK_ENTRY(entry), "abc");
    CHECK(strcmp(gtk_entry_get_text(GTK_ENTRY(entry)), "abc") == 0, "entry text");
    CHECK(strcmp(entry->subtitle, "type here") == 0, "entry placeholder");

    /* combo */
    GtkWidget *combo = gtk_combo_box_text_new();
    gtk_combo_box_text_append(GTK_COMBO_BOX_TEXT(combo), "a", "Alpha");
    gtk_combo_box_text_append(GTK_COMBO_BOX_TEXT(combo), "b", "Beta");
    gtk_combo_box_set_active(GTK_COMBO_BOX(combo), 0);
    CHECK(gtk_combo_box_get_active(GTK_COMBO_BOX(combo)) == 0, "combo active 0");
    gchar *ct = gtk_combo_box_text_get_active_text(GTK_COMBO_BOX_TEXT(combo));
    CHECK(ct && strcmp(ct, "Alpha") == 0, "combo active text");
    g_free(ct);
    CHECK(gtk_combo_box_set_active_id(GTK_COMBO_BOX(combo), "b"), "combo set active id");
    gchar *cid = gtk_combo_box_get_active_id(GTK_COMBO_BOX(combo));
    CHECK(cid && strcmp(cid, "b") == 0, "combo active id");
    g_free(cid);

    /* switch */
    GtkWidget *sw = gtk_switch_new();
    gtk_switch_set_active(GTK_SWITCH(sw), TRUE);
    CHECK(gtk_switch_get_active(GTK_SWITCH(sw)), "switch active");
    gtk_switch_set_active(GTK_SWITCH(sw), FALSE);
    CHECK(!gtk_switch_get_active(GTK_SWITCH(sw)), "switch inactive");

    /* progress / scale */
    GtkWidget *pb = gtk_progress_bar_new();
    gtk_progress_bar_set_fraction(GTK_PROGRESS_BAR(pb), 0.25);
    CHECK(fabs(gtk_progress_bar_get_fraction(GTK_PROGRESS_BAR(pb)) - 0.25) < 1e-9, "progress fraction");
    GtkWidget *sc = gtk_scale_new_with_range(GTK_ORIENTATION_HORIZONTAL, 0, 10, 1);
    gtk_range_set_value(GTK_RANGE(sc), 4);
    CHECK(fabs(gtk_range_get_value(GTK_RANGE(sc)) - 4.0) < 1e-9, "scale value");
    gtk_range_set_value(GTK_RANGE(sc), 99);
    CHECK(fabs(gtk_range_get_value(GTK_RANGE(sc)) - 10.0) < 1e-9, "scale clamped");

    /* notebook */
    GtkWidget *nb = gtk_notebook_new();
    CHECK(gtk_notebook_append_page(GTK_NOTEBOOK(nb), gtk_label_new("p1"), gtk_label_new("One")) == 0, "notebook append 0");
    CHECK(gtk_notebook_append_page(GTK_NOTEBOOK(nb), gtk_label_new("p2"), gtk_label_new("Two")) == 1, "notebook append 1");
    CHECK(gtk_notebook_get_n_pages(GTK_NOTEBOOK(nb)) == 2, "notebook n_pages");
    gtk_notebook_set_current_page(GTK_NOTEBOOK(nb), 1);
    CHECK(gtk_notebook_get_current_page(GTK_NOTEBOOK(nb)) == 1, "notebook current page");
    CHECK(gtk_notebook_page_num(GTK_NOTEBOOK(nb), gtk_notebook_get_nth_page(GTK_NOTEBOOK(nb), 1)) == 1, "notebook page_num");

    /* image */
    GtkWidget *img = gtk_image_new_from_icon_name("dialog-info", GTK_ICON_SIZE_BUTTON);
    gtk_image_set_pixel_size(GTK_IMAGE(img), 32);
    okgtk_measure(img);
    CHECK(img->natural_w >= 32 && img->natural_h >= 32, "image pixel size in measure");

    g_object_unref(win);
    g_object_unref(r1);
    g_object_unref(r2);
    g_object_unref(r3);
    g_object_unref(entry);
    g_object_unref(combo);
    g_object_unref(sw);
    g_object_unref(pb);
    g_object_unref(sc);
    g_object_unref(nb);
    g_object_unref(img);
}

static int g_switch_state_calls = 0;
static gboolean block_state_set(GtkSwitch *sw, gboolean state, gpointer data) {
    (void)sw; (void)state; (void)data;
    g_switch_state_calls++;
    return TRUE;
}
static int g_combobox_changed = 0;
static void on_combo_changed(GtkComboBox *c, gpointer data) { (void)c; (void)data; g_combobox_changed++; }
static void test_switch_block_and_combo_signal(void) {
    GtkWidget *sw = gtk_switch_new();
    g_switch_state_calls = 0;
    g_signal_connect(sw, "state-set", G_CALLBACK(block_state_set), NULL);
    gtk_switch_set_active(GTK_SWITCH(sw), TRUE);
    CHECK(g_switch_state_calls == 1, "state-set handler called");
    CHECK(!gtk_switch_get_active(GTK_SWITCH(sw)), "state-set TRUE blocks activation");
    g_object_unref(sw);

    GtkWidget *combo = gtk_combo_box_text_new();
    gtk_combo_box_text_append_text(GTK_COMBO_BOX_TEXT(combo), "A");
    gtk_combo_box_text_append_text(GTK_COMBO_BOX_TEXT(combo), "B");
    g_combobox_changed = 0;
    g_signal_connect(combo, "changed", G_CALLBACK(on_combo_changed), NULL);
    gtk_combo_box_set_active(GTK_COMBO_BOX(combo), 0);
    gtk_combo_box_set_active(GTK_COMBO_BOX(combo), 1);
    CHECK(g_combobox_changed >= 1, "combo set_active emits changed");
    g_object_unref(combo);
}

static int g_response_seen = -999;
static void on_dialog_response(GtkDialog *dlg, gint response, gpointer data) {
    (void)dlg; (void)data;
    g_response_seen = response;
}
static void test_dialog_signals(void) {
    GtkWidget *dlg = gtk_dialog_new_with_buttons("Dlg", NULL, GTK_DIALOG_MODAL,
                                                 "取消", GTK_RESPONSE_CANCEL,
                                                 "确定", GTK_RESPONSE_OK,
                                                 NULL);
    g_response_seen = -999;
    g_signal_connect(dlg, "response", G_CALLBACK(on_dialog_response), NULL);
    GtkWidget *action = gtk_dialog_get_action_area(GTK_DIALOG(dlg));
    CHECK(action && action->n_children == 2, "dialog has 2 action buttons");
    GtkWidget *okbtn = action->children[1];
    CHECK(okbtn->response_id == GTK_RESPONSE_OK, "ok button response id");
    gtk_button_clicked(GTK_BUTTON(okbtn));
    CHECK(g_response_seen == GTK_RESPONSE_OK, "response signal forwarded from button click");
    g_object_unref(dlg);
}

static int g_entry_activate = 0;
static int g_entry_changed = 0;
static void on_entry_activate_cb(GtkEntry *e, gpointer data) { (void)e; (void)data; g_entry_activate++; }
static void on_entry_changed_cb(GtkEditable *e, gpointer data) { (void)e; (void)data; g_entry_changed++; }

static void test_layout_headless(void) {
    int argc = 0;
    char **argv = NULL;
    gtk_init(&argc, &argv);
    OkUiContext *ctx = g_malloc0(sizeof(OkUiContext));
    ok_ui_init_theme(ctx, okgtk_font(), ok_theme_default());
    ctx->width = 400;
    ctx->height = 300;

    GtkWidget *win = gtk_window_new(GTK_WINDOW_TOPLEVEL);
    win->uictx = ctx;
    GtkWidget *box = gtk_box_new(GTK_ORIENTATION_VERTICAL, 10);
    gtk_container_set_border_width(GTK_CONTAINER(box), 10);
    gtk_container_add(GTK_CONTAINER(win), box);
    GtkWidget *label = gtk_label_new("标题文字");
    GtkWidget *entry = gtk_entry_new();
    GtkWidget *button = gtk_button_new_with_label("确定");
    gtk_box_pack_start(GTK_BOX(box), label, FALSE, FALSE, 0);
    gtk_box_pack_start(GTK_BOX(box), entry, FALSE, TRUE, 0);
    gtk_box_pack_start(GTK_BOX(box), button, TRUE, TRUE, 0);

    okgtk_realize_tree(win, ctx);
    okgtk_layout_and_sync(win);
    CHECK(box->alloc_w == 400 && box->alloc_h == 300, "root box fills window");
    CHECK(label->okw != NULL && entry->okw != NULL && button->okw != NULL, "widgets realized");
    CHECK(label->alloc_x == 10 && label->alloc_y == 10, "label offset by box margin");
    CHECK(label->okw->rect.x == 10 && label->okw->rect.y == 10, "label ok widget rect");
    CHECK(entry->alloc_y > label->alloc_y, "entry below label");
    CHECK(entry->alloc_w == 380, "entry fills cross axis");
    CHECK(button->alloc_y > entry->alloc_y, "button below entry");
    CHECK(button->alloc_w == 380, "expanding button fills width");
    CHECK(button->alloc_y + button->alloc_h == 290, "expanding button reaches bottom inner edge");
    CHECK(button->alloc_h > button->natural_h, "expanding button taller than natural");

    /* clicking an entry must only focus it; Enter triggers activate; typing triggers changed */
    g_entry_activate = g_entry_changed = 0;
    g_signal_connect(entry, "activate", G_CALLBACK(on_entry_activate_cb), NULL);
    g_signal_connect(entry, "changed", G_CALLBACK(on_entry_changed_cb), NULL);
    int ex = entry->okw->rect.x + 10, ey = entry->okw->rect.y + 10;
    ok_ui_pointer_motion(ctx, ex, ey);
    ok_ui_pointer_down(ctx, ex, ey);
    ok_ui_pointer_up(ctx, ex, ey);
    CHECK(g_entry_activate == 0, "clicking entry does not emit activate");
    CHECK(ctx->focused == entry->okw, "clicking entry focuses it");
    ok_ui_key_char(ctx, 'a');
    CHECK(g_entry_changed == 1, "typing emits changed");
    CHECK(strcmp(gtk_entry_get_text(GTK_ENTRY(entry)), "a") == 0, "typed text visible via gtk_entry_get_text");
    ok_ui_key_activate(ctx);
    CHECK(g_entry_activate == 1, "Enter emits activate");

    /* hidden widget takes no space and is not drawn */
    gtk_widget_hide(entry);
    okgtk_layout_and_sync(win);
    CHECK(entry->okw->visible == 0, "hidden entry invisible in core");
    CHECK(button->alloc_y < 200, "hidden entry does not occupy space");

    g_object_unref(win);
    g_free(ctx);
}

static void test_notebook_layout_headless(void) {
    OkUiContext *ctx = g_malloc0(sizeof(OkUiContext));
    ok_ui_init_theme(ctx, okgtk_font(), ok_theme_default());
    ctx->width = 500;
    ctx->height = 400;
    GtkWidget *win = gtk_window_new(GTK_WINDOW_TOPLEVEL);
    win->uictx = ctx;
    GtkWidget *nb = gtk_notebook_new();
    gtk_container_add(GTK_CONTAINER(win), nb);
    GtkWidget *p1 = gtk_box_new(GTK_ORIENTATION_VERTICAL, 4);
    GtkWidget *p1btn = gtk_button_new_with_label("Page 1 Button");
    gtk_box_pack_start(GTK_BOX(p1), p1btn, FALSE, FALSE, 0);
    GtkWidget *p2 = gtk_box_new(GTK_ORIENTATION_VERTICAL, 4);
    GtkWidget *p2btn = gtk_button_new_with_label("Page 2 Button");
    gtk_box_pack_start(GTK_BOX(p2), p2btn, FALSE, FALSE, 0);
    gtk_notebook_append_page(GTK_NOTEBOOK(nb), p1, gtk_label_new("一"));
    gtk_notebook_append_page(GTK_NOTEBOOK(nb), p2, gtk_label_new("二"));
    okgtk_realize_tree(win, ctx);
    okgtk_layout_and_sync(win);
    CHECK(p1btn->okw && p1btn->okw->visible == 1, "notebook page1 visible");
    CHECK(p2btn->okw && p2btn->okw->visible == 0, "notebook page2 hidden");
    CHECK(nb->okw && nb->okw->rect.y == 0, "notebook rect");
    CHECK(p1->alloc_y >= 26, "page1 body starts below tabs");
    gtk_notebook_set_current_page(GTK_NOTEBOOK(nb), 1);
    okgtk_layout_and_sync(win);
    CHECK(p1btn->okw->visible == 0, "page1 hidden after switch");
    CHECK(p2btn->okw->visible == 1, "page2 visible after switch");
    CHECK(nb->okw->active == 1, "notebook core active index");
    g_object_unref(win);
    g_free(ctx);
}

static void test_dialog_layout_headless(void) {
    OkUiContext *ctx = g_malloc0(sizeof(OkUiContext));
    ok_ui_init_theme(ctx, okgtk_font(), ok_theme_default());
    ctx->width = 420;
    ctx->height = 220;
    GtkWidget *dlg = gtk_dialog_new_with_buttons("Headless", NULL, GTK_DIALOG_MODAL,
                                                 "取消", GTK_RESPONSE_CANCEL,
                                                 "确定", GTK_RESPONSE_OK,
                                                 NULL);
    dlg->uictx = ctx;
    GtkWidget *label = gtk_label_new("hello dialog");
    gtk_container_add(GTK_CONTAINER(dlg), label);
    okgtk_realize_tree(dlg, ctx);
    okgtk_layout_and_sync(dlg);
    GtkWidget *action = dlg->dialog_action;
    CHECK(action && action->n_children == 2, "dialog layout buttons");
    CHECK(action->alloc_y + action->alloc_h <= 220, "action area inside dialog");
    CHECK(action->alloc_x + action->alloc_w <= 420, "action area right aligned");
    CHECK(action->alloc_x > 100, "action area near right edge");
    CHECK(label->okw && label->okw->visible == 1, "dialog content visible");
    CHECK(label->alloc_x == 12 && label->alloc_y == 12, "dialog content has 12px padding");
    GtkWidget *last_btn = action->children[action->n_children - 1];
    CHECK(last_btn->alloc_x + last_btn->alloc_w == 408, "last action button respects right margin");
    CHECK(last_btn->alloc_y + last_btn->alloc_h == 208, "action buttons respect bottom margin");
    CHECK(label->alloc_y < action->alloc_y, "content above action area");

    /* message dialog auto size */
    GtkWidget *msg = gtk_message_dialog_new(NULL, GTK_DIALOG_MODAL, GTK_MESSAGE_INFO, GTK_BUTTONS_OK, "message %d", 42);
    CHECK(msg->default_w >= 340 && msg->default_h >= 150, "message dialog default size");
    CHECK(msg->dialog_action && msg->dialog_action->n_children == 1, "message dialog OK button");
    g_object_unref(msg);
    g_object_unref(dlg);
    g_free(ctx);
}

static int g_spin_changes = 0;
static int g_expander_activates = 0;
static void on_spin_value_changed(GtkSpinButton *spin, gpointer data) {
    (void)spin; (void)data; g_spin_changes++;
}
static void on_expander_activate(GtkExpander *exp, gpointer data) {
    (void)exp; (void)data; g_expander_activates++;
}

static void test_new_widgets_headless(void) {
    OkUiContext *ctx = g_malloc0(sizeof(OkUiContext));
    ok_ui_init_theme(ctx, okgtk_font(), ok_theme_default());
    ctx->width = 520;
    ctx->height = 500;
    GtkWidget *win = gtk_window_new(GTK_WINDOW_TOPLEVEL);
    win->uictx = ctx;

    GtkWidget *hb = gtk_header_bar_new();
    gtk_header_bar_set_title(GTK_HEADER_BAR(hb), "应用设置");
    gtk_header_bar_set_subtitle(GTK_HEADER_BAR(hb), "GTK3 兼容层");
    GtkWidget *hb_back = gtk_button_new_with_label("返回");
    GtkWidget *hb_menu = gtk_button_new_with_label("菜单");
    gtk_header_bar_pack_start(GTK_HEADER_BAR(hb), hb_back);
    gtk_header_bar_pack_end(GTK_HEADER_BAR(hb), hb_menu);
    gtk_window_set_titlebar(GTK_WINDOW(win), hb);
    CHECK(win->titlebar == hb && gtk_window_get_titlebar(GTK_WINDOW(win)) == hb, "window titlebar stored");
    CHECK(strcmp(gtk_header_bar_get_title(GTK_HEADER_BAR(hb)), "应用设置") == 0, "header bar title");
    CHECK(strcmp(gtk_header_bar_get_subtitle(GTK_HEADER_BAR(hb)), "GTK3 兼容层") == 0, "header bar subtitle");

    GtkWidget *box = gtk_box_new(GTK_ORIENTATION_VERTICAL, 6);
    gtk_container_set_border_width(GTK_CONTAINER(box), 10);
    gtk_container_add(GTK_CONTAINER(win), box);

    GtkWidget *exp = gtk_expander_new("高级选项");
    gtk_expander_set_expanded(GTK_EXPANDER(exp), TRUE);
    GtkWidget *exp_body = gtk_box_new(GTK_ORIENTATION_VERTICAL, 4);
    GtkWidget *spin = gtk_spin_button_new_with_range(0, 10, 1);
    gtk_spin_button_set_value(GTK_SPIN_BUTTON(spin), 3);
    gtk_box_pack_start(GTK_BOX(exp_body), spin, FALSE, FALSE, 0);
    gtk_container_add(GTK_CONTAINER(exp), exp_body);
    gtk_box_pack_start(GTK_BOX(box), exp, FALSE, FALSE, 0);

    GtkWidget *stack = gtk_stack_new();
    GtkWidget *p1 = gtk_box_new(GTK_ORIENTATION_VERTICAL, 0);
    GtkWidget *p1label = gtk_label_new("第一页内容");
    gtk_box_pack_start(GTK_BOX(p1), p1label, FALSE, FALSE, 0);
    GtkWidget *p2 = gtk_box_new(GTK_ORIENTATION_VERTICAL, 0);
    GtkWidget *p2label = gtk_label_new("第二页内容");
    gtk_box_pack_start(GTK_BOX(p2), p2label, FALSE, FALSE, 0);
    gtk_stack_add_titled(GTK_STACK(stack), p1, "first", "第一页");
    gtk_stack_add_titled(GTK_STACK(stack), p2, "second", "第二页");
    gtk_box_pack_start(GTK_BOX(box), stack, FALSE, FALSE, 0);
    GtkWidget *switcher = gtk_stack_switcher_new();
    gtk_stack_switcher_set_stack(GTK_STACK_SWITCHER(switcher), GTK_STACK(stack));
    gtk_box_pack_start(GTK_BOX(box), switcher, FALSE, FALSE, 0);

    GtkWidget *revealer = gtk_revealer_new();
    GtkWidget *reveal_label = gtk_label_new("展开后的提示内容");
    gtk_container_add(GTK_CONTAINER(revealer), reveal_label);
    gtk_box_pack_start(GTK_BOX(box), revealer, FALSE, FALSE, 0);

    okgtk_realize_tree(win, ctx);
    okgtk_layout_and_sync(win);

    /* header bar sits on top of the window content */
    CHECK(hb->alloc_y == 0 && hb->alloc_h == 48, "header bar allocated at window top");
    CHECK(hb->okw && hb->okw->visible == 1, "header bar background realized");
    CHECK(box->alloc_y == 48, "window child starts below header bar");
    CHECK(exp->alloc_y == 48 + 10, "box margin pushes expander below header bar");
    CHECK(hb_back->alloc_x == 8 && hb_menu->alloc_x + hb_menu->alloc_w == 520 - 8, "header bar start/end children placed");
    CHECK(hb_menu->alloc_x > hb_back->alloc_x, "header bar end child on the right");

    /* expander */
    CHECK(exp->okw && exp->okw->rect.h == 26, "expander header rect height");
    CHECK(spin->children[0]->okw && spin->children[0]->okw->visible == 1, "expanded body visible");
    CHECK(exp_body->alloc_y == exp->alloc_y + 26, "expander body below header");
    CHECK(spin->okw == NULL && spin->n_children == 3, "spin button composite children");

    /* spin button */
    CHECK(gtk_spin_button_get_value(GTK_SPIN_BUTTON(spin)) == 3.0, "spin initial value");
    CHECK(strcmp(gtk_entry_get_text(GTK_ENTRY(spin->children[0])), "3") == 0, "spin entry text");
    g_spin_changes = 0;
    g_signal_connect(spin, "value-changed", G_CALLBACK(on_spin_value_changed), NULL);
    g_signal_emit_by_name(spin->children[1], "clicked");
    CHECK(gtk_spin_button_get_value(GTK_SPIN_BUTTON(spin)) == 4.0, "spin up increments");
    CHECK(g_spin_changes == 1, "spin value-changed emitted");
    gtk_spin_button_spin(GTK_SPIN_BUTTON(spin), GTK_SPIN_END, 0);
    CHECK(gtk_spin_button_get_value(GTK_SPIN_BUTTON(spin)) == 10.0, "spin END goes to max");
    gtk_spin_button_set_value(GTK_SPIN_BUTTON(spin), 3.5);
    CHECK(gtk_spin_button_get_value(GTK_SPIN_BUTTON(spin)) == 4.0, "spin snaps to step");
    gtk_entry_set_text(GTK_ENTRY(spin->children[0]), "7");
    g_signal_emit_by_name(spin->children[0], "activate");
    CHECK(gtk_spin_button_get_value(GTK_SPIN_BUTTON(spin)) == 7.0, "spin parses entry on activate");
    gtk_spin_button_set_value(GTK_SPIN_BUTTON(spin), 3);
    GtkAdjustment *adj = gtk_adjustment_new(2, 1, 9, 2, 1, 0);
    GtkWidget *spin2 = gtk_spin_button_new(adj, 1, 1);
    CHECK(gtk_spin_button_get_value(GTK_SPIN_BUTTON(spin2)) == 3.0, "spin new with adjustment snaps value");
    CHECK(gtk_spin_button_get_digits(GTK_SPIN_BUTTON(spin2)) == 1, "spin digits from constructor");
    gtk_spin_button_set_value(GTK_SPIN_BUTTON(spin2), 10);
    CHECK(gtk_spin_button_get_value(GTK_SPIN_BUTTON(spin2)) == 9.0, "spin clamps and snaps to step");
    g_free(adj);
    g_object_unref(spin2);

    /* expander click through core hit testing */
    g_expander_activates = 0;
    g_signal_connect(exp, "activate", G_CALLBACK(on_expander_activate), NULL);
    int ehx = exp->okw->rect.x + 10, ehy = exp->okw->rect.y + 10;
    ok_ui_pointer_motion(ctx, ehx, ehy);
    ok_ui_pointer_down(ctx, ehx, ehy);
    ok_ui_pointer_up(ctx, ehx, ehy);
    CHECK(!gtk_expander_get_expanded(GTK_EXPANDER(exp)), "clicking expander header collapses");
    CHECK(g_expander_activates == 1, "expander activate signal emitted");
    okgtk_layout_and_sync(win);
    CHECK(spin->children[0]->okw && spin->children[0]->okw->visible == 0, "collapsed expander body hidden");
    CHECK(stack->alloc_y < exp->alloc_y + 26 + 30, "collapsed expander frees vertical space");

    /* stack + switcher */
    CHECK(stack->nb_current == 0, "stack initial page");
    CHECK(p1label->okw && p1label->okw->visible == 1, "stack page1 visible");
    CHECK(p2label->okw && p2label->okw->visible == 0, "stack page2 hidden");
    CHECK(switcher->n_children == 2, "stack switcher creates one button per page");
    CHECK(switcher->children[0]->active_flag == 1 && switcher->children[1]->active_flag == 0, "stack switcher active state");
    GtkWidget *swbtn2 = switcher->children[1];
    okgtk_layout_and_sync(win);
    int sx = swbtn2->okw->rect.x + 5, sy = swbtn2->okw->rect.y + 5;
    ok_ui_pointer_motion(ctx, sx, sy);
    ok_ui_pointer_down(ctx, sx, sy);
    ok_ui_pointer_up(ctx, sx, sy);
    okgtk_layout_and_sync(win);
    CHECK(stack->nb_current == 1, "switcher click changes stack page");
    CHECK(p1label->okw->visible == 0 && p2label->okw->visible == 1, "stack visibility follows selected page");
    gtk_stack_set_visible_child_name(GTK_STACK(stack), "first");
    CHECK(stack->nb_current == 0, "stack set_visible_child_name");
    CHECK(strcmp(gtk_stack_get_visible_child_name(GTK_STACK(stack)), "first") == 0, "stack visible child name");
    CHECK(gtk_stack_get_visible_child(GTK_STACK(stack)) == p1, "stack visible child widget");

    /* revealer */
    CHECK(!gtk_revealer_get_reveal_child(GTK_REVEALER(revealer)), "revealer default hidden");
    okgtk_layout_and_sync(win);
    CHECK(reveal_label->okw && reveal_label->okw->visible == 0, "hidden revealer child invisible");
    CHECK(revealer->alloc_h == 0, "hidden revealer takes no height");
    int y_before = revealer->alloc_y;
    gtk_revealer_set_reveal_child(GTK_REVEALER(revealer), TRUE);
    okgtk_layout_and_sync(win);
    CHECK(gtk_revealer_get_reveal_child(GTK_REVEALER(revealer)), "revealer reveal_child TRUE");
    CHECK(reveal_label->okw->visible == 1, "revealed child visible");
    CHECK(revealer->alloc_h > 0 && revealer->alloc_y == y_before, "revealer expands in place");
    CHECK(reveal_label->alloc_y == revealer->alloc_y, "revealed child at revealer origin");

    g_object_unref(win);
    g_free(ctx);
}


static int g_tv_activated = 0;
static int g_tv_activated_row = -1;
static int g_tv_sel_changed = 0;
static int g_text_changed = 0;

static void on_tree_row_activated(GtkTreeView *view, GtkTreePath *path, GtkTreeViewColumn *col, gpointer data) {
    (void)view; (void)col; (void)data;
    g_tv_activated++;
    if (path) g_tv_activated_row = gtk_tree_path_get_indices(path)[0];
}
static void on_tree_sel_changed(GtkTreeSelection *sel, gpointer data) {
    (void)sel; (void)data; g_tv_sel_changed++;
}
static void on_buffer_changed(GtkTextBuffer *buf, gpointer data) {
    (void)buf; (void)data; g_text_changed++;
}

static void test_tree_text_headless(void) {
    /* GValue basics */
    GValue gv;
    g_value_init(&gv, G_TYPE_STRING);
    g_value_set_string(&gv, "okuikit");
    CHECK(strcmp(g_value_get_string(&gv), "okuikit") == 0, "GValue string");
    gchar *dup = g_value_dup_string(&gv);
    CHECK(strcmp(dup, "okuikit") == 0, "GValue dup string");
    g_free(dup);
    g_value_unset(&gv);
    CHECK(g_value_get_string(&gv) == NULL, "GValue unset clears string");

    /* ListStore */
    GtkListStore *store = gtk_list_store_new(3, G_TYPE_STRING, G_TYPE_INT, G_TYPE_STRING);
    CHECK(gtk_tree_model_get_n_columns(GTK_TREE_MODEL(store)) == 3, "list store columns");
    CHECK(gtk_tree_model_get_column_type(GTK_TREE_MODEL(store), 1) == G_TYPE_INT, "list store column type");
    GtkTreeIter iter;
    gtk_list_store_append(store, &iter);
    gtk_list_store_set(store, &iter, 0, "alpha.c", 1, 12, 2, "C 源码", -1);
    gtk_list_store_insert_with_values(store, &iter, -1, 0, "beta.h", 1, 8, 2, "头文件", -1);
    gtk_list_store_append(store, &iter);
    gtk_list_store_set(store, &iter, 0, "gamma.txt", 1, 3, 2, "文本", -1);
    gtk_list_store_insert_with_values(store, &iter, 0, 0, "readme.md", 1, 5, 2, "文档", -1);
    CHECK(store->n_rows == 4, "list store row count after insert");
    gchar *s = NULL; gint n = 0; gchar *kind = NULL;
    CHECK(gtk_tree_model_get_iter_first(GTK_TREE_MODEL(store), &iter), "tree model iter first");
    gtk_tree_model_get(GTK_TREE_MODEL(store), &iter, 0, &s, 1, &n, 2, &kind, -1);
    CHECK(s && strcmp(s, "readme.md") == 0 && n == 5 && strcmp(kind, "文档") == 0, "tree model get row 0");
    g_free(s); g_free(kind);
    CHECK(gtk_tree_model_iter_next(GTK_TREE_MODEL(store), &iter), "tree model iter next");
    s = NULL; n = 0; kind = NULL;
    gtk_tree_model_get(GTK_TREE_MODEL(store), &iter, 0, &s, 1, &n, 2, &kind, -1);
    CHECK(s && strcmp(s, "alpha.c") == 0 && n == 12 && strcmp(kind, "C 源码") == 0, "tree model get row 1");
    g_free(s); g_free(kind);
    GtkTreePath *p = gtk_tree_model_get_path(GTK_TREE_MODEL(store), &iter);
    CHECK(p && gtk_tree_path_get_indices(p)[0] == 1 && gtk_tree_path_get_depth(p) == 1, "tree model get path");
    gchar *pstr = gtk_tree_path_to_string(p);
    CHECK(pstr && strcmp(pstr, "1") == 0, "tree path to string");
    g_free(pstr);
    GValue v;
    gtk_tree_model_get_value(GTK_TREE_MODEL(store), &iter, 1, &v);
    CHECK(g_value_get_int(&v) == 12, "tree model get_value int");
    g_value_unset(&v);
    gtk_tree_model_get_value(GTK_TREE_MODEL(store), &iter, 0, &v);
    CHECK(g_value_get_string(&v) && strcmp(g_value_get_string(&v), "alpha.c") == 0, "tree model get_value string");
    g_value_unset(&v);
    gtk_tree_path_free(p);

    /* TreeView with columns and selection */
    GtkWidget *win = gtk_window_new(GTK_WINDOW_TOPLEVEL);
    gtk_window_set_default_size(GTK_WINDOW(win), 520, 320);
    GtkWidget *tv = gtk_tree_view_new_with_model(GTK_TREE_MODEL(store));
    CHECK(gtk_tree_view_get_model(GTK_TREE_VIEW(tv)) == GTK_TREE_MODEL(store), "tree view model getter");
    GtkCellRenderer *r0 = gtk_cell_renderer_text_new();
    GtkTreeViewColumn *c0 = gtk_tree_view_column_new_with_attributes("文件", r0, "text", 0, NULL);
    gtk_tree_view_append_column(GTK_TREE_VIEW(tv), c0);
    GtkCellRenderer *r1 = gtk_cell_renderer_text_new();
    gtk_tree_view_insert_column_with_attributes(GTK_TREE_VIEW(tv), -1, "行数", r1, "text", 1, NULL);
    GtkCellRenderer *r2 = gtk_cell_renderer_text_new();
    GtkTreeViewColumn *c2 = gtk_tree_view_column_new();
    gtk_tree_view_column_set_title(c2, "类型");
    gtk_tree_view_column_pack_start(c2, r2, TRUE);
    gtk_tree_view_column_add_attribute(c2, r2, "text", 2);
    gtk_tree_view_column_set_expand(c2, TRUE);
    gtk_tree_view_append_column(GTK_TREE_VIEW(tv), c2);
    CHECK(tv->n_tree_columns == 3, "tree view has three columns");
    CHECK(strcmp(gtk_tree_view_column_get_title(GTK_TREE_VIEW(tv)->tree_columns[0]), "文件") == 0, "tree column title");
    CHECK(gtk_tree_view_column_get_expand(GTK_TREE_VIEW(tv)->tree_columns[2]), "tree column expand");
    gtk_container_add(GTK_CONTAINER(win), tv);

    OkUiContext *ctx = g_malloc0(sizeof(OkUiContext));
    ok_ui_init_theme(ctx, okgtk_font(), ok_theme_default());
    ctx->width = 520;
    ctx->height = 320;
    win->uictx = ctx;

    GtkTreeSelection *sel = gtk_tree_view_get_selection(GTK_TREE_VIEW(tv));
    g_signal_connect(sel, "changed", G_CALLBACK(on_tree_sel_changed), NULL);
    g_signal_connect(tv, "row-activated", G_CALLBACK(on_tree_row_activated), NULL);

    okgtk_realize_tree(win, ctx);
    okgtk_layout_and_sync(win);
    CHECK(tv->okw && tv->okw->option_count == 4, "tree view row count synced to core list");
    CHECK(tv->okw->text[0] != 0, "tree view reserves header band");
    CHECK(strcmp(gtk_tree_view_column_get_title(GTK_TREE_VIEW(tv)->tree_columns[1]), "行数") == 0, "inserted column title");

    /* click row 1 inside the core list area (header 22 + row index) */
    int tx = tv->okw->rect.x + 40;
    int ty = tv->okw->rect.y + 22 + 22 + 10;
    ok_ui_pointer_motion(ctx, tx, ty);
    ok_ui_pointer_down(ctx, tx, ty);
    ok_ui_pointer_up(ctx, tx, ty);
    CHECK(tv->sel_row == 1, "tree view click selects row");
    CHECK(g_tv_sel_changed == 1, "tree selection changed emitted");
    GtkTreeModel *smodel = NULL;
    GtkTreeIter siter;
    CHECK(gtk_tree_selection_get_selected(sel, &smodel, &siter) && siter.row == 1, "tree selection get_selected");
    CHECK(gtk_tree_selection_count_selected_rows(sel) == 1, "tree selection count");
    gchar *sel_name = NULL;
    gtk_tree_model_get(smodel, &siter, 0, &sel_name, -1);
    CHECK(sel_name && strcmp(sel_name, "alpha.c") == 0, "tree selection iter maps to store row");
    g_free(sel_name);
    GList *rows = gtk_tree_selection_get_selected_rows(sel, NULL);
    CHECK(rows && g_list_length(rows) == 1, "tree selection selected rows list");
    if (rows) {
        gtk_tree_path_free((GtkTreePath *)rows->data);
        g_list_free(rows);
    }

    /* double click on the same row emits row-activated */
    ok_ui_pointer_down(ctx, tx, ty);
    ok_ui_pointer_up(ctx, tx, ty);
    CHECK(g_tv_activated == 1 && g_tv_activated_row == 1, "tree row-activated on double click");

    /* keyboard navigation and Enter */
    tv->okw->on_key(tv->okw, OK_KEY_DOWN, 0);
    CHECK(tv->sel_row == 2, "tree keyboard down moves selection");
    tv->okw->on_key(tv->okw, OK_KEY_END, 0);
    CHECK(tv->sel_row == 3, "tree keyboard End selects last row");
    tv->okw->on_key(tv->okw, OK_KEY_RETURN, 0);
    CHECK(g_tv_activated == 2 && g_tv_activated_row == 3, "tree Enter activates selected row");
    tv->okw->on_key(tv->okw, OK_KEY_HOME, 0);
    CHECK(tv->sel_row == 0, "tree keyboard Home selects first row");
    gtk_tree_selection_select_path(sel, p = gtk_tree_path_new_from_string("2"));
    gtk_tree_path_free(p);
    CHECK(tv->sel_row == 2 && tv->okw->selected == 2, "tree selection select_path");
    gtk_tree_selection_unselect_all(sel);
    CHECK(tv->sel_row == -1 && g_tv_sel_changed >= 3, "tree selection unselect_all");
    gtk_tree_selection_set_mode(sel, GTK_SELECTION_NONE);
    gtk_tree_selection_select_iter(sel, &siter);
    CHECK(tv->sel_row == -1, "tree selection NONE blocks selection");
    gtk_tree_selection_set_mode(sel, GTK_SELECTION_SINGLE);

    /* columns headers visibility */
    gtk_tree_view_set_headers_visible(GTK_TREE_VIEW(tv), FALSE);
    okgtk_layout_and_sync(win);
    CHECK(tv->okw->text[0] == 0, "hidden headers clear core header band");
    gtk_tree_view_set_headers_visible(GTK_TREE_VIEW(tv), TRUE);
    okgtk_layout_and_sync(win);
    CHECK(tv->okw->text[0] != 0, "shown headers restore core header band");

    g_object_unref(win);
    g_free(ctx);
    g_object_unref(store);

    /* TextBuffer / GtkTextIter / GtkTextMark */
    GtkTextBuffer *buf = gtk_text_buffer_new(NULL);
    g_signal_connect(buf, "changed", G_CALLBACK(on_buffer_changed), NULL);
    gtk_text_buffer_set_text(buf, "hello\nworld\n", -1);
    CHECK(g_text_changed == 1, "text buffer changed signal on set_text");
    CHECK(gtk_text_buffer_get_char_count(buf) == 12, "text buffer char count");
    CHECK(gtk_text_buffer_get_line_count(buf) == 3, "text buffer line count");
    GtkTextIter start, end, it;
    gtk_text_buffer_get_bounds(buf, &start, &end);
    gchar *all = gtk_text_buffer_get_text(buf, &start, &end, FALSE);
    CHECK(strcmp(all, "hello\nworld\n") == 0, "text buffer get full text");
    g_free(all);
    gtk_text_buffer_get_iter_at_offset(buf, &it, 0);
    CHECK(gtk_text_iter_get_line(&it) == 0 && gtk_text_iter_get_line_offset(&it) == 0, "text iter at offset 0");
    CHECK(gtk_text_iter_get_char(&it) == 'h', "text iter get char");
    CHECK(gtk_text_iter_forward_char(&it) && it.offset == 1, "text iter forward_char");
    CHECK(gtk_text_iter_backward_char(&it) && it.offset == 0, "text iter backward_char");
    gtk_text_buffer_get_iter_at_line_offset(buf, &it, 1, 2);
    CHECK(it.offset == 8 && gtk_text_iter_get_line(&it) == 1 && gtk_text_iter_get_line_offset(&it) == 2, "text iter at line offset");
    CHECK(gtk_text_iter_forward_line(&it) && gtk_text_iter_get_line(&it) == 2, "text iter forward_line");
    CHECK(gtk_text_iter_backward_line(&it) && gtk_text_iter_get_line(&it) == 1, "text iter backward_line");
    gtk_text_buffer_get_iter_at_offset(buf, &it, 3);
    gtk_text_buffer_insert(buf, &it, "XYZ", -1);
    CHECK(g_text_changed == 2, "text buffer insert emits changed");
    gtk_text_buffer_get_bounds(buf, &start, &end);
    all = gtk_text_buffer_get_text(buf, &start, &end, FALSE);
    CHECK(strcmp(all, "helXYZlo\nworld\n") == 0, "text buffer insert at iter");
    g_free(all);
    gtk_text_buffer_get_iter_at_offset(buf, &it, 0);
    GtkTextMark *mark = gtk_text_buffer_create_mark(buf, "bookmark", &it, FALSE);
    CHECK(mark && gtk_text_buffer_get_mark(buf, "bookmark") == mark, "text mark create and lookup");
    gtk_text_buffer_get_iter_at_offset(buf, &it, 3);
    gtk_text_buffer_insert(buf, &it, "12", -1);
    GtkTextIter mit;
    gtk_text_buffer_get_iter_at_mark(buf, &mit, mark);
    CHECK(mit.offset == 0, "text mark before insertion stays at start");
    gtk_text_buffer_get_iter_at_offset(buf, &it, 0);
    gtk_text_buffer_move_mark(buf, mark, &it);
    gtk_text_buffer_get_iter_at_offset(buf, &it, 2);
    gtk_text_buffer_insert(buf, &it, "ab", -1);
    gtk_text_buffer_get_iter_at_mark(buf, &mit, mark);
    CHECK(mit.offset == 0, "text mark left gravity unchanged");
    gtk_text_buffer_get_iter_at_offset(buf, &it, 0);
    gtk_text_buffer_place_cursor(buf, &it);
    gtk_text_buffer_insert_at_cursor(buf, ">>", -1);
    gtk_text_buffer_get_iter_at_mark(buf, &mit, gtk_text_buffer_get_insert(buf));
    CHECK(mit.offset == 2, "insert_at_cursor moves insert mark");

    /* TextView editing and signals */
    GtkWidget *twin = gtk_window_new(GTK_WINDOW_TOPLEVEL);
    gtk_window_set_default_size(GTK_WINDOW(twin), 420, 180);
    GtkTextBuffer *vbuf = gtk_text_buffer_new(NULL);
    g_signal_connect(vbuf, "changed", G_CALLBACK(on_buffer_changed), NULL);
    GtkWidget *textview = gtk_text_view_new_with_buffer(vbuf);
    gtk_container_add(GTK_CONTAINER(twin), textview);
    CHECK(gtk_text_view_get_buffer(GTK_TEXT_VIEW(textview)) == vbuf, "text view buffer getter");
    OkUiContext *tctx = g_malloc0(sizeof(OkUiContext));
    ok_ui_init_theme(tctx, okgtk_font(), ok_theme_default());
    tctx->width = 420;
    tctx->height = 180;
    twin->uictx = tctx;
    okgtk_realize_tree(twin, tctx);
    okgtk_layout_and_sync(twin);
    CHECK(textview->okw && textview->okw->interactive && textview->okw->focusable, "text view core widget interactive");
    gtk_text_buffer_set_text(vbuf, "abc\ndef", -1);
    int changed_before = g_text_changed;
    /* top-left of first line */
    gtk_text_buffer_get_iter_at_offset(vbuf, &it, 0);
    gtk_text_buffer_place_cursor(vbuf, &it);
    /* End then type '!' */
    textview->okw->on_key(textview->okw, OK_KEY_END, 0);
    gtk_text_buffer_get_iter_at_mark(vbuf, &it, gtk_text_buffer_get_insert(vbuf));
    CHECK(it.offset == 3, "text view End moves cursor to line end");
    textview->okw->on_key(textview->okw, OK_KEY_CHAR, '!');
    CHECK(g_text_changed == changed_before + 1, "text view typing emits buffer changed");
    gtk_text_buffer_get_bounds(vbuf, &start, &end);
    all = gtk_text_buffer_get_text(vbuf, &start, &end, FALSE);
    CHECK(strcmp(all, "abc!\ndef") == 0, "text view inserts character");
    g_free(all);
    textview->okw->on_key(textview->okw, OK_KEY_RETURN, 0);
    textview->okw->on_key(textview->okw, OK_KEY_CHAR, 'X');
    textview->okw->on_key(textview->okw, OK_KEY_BACKSPACE, 0);
    gtk_text_buffer_get_bounds(vbuf, &start, &end);
    all = gtk_text_buffer_get_text(vbuf, &start, &end, FALSE);
    CHECK(strcmp(all, "abc!\n\ndef") == 0, "text view Return and Backspace");
    g_free(all);
    textview->okw->on_key(textview->okw, OK_KEY_LEFT, 0);
    textview->okw->on_key(textview->okw, OK_KEY_DELETE, 0);
    gtk_text_buffer_get_bounds(vbuf, &start, &end);
    all = gtk_text_buffer_get_text(vbuf, &start, &end, FALSE);
    CHECK(strcmp(all, "abc!\ndef") == 0, "text view Left and Delete");
    g_free(all);

    /* click caret placement on second line via core pointer hook */
    gtk_text_buffer_set_text(vbuf, "abc\ndef", -1);
    int fh = ok_font_px(okgtk_font());
    int lh = fh + 4;
    int cx = textview->okw->rect.x + 6 + 1;
    int cy = textview->okw->rect.y + 6 + lh + lh / 2;
    ok_ui_pointer_down(tctx, cx, cy);
    ok_ui_pointer_up(tctx, cx, cy);
    textview->okw->on_key(textview->okw, OK_KEY_CHAR, 'X');
    gtk_text_buffer_get_bounds(vbuf, &start, &end);
    all = gtk_text_buffer_get_text(vbuf, &start, &end, FALSE);
    CHECK(strcmp(all, "abc\nXdef") == 0, "text view mouse click places caret");
    g_free(all);

    /* read-only blocks edits but preserves navigation */
    gtk_text_view_set_editable(GTK_TEXT_VIEW(textview), FALSE);
    textview->okw->on_key(textview->okw, OK_KEY_CHAR, 'Q');
    gtk_text_buffer_get_bounds(vbuf, &start, &end);
    all = gtk_text_buffer_get_text(vbuf, &start, &end, FALSE);
    CHECK(strcmp(all, "abc\nXdef") == 0, "read-only text view ignores typing");
    g_free(all);
    gtk_text_view_set_editable(GTK_TEXT_VIEW(textview), TRUE);
    CHECK(gtk_text_view_get_editable(GTK_TEXT_VIEW(textview)), "text view editable getter");

    /* wheel scrolling and iter location */
    GString *many = g_string_new("");
    for (int i = 0; i < 40; i++) g_string_append_printf(many, "line%02d\n", i);
    gtk_text_buffer_set_text(vbuf, many->str, (gint)many->len);
    g_string_free(many, TRUE);
    okgtk_layout_and_sync(twin);
    int wheel = ok_ui_wheel(tctx, textview->okw->rect.x + 20, textview->okw->rect.y + 20, 1);
    CHECK(wheel == 1 && textview->text_scroll_line == 1, "text view wheel scrolls lines");
    gtk_text_buffer_get_iter_at_line(vbuf, &it, 2);
    gtk_text_view_scroll_to_iter(GTK_TEXT_VIEW(textview), &it, 0.0, FALSE, 0.0, 0.0);
    CHECK(textview->text_scroll_line >= 0, "text view scroll_to_iter within range");
    GdkRectangle loc;
    gtk_text_view_get_iter_location(GTK_TEXT_VIEW(textview), &it, &loc);
    CHECK(loc.height == lh && loc.width > 0, "text view iter location");
    int ly = 0, lh2 = 0;
    gtk_text_view_get_line_yrange(GTK_TEXT_VIEW(textview), &it, &ly, &lh2);
    CHECK(lh2 == lh, "text view line yrange");

    /* GtkTextIter helpers and buffer delete */
    gtk_text_buffer_get_iter_at_offset(vbuf, &it, 0);
    gtk_text_buffer_get_end_iter(vbuf, &end);
    GtkTextIter it2 = it;
    CHECK(gtk_text_iter_equal(&it, &it2), "text iter equal");
    gtk_text_iter_forward_char(&it2);
    CHECK(gtk_text_iter_compare(&it, &it2) < 0, "text iter compare");
    gtk_text_buffer_delete(vbuf, &it, &it2);
    gtk_text_buffer_get_bounds(vbuf, &start, &end);
    all = gtk_text_buffer_get_text(vbuf, &start, &end, FALSE);
    CHECK(all && all[0] && all[0] != 'l', "text buffer delete range");
    g_free(all);

    g_object_unref(vbuf);
    g_object_unref(twin);
    g_free(tctx);
    g_object_unref(buf);
}

int main(void) {
    test_glib_basics();
    test_glib_timers();
    test_gobject_signals();
    test_widgets_basic();
    test_switch_block_and_combo_signal();
    test_dialog_signals();
    test_layout_headless();
    test_notebook_layout_headless();
    test_dialog_layout_headless();
    test_new_widgets_headless();
    test_tree_text_headless();
    printf("%d checks passed\n", g_checks);
    return g_fail ? 1 : 0;
}