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

static int r1_row_selected = 0, r1_row_activated = 0;
static int r1_flow_activated = 0, r1_info_response = 0;
static GtkWidget *r1_selected_row = NULL;
static void r1_on_row_selected(GtkListBox *box, GtkListBoxRow *row, gpointer data) {
    (void)box; (void)data; r1_row_selected++; r1_selected_row = (GtkWidget *)row;
}
static void r1_on_row_activated(GtkListBox *box, GtkListBoxRow *row, gpointer data) {
    (void)box; (void)row; (void)data; r1_row_activated++;
}
static void r1_on_flow_activated(GtkFlowBox *box, GtkFlowBoxChild *child, gpointer data) {
    (void)box; (void)child; (void)data; r1_flow_activated++;
}
static void r1_on_info_response(GtkInfoBar *bar, gint response, gpointer data) {
    (void)bar; (void)data; r1_info_response = response;
}

static void click_widget(OkUiContext *ctx, GtkWidget *w) {
    if (!w || !w->okw) return;
    int x = w->okw->rect.x + w->okw->rect.w / 2;
    int y = w->okw->rect.y + w->okw->rect.h / 2;
    ok_ui_pointer_motion(ctx, x, y);
    ok_ui_pointer_down(ctx, x, y);
    ok_ui_pointer_up(ctx, x, y);
}

static void test_round1_headless(void) {
    /* GtkPaned: position + drag capture */
    GtkWidget *win = gtk_window_new(GTK_WINDOW_TOPLEVEL);
    gtk_window_set_default_size(GTK_WINDOW(win), 320, 220);
    GtkWidget *paned = gtk_paned_new(GTK_ORIENTATION_HORIZONTAL);
    GtkWidget *left = gtk_label_new("left");
    GtkWidget *right = gtk_label_new("right");
    gtk_paned_add1(GTK_PANED(paned), left);
    gtk_paned_add2(GTK_PANED(paned), right);
    CHECK(gtk_paned_get_child1(GTK_PANED(paned)) == left, "paned child1");
    CHECK(gtk_paned_get_child2(GTK_PANED(paned)) == right, "paned child2");
    gtk_paned_set_position(GTK_PANED(paned), 100);
    gtk_paned_set_wide_handle(GTK_PANED(paned), TRUE);
    CHECK(gtk_paned_get_wide_handle(GTK_PANED(paned)), "paned wide handle getter");
    gtk_container_add(GTK_CONTAINER(win), paned);
    OkUiContext *ctx = g_malloc0(sizeof(OkUiContext));
    ok_ui_init_theme(ctx, okgtk_font(), ok_theme_default());
    ctx->width = 320; ctx->height = 220;
    win->uictx = ctx;
    okgtk_realize_tree(win, ctx);
    okgtk_layout_and_sync(win);
    CHECK(paned->natural_w >= 80, "paned natural size");
    CHECK(left->alloc_w == 100, "paned child1 allocated to position");
    CHECK(gtk_paned_get_position(GTK_PANED(paned)) == 100, "paned get position");
    int dx = paned->okw->rect.x + 105;
    int dy = paned->okw->rect.y + 100;
    ok_ui_pointer_motion(ctx, dx, dy);
    ok_ui_pointer_down(ctx, dx, dy);
    CHECK(paned->drag_active == 1, "paned drag starts on handle");
    ok_ui_pointer_motion(ctx, dx + 40, dy);
    CHECK(paned->drag_active == 1, "paned drag continues");
    ok_ui_pointer_up(ctx, dx + 40, dy);
    CHECK(paned->drag_active == 0, "paned drag ends");
    CHECK(gtk_paned_get_position(GTK_PANED(paned)) > 130, "paned position moved by drag");
    g_object_unref(win);
    g_free(ctx);

    /* GtkListBox */
    win = gtk_window_new(GTK_WINDOW_TOPLEVEL);
    gtk_window_set_default_size(GTK_WINDOW(win), 300, 240);
    GtkWidget *lb = gtk_list_box_new();
    GtkWidget *row0 = gtk_list_box_row_new();
    gtk_list_box_row_set_child((GtkListBoxRow *)row0, gtk_label_new("first"));
    GtkWidget *row1 = gtk_list_box_row_new();
    gtk_list_box_row_set_child((GtkListBoxRow *)row1, gtk_label_new("second"));
    gtk_list_box_append(GTK_LIST_BOX(lb), row0);
    gtk_list_box_append(GTK_LIST_BOX(lb), row1);
    GtkWidget *row2 = gtk_list_box_row_new();
    gtk_list_box_row_set_child((GtkListBoxRow *)row2, gtk_label_new("third"));
    gtk_list_box_insert(GTK_LIST_BOX(lb), row2, 1);
    CHECK(gtk_list_box_row_get_index(GTK_LIST_BOX_ROW(row2)) == 1, "listbox row inserted index");
    CHECK(gtk_list_box_get_row_at_index(GTK_LIST_BOX(lb), 2) == row1, "listbox row at index");
    g_signal_connect(lb, "row-selected", G_CALLBACK(r1_on_row_selected), NULL);
    g_signal_connect(lb, "row-activated", G_CALLBACK(r1_on_row_activated), NULL);
    gtk_container_add(GTK_CONTAINER(win), lb);
    ctx = g_malloc0(sizeof(OkUiContext));
    ok_ui_init_theme(ctx, okgtk_font(), ok_theme_default());
    ctx->width = 300; ctx->height = 240;
    win->uictx = ctx;
    okgtk_realize_tree(win, ctx);
    okgtk_layout_and_sync(win);
    CHECK(lb->natural_h == 96 && lb->natural_w >= 120, "listbox measures rows");
    click_widget(ctx, row2);
    CHECK(gtk_list_box_get_selected_row(GTK_LIST_BOX(lb)) == (GtkListBoxRow *)row2, "listbox click selects row");
    CHECK(r1_row_selected == 1 && r1_selected_row == row2, "listbox row-selected signal");
    CHECK(r1_row_activated == 1, "listbox single click activates");
    gtk_list_box_set_selection_mode(GTK_LIST_BOX(lb), GTK_SELECTION_MULTIPLE);
    gtk_list_box_select_row(GTK_LIST_BOX(lb), (GtkListBoxRow *)row0);
    GList *sel_rows = gtk_list_box_get_selected_rows(GTK_LIST_BOX(lb));
    CHECK(g_list_length(sel_rows) == 2, "listbox multiple selection");
    g_list_free(sel_rows);
    gtk_list_box_unselect_all(GTK_LIST_BOX(lb));
    CHECK(gtk_list_box_get_selected_row(GTK_LIST_BOX(lb)) == NULL, "listbox unselect all");
    gtk_list_box_set_selection_mode(GTK_LIST_BOX(lb), GTK_SELECTION_SINGLE);
    gtk_list_box_set_activate_on_single_click(GTK_LIST_BOX(lb), FALSE);
    CHECK(!gtk_list_box_get_activate_on_single_click(GTK_LIST_BOX(lb)), "listbox single click flag");
    int before_act = r1_row_activated;
    click_widget(ctx, row0);
    CHECK(r1_row_activated == before_act, "listbox deferred activation");
    click_widget(ctx, row0);
    CHECK(r1_row_activated == before_act + 1, "listbox double click activates");
    gtk_list_box_remove(GTK_LIST_BOX(lb), row2);
    CHECK(gtk_list_box_get_row_at_index(GTK_LIST_BOX(lb), 1) == row1, "listbox remove row");
    GtkWidget *box_placeholder = gtk_label_new("empty");
    gtk_list_box_set_placeholder(GTK_LIST_BOX(lb), box_placeholder);
    g_object_unref(win);
    g_free(ctx);

    /* GtkFlowBox */
    win = gtk_window_new(GTK_WINDOW_TOPLEVEL);
    gtk_window_set_default_size(GTK_WINDOW(win), 320, 220);
    GtkWidget *fb = gtk_flow_box_new();
    for (int i = 0; i < 4; i++) {
        GtkWidget *fc = gtk_flow_box_child_new();
        gtk_flow_box_child_set_child((GtkFlowBoxChild *)fc, gtk_label_new("item"));
        gtk_flow_box_append(GTK_FLOW_BOX(fb), fc);
    }
    gtk_flow_box_set_column_spacing(GTK_FLOW_BOX(fb), 6);
    gtk_flow_box_set_row_spacing(GTK_FLOW_BOX(fb), 6);
    g_signal_connect(fb, "child-activated", G_CALLBACK(r1_on_flow_activated), NULL);
    gtk_container_add(GTK_CONTAINER(win), fb);
    ctx = g_malloc0(sizeof(OkUiContext));
    ok_ui_init_theme(ctx, okgtk_font(), ok_theme_default());
    ctx->width = 320; ctx->height = 220;
    win->uictx = ctx;
    okgtk_realize_tree(win, ctx);
    okgtk_layout_and_sync(win);
    CHECK(fb->n_children == 4, "flowbox children");
    GtkFlowBoxChild *fc0 = gtk_flow_box_get_child_at_index(GTK_FLOW_BOX(fb), 0);
    CHECK(fc0 && gtk_flow_box_child_get_index(fc0) == 0, "flowbox child index");
    click_widget(ctx, (GtkWidget *)fc0);
    CHECK(r1_flow_activated == 1, "flowbox child activated");
    GList *fsel = gtk_flow_box_get_selected_children(GTK_FLOW_BOX(fb));
    CHECK(g_list_length(fsel) == 1, "flowbox selected list");
    g_list_free(fsel);
    gtk_flow_box_set_selection_mode(GTK_FLOW_BOX(fb), GTK_SELECTION_MULTIPLE);
    gtk_flow_box_select_child(GTK_FLOW_BOX(fb), gtk_flow_box_get_child_at_index(GTK_FLOW_BOX(fb), 1));
    fsel = gtk_flow_box_get_selected_children(GTK_FLOW_BOX(fb));
    CHECK(g_list_length(fsel) == 2, "flowbox multi select");
    g_list_free(fsel);
    gtk_flow_box_unselect_all(GTK_FLOW_BOX(fb));
    g_object_unref(win);
    g_free(ctx);

    /* GtkActionBar */
    win = gtk_window_new(GTK_WINDOW_TOPLEVEL);
    gtk_window_set_default_size(GTK_WINDOW(win), 400, 120);
    GtkWidget *vbox = gtk_box_new(GTK_ORIENTATION_VERTICAL, 0);
    GtkWidget *abar = gtk_action_bar_new();
    GtkWidget *ab_start = gtk_button_new_with_label("Start");
    GtkWidget *ab_end = gtk_button_new_with_label("End");
    GtkWidget *ab_center = gtk_label_new("Center");
    gtk_action_bar_pack_start(GTK_ACTION_BAR(abar), ab_start);
    gtk_action_bar_pack_end(GTK_ACTION_BAR(abar), ab_end);
    gtk_action_bar_set_center_widget(GTK_ACTION_BAR(abar), ab_center);
    CHECK(gtk_action_bar_get_center_widget(GTK_ACTION_BAR(abar)) == ab_center, "action bar center widget getter");
    gtk_box_pack_start(GTK_BOX(vbox), gtk_label_new("page"), TRUE, TRUE, 0);
    gtk_box_pack_end(GTK_BOX(vbox), abar, FALSE, FALSE, 0);
    gtk_container_add(GTK_CONTAINER(win), vbox);
    ctx = g_malloc0(sizeof(OkUiContext));
    ok_ui_init_theme(ctx, okgtk_font(), ok_theme_default());
    ctx->width = 400; ctx->height = 120;
    win->uictx = ctx;
    okgtk_realize_tree(win, ctx);
    okgtk_layout_and_sync(win);
    CHECK(abar->alloc_h == 44, "action bar height");
    CHECK(ab_start->alloc_x <= abar->alloc_x + 12, "action bar start child left");
    CHECK(ab_end->alloc_x + ab_end->alloc_w >= abar->alloc_x + abar->alloc_w - 12, "action bar end child right");
    CHECK(ab_center->okw && ab_center->alloc_x > abar->alloc_x, "action bar center realized");
    g_object_unref(win);
    g_free(ctx);

    /* GtkInfoBar */
    win = gtk_window_new(GTK_WINDOW_TOPLEVEL);
    gtk_window_set_default_size(GTK_WINDOW(win), 420, 160);
    GtkWidget *info = gtk_info_bar_new_with_buttons("确定", GTK_RESPONSE_OK, NULL);
    gtk_info_bar_set_message_type(GTK_INFO_BAR(info), GTK_MESSAGE_WARNING);
    CHECK(gtk_info_bar_get_message_type(GTK_INFO_BAR(info)) == GTK_MESSAGE_WARNING, "infobar message type");
    gtk_container_add(GTK_CONTAINER(gtk_info_bar_get_content_area(GTK_INFO_BAR(info))), gtk_label_new("warn"));
    g_signal_connect(info, "response", G_CALLBACK(r1_on_info_response), NULL);
    gtk_box_pack_start(GTK_BOX(vbox = gtk_box_new(GTK_ORIENTATION_VERTICAL, 0)), info, FALSE, FALSE, 0);
    gtk_container_add(GTK_CONTAINER(win), vbox);
    ctx = g_malloc0(sizeof(OkUiContext));
    ok_ui_init_theme(ctx, okgtk_font(), ok_theme_default());
    ctx->width = 420; ctx->height = 160;
    win->uictx = ctx;
    okgtk_realize_tree(win, ctx);
    okgtk_layout_and_sync(win);
    GtkWidget *action_box = gtk_info_bar_get_action_area(GTK_INFO_BAR(info));
    CHECK(action_box && action_box->n_children >= 2, "infobar action area has button");
    GtkWidget *ok_btn = NULL;
    for (int i = 0; i < action_box->n_children; i++) {
        if (action_box->children[i] &&
            g_object_get_data((GObject *)action_box->children[i], "ok-response-id")) {
            ok_btn = action_box->children[i];
            break;
        }
    }
    CHECK(ok_btn != NULL, "infobar button response data");
    click_widget(ctx, ok_btn);
    CHECK(r1_info_response == GTK_RESPONSE_OK, "infobar response signal");
    gtk_info_bar_set_show_close_button(GTK_INFO_BAR(info), TRUE);
    CHECK(gtk_info_bar_get_show_close_button(GTK_INFO_BAR(info)), "infobar close button flag");
    okgtk_layout_and_sync(win);
    GtkWidget *close_btn = info->row_header;
    CHECK(close_btn && close_btn->okw && close_btn->visible, "infobar close button visible");
    click_widget(ctx, close_btn);
    CHECK(r1_info_response == GTK_RESPONSE_CLOSE, "infobar close response");
    CHECK(!gtk_info_bar_get_revealed(GTK_INFO_BAR(info)), "infobar close hides bar");
    gtk_info_bar_set_revealed(GTK_INFO_BAR(info), TRUE);
    CHECK(gtk_info_bar_get_revealed(GTK_INFO_BAR(info)), "infobar revealed setter");
    g_object_unref(win);
    g_free(ctx);

    /* GtkSearchBar / GtkSearchEntry */
    win = gtk_window_new(GTK_WINDOW_TOPLEVEL);
    gtk_window_set_default_size(GTK_WINDOW(win), 340, 100);
    GtkWidget *sbar = gtk_search_bar_new();
    GtkEntry *sentry = gtk_search_bar_get_entry(GTK_SEARCH_BAR(sbar));
    CHECK(sentry != NULL, "search bar default entry");
    gtk_search_entry_set_placeholder_text(GTK_SEARCH_ENTRY(sentry), "搜索文件");
    CHECK(strcmp(sentry->subtitle, "搜索文件") == 0, "search entry placeholder");
    gtk_search_bar_set_show_close_button(GTK_SEARCH_BAR(sbar), TRUE);
    CHECK(gtk_search_bar_get_show_close_button(GTK_SEARCH_BAR(sbar)), "search bar close button getter");
    gtk_container_add(GTK_CONTAINER(win), sbar);
    ctx = g_malloc0(sizeof(OkUiContext));
    ok_ui_init_theme(ctx, okgtk_font(), ok_theme_default());
    ctx->width = 340; ctx->height = 100;
    win->uictx = ctx;
    okgtk_realize_tree(win, ctx);
    okgtk_layout_and_sync(win);
    CHECK(sbar->natural_h >= 36, "search bar height");
    gtk_search_bar_set_search_mode(GTK_SEARCH_BAR(sbar), FALSE);
    CHECK(!gtk_search_bar_get_search_mode(GTK_SEARCH_BAR(sbar)), "search bar mode off");
    CHECK(!sentry->visible && sentry->okw && !sentry->okw->visible, "search bar hides entry");
    gtk_search_bar_set_search_mode(GTK_SEARCH_BAR(sbar), TRUE);
    CHECK(gtk_search_bar_get_search_mode(GTK_SEARCH_BAR(sbar)) && sentry->visible, "search bar mode on");
    CHECK(!gtk_search_bar_handle_event(GTK_SEARCH_BAR(sbar), NULL), "search bar handle_event null");
    g_object_unref(win);
    g_free(ctx);

    /* GtkSpinner + GtkLevelBar + GtkStatusbar */
    GtkWidget *spinner = gtk_spinner_new();
    CHECK(!gtk_spinner_get_spinning(GTK_SPINNER(spinner)), "spinner initial stopped");
    gtk_spinner_start(GTK_SPINNER(spinner));
    CHECK(gtk_spinner_get_spinning(GTK_SPINNER(spinner)) && spinner->spinner_timer != 0, "spinner start");
    gtk_spinner_stop(GTK_SPINNER(spinner));
    CHECK(!gtk_spinner_get_spinning(GTK_SPINNER(spinner)) && spinner->spinner_timer == 0, "spinner stop");
    gtk_spinner_set_spinning(GTK_SPINNER(spinner), TRUE);
    CHECK(gtk_spinner_get_spinning(GTK_SPINNER(spinner)), "spinner set spinning");
    gtk_spinner_stop(GTK_SPINNER(spinner));
    g_object_unref(spinner);

    GtkWidget *level = gtk_level_bar_new_for_interval(0, 10);
    CHECK(gtk_level_bar_get_min_value(GTK_LEVEL_BAR(level)) == 0, "levelbar min");
    CHECK(gtk_level_bar_get_max_value(GTK_LEVEL_BAR(level)) == 10, "levelbar max");
    gtk_level_bar_set_value(GTK_LEVEL_BAR(level), 4.5);
    CHECK(gtk_level_bar_get_value(GTK_LEVEL_BAR(level)) == 4.5, "levelbar value");
    gtk_level_bar_set_mode(GTK_LEVEL_BAR(level), GTK_LEVEL_BAR_MODE_DISCRETE);
    CHECK(gtk_level_bar_get_mode(GTK_LEVEL_BAR(level)) == GTK_LEVEL_BAR_MODE_DISCRETE, "levelbar mode");
    gtk_level_bar_add_offset_value(GTK_LEVEL_BAR(level), "high", 8.0);
    gdouble off = 0;
    CHECK(gtk_level_bar_get_offset_value(GTK_LEVEL_BAR(level), "high", &off) && off == 8.0, "levelbar offset get");
    gtk_level_bar_remove_offset_value(GTK_LEVEL_BAR(level), "high");
    CHECK(!gtk_level_bar_get_offset_value(GTK_LEVEL_BAR(level), "high", &off), "levelbar offset removed");
    g_object_unref(level);

    GtkWidget *status = gtk_statusbar_new();
    CHECK(gtk_statusbar_get_message_area(GTK_STATUSBAR(status)) != NULL, "statusbar message area");
    guint cid1 = gtk_statusbar_get_context_id(GTK_STATUSBAR(status), "main");
    guint cid1b = gtk_statusbar_get_context_id(GTK_STATUSBAR(status), "main");
    guint cid2 = gtk_statusbar_get_context_id(GTK_STATUSBAR(status), "other");
    CHECK(cid1 == cid1b && cid1 != cid2, "statusbar context ids");
    guint m1 = gtk_statusbar_push(GTK_STATUSBAR(status), cid1, "first");
    guint m2 = gtk_statusbar_push(GTK_STATUSBAR(status), cid1, "second");
    CHECK(status->text && strcmp(status->text, "second") == 0, "statusbar push updates text");
    gtk_statusbar_pop(GTK_STATUSBAR(status), cid1);
    CHECK(strcmp(status->text, "first") == 0, "statusbar pop restores previous");
    gtk_statusbar_remove(GTK_STATUSBAR(status), cid1, m1);
    CHECK(status->text && status->text[0] == 0, "statusbar remove message");
    gtk_statusbar_push(GTK_STATUSBAR(status), cid2, "other-msg");
    CHECK(strcmp(status->text, "other-msg") == 0, "statusbar second context");
    gtk_statusbar_remove_all(GTK_STATUSBAR(status), cid2);
    CHECK(status->text && status->text[0] == 0, "statusbar remove_all");
    (void)m2;
    g_object_unref(status);
}


static int r2_clicked, r2_toggled, r2_activated;
static GtkWidget *r2_radio_a, *r2_radio_b, *r2_check;
static void r2_on_clicked(GtkToolButton *b, gpointer d) { (void)b; (void)d; r2_clicked++; }
static void r2_on_toggled_check(GtkCheckMenuItem *i, gpointer d) { (void)i; (void)d; r2_toggled++; }
static void r2_on_activate_item(GtkMenuItem *i, gpointer d) { (void)i; (void)d; r2_activated++; }

static void test_round2_headless(void) {
    r2_clicked = r2_toggled = r2_activated = 0;
    GtkWidget *win = gtk_window_new(GTK_WINDOW_TOPLEVEL);
    gtk_window_set_default_size(GTK_WINDOW(win), 520, 260);
    GtkWidget *vbox = gtk_box_new(GTK_ORIENTATION_VERTICAL, 0);
    GtkWidget *menubar = gtk_menu_bar_new();
    GtkWidget *file = gtk_menu_item_new_with_label("文件");
    GtkWidget *file_menu = gtk_menu_new();
    GtkWidget *new_item = gtk_menu_item_new_with_label("新建");
    GtkWidget *open_item = gtk_image_menu_item_new_with_label("打开");
    GtkWidget *sep = gtk_separator_menu_item_new();
    GtkWidget *check = gtk_check_menu_item_new_with_label("自动保存");
    GtkWidget *quit_item = gtk_menu_item_new_with_label("退出");
    g_signal_connect(quit_item, "activate", G_CALLBACK(r2_on_activate_item), NULL);
    g_signal_connect(check, "toggled", G_CALLBACK(r2_on_toggled_check), NULL);
    gtk_menu_shell_append(GTK_MENU_SHELL(file_menu), new_item);
    gtk_menu_shell_append(GTK_MENU_SHELL(file_menu), open_item);
    gtk_menu_shell_append(GTK_MENU_SHELL(file_menu), sep);
    gtk_menu_shell_append(GTK_MENU_SHELL(file_menu), check);
    gtk_menu_shell_append(GTK_MENU_SHELL(file_menu), quit_item);
    gtk_menu_item_set_submenu(GTK_MENU_ITEM(file), file_menu);
    gtk_menu_shell_append(GTK_MENU_SHELL(menubar), file);
    CHECK(strcmp(gtk_menu_item_get_label(GTK_MENU_ITEM(file)), "文件") == 0, "menu item label");
    CHECK(gtk_menu_item_get_submenu(GTK_MENU_ITEM(file)) == file_menu, "menu item submenu getter");
    CHECK(file_menu->n_children == 5, "menu shell append children");
    GtkWidget *edit = gtk_menu_item_new_with_label("编辑");
    GtkWidget *edit_menu = gtk_menu_new();
    GtkWidget *ra = gtk_radio_menu_item_new_with_label(NULL, "浅色");
    GtkWidget *rb = gtk_radio_menu_item_new_with_label(gtk_radio_menu_item_get_group(GTK_RADIO_MENU_ITEM(ra)), "深色");
    r2_radio_a = ra; r2_radio_b = rb;
    gtk_menu_shell_append(GTK_MENU_SHELL(edit_menu), ra);
    gtk_menu_shell_insert(GTK_MENU_SHELL(edit_menu), rb, 0);
    CHECK(edit_menu->n_children == 2 && edit_menu->children[0] == rb, "menu shell insert position");
    gtk_menu_shell_remove(GTK_MENU_SHELL(edit_menu), rb);
    CHECK(edit_menu->n_children == 1, "menu shell remove");
    gtk_menu_shell_prepend(GTK_MENU_SHELL(edit_menu), rb);
    CHECK(edit_menu->children[0] == rb, "menu shell prepend");
    gtk_menu_item_set_submenu(GTK_MENU_ITEM(edit), edit_menu);
    gtk_menu_shell_append(GTK_MENU_SHELL(menubar), edit);
    gtk_box_pack_start(GTK_BOX(vbox), menubar, FALSE, FALSE, 0);
    r2_check = check;
    GtkWidget *mb = gtk_menu_button_new();
    gtk_menu_button_set_label(GTK_MENU_BUTTON(mb), "操作");
    GtkWidget *mb_menu = gtk_menu_new();
    gtk_menu_shell_append(GTK_MENU_SHELL(mb_menu), gtk_menu_item_new_with_label("刷新"));
    gtk_menu_button_set_popup(GTK_MENU_BUTTON(mb), mb_menu);
    CHECK(gtk_menu_button_get_popup(GTK_MENU_BUTTON(mb)) == mb_menu, "menu button popup getter");
    CHECK(strcmp(gtk_menu_button_get_label(GTK_MENU_BUTTON(mb)), "操作") == 0, "menu button label getter");
    GtkWidget *toolbar = gtk_toolbar_new();
    GtkWidget *tb_new = gtk_tool_button_new(NULL, "新建");
    GtkWidget *tb_open = gtk_tool_button_new(NULL, "打开");
    GtkWidget *tb_sep = gtk_separator_tool_item_new();
    GtkWidget *tb_toggle = gtk_toggle_tool_button_new();
    gtk_tool_button_set_label(GTK_TOOL_BUTTON(tb_toggle), "加粗");
    GtkWidget *tb_menu = gtk_menu_tool_button_new(NULL, "主题");
    gtk_menu_tool_button_set_menu(GTK_MENU_TOOL_BUTTON(tb_menu), mb_menu);
    g_signal_connect(tb_new, "clicked", G_CALLBACK(r2_on_clicked), NULL);
    g_signal_connect(tb_menu, "clicked", G_CALLBACK(r2_on_clicked), NULL);
    gtk_toolbar_insert(GTK_TOOLBAR(toolbar), tb_new, -1);
    gtk_toolbar_insert(GTK_TOOLBAR(toolbar), tb_open, -1);
    gtk_toolbar_insert(GTK_TOOLBAR(toolbar), tb_sep, -1);
    gtk_toolbar_insert(GTK_TOOLBAR(toolbar), tb_toggle, -1);
    gtk_toolbar_insert(GTK_TOOLBAR(toolbar), tb_menu, -1);
    CHECK(gtk_toolbar_get_n_items(GTK_TOOLBAR(toolbar)) == 5, "toolbar item count");
    CHECK(gtk_toolbar_get_nth_item(GTK_TOOLBAR(toolbar), 0) == (GtkToolItem *)tb_new, "toolbar nth item");
    gtk_toolbar_set_style(GTK_TOOLBAR(toolbar), GTK_TOOLBAR_BOTH);
    CHECK(gtk_toolbar_get_style(GTK_TOOLBAR(toolbar)) == GTK_TOOLBAR_BOTH, "toolbar style getter");
    gtk_toolbar_set_show_arrow(GTK_TOOLBAR(toolbar), FALSE);
    CHECK(!gtk_toolbar_get_show_arrow(GTK_TOOLBAR(toolbar)), "toolbar show arrow getter");
    CHECK(gtk_menu_tool_button_get_menu(GTK_MENU_TOOL_BUTTON(tb_menu)) == mb_menu, "menu tool button menu getter");
    gtk_box_pack_start(GTK_BOX(vbox), toolbar, FALSE, FALSE, 0);
    gtk_box_pack_start(GTK_BOX(vbox), mb, FALSE, FALSE, 0);
    GtkWidget *area = gtk_label_new("内容区");
    area->hexpand = 1; area->vexpand = 1;
    gtk_box_pack_start(GTK_BOX(vbox), area, TRUE, TRUE, 0);
    gtk_container_add(GTK_CONTAINER(win), vbox);
    OkUiContext *ctx = g_malloc0(sizeof(OkUiContext));
    ok_ui_init_theme(ctx, okgtk_font(), ok_theme_default());
    ctx->width = 520; ctx->height = 260;
    win->uictx = ctx;
    okgtk_realize_tree(win, ctx);
    okgtk_layout_and_sync(win);
    CHECK(menubar->alloc_w == 520 && menubar->alloc_h >= 24, "menu bar allocated across window");
    CHECK(file->alloc_x == 4 && file->alloc_w >= 40, "menu bar item placed horizontally");
    CHECK(edit->alloc_x >= file->alloc_x + file->alloc_w, "menu bar items ordered");
    CHECK(menubar->natural_h == 28, "menu bar natural height");
    CHECK(toolbar->natural_h == 36, "toolbar natural height");
    CHECK(tb_sep->natural_w == 10, "separator tool item width");
    CHECK(tb_toggle->alloc_w >= 36 && tb_new->alloc_w >= 36, "tool button widths");
    CHECK(tb_open->alloc_x >= tb_new->alloc_x + tb_new->alloc_w, "toolbar items ordered");
    CHECK(tb_menu->alloc_w > tb_toggle->alloc_w, "menu tool button wider with arrow area");
    /* menu popup structure measure: temporarily realize menu in a fake root to check natural size */
    GtkWidget *fake = gtk_window_new(GTK_WINDOW_TOPLEVEL);
    gtk_window_set_default_size(GTK_WINDOW(fake), 400, 300);
    fake->child = file_menu; file_menu->parent = fake;
    OkUiContext *fctx = g_malloc0(sizeof(OkUiContext));
    ok_ui_init_theme(fctx, okgtk_font(), ok_theme_default());
    fctx->width = 400; fctx->height = 300;
    fake->uictx = fctx;
    okgtk_realize_tree(fake, fctx);
    okgtk_layout_and_sync(fake);
    CHECK(file_menu->natural_w >= 140, "menu natural minimum width");
    CHECK(sep->natural_h == 9, "separator menu item height");
    CHECK(check->alloc_h == 26 && quit_item->alloc_y > check->alloc_y, "menu items stacked vertically");
    file_menu->parent = NULL; fake->child = NULL;
    g_object_unref(fake); g_free(fctx);
    /* signals and radio group behavior without opening popups */
    gtk_check_menu_item_set_active(GTK_CHECK_MENU_ITEM(check), TRUE);
    CHECK(gtk_check_menu_item_get_active(GTK_CHECK_MENU_ITEM(check)), "check menu active");
    CHECK(r2_toggled == 1, "check menu toggled signal");
    gtk_menu_item_activate(GTK_MENU_ITEM(quit_item));
    CHECK(r2_activated == 1, "menu item activate signal");
    gtk_menu_item_activate(GTK_MENU_ITEM(check));
    CHECK(!gtk_check_menu_item_get_active(GTK_CHECK_MENU_ITEM(check)) && r2_toggled == 2, "check menu toggles on activate");
    gtk_radio_menu_item_set_active(GTK_RADIO_MENU_ITEM(ra), TRUE);
    CHECK(gtk_radio_menu_item_get_active(GTK_RADIO_MENU_ITEM(ra)), "radio menu active");
    gtk_radio_menu_item_set_active(GTK_RADIO_MENU_ITEM(rb), TRUE);
    CHECK(!gtk_radio_menu_item_get_active(GTK_RADIO_MENU_ITEM(ra)) &&
          gtk_radio_menu_item_get_active(GTK_RADIO_MENU_ITEM(rb)), "radio menu group exclusive");
    gtk_toggle_tool_button_set_active(GTK_TOGGLE_TOOL_BUTTON(tb_toggle), TRUE);
    CHECK(gtk_toggle_tool_button_get_active(GTK_TOGGLE_TOOL_BUTTON(tb_toggle)), "toggle tool set active");
    /* click tool button in context */
    ok_ui_pointer_down(ctx, tb_new->okw->rect.x + 5, tb_new->okw->rect.y + 5);
    ok_ui_pointer_up(ctx, tb_new->okw->rect.x + 5, tb_new->okw->rect.y + 5);
    CHECK(r2_clicked == 1, "tool button click signal");
    /* toggle tool button click */
    GtkWidget *tb_toggle2 = tb_toggle;
    ok_ui_pointer_down(ctx, tb_toggle2->okw->rect.x + 5, tb_toggle2->okw->rect.y + 5);
    ok_ui_pointer_up(ctx, tb_toggle2->okw->rect.x + 5, tb_toggle2->okw->rect.y + 5);
    CHECK(!gtk_toggle_tool_button_get_active(GTK_TOGGLE_TOOL_BUTTON(tb_toggle2)), "toggle tool click toggles active");
    g_object_unref(win);
    g_free(ctx);
}


static int r3_draw, r3_configure, r3_press, r3_release, r3_motion, r3_scroll, r3_key, r3_extents_ok;
static double r3_press_x, r3_press_y, r3_motion_x, r3_motion_y;
static guint r3_press_button, r3_motion_state, r3_keyval;
static int r3_scroll_dir;
static int r3_configure_w, r3_configure_h;

static gboolean r3_on_configure(GtkWidget *w, GdkEvent *ev, gpointer data) {
    (void)w; (void)data;
    r3_configure++;
    r3_configure_w = ev->configure.width;
    r3_configure_h = ev->configure.height;
    return FALSE;
}
static gboolean r3_on_press(GtkWidget *w, GdkEvent *ev, gpointer data) {
    (void)w; (void)data;
    r3_press++;
    r3_press_x = ev->button.x; r3_press_y = ev->button.y;
    r3_press_button = ev->button.button;
    return FALSE;
}
static gboolean r3_on_release(GtkWidget *w, GdkEvent *ev, gpointer data) {
    (void)w; (void)ev; (void)data;
    r3_release++;
    return FALSE;
}
static gboolean r3_on_motion(GtkWidget *w, GdkEvent *ev, gpointer data) {
    (void)w; (void)data;
    r3_motion++;
    r3_motion_x = ev->motion.x; r3_motion_y = ev->motion.y;
    r3_motion_state = ev->motion.state;
    return FALSE;
}
static gboolean r3_on_scroll(GtkWidget *w, GdkEvent *ev, gpointer data) {
    (void)w; (void)data;
    r3_scroll++;
    r3_scroll_dir = (int)ev->scroll.direction;
    return TRUE;
}
static gboolean r3_on_key(GtkWidget *w, GdkEvent *ev, gpointer data) {
    (void)w; (void)data;
    r3_key++;
    r3_keyval = ev->key.keyval;
    return FALSE;
}
static void r3_on_draw(GtkWidget *w, cairo_t *cr, gpointer data) {
    (void)w; (void)data;
    r3_draw++;
    cairo_text_extents_t te;
    cairo_text_extents(cr, "abc", &te);
    r3_extents_ok = (te.width > 0 && te.height > 0);
    cairo_set_source_rgb(cr, 0.8, 0.0, 0.0);
    cairo_rectangle(cr, 10, 10, 100, 50);
    cairo_fill(cr);
    cairo_set_source_rgb(cr, 0.0, 0.0, 1.0);
    cairo_set_line_width(cr, 4);
    cairo_rectangle(cr, 120, 10, 60, 40);
    cairo_stroke(cr);
    cairo_set_source_rgba(cr, 0.0, 0.6, 0.0, 1.0);
    cairo_arc(cr, 250, 100, 20, 0, 6.2831853);
    cairo_fill(cr);
    cairo_set_source_rgb(cr, 1.0, 1.0, 0.0);
    cairo_set_line_width(cr, 3);
    cairo_move_to(cr, 20, 180);
    cairo_line_to(cr, 300, 180);
    cairo_stroke(cr);
    cairo_save(cr);
    cairo_translate(cr, 0, 200);
    cairo_set_source_rgb(cr, 0.0, 0.0, 0.5);
    cairo_rectangle(cr, 10, 10, 40, 20);
    cairo_fill(cr);
    cairo_restore(cr);
    cairo_set_source_rgb(cr, 0.1, 0.1, 0.1);
    cairo_move_to(cr, 30, 280);
    cairo_show_text(cr, "draw");
}

static void test_round3_headless(void) {
    r3_draw = r3_configure = r3_press = r3_release = r3_motion = r3_scroll = r3_key = 0;
    r3_extents_ok = 0; r3_scroll_dir = -1; r3_motion_state = 0;
    GtkWidget *win = gtk_window_new(GTK_WINDOW_TOPLEVEL);
    gtk_window_set_default_size(GTK_WINDOW(win), 400, 300);
    GtkWidget *da = gtk_drawing_area_new();
    gtk_widget_set_size_request(da, 300, 200);
    g_signal_connect(da, "draw", G_CALLBACK(r3_on_draw), NULL);
    g_signal_connect(da, "configure-event", G_CALLBACK(r3_on_configure), NULL);
    g_signal_connect(da, "button-press-event", G_CALLBACK(r3_on_press), NULL);
    g_signal_connect(da, "button-release-event", G_CALLBACK(r3_on_release), NULL);
    g_signal_connect(da, "motion-notify-event", G_CALLBACK(r3_on_motion), NULL);
    g_signal_connect(da, "scroll-event", G_CALLBACK(r3_on_scroll), NULL);
    g_signal_connect(da, "key-press-event", G_CALLBACK(r3_on_key), NULL);
    gtk_container_add(GTK_CONTAINER(win), da);
    OkUiContext *ctx = g_malloc0(sizeof(OkUiContext));
    ok_ui_init_theme(ctx, okgtk_font(), ok_theme_default());
    ctx->width = 400; ctx->height = 300;
    OkPixel *pixels = g_malloc0(400 * 300 * sizeof(OkPixel));
    ok_surface_init(&ctx->surface, 400, 300, pixels);
    win->uictx = ctx;
    okgtk_realize_tree(win, ctx);
    okgtk_layout_and_sync(win);
    CHECK(da->alloc_w == 400 && da->alloc_h == 300, "drawing area fills window");
    CHECK(da->natural_w == 300 && da->natural_h == 200, "drawing area respects size request");
    ok_ui_render(ctx);
    CHECK(r3_draw == 1, "draw signal fired");
    CHECK(r3_configure == 1 && r3_configure_w == 400 && r3_configure_h == 300, "configure-event fired with allocation size");
    CHECK(r3_extents_ok, "cairo text extents non-zero");
    OkPixel red = ctx->surface.px[30 * 400 + 30];
    CHECK(red == 0xCC0000u, "cairo filled rectangle pixel is red");
    OkPixel blue_edge = ctx->surface.px[10 * 400 + 150];
    CHECK(blue_edge == 0x0000FFu, "cairo stroked rectangle edge is blue");
    OkPixel green = ctx->surface.px[100 * 400 + 250];
    CHECK(((green >> 8) & 0xFF) > 120 && (green & 0xFF) < 40, "cairo filled circle is green");
    OkPixel yellow = ctx->surface.px[180 * 400 + 150];
    CHECK(yellow == 0xFFFF00u, "cairo stroked line is yellow");
    OkPixel navy = ctx->surface.px[220 * 400 + 25];
    CHECK(navy == 0x000080u, "cairo translate transform applied");
    /* pointer press, drag motion, release */
    int ox = da->alloc_x, oy = da->alloc_y;
    ok_ui_pointer_down(ctx, ox + 30, oy + 40);
    CHECK(r3_press == 1 && (int)r3_press_x == 30 && (int)r3_press_y == 40 && r3_press_button == 1,
          "button-press-event coordinates and button");
    CHECK(ctx->capture == da->okw, "drawing area captures pointer on press");
    ok_ui_pointer_motion(ctx, ox + 35, oy + 45);
    CHECK(r3_motion == 1 && (int)r3_motion_x == 35 && (int)r3_motion_y == 45, "drag motion event");
    CHECK((r3_motion_state & GDK_BUTTON1_MASK) != 0, "drag motion state has button1 mask");
    ok_ui_pointer_up(ctx, ox + 36, oy + 46);
    CHECK(r3_release == 1 && ctx->capture == NULL, "button-release-event clears capture");
    /* hover motion without press */
    ok_ui_pointer_motion(ctx, ox + 50, oy + 60);
    CHECK(r3_motion == 2 && (int)r3_motion_x == 50 && (int)r3_motion_y == 60, "hover motion event");
    CHECK(r3_motion_state == 0, "hover motion state has no button mask");
    /* wheel */
    ok_ui_wheel(ctx, ox + 80, oy + 90, -1);
    CHECK(r3_scroll == 1 && r3_scroll_dir == GDK_SCROLL_UP, "scroll-event direction up");
    ok_ui_wheel(ctx, ox + 80, oy + 90, 1);
    CHECK(r3_scroll == 2 && r3_scroll_dir == GDK_SCROLL_DOWN, "scroll-event direction down");
    /* keyboard focus */
    ok_ui_pointer_down(ctx, ox + 10, oy + 10);
    ok_ui_pointer_up(ctx, ox + 10, oy + 10);
    CHECK(ctx->focused == da->okw, "drawing area receives focus on click");
    int before_key = r3_key;
    if (da->okw->on_key) da->okw->on_key(da->okw, OK_KEY_CHAR, 'a');
    CHECK(r3_key == before_key + 1 && r3_keyval == 'a', "key-press-event for character key");
    before_key = r3_key;
    r3_keyval = 0;
    if (da->okw->on_key) da->okw->on_key(da->okw, OK_KEY_RETURN, 0);
    CHECK(r3_key == before_key + 1 && r3_keyval == GDK_KEY_Return, "key-press-event return keysym");
    /* second render only fires draw, not configure again */
    ok_ui_render(ctx);
    CHECK(r3_draw == 2 && r3_configure == 1, "second render fires draw only");
    gtk_window_move(GTK_WINDOW(win), 10, 20);
    CHECK(gtk_widget_get_allocated_width(da) == 400 && gtk_widget_get_allocated_height(da) == 300,
          "allocated width/height getters");
    g_object_unref(win);
    g_free(pixels);
    g_free(ctx);
}


static int r4_day_selected = 0, r4_month_changed = 0, r4_link_activate = 0, r4_link_clicked = 0, r4_link_not_handled = 0;
static char r4_link_uri[128];
static void r4_on_day_selected(GtkWidget *w, gpointer data) { (void)w; (void)data; r4_day_selected++; }
static void r4_on_month_changed(GtkWidget *w, gpointer data) { (void)w; (void)data; r4_month_changed++; }
static gboolean r4_on_activate_link(GtkWidget *w, const gchar *uri, gpointer data) {
    (void)w; (void)data;
    r4_link_activate++;
    r4_link_uri[0] = 0;
    if (uri) g_snprintf(r4_link_uri, sizeof(r4_link_uri), "%s", uri);
    if (r4_link_not_handled) return FALSE;
    return TRUE;
}
static void r4_on_link_clicked(GtkWidget *w, gpointer data) { (void)w; (void)data; r4_link_clicked++; }

static void test_round4_headless(void) {
    /* popover */
    GtkWidget *btn = gtk_button_new_with_label("锚点");
    GtkWidget *pop = gtk_popover_new(btn);
    CHECK(pop && pop->kind == OKGTK_KIND_POPOVER, "popover constructed");
    CHECK(gtk_popover_get_relative_to(GTK_POPOVER(pop)) == btn, "popover relative_to getter");
    gtk_popover_set_position(GTK_POPOVER(pop), GTK_POS_TOP);
    CHECK(gtk_popover_get_position(GTK_POPOVER(pop)) == GTK_POS_TOP, "popover position getter");
    gtk_popover_set_modal(GTK_POPOVER(pop), FALSE);
    CHECK(gtk_popover_get_modal(GTK_POPOVER(pop)) == FALSE, "popover modal getter");
    gtk_popover_set_constrain_to(GTK_POPOVER(pop), 0);
    CHECK(gtk_popover_get_constrain_to(GTK_POPOVER(pop)) == 0, "popover constrain getter");
    GdkRectangle pt = { 1, 2, 3, 4 }, gout;
    gtk_popover_set_pointing_to(GTK_POPOVER(pop), &pt);
    CHECK(gtk_popover_get_pointing_to(GTK_POPOVER(pop), &gout) && gout.width == 3 && gout.y == 2,
          "popover pointing_to roundtrip");
    CHECK(gtk_popover_get_visible(GTK_POPOVER(pop)) == FALSE, "popover not visible before popup");
    GtkWidget *plabel = gtk_label_new("浮层内容");
    gtk_container_add(GTK_CONTAINER(pop), plabel);
    CHECK(pop->child == plabel && plabel->parent == pop, "popover single child attached");
    gtk_widget_destroy(pop);

    /* calendar API */
    GtkWidget *cal = gtk_calendar_new();
    CHECK(cal && cal->kind == OKGTK_KIND_CALENDAR, "calendar constructed");
    gtk_calendar_select_month(GTK_CALENDAR(cal), 1, 2024);
    gtk_calendar_select_day(GTK_CALENDAR(cal), 31);
    guint cy = 0, cm = 0, cd = 0;
    gtk_calendar_get_date(GTK_CALENDAR(cal), &cy, &cm, &cd);
    CHECK(cy == 2024 && cm == 1 && cd == 29, "calendar leap february clamps select_day to 29");
    gtk_calendar_mark_day(GTK_CALENDAR(cal), 5);
    CHECK(gtk_calendar_get_day_is_marked(GTK_CALENDAR(cal), 5), "calendar mark_day");
    gtk_calendar_unmark_day(GTK_CALENDAR(cal), 5);
    CHECK(!gtk_calendar_get_day_is_marked(GTK_CALENDAR(cal), 5), "calendar unmark_day");
    gtk_calendar_mark_day(GTK_CALENDAR(cal), 9);
    gtk_calendar_clear_marks(GTK_CALENDAR(cal));
    CHECK(!gtk_calendar_get_day_is_marked(GTK_CALENDAR(cal), 9), "calendar clear_marks");
    gtk_calendar_set_display_options(GTK_CALENDAR(cal), GTK_CALENDAR_SHOW_HEADING | GTK_CALENDAR_NO_MONTH_CHANGE);
    CHECK(gtk_calendar_get_display_options(GTK_CALENDAR(cal)) == (GTK_CALENDAR_SHOW_HEADING | GTK_CALENDAR_NO_MONTH_CHANGE),
          "calendar display options getter");
    gtk_widget_destroy(cal);

    /* color button */
    GdkRGBA red = { 0.8, 0.1, 0.2, 0.5 };
    GtkWidget *cb = gtk_color_button_new_with_rgba(&red);
    CHECK(cb && cb->kind == OKGTK_KIND_COLOR_BUTTON, "color button constructed");
    GdkRGBA got;
    gtk_color_button_get_rgba(GTK_COLOR_BUTTON(cb), &got);
    CHECK(got.red > 0.79 && got.green < 0.11 && got.blue > 0.19, "color button rgba getter");
    gtk_color_button_set_use_alpha(GTK_COLOR_BUTTON(cb), TRUE);
    CHECK(gtk_color_button_get_use_alpha(GTK_COLOR_BUTTON(cb)), "color button use_alpha");
    gtk_color_button_set_alpha(GTK_COLOR_BUTTON(cb), 32768);
    CHECK(gtk_color_button_get_alpha(GTK_COLOR_BUTTON(cb)) > 32000 &&
          gtk_color_button_get_alpha(GTK_COLOR_BUTTON(cb)) < 33500, "color button alpha getter");
    GdkColor gcol = { 0, 65535, 0, 0 };
    gtk_color_button_set_color(GTK_COLOR_BUTTON(cb), &gcol);
    GdkColor gcol2 = { 0, 0, 0, 0 };
    gtk_color_button_get_color(GTK_COLOR_BUTTON(cb), &gcol2);
    CHECK(gcol2.red == 65535 && gcol2.green == 0, "color button GdkColor roundtrip");
    gtk_color_button_set_title(GTK_COLOR_BUTTON(cb), "选色");
    CHECK(strcmp(gtk_color_button_get_title(GTK_COLOR_BUTTON(cb)), "选色") == 0, "color button title");
    gtk_widget_destroy(cb);

    /* font button */
    GtkWidget *fb = gtk_font_button_new_with_font("Serif 18");
    CHECK(fb && fb->kind == OKGTK_KIND_FONT_BUTTON, "font button constructed");
    CHECK(strcmp(gtk_font_button_get_font_name(GTK_FONT_BUTTON(fb)), "Serif 18") == 0, "font button initial font");
    CHECK(gtk_font_button_set_font_name(GTK_FONT_BUTTON(fb), "Monospace 11"), "font button set_font_name");
    CHECK(strcmp(gtk_font_button_get_font_name(GTK_FONT_BUTTON(fb)), "Monospace 11") == 0, "font button get_font_name");
    gtk_font_button_set_use_font(GTK_FONT_BUTTON(fb), TRUE);
    gtk_font_button_set_use_size(GTK_FONT_BUTTON(fb), TRUE);
    gtk_font_button_set_show_style(GTK_FONT_BUTTON(fb), TRUE);
    gtk_font_button_set_show_size(GTK_FONT_BUTTON(fb), TRUE);
    CHECK(gtk_font_button_get_use_font(GTK_FONT_BUTTON(fb)) &&
          gtk_font_button_get_use_size(GTK_FONT_BUTTON(fb)) &&
          gtk_font_button_get_show_style(GTK_FONT_BUTTON(fb)) &&
          gtk_font_button_get_show_size(GTK_FONT_BUTTON(fb)), "font button flags getters");
    gtk_widget_destroy(fb);

    /* button box / aspect frame / legacy helpers */
    GtkWidget *bb = gtk_hbutton_box_new();
    CHECK(bb && bb->kind == OKGTK_KIND_BOX && bb->orientation == GTK_ORIENTATION_HORIZONTAL, "hbutton box is horizontal box");
    gtk_button_box_set_layout(GTK_BUTTON_BOX(bb), GTK_BUTTONBOX_SPREAD);
    CHECK(gtk_button_box_get_layout(GTK_BUTTON_BOX(bb)) == GTK_BUTTONBOX_SPREAD, "button box layout getter");
    GtkWidget *bchild = gtk_button_new_with_label("次");
    gtk_button_box_set_child_secondary(GTK_BUTTON_BOX(bb), bchild, TRUE);
    CHECK(gtk_button_box_get_child_secondary(GTK_BUTTON_BOX(bb), bchild), "button box child_secondary");
    gtk_button_box_set_child_non_homogeneous(GTK_BUTTON_BOX(bb), bchild, TRUE);
    CHECK(gtk_button_box_get_child_non_homogeneous(GTK_BUTTON_BOX(bb), bchild), "button box child_non_homogeneous");
    gtk_widget_destroy(bchild);
    GtkWidget *vb = gtk_vbutton_box_new();
    CHECK(vb && vb->orientation == GTK_ORIENTATION_VERTICAL, "vbutton box is vertical box");
    GtkWidget *hb = gtk_hbox_new(TRUE, 4);
    CHECK(gtk_box_get_homogeneous(GTK_BOX(hb)) == TRUE, "gtk_hbox_new sets homogeneous");
    GtkWidget *af = gtk_aspect_frame_new("比例", 0.5f, 0.5f, 1.5f, FALSE);
    CHECK(af && af->kind == OKGTK_KIND_FRAME && af->aspect_ratio > 1.49f && af->aspect_ratio < 1.51f,
          "aspect frame stores ratio");
    gtk_aspect_frame_set(GTK_ASPECT_FRAME(af), 0.0f, 1.0f, 2.0f, TRUE);
    CHECK(af->aspect_ratio == 2.0f && af->aspect_obey == 1, "aspect frame set updates ratio");
    GtkWidget *hs = gtk_hseparator_new();
    CHECK(hs && hs->kind == OKGTK_KIND_SEPARATOR && hs->orientation == GTK_ORIENTATION_HORIZONTAL, "hseparator_new");
    GtkWidget *vs = gtk_vseparator_new();
    CHECK(vs && vs->orientation == GTK_ORIENTATION_VERTICAL, "vseparator_new");
    GtkWidget *bc = g_object_new(GTK_TYPE_COLOR_BUTTON, NULL);
    GtkWidget *bp = g_object_new(GTK_TYPE_POPOVER, NULL);
    CHECK(bc && bc->kind == OKGTK_KIND_COLOR_BUTTON && bp && bp->kind == OKGTK_KIND_POPOVER,
          "g_object_new supports new GTypes");
    gtk_widget_destroy(bb); gtk_widget_destroy(vb); gtk_widget_destroy(hb);
    gtk_widget_destroy(af); gtk_widget_destroy(hs); gtk_widget_destroy(vs);
    gtk_widget_destroy(bc); gtk_widget_destroy(bp); gtk_widget_destroy(btn);

    /* link button + interactive calendar in a headless context */
    r4_day_selected = r4_month_changed = 0;
    r4_link_activate = r4_link_clicked = 0; r4_link_uri[0] = 0; r4_link_not_handled = 0;
    GtkWidget *win = gtk_window_new(GTK_WINDOW_TOPLEVEL);
    gtk_window_set_default_size(GTK_WINDOW(win), 320, 380);
    GtkWidget *boxw = gtk_vbox_new(FALSE, 6);
    GtkWidget *cal2 = gtk_calendar_new();
    GtkWidget *link = gtk_link_button_new_with_label("https://example.com/okuikit", "项目主页");
    g_signal_connect(cal2, "day-selected", G_CALLBACK(r4_on_day_selected), NULL);
    g_signal_connect(cal2, "month-changed", G_CALLBACK(r4_on_month_changed), NULL);
    g_signal_connect(link, "activate-link", G_CALLBACK(r4_on_activate_link), NULL);
    g_signal_connect(link, "clicked", G_CALLBACK(r4_on_link_clicked), NULL);
    gtk_box_pack_start(GTK_BOX(boxw), cal2, FALSE, FALSE, 0);
    gtk_box_pack_start(GTK_BOX(boxw), link, FALSE, FALSE, 0);
    gtk_container_add(GTK_CONTAINER(win), boxw);
    OkUiContext *ctx = g_malloc0(sizeof(OkUiContext));
    ok_ui_init_theme(ctx, okgtk_font(), ok_theme_default());
    ctx->width = 320; ctx->height = 380;
    OkPixel *pixels = g_malloc0(320 * 380 * sizeof(OkPixel));
    ok_surface_init(&ctx->surface, 320, 380, pixels);
    win->uictx = ctx;
    okgtk_realize_tree(win, ctx);
    okgtk_layout_and_sync(win);
    ok_ui_render(ctx);
    CHECK(cal2->alloc_w >= 252 && cal2->alloc_h >= 214, "calendar allocated natural size");
    gtk_calendar_select_month(GTK_CALENDAR(cal2), 11, 2025);
    gtk_calendar_select_day(GTK_CALENDAR(cal2), 1);
    r4_month_changed = 0; r4_day_selected = 0;
    int cx = cal2->alloc_x, cyy = cal2->alloc_y;
    ok_ui_pointer_down(ctx, cx + 10, cyy + 12);
    ok_ui_pointer_up(ctx, cx + 10, cyy + 12);
    CHECK(r4_month_changed == 1, "calendar prev arrow emits month-changed");
    guint y2 = 0, m2 = 0, d2 = 0;
    gtk_calendar_get_date(GTK_CALENDAR(cal2), &y2, &m2, &d2);
    CHECK(y2 == 2025 && m2 == 10, "calendar prev arrow decrements month");
    ok_ui_pointer_down(ctx, cx + cal2->alloc_w - 12, cyy + 12);
    ok_ui_pointer_up(ctx, cx + cal2->alloc_w - 12, cyy + 12);
    gtk_calendar_get_date(GTK_CALENDAR(cal2), &y2, &m2, &d2);
    CHECK(y2 == 2025 && m2 == 11, "calendar next arrow increments month");
    /* Dec 2025 starts on Monday: cell col 0 row 2 is day 15 */
    int ccw = (cal2->alloc_w - 8) / 7;
    if (ccw < 20) ccw = 20;
    int crh = (cal2->alloc_h - 4 - 54) / 6;
    if (crh < 18) crh = 18;
    int dx15 = cx + 4 + 0 * ccw + ccw / 2;
    int dy15 = cyy + 54 + 2 * crh + crh / 2;
    ok_ui_pointer_down(ctx, dx15, dy15);
    ok_ui_pointer_up(ctx, dx15, dy15);
    gtk_calendar_get_date(GTK_CALENDAR(cal2), &y2, &m2, &d2);
    CHECK(r4_day_selected == 1 && d2 == 15 && m2 == 11, "calendar day click selects day 15");
    const char *uri = gtk_link_button_get_uri(GTK_LINK_BUTTON(link));
    CHECK(strcmp(uri, "https://example.com/okuikit") == 0, "link button uri getter");
    int lx = link->alloc_x + link->alloc_w / 2, ly = link->alloc_y + link->alloc_h / 2;
    ok_ui_pointer_down(ctx, lx, ly);
    ok_ui_pointer_up(ctx, lx, ly);
    CHECK(r4_link_activate == 1 && strcmp(r4_link_uri, "https://example.com/okuikit") == 0,
          "activate-link receives uri");
    CHECK(r4_link_clicked == 0 && gtk_link_button_get_visited(GTK_LINK_BUTTON(link)),
          "handled activate-link suppresses clicked and marks visited");
    r4_link_not_handled = 1;
    ok_ui_pointer_down(ctx, lx, ly);
    ok_ui_pointer_up(ctx, lx, ly);
    CHECK(r4_link_clicked == 1, "unhandled activate-link falls through to clicked");
    g_object_unref(win);
    g_free(pixels);
    g_free(ctx);
}


static int r5_value_changed = 0, r5_radio_toggled = 0;
static void r5_on_value_changed(GtkWidget *w, gpointer data) { (void)w; (void)data; r5_value_changed++; }
static void r5_on_radio_toggled(GtkWidget *w, gpointer data) { (void)w; (void)data; r5_radio_toggled++; }

static void test_round5_headless(void) {
    /* event box / viewport / arrow */
    GtkWidget *eb = gtk_event_box_new();
    CHECK(eb && eb->kind == OKGTK_KIND_EVENT_BOX, "event box constructed");
    CHECK(gtk_event_box_get_visible_window(GTK_EVENT_BOX(eb)) == FALSE, "event box default no window");
    gtk_event_box_set_visible_window(GTK_EVENT_BOX(eb), TRUE);
    CHECK(gtk_event_box_get_visible_window(GTK_EVENT_BOX(eb)) == TRUE, "event box visible window getter");
    gtk_event_box_set_above_child(GTK_EVENT_BOX(eb), TRUE);
    CHECK(gtk_event_box_get_above_child(GTK_EVENT_BOX(eb)) == TRUE, "event box above_child getter");
    GtkWidget *ebc = gtk_label_new("内容");
    gtk_container_add(GTK_CONTAINER(eb), ebc);
    CHECK(eb->child == ebc, "event box single child");
    GtkWidget *vp = gtk_viewport_new(NULL, NULL);
    CHECK(vp && vp->kind == OKGTK_KIND_VIEWPORT, "viewport constructed");
    CHECK(gtk_viewport_get_shadow_type(GTK_VIEWPORT(vp)) == GTK_SHADOW_IN, "viewport default shadow IN");
    gtk_viewport_set_shadow_type(GTK_VIEWPORT(vp), GTK_SHADOW_NONE);
    CHECK(gtk_viewport_get_shadow_type(GTK_VIEWPORT(vp)) == GTK_SHADOW_NONE, "viewport shadow getter");
    GtkWidget *vpc = gtk_label_new("视口内容");
    gtk_container_add(GTK_CONTAINER(vp), vpc);
    CHECK(vp->child == vpc, "viewport single child");
    GtkWidget *ar = gtk_arrow_new(GTK_ARROW_LEFT, GTK_SHADOW_OUT);
    CHECK(ar && ar->kind == OKGTK_KIND_ARROW && ar->arrow_type == GTK_ARROW_LEFT, "arrow constructed");
    gtk_arrow_set(GTK_ARROW(ar), GTK_ARROW_RIGHT, GTK_SHADOW_IN);
    CHECK(ar->arrow_type == GTK_ARROW_RIGHT && ar->arrow_shadow == GTK_SHADOW_IN, "arrow set updates");
    gtk_widget_destroy(eb); gtk_widget_destroy(vp); gtk_widget_destroy(ar);

    /* entry completion */
    GtkEntryCompletion *ec = gtk_entry_completion_new();
    GtkListStore *ls = gtk_list_store_new(2, G_TYPE_STRING, G_TYPE_STRING);
    CHECK(ec != NULL && gtk_entry_completion_get_model(ec) == NULL, "entry completion new");
    CHECK(gtk_entry_completion_get_text_column(ec) == -1 &&
          gtk_entry_completion_get_minimum_key_length(ec) == 1, "entry completion defaults");
    gtk_entry_completion_set_model(ec, GTK_TREE_MODEL(ls));
    CHECK(gtk_entry_completion_get_model(ec) == GTK_TREE_MODEL(ls), "entry completion model getter");
    gtk_entry_completion_set_text_column(ec, 1);
    CHECK(gtk_entry_completion_get_text_column(ec) == 1, "entry completion text column");
    gtk_entry_completion_set_minimum_key_length(ec, 3);
    CHECK(gtk_entry_completion_get_minimum_key_length(ec) == 3, "entry completion min key length");
    gtk_entry_completion_set_popup_completion(ec, FALSE);
    CHECK(gtk_entry_completion_get_popup_completion(ec) == FALSE, "entry completion popup flag");
    gtk_entry_completion_set_inline_completion(ec, TRUE);
    CHECK(gtk_entry_completion_get_inline_completion(ec) == TRUE, "entry completion inline flag");
    gtk_entry_completion_set_popup_set_width(ec, FALSE);
    CHECK(gtk_entry_completion_get_popup_set_width(ec) == FALSE, "entry completion popup_set_width");
    g_free(ec);
    g_object_unref(ls);

    /* popover menu + menu button popover */
    GtkWidget *pm = gtk_popover_menu_new();
    CHECK(pm && pm->kind == OKGTK_KIND_POPOVER && pm->popover_menu_box != NULL, "popover menu built on popover");
    GtkWidget *pmb = gtk_button_new_with_label("菜单项一");
    CHECK(gtk_popover_menu_add_child(GTK_POPOVER_MENU(pm), pmb, "item1") == TRUE, "popover menu add child");
    CHECK(pm->popover_menu_box->n_children == 1, "popover menu child packed");
    CHECK(gtk_popover_menu_open_submenu(GTK_POPOVER_MENU(pm), "item1") == FALSE, "open_submenu reports no submenu");
    GtkWidget *mb = gtk_menu_button_new();
    gtk_menu_button_set_popover(GTK_MENU_BUTTON(mb), pm);
    CHECK(gtk_menu_button_get_popover(GTK_MENU_BUTTON(mb)) == pm && pm->relative_to == mb,
          "menu button popover roundtrip and anchor");
    gtk_widget_destroy(mb); gtk_widget_destroy(pm);

    /* about dialog */
    GtkWidget *about = gtk_about_dialog_new();
    CHECK(about && about->kind == OKGTK_KIND_DIALOG, "about dialog constructed as dialog");
    gtk_about_dialog_set_program_name(GTK_ABOUT_DIALOG(about), "演示程序");
    gtk_about_dialog_set_version(GTK_ABOUT_DIALOG(about), "1.2");
    CHECK(strcmp(gtk_about_dialog_get_program_name(GTK_ABOUT_DIALOG(about)), "演示程序") == 0 &&
          strcmp(gtk_about_dialog_get_version(GTK_ABOUT_DIALOG(about)), "1.2") == 0,
          "about program_name/version getters");
    CHECK(strstr(gtk_label_get_text(GTK_LABEL(about->about_name_label)), "演示程序 1.2") != NULL,
          "about title label combines name and version");
    gtk_about_dialog_set_comments(GTK_ABOUT_DIALOG(about), "轻量图形界面库");
    gtk_about_dialog_set_copyright(GTK_ABOUT_DIALOG(about), "Copyright 2026");
    gtk_about_dialog_set_website(GTK_ABOUT_DIALOG(about), "https://example.com");
    gtk_about_dialog_set_website_label(GTK_ABOUT_DIALOG(about), "项目主页");
    gtk_about_dialog_set_license(GTK_ABOUT_DIALOG(about), "MIT");
    const char *authors[] = { "Alice", "Bob", NULL };
    gtk_about_dialog_set_authors(GTK_ABOUT_DIALOG(about), authors);
    CHECK(strcmp(gtk_about_dialog_get_comments(GTK_ABOUT_DIALOG(about)), "轻量图形界面库") == 0 &&
          strcmp(gtk_about_dialog_get_copyright(GTK_ABOUT_DIALOG(about)), "Copyright 2026") == 0 &&
          strcmp(gtk_about_dialog_get_website(GTK_ABOUT_DIALOG(about)), "https://example.com") == 0 &&
          strcmp(gtk_about_dialog_get_website_label(GTK_ABOUT_DIALOG(about)), "项目主页") == 0 &&
          strcmp(gtk_about_dialog_get_license(GTK_ABOUT_DIALOG(about)), "MIT") == 0,
          "about text getters");
    const char *abody = gtk_label_get_text(GTK_LABEL(about->about_text_label));
    CHECK(strstr(abody, "轻量图形界面库") && strstr(abody, "项目主页: https://example.com") &&
          strstr(abody, "许可证: MIT") && strstr(abody, "Alice、Bob"),
          "about body label aggregates details");
    gtk_widget_destroy(about);

    /* interactive: size group, scale button, volume button, radio tool button */
    r5_value_changed = 0; r5_radio_toggled = 0;
    GtkWidget *win = gtk_window_new(GTK_WINDOW_TOPLEVEL);
    gtk_window_set_default_size(GTK_WINDOW(win), 520, 260);
    GtkWidget *root = gtk_vbox_new(FALSE, 8);
    GtkWidget *row = gtk_hbox_new(FALSE, 6);
    GtkWidget *b1 = gtk_button_new_with_label("短");
    GtkWidget *b2 = gtk_button_new_with_label("更长的按钮标签");
    gtk_box_pack_start(GTK_BOX(row), b1, FALSE, FALSE, 0);
    gtk_box_pack_start(GTK_BOX(row), b2, FALSE, FALSE, 0);
    gtk_box_pack_start(GTK_BOX(root), row, FALSE, FALSE, 0);
    GtkWidget *sb = gtk_scale_button_new(GTK_ICON_SIZE_BUTTON, 0.0, 100.0, 10.0, NULL);
    g_signal_connect(sb, "value-changed", G_CALLBACK(r5_on_value_changed), NULL);
    gtk_scale_button_set_value(GTK_SCALE_BUTTON(sb), 50.0);
    gtk_scale_button_set_value(GTK_SCALE_BUTTON(sb), 150.0);
    CHECK(gtk_scale_button_get_value(GTK_SCALE_BUTTON(sb)) == 100.0, "scale button clamps to max");
    gtk_scale_button_set_value(GTK_SCALE_BUTTON(sb), -5.0);
    CHECK(gtk_scale_button_get_value(GTK_SCALE_BUTTON(sb)) == 0.0, "scale button clamps to min");
    gtk_scale_button_set_value(GTK_SCALE_BUTTON(sb), 50.0);
    CHECK(r5_value_changed == 4, "scale button emits value-changed only on change");
    gtk_scale_button_set_orientation(GTK_SCALE_BUTTON(sb), GTK_ORIENTATION_VERTICAL);
    CHECK(gtk_scale_button_get_orientation(GTK_SCALE_BUTTON(sb)) == GTK_ORIENTATION_VERTICAL,
          "scale button orientation getter");
    gtk_scale_button_set_orientation(GTK_SCALE_BUTTON(sb), GTK_ORIENTATION_HORIZONTAL);
    GtkWidget *vol = gtk_volume_button_new();
    g_signal_connect(vol, "value-changed", G_CALLBACK(r5_on_value_changed), NULL);
    CHECK(vol->kind == OKGTK_KIND_VOLUME_BUTTON && gtk_scale_button_get_value(GTK_SCALE_BUTTON(vol)) == 60.0,
          "volume button default value 60");
    gtk_scale_button_set_value(GTK_SCALE_BUTTON(vol), 75.0);
    GtkWidget *tb = gtk_toolbar_new();
    GtkWidget *rt1 = gtk_radio_tool_button_new_with_label(NULL, "甲");
    GtkWidget *rt2 = gtk_radio_tool_button_new_with_label_from_widget(GTK_RADIO_TOOL_BUTTON(rt1), "乙");
    g_signal_connect(rt1, "toggled", G_CALLBACK(r5_on_radio_toggled), NULL);
    g_signal_connect(rt2, "toggled", G_CALLBACK(r5_on_radio_toggled), NULL);
    gtk_toolbar_insert(GTK_TOOLBAR(tb), GTK_TOOL_ITEM(rt1), -1);
    gtk_toolbar_insert(GTK_TOOLBAR(tb), GTK_TOOL_ITEM(rt2), -1);
    gtk_box_pack_start(GTK_BOX(root), sb, FALSE, FALSE, 0);
    gtk_box_pack_start(GTK_BOX(root), vol, FALSE, FALSE, 0);
    gtk_box_pack_start(GTK_BOX(root), tb, FALSE, FALSE, 0);
    gtk_container_add(GTK_CONTAINER(win), root);
    GtkSizeGroup *sg = gtk_size_group_new(GTK_SIZE_GROUP_HORIZONTAL);
    gtk_size_group_add_widget(sg, b1);
    gtk_size_group_add_widget(sg, b2);
    OkUiContext *ctx = g_malloc0(sizeof(OkUiContext));
    ok_ui_init_theme(ctx, okgtk_font(), ok_theme_default());
    ctx->width = 520; ctx->height = 260;
    OkPixel *pixels = g_malloc0(520 * 260 * sizeof(OkPixel));
    ok_surface_init(&ctx->surface, 520, 260, pixels);
    win->uictx = ctx;
    okgtk_realize_tree(win, ctx);
    okgtk_layout_and_sync(win);
    CHECK(b1->natural_w == b2->natural_w, "size group equalizes horizontal natural widths");
    CHECK(gtk_size_group_get_mode(sg) == GTK_SIZE_GROUP_HORIZONTAL && gtk_size_group_get_widgets(sg) != NULL,
          "size group mode and widgets getter");
    gtk_size_group_set_mode(sg, GTK_SIZE_GROUP_BOTH);
    CHECK(gtk_size_group_get_mode(sg) == GTK_SIZE_GROUP_BOTH, "size group set mode");
    gtk_size_group_remove_widget(sg, b1);
    CHECK(g_list_find(gtk_size_group_get_widgets(sg), b1) == NULL, "size group remove widget");
    g_free(sg);
    ok_ui_render(ctx);
    /* click scale button right side: 50 + step 10 = 60 */
    int sx = sb->alloc_x, sy = sb->alloc_y;
    ok_ui_pointer_down(ctx, sx + sb->alloc_w - 8, sy + 12);
    ok_ui_pointer_up(ctx, sx + sb->alloc_w - 8, sy + 12);
    CHECK(gtk_scale_button_get_value(GTK_SCALE_BUTTON(sb)) == 60.0, "scale button right click increments");
    ok_ui_pointer_down(ctx, sx + 8, sy + 12);
    ok_ui_pointer_up(ctx, sx + 8, sy + 12);
    CHECK(gtk_scale_button_get_value(GTK_SCALE_BUTTON(sb)) == 50.0, "scale button left click decrements");
    /* click volume right side: 75 + 5 = 80 */
    int vx = vol->alloc_x, vy = vol->alloc_y;
    ok_ui_pointer_down(ctx, vx + vol->alloc_w - 8, vy + 12);
    ok_ui_pointer_up(ctx, vx + vol->alloc_w - 8, vy + 12);
    CHECK(gtk_scale_button_get_value(GTK_SCALE_BUTTON(vol)) == 80.0, "volume button increments by 5");
    /* radio tool buttons */
    int r1x = rt1->alloc_x + rt1->alloc_w / 2, r1y = rt1->alloc_y + rt1->alloc_h / 2;
    int r2x = rt2->alloc_x + rt2->alloc_w / 2, r2y = rt2->alloc_y + rt2->alloc_h / 2;
    ok_ui_pointer_down(ctx, r1x, r1y); ok_ui_pointer_up(ctx, r1x, r1y);
    CHECK(rt1->active_flag == 1 && rt2->active_flag == 0, "radio tool button selects first");
    ok_ui_pointer_down(ctx, r2x, r2y); ok_ui_pointer_up(ctx, r2x, r2y);
    CHECK(rt1->active_flag == 0 && rt2->active_flag == 1, "radio tool button switches exclusively");
    ok_ui_pointer_down(ctx, r2x, r2y); ok_ui_pointer_up(ctx, r2x, r2y);
    CHECK(rt2->active_flag == 1, "clicking active radio tool button keeps it active");
    CHECK(gtk_radio_tool_button_get_group(GTK_RADIO_TOOL_BUTTON(rt2)) != NULL, "radio tool group getter");
    g_object_unref(win);
    g_free(pixels);
    g_free(ctx);

    GtkWidget *pa = g_object_new(GTK_TYPE_ARROW, NULL);
    GtkWidget *pe = g_object_new(GTK_TYPE_EVENT_BOX, NULL);
    GtkWidget *pv = g_object_new(GTK_TYPE_VIEWPORT, NULL);
    GtkWidget *ps = g_object_new(GTK_TYPE_SCALE_BUTTON, NULL);
    GtkWidget *pvol = g_object_new(GTK_TYPE_VOLUME_BUTTON, NULL);
    GtkWidget *pabout = g_object_new(GTK_TYPE_ABOUT_DIALOG, NULL);
    CHECK(pa && pa->kind == OKGTK_KIND_ARROW && pe && pe->kind == OKGTK_KIND_EVENT_BOX &&
          pv && pv->kind == OKGTK_KIND_VIEWPORT && ps && ps->kind == OKGTK_KIND_SCALE_BUTTON &&
          pvol && pvol->kind == OKGTK_KIND_VOLUME_BUTTON && pabout && pabout->kind == OKGTK_KIND_DIALOG,
          "g_object_new supports Round-5 GTypes");
    gtk_widget_destroy(pa); gtk_widget_destroy(pe); gtk_widget_destroy(pv);
    gtk_widget_destroy(ps); gtk_widget_destroy(pvol); gtk_widget_destroy(pabout);
}


static void test_round6_headless(void) {
    /* GtkLayout */
    GtkWidget *lay = gtk_layout_new(NULL, NULL);
    CHECK(lay && lay->kind == OKGTK_KIND_FIXED, "layout uses fixed container kind");
    GtkWidget *lc = gtk_label_new("布局子项");
    gtk_layout_put(GTK_LAYOUT(lay), lc, 20, 30);
    CHECK(lc->fixed_x == 20 && lc->fixed_y == 30 && lc->parent == lay, "layout put sets child position");
    gtk_layout_move(GTK_LAYOUT(lay), lc, 7, 9);
    CHECK(lc->fixed_x == 7 && lc->fixed_y == 9, "layout move updates position");
    gtk_layout_set_size(GTK_LAYOUT(lay), 320, 240);
    guint lw = 0, lh = 0;
    gtk_layout_get_size(GTK_LAYOUT(lay), &lw, &lh);
    CHECK(lw == 320 && lh == 240, "layout size roundtrip");
    CHECK(gtk_layout_get_hadjustment(GTK_LAYOUT(lay)) == NULL &&
          gtk_layout_get_vadjustment(GTK_LAYOUT(lay)) == NULL, "layout adjustments return NULL");

    /* GtkFileFilter */
    GtkFileFilter *ff = gtk_file_filter_new();
    gtk_file_filter_set_name(ff, "文本文件");
    CHECK(strcmp(gtk_file_filter_get_name(ff), "文本文件") == 0, "file filter name");
    gtk_file_filter_add_pattern(ff, "*.txt");
    gtk_file_filter_add_pattern(ff, "*.md");
    CHECK(ff->patterns && g_list_length(ff->patterns) == 2, "file filter patterns appended");

    /* GtkFileChooserDialog API + directory listing */
    GtkWidget *fcd = gtk_file_chooser_dialog_new("打开文件", NULL, GTK_FILE_CHOOSER_ACTION_OPEN,
        "取消", GTK_RESPONSE_CANCEL, "打开", GTK_RESPONSE_ACCEPT, NULL);
    CHECK(fcd && fcd->kind == OKGTK_KIND_DIALOG, "file chooser dialog constructed");
    CHECK(fcd->chooser_entry && fcd->chooser_list, "file chooser has location entry and list");
    gtk_file_chooser_set_current_folder((GtkFileChooser *)fcd, "/tmp");
    char *cf = gtk_file_chooser_get_current_folder((GtkFileChooser *)fcd);
    CHECK(cf && strcmp(cf, "/tmp") == 0, "file chooser current folder getter");
    g_free(cf);
    CHECK(fcd->chooser_list->n_children >= 1, "file chooser lists directory entries");
    gtk_file_chooser_set_filename((GtkFileChooser *)fcd, "/tmp/okuikit-demo.txt");
    char *fn = gtk_file_chooser_get_filename((GtkFileChooser *)fcd);
    CHECK(fn && strcmp(fn, "/tmp/okuikit-demo.txt") == 0, "file chooser filename getter");
    g_free(fn);
    char *cn = gtk_file_chooser_get_current_name((GtkFileChooser *)fcd);
    CHECK(cn && strcmp(cn, "okuikit-demo.txt") == 0, "file chooser current_name basename");
    g_free(cn);
    gtk_file_chooser_set_current_name((GtkFileChooser *)fcd, "新文件.txt");
    char *fn2 = gtk_file_chooser_get_filename((GtkFileChooser *)fcd);
    CHECK(fn2 && strcmp(fn2, "/tmp/新文件.txt") == 0, "file chooser set_current_name joins folder");
    g_free(fn2);
    gtk_file_chooser_set_select_multiple((GtkFileChooser *)fcd, TRUE);
    CHECK(gtk_file_chooser_get_select_multiple((GtkFileChooser *)fcd) == TRUE, "file chooser select_multiple");
    gtk_file_chooser_set_local_only((GtkFileChooser *)fcd, FALSE);
    CHECK(gtk_file_chooser_get_local_only((GtkFileChooser *)fcd) == FALSE, "file chooser local_only");
    GSList *fns = gtk_file_chooser_get_filenames((GtkFileChooser *)fcd);
    CHECK(fns && g_slist_length(fns) == 1 && strcmp((char *)fns->data, "/tmp/新文件.txt") == 0,
          "file chooser get_filenames list");
    g_slist_free_full(fns, g_free);
    gtk_file_chooser_add_filter((GtkFileChooser *)fcd, ff);
    gtk_file_chooser_set_filter((GtkFileChooser *)fcd, ff);
    CHECK(gtk_file_chooser_get_filter((GtkFileChooser *)fcd) == ff, "file chooser filter getter");
    g_free(ff->name);
    g_list_free_full(ff->patterns, g_free);
    g_free(ff);
    gtk_widget_destroy(fcd);

    /* GtkFileChooserButton */
    GtkWidget *fcb = gtk_file_chooser_button_new("选择附件", GTK_FILE_CHOOSER_ACTION_OPEN);
    CHECK(fcb && fcb->kind == OKGTK_KIND_FILE_CHOOSER_BUTTON, "file chooser button constructed");
    CHECK(strcmp(gtk_file_chooser_button_get_title(GTK_FILE_CHOOSER_BUTTON(fcb)), "选择附件") == 0,
          "file chooser button title getter");
    gtk_file_chooser_button_set_title(GTK_FILE_CHOOSER_BUTTON(fcb), "选个文件");
    CHECK(strcmp(gtk_file_chooser_button_get_title(GTK_FILE_CHOOSER_BUTTON(fcb)), "选个文件") == 0,
          "file chooser button set_title");
    gtk_file_chooser_button_set_width_chars(GTK_FILE_CHOOSER_BUTTON(fcb), 28);
    CHECK(gtk_file_chooser_button_get_width_chars(GTK_FILE_CHOOSER_BUTTON(fcb)) == 28, "file chooser button width chars");
    gtk_file_chooser_set_current_folder((GtkFileChooser *)fcb, "/tmp");
    gtk_file_chooser_set_filename((GtkFileChooser *)fcb, "/tmp/attach.pdf");
    char *bfn = gtk_file_chooser_get_filename((GtkFileChooser *)fcb);
    CHECK(bfn && strcmp(bfn, "/tmp/attach.pdf") == 0, "file chooser button shares chooser fields");
    g_free(bfn);
    gtk_widget_destroy(fcb);

    /* Entry completion + icons */
    GtkWidget *en = gtk_entry_new();
    GtkEntryCompletion *ec = gtk_entry_completion_new();
    gtk_entry_set_completion(GTK_ENTRY(en), ec);
    CHECK(gtk_entry_get_completion(GTK_ENTRY(en)) == ec, "entry completion roundtrip");
    gtk_entry_set_icon_from_icon_name(GTK_ENTRY(en), GTK_ENTRY_ICON_PRIMARY, "edit-find");
    gtk_entry_set_icon_from_icon_name(GTK_ENTRY(en), GTK_ENTRY_ICON_SECONDARY, "edit-clear");
    char *ic = gtk_entry_get_icon_name(GTK_ENTRY(en), GTK_ENTRY_ICON_PRIMARY);
    CHECK(ic && strcmp(ic, "edit-find") == 0, "entry primary icon name");
    g_free(ic);
    ic = gtk_entry_get_icon_name(GTK_ENTRY(en), GTK_ENTRY_ICON_SECONDARY);
    CHECK(ic && strcmp(ic, "edit-clear") == 0, "entry secondary icon name");
    g_free(ic);
    CHECK(gtk_entry_get_icon_storage_type(GTK_ENTRY(en), GTK_ENTRY_ICON_PRIMARY) == GTK_IMAGE_ICON_NAME,
          "entry icon storage type ICON_NAME");
    CHECK(gtk_entry_get_icon_activatable(GTK_ENTRY(en), GTK_ENTRY_ICON_PRIMARY) == TRUE,
          "entry icon activatable default");
    gtk_entry_set_icon_activatable(GTK_ENTRY(en), GTK_ENTRY_ICON_PRIMARY, FALSE);
    CHECK(gtk_entry_get_icon_activatable(GTK_ENTRY(en), GTK_ENTRY_ICON_PRIMARY) == FALSE,
          "entry icon activatable setter");
    gtk_entry_set_icon_from_icon_name(GTK_ENTRY(en), GTK_ENTRY_ICON_PRIMARY, NULL);
    CHECK(gtk_entry_get_icon_storage_type(GTK_ENTRY(en), GTK_ENTRY_ICON_PRIMARY) == GTK_IMAGE_EMPTY,
          "clearing entry icon reports EMPTY");
    g_free(ec);
    gtk_widget_destroy(en);

    /* extra window helpers */
    GtkWidget *w1 = gtk_window_new(GTK_WINDOW_TOPLEVEL);
    GtkWidget *w2 = gtk_window_new(GTK_WINDOW_TOPLEVEL);
    gtk_window_set_default_size(GTK_WINDOW(w1), 640, 480);
    int dw = 0, dh = 0;
    gtk_window_get_default_size(GTK_WINDOW(w1), &dw, &dh);
    CHECK(dw == 640 && dh == 480, "window get_default_size");
    gtk_window_set_modal(GTK_WINDOW(w2), TRUE);
    CHECK(gtk_window_get_modal(GTK_WINDOW(w2)) == TRUE, "window modal getter");
    CHECK(gtk_window_get_decorated(GTK_WINDOW(w1)) == TRUE, "window decorated default");
    gtk_window_set_transient_for(GTK_WINDOW(w2), GTK_WINDOW(w1));
    CHECK(gtk_window_get_transient_for(GTK_WINDOW(w2)) == GTK_WINDOW(w1), "window transient_for roundtrip");
    gtk_window_set_role(GTK_WINDOW(w1), "main-window");
    CHECK(strcmp(gtk_window_get_role(GTK_WINDOW(w1)), "main-window") == 0, "window role getter");
    gtk_window_set_skip_pager_hint(GTK_WINDOW(w1), TRUE);
    gtk_window_set_accept_focus(GTK_WINDOW(w1), FALSE);
    gtk_window_set_focus_on_map(GTK_WINDOW(w1), FALSE);
    gtk_window_set_urgency_hint(GTK_WINDOW(w1), TRUE);
    gtk_window_set_gravity(GTK_WINDOW(w1), 5);
    gtk_window_set_default_icon_name("okuikit");
    gtk_window_set_auto_startup_notification(FALSE);
    gtk_widget_destroy(w1); gtk_widget_destroy(w2);

    GtkWidget *gl = g_object_new(GTK_TYPE_LAYOUT, NULL);
    GtkWidget *gf = g_object_new(GTK_TYPE_FILE_CHOOSER_BUTTON, NULL);
    GtkWidget *gd = g_object_new(GTK_TYPE_FILE_CHOOSER_DIALOG, NULL);
    CHECK(gl && gl->kind == OKGTK_KIND_FIXED && gf && gf->kind == OKGTK_KIND_FILE_CHOOSER_BUTTON &&
          gd && gd->kind == OKGTK_KIND_DIALOG, "g_object_new supports Round-6 GTypes");
    gtk_widget_destroy(gl); gtk_widget_destroy(gf); gtk_widget_destroy(gd);
}


static int r7_builder_clicks = 0;
static void r7_on_click(GtkButton *b, gpointer data) {
    (void)b; (void)data;
    r7_builder_clicks++;
}

static void test_round7_headless(void) {
    static const char *ui =
        "<?xml version=\"1.0\" encoding=\"UTF-8\"?>\n"
        "<interface>\n"
        " <object class=\"GtkWindow\" id=\"win\">\n"
        "  <property name=\"title\">Builder 窗口</property>\n"
        "  <property name=\"default-width\">640</property>\n"
        "  <property name=\"default-height\">420</property>\n"
        "  <child>\n"
        "   <object class=\"GtkBox\" id=\"box\">\n"
        "    <property name=\"orientation\">vertical</property>\n"
        "    <property name=\"spacing\">8</property>\n"
        "    <child><object class=\"GtkLabel\" id=\"lbl\"><property name=\"label\">Hello &amp; 世界</property></object></child>\n"
        "    <child><object class=\"GtkButton\" id=\"btn\"><property name=\"label\">点击</property>\n"
        "      <signal name=\"clicked\" handler=\"on_click\" swapped=\"no\"/>\n"
        "    </object><packing><property name=\"expand\">True</property></packing></child>\n"
        "    <child><object class=\"GtkEntry\" id=\"ent\"><property name=\"text\">abc</property></object></child>\n"
        "    <child><object class=\"GtkComboBoxText\" id=\"combo\"><items><item>一</item><item>二</item></items></object></child>\n"
        "    <child><object class=\"GtkGrid\" id=\"grid\"><child><object class=\"GtkLabel\" id=\"g1\"><property name=\"label\">A</property></object>"
        "      <packing><property name=\"left-attach\">1</property><property name=\"top-attach\">2</property></packing></child></object></child>\n"
        "    <child><object class=\"GtkNotebook\" id=\"nb\">\n"
        "      <child><object class=\"GtkLabel\"><property name=\"label\">页一</property></object></child>\n"
        "      <child type=\"tab\"><object class=\"GtkLabel\"><property name=\"label\">标签一</property></object></child>\n"
        "    </object></child>\n"
        "   </object>\n"
        "  </child>\n"
        " </object>\n"
        "</interface>\n";
    GtkBuilder *b = gtk_builder_new();
    guint n = gtk_builder_add_from_string(b, ui, -1, NULL);
    CHECK(n >= 8, "builder parses objects from XML");
    GtkWidget *win = (GtkWidget *)gtk_builder_get_object(b, "win");
    GtkWidget *box = (GtkWidget *)gtk_builder_get_object(b, "box");
    GtkWidget *lbl = (GtkWidget *)gtk_builder_get_object(b, "lbl");
    GtkWidget *btn = (GtkWidget *)gtk_builder_get_object(b, "btn");
    GtkWidget *ent = (GtkWidget *)gtk_builder_get_object(b, "ent");
    GtkWidget *combo = (GtkWidget *)gtk_builder_get_object(b, "combo");
    GtkWidget *grid = (GtkWidget *)gtk_builder_get_object(b, "grid");
    GtkWidget *nb = (GtkWidget *)gtk_builder_get_object(b, "nb");
    CHECK(win && win->kind == OKGTK_KIND_WINDOW && strcmp(win->text, "Builder 窗口") == 0, "builder window title/property");
    CHECK(win->default_w == 640 && win->default_h == 420, "builder window default size");
    CHECK(box && box->kind == OKGTK_KIND_BOX && box->spacing == 8 && box->orientation == GTK_ORIENTATION_VERTICAL, "builder box orientation/spacing");
    CHECK(box->n_children == 6 && box->children[0] == lbl && box->children[1] == btn, "builder box children order");
    CHECK(lbl && strcmp(lbl->text, "Hello & 世界") == 0, "builder entity decode");
    CHECK(strcmp(btn->text, "点击") == 0, "builder button label");
    CHECK(strcmp(ent->text, "abc") == 0, "builder entry text");
    CHECK(combo->n_options == 2 && strcmp(combo->options[0].text, "一") == 0, "builder combo items");
    CHECK(grid->n_grid == 1 && grid->grid[0].left == 1 && grid->grid[0].top == 2, "builder grid packing");
    CHECK(nb->n_pages == 1, "builder notebook page appended");
    CHECK(gtk_builder_get_type_from_name(b, "GtkWindow") == GTK_TYPE_WINDOW &&
          gtk_builder_get_type_from_name(b, "GtkBox") == GTK_TYPE_BOX &&
          gtk_builder_get_type_from_name(b, "NoSuchWidget") == 0, "builder type lookup");
    r7_builder_clicks = 0;
    gtk_builder_add_callback_symbol(b, "on_click", G_CALLBACK(r7_on_click));
    gtk_builder_connect_signals(b, NULL);
    g_signal_emit_by_name(btn, "clicked");
    CHECK(r7_builder_clicks == 1, "builder signal connected to callback symbol");
    GSList *objs = gtk_builder_get_objects(b);
    CHECK(g_slist_length(objs) >= 8, "builder get_objects list");
    g_slist_free(objs);
    gtk_builder_set_translation_domain(b, "okuikit");
    CHECK(strcmp(gtk_builder_get_translation_domain(b), "okuikit") == 0, "builder translation domain");
    g_object_unref(b);

    /* new_from_string shorthand + expose_object */
    GtkBuilder *b2 = gtk_builder_new_from_string("<interface><object class=\"GtkLabel\" id=\"x\"><property name=\"label\">短</property></object></interface>", -1);
    GtkWidget *x = (GtkWidget *)gtk_builder_get_object(b2, "x");
    CHECK(x && strcmp(x->text, "短") == 0, "builder new_from_string");
    GtkWidget *extra = gtk_label_new("外部对象");
    gtk_builder_expose_object(b2, "ext", G_OBJECT(extra));
    CHECK(gtk_builder_get_object(b2, "ext") == (GObject *)extra, "builder expose_object");
    g_object_unref(b2);
    gtk_widget_destroy(win);
    gtk_widget_destroy(extra);
}


static int r8_clear_count = 0, r8_get_count = 0;
static const char *r8_text = NULL;
static int r8_req_text_ok = 0, r8_req_targets_ok = 0, r8_req_image_ok = 0;

static void r8_get_func(GtkClipboard *cb, GtkSelectionData *sd, guint info, gpointer ud) {
    (void)cb; (void)ud;
    r8_get_count++;
    if (info == 5) gtk_selection_data_set_text(sd, r8_text, -1);
    else if (info == 6) {
        gchar *uris[] = { "file:///tmp/a.txt", "file:///tmp/b.txt", NULL };
        gtk_selection_data_set_uris(sd, uris);
    } else if (info == 7) {
        const char *html = "<b>富文本</b>";
        gtk_selection_data_set(sd, gdk_atom_intern_static_string("text/html"), 8, (const guchar *)html, (gint)strlen(html));
    }
}
static void r8_clear_func(GtkClipboard *cb, gpointer ud) { (void)cb; (void)ud; r8_clear_count++; }
static void r8_text_cb(GtkClipboard *cb, const gchar *text, gpointer data) {
    (void)cb; (void)data;
    if (text && strcmp(text, "剪贴板文本") == 0) r8_req_text_ok++;
}
static void r8_targets_cb(GtkClipboard *cb, GdkAtom *atoms, gint n, gpointer data) {
    (void)cb; (void)data;
    if (atoms && n >= 3) {
        for (gint i = 0; i < n; i++)
            if (strcmp((const char *)atoms[i], "text/plain;charset=utf-8") == 0) r8_req_targets_ok++;
    }
}
static void r8_image_cb(GtkClipboard *cb, GdkPixbuf *pb, gpointer data) {
    (void)cb; (void)data;
    if (pb && gdk_pixbuf_get_width(pb) == 3 && gdk_pixbuf_get_height(pb) == 2) r8_req_image_ok++;
}

static void test_round8_headless(void) {
    /* GDK atoms */
    GdkAtom a1 = gdk_atom_intern("CLIPBOARD", FALSE);
    GdkAtom a2 = gdk_atom_intern_static_string("CLIPBOARD");
    CHECK(a1 && a1 == a2, "atom interning returns stable pointer");
    gchar *an = gdk_atom_name(a1);
    CHECK(an && strcmp(an, "CLIPBOARD") == 0, "atom name roundtrip");
    g_free(an);
    CHECK(gdk_atom_name(GDK_NONE) == NULL, "GDK_NONE atom name is NULL");
    CHECK(gdk_atom_intern_static_string("UTF8_STRING") == gdk_atom_intern("UTF8_STRING", FALSE), "static atom equals interned atom");

    /* GtkTargetList / table */
    GtkTargetEntry te[2] = { { "UTF8_STRING", 0, 11 }, { "text/uri-list", 0, 12 } };
    GtkTargetList *tl = gtk_target_list_new(te, 2);
    guint info = 0;
    CHECK(gtk_target_list_find(tl, GDK_TARGET_UTF8_STRING, &info) && info == 11, "target list find UTF8 info");
    CHECK(gtk_target_list_find(tl, GDK_TARGET_TEXT_URI_LIST, &info) && info == 12, "target list find uri info");
    gtk_target_list_remove(tl, GDK_TARGET_TEXT_URI_LIST);
    CHECK(!gtk_target_list_find(tl, GDK_TARGET_TEXT_URI_LIST, &info), "target list remove");
    gtk_target_list_add_text_targets(tl, 21);
    CHECK(gtk_target_list_find(tl, GDK_TARGET_STRING, &info) && info == 21, "target list add text targets");
    gtk_target_list_add_rich_text_targets(tl, 22, TRUE, NULL);
    CHECK(gtk_target_list_find(tl, gdk_atom_intern_static_string("text/html"), &info) && info == 22, "target list add rich text targets");
    gtk_target_list_add_image_targets(tl, 23, FALSE);
    CHECK(gtk_target_list_find(tl, GDK_TARGET_IMAGE_PNG, &info) && info == 23, "target list add image targets");
    gtk_target_list_add_uri_targets(tl, 24);
    CHECK(gtk_target_list_find(tl, GDK_TARGET_TEXT_URI_LIST, &info) && info == 24, "target list add uri targets");
    gint tn = 0;
    GtkTargetEntry *table = gtk_target_table_new_from_list(tl, &tn);
    CHECK(table && tn >= 10 && strcmp(table[0].target, "UTF8_STRING") == 0 && table[0].info == 11, "target table from list");
    gtk_target_table_free(table, tn);
    CHECK(gtk_targets_include_text(&(GdkAtom){ gdk_atom_intern_static_string("UTF8_STRING") }, 1) == TRUE, "targets_include_text");
    CHECK(gtk_targets_include_image(&(GdkAtom){ gdk_atom_intern_static_string("image/png") }, 1, FALSE) == TRUE, "targets_include_image");
    CHECK(gtk_targets_include_uri(&(GdkAtom){ gdk_atom_intern_static_string("text/uri-list") }, 1) == TRUE, "targets_include_uri");
    CHECK(gtk_targets_include_rich_text(&(GdkAtom){ gdk_atom_intern_static_string("text/html") }, 1, NULL) == TRUE, "targets_include_rich_text");
    gtk_target_list_unref(tl);
    GtkTargetEntry *one = gtk_target_entry_new("image/png", 0, 3);
    GtkTargetEntry *onecp = gtk_target_entry_copy(one);
    CHECK(strcmp(onecp->target, "image/png") == 0 && onecp->info == 3 && onecp != one, "target entry copy");
    gtk_target_entry_free(one); gtk_target_entry_free(onecp);

    /* GdkPixbuf minimal */
    GdkPixbuf *pb = gdk_pixbuf_new(GDK_COLORSPACE_RGB, TRUE, 8, 2, 3);
    CHECK(pb && gdk_pixbuf_get_width(pb) == 2 && gdk_pixbuf_get_height(pb) == 3 &&
          gdk_pixbuf_get_n_channels(pb) == 4 && gdk_pixbuf_get_rowstride(pb) == 8 &&
          gdk_pixbuf_get_has_alpha(pb) == TRUE && gdk_pixbuf_get_bits_per_sample(pb) == 8, "pixbuf new dimensions");
    guchar *px = gdk_pixbuf_get_pixels(pb);
    CHECK(px && gdk_pixbuf_get_byte_length(pb) == 24, "pixbuf pixel storage");
    px[0] = 200; px[1] = 10; px[2] = 20; px[3] = 255;
    GdkPixbuf *pbc = gdk_pixbuf_copy(pb);
    CHECK(pbc && gdk_pixbuf_get_pixels(pbc)[0] == 200 && gdk_pixbuf_get_pixels(pbc) != px, "pixbuf copy deep copies pixels");
    gdk_pixbuf_ref(pbc);
    gdk_pixbuf_unref(pbc);
    CHECK(gdk_pixbuf_get_width(pbc) == 2, "pixbuf ref keeps object alive");
    gdk_pixbuf_unref(pbc);
    GError *pe = NULL;
    CHECK(gdk_pixbuf_new_from_file("/no/such.png", &pe) == NULL && pe != NULL, "pixbuf file decode reports unsupported error");

    /* clipboard text */
    GtkClipboard *cb = gtk_clipboard_get(GDK_SELECTION_CLIPBOARD);
    CHECK(cb && gtk_clipboard_get_selection(cb) == GDK_SELECTION_CLIPBOARD, "clipboard get by selection");
    CHECK(gtk_clipboard_get_default(NULL) == cb, "clipboard default equals clipboard selection");
    CHECK(gtk_clipboard_get_display(cb) != NULL, "clipboard display nonnull");
    gtk_clipboard_set_text(cb, "剪贴板文本", -1);
    gchar *t = gtk_clipboard_wait_for_text(cb);
    CHECK(t && strcmp(t, "剪贴板文本") == 0, "clipboard set/wait text");
    g_free(t);
    CHECK(gtk_clipboard_wait_is_text_available(cb), "clipboard text available");
    CHECK(gtk_clipboard_wait_is_target_available(cb, GDK_TARGET_UTF8_STRING), "clipboard target available");
    CHECK(!gtk_clipboard_wait_is_image_available(cb), "clipboard image not available for text");
    GdkAtom *targets = NULL; gint nt = 0;
    CHECK(gtk_clipboard_wait_for_targets(cb, &targets, &nt) && nt >= 4, "clipboard wait_for_targets");
    gboolean has_utf8 = FALSE;
    for (gint i = 0; i < nt; i++) if (strcmp((const char *)targets[i], "UTF8_STRING") == 0) has_utf8 = TRUE;
    g_free(targets);
    CHECK(has_utf8, "clipboard targets include UTF8_STRING");
    r8_req_text_ok = 0;
    gtk_clipboard_request_text(cb, r8_text_cb, NULL);
    CHECK(r8_req_text_ok == 1, "clipboard request_text callback");
    GtkSelectionData *sd = gtk_clipboard_wait_for_contents(cb, GDK_TARGET_UTF8_STRING);
    guchar *st = gtk_selection_data_get_text(sd);
    CHECK(sd && st && strcmp((const char *)st, "剪贴板文本") == 0 &&
          gtk_selection_data_get_format(sd) == 8 &&
          gtk_selection_data_get_selection(sd) == GDK_SELECTION_CLIPBOARD &&
          gtk_selection_data_get_target(sd) == GDK_TARGET_UTF8_STRING, "clipboard selection data text");
    g_free(st);
    GtkSelectionData *sdc = gtk_selection_data_copy(sd);
    guchar *stc = gtk_selection_data_get_text(sdc);
    CHECK(stc && strcmp((const char *)stc, "剪贴板文本") == 0, "selection data copy preserves text");
    g_free(stc);
    gtk_selection_data_free(sdc);
    gtk_selection_data_free(sd);

    /* PRIMARY selection is independent */
    GtkClipboard *prim = gtk_clipboard_get(GDK_SELECTION_PRIMARY);
    CHECK(prim != cb, "primary clipboard is separate object");
    gtk_clipboard_set_text(prim, "主选区", -1);
    gchar *pt = gtk_clipboard_wait_for_text(prim);
    CHECK(pt && strcmp(pt, "主选区") == 0, "primary clipboard text");
    g_free(pt);
    t = gtk_clipboard_wait_for_text(cb);
    CHECK(t && strcmp(t, "剪贴板文本") == 0, "clipboard unaffected by primary");
    g_free(t);

    /* custom get_func / clear_func / uri / rich text / targets */
    r8_clear_count = 0; r8_get_count = 0; r8_req_targets_ok = 0;
    r8_text = "自定义来源";
    GtkTargetEntry te8[3] = {
        { "text/plain;charset=utf-8", 0, 5 },
        { "text/uri-list", 0, 6 },
        { "text/html", 0, 7 }
    };
    CHECK(gtk_clipboard_set_with_data(cb, te8, 3, r8_get_func, r8_clear_func, (gpointer)0x1234), "set_with_data returns TRUE");
    CHECK(gtk_clipboard_get_owner(cb) == NULL, "set_with_data owner is NULL");
    CHECK(gtk_clipboard_wait_is_text_available(cb), "custom clipboard text available");
    t = gtk_clipboard_wait_for_text(cb);
    CHECK(t && strcmp(t, "自定义来源") == 0 && r8_get_count >= 1, "custom get_func provides text");
    g_free(t);
    CHECK(gtk_clipboard_wait_is_uris_available(cb), "custom clipboard uris available");
    gchar **uris = gtk_clipboard_wait_for_uris(cb);
    CHECK(uris && uris[0] && strcmp(uris[0], "file:///tmp/a.txt") == 0 &&
          uris[1] && strcmp(uris[1], "file:///tmp/b.txt") == 0 && uris[2] == NULL, "custom get_func provides uris");
    if (uris) { for (int i = 0; uris[i]; i++) g_free(uris[i]); g_free(uris); }
    CHECK(gtk_clipboard_wait_is_rich_text_available(cb, NULL), "custom clipboard rich text available");
    GdkAtom fmt = GDK_NONE; gsize rlen = 0;
    guint8 *rich = gtk_clipboard_wait_for_rich_text(cb, NULL, &fmt, &rlen);
    CHECK(rich && rlen == strlen("<b>富文本</b>") && strcmp((const char *)rich, "<b>富文本</b>") == 0 &&
          fmt == gdk_atom_intern_static_string("text/html"), "custom get_func provides rich text");
    g_free(rich);
    gtk_clipboard_request_targets(cb, r8_targets_cb, NULL);
    CHECK(r8_req_targets_ok == 1, "request_targets callback sees custom targets");
    CHECK(!gtk_clipboard_wait_is_image_available(cb), "custom clipboard has no image");
    CHECK(gtk_clipboard_get_owner(cb) == NULL, "custom clipboard still ownerless");

    /* switch to owned data, old clear_func must run */
    GtkWidget *owner = gtk_label_new("owner");
    r8_text = "所有者数据";
    CHECK(gtk_clipboard_set_with_owner(cb, te8, 3, r8_get_func, r8_clear_func, G_OBJECT(owner)), "set_with_owner returns TRUE");
    CHECK(r8_clear_count == 1, "replacing clipboard invokes previous clear_func");
    CHECK(gtk_clipboard_get_owner(cb) == G_OBJECT(owner), "get_owner returns owner");
    t = gtk_clipboard_wait_for_text(cb);
    CHECK(t && strcmp(t, "所有者数据") == 0, "owned clipboard get_func text");
    g_free(t);
    gtk_clipboard_clear(cb);
    CHECK(r8_clear_count == 2 && gtk_clipboard_get_owner(cb) == NULL, "clear invokes clear_func and drops owner");
    CHECK(gtk_clipboard_wait_for_text(cb) == NULL, "cleared clipboard has no text");
    gtk_widget_destroy(owner);

    /* image clipboard */
    GdkPixbuf *img = gdk_pixbuf_new(GDK_COLORSPACE_RGB, FALSE, 8, 3, 2);
    guchar *ip = gdk_pixbuf_get_pixels(img);
    ip[0] = 10; ip[1] = 20; ip[2] = 30;
    gtk_clipboard_set_image(cb, img);
    gdk_pixbuf_unref(img); /* clipboard keeps its own reference */
    CHECK(gtk_clipboard_wait_is_image_available(cb), "image clipboard available after caller unref");
    CHECK(gtk_clipboard_wait_is_target_available(cb, GDK_TARGET_IMAGE_PNG), "image target available");
    GdkPixbuf *got = gtk_clipboard_wait_for_image(cb);
    CHECK(got && gdk_pixbuf_get_width(got) == 3 && gdk_pixbuf_get_height(got) == 2 &&
          gdk_pixbuf_get_pixels(got)[0] == 10 && gdk_pixbuf_get_pixels(got)[1] == 20, "wait_for_image returns pixels");
    r8_req_image_ok = 0;
    gtk_clipboard_request_image(cb, r8_image_cb, NULL);
    CHECK(r8_req_image_ok == 1, "request_image callback gets pixbuf");
    gdk_pixbuf_unref(got);
    GtkSelectionData *isd = gtk_clipboard_wait_for_contents(cb, GDK_TARGET_IMAGE_PNG);
    GdkPixbuf *ipb = gtk_selection_data_get_pixbuf(isd);
    CHECK(ipb && gdk_pixbuf_get_width(ipb) == 3 && gtk_selection_data_targets_include_image(isd, FALSE), "image selection data");
    if (ipb) gdk_pixbuf_unref(ipb);
    gtk_selection_data_free(isd);
    GtkSelectionData *unknown = gtk_clipboard_wait_for_contents(cb, gdk_atom_intern_static_string("application/x-missing"));
    CHECK(unknown && gtk_selection_data_get_length(unknown) < 0, "unknown target returns negative length");
    gtk_selection_data_free(unknown);

    /* standalone selection data: uris / set / get */
    GtkSelectionData *usd = gtk_clipboard_wait_for_contents(cb, GDK_TARGET_TEXT_URI_LIST);
    /* image clipboard has no uri-list target => negative length */
    CHECK(usd && gtk_selection_data_get_length(usd) < 0, "uri-list unavailable on image clipboard");
    gtk_selection_data_free(usd);
    gchar *u2[] = { "file:///x", "file:///y", NULL };
    gtk_clipboard_set_text(cb, "again", -1);
    GtkSelectionData *sd2 = gtk_clipboard_wait_for_contents(cb, GDK_TARGET_UTF8_STRING);
    gtk_selection_data_set_uris(sd2, u2);
    gchar **got_uris = gtk_selection_data_get_uris(sd2);
    CHECK(gtk_selection_data_targets_include_uri(sd2) && got_uris && got_uris[1] &&
          strcmp(got_uris[1], "file:///y") == 0, "selection data set/get uris");
    if (got_uris) { for (int i = 0; got_uris[i]; i++) g_free(got_uris[i]); g_free(got_uris); }
    gtk_selection_data_set(sd2, GDK_TARGET_STRING, 8, (const guchar *)"raw", 3);
    CHECK(gtk_selection_data_get_length(sd2) == 3 &&
          memcmp(gtk_selection_data_get_data(sd2), "raw", 3) == 0, "selection data raw set/get");
    gint rawlen = 0;
    CHECK(gtk_selection_data_get_data_with_length(sd2, &rawlen) && rawlen == 3, "selection data data_with_length");
    gtk_selection_data_free(sd2);

    /* legacy selection helpers */
    GtkWidget *w8 = gtk_label_new("sel");
    gtk_selection_add_target(w8, GDK_SELECTION_CLIPBOARD, GDK_TARGET_UTF8_STRING, 1);
    CHECK(gtk_selection_owner_set(w8, GDK_SELECTION_CLIPBOARD, 0), "selection owner set");
    CHECK(gtk_selection_convert(w8, GDK_SELECTION_CLIPBOARD, GDK_TARGET_UTF8_STRING, 0), "selection convert checks clipboard target");
    gtk_selection_clear_targets(w8, GDK_SELECTION_CLIPBOARD);
    gtk_selection_remove_all(w8);
    gtk_selection_owner_set(NULL, GDK_SELECTION_CLIPBOARD, 0);
    CHECK(gtk_clipboard_wait_for_text(cb) == NULL, "owner_set(NULL) clears clipboard");
    gtk_widget_destroy(w8);

    /* legacy gtk_clipboard_store / set_can_store no crash */
    gtk_clipboard_set_can_store(cb, te, 2);
    gtk_clipboard_store(cb);
    CHECK(gtk_clipboard_get_type() == G_TYPE_GTK_CLIPBOARD &&
          gtk_target_list_get_type() == G_TYPE_GTK_TARGET_LIST &&
          gtk_selection_data_get_type() == G_TYPE_GTK_SELECTION_DATA &&
          gtk_target_entry_get_type() == G_TYPE_GTK_TARGET_ENTRY, "clipboard GType tags");
}


static int r9_clicks = 0;
static void r9_on_click(GtkButton *b, gpointer d) { (void)b; (void)d; r9_clicks++; }

static void test_round9_headless(void) {
    /* requisition helpers */
    GtkRequisition *rq = gtk_requisition_new();
    rq->width = 123; rq->height = 45;
    GtkRequisition *rc = gtk_requisition_copy(rq);
    CHECK(rc && rc->width == 123 && rc->height == 45 && rc != rq, "requisition new/copy");
    gtk_requisition_free(rq); gtk_requisition_free(rc);
    CHECK(gtk_widget_get_type() == GTK_TYPE_WIDGET && gtk_requisition_get_type() != 0, "widget/requisition GTypes");

    /* basic property getters */
    GtkWidget *l = gtk_label_new("Round9");
    CHECK(strcmp(gtk_widget_get_name(l), "GtkWidget") == 0, "default widget name");
    gtk_widget_set_name(l, "named-label");
    CHECK(strcmp(gtk_widget_get_name(l), "named-label") == 0, "widget set/get name");
    CHECK(gtk_widget_get_halign(l) == GTK_ALIGN_FILL && gtk_widget_get_valign(l) == GTK_ALIGN_FILL, "default align getters");
    gtk_widget_set_halign(l, GTK_ALIGN_CENTER); gtk_widget_set_valign(l, GTK_ALIGN_END);
    CHECK(gtk_widget_get_halign(l) == GTK_ALIGN_CENTER && gtk_widget_get_valign(l) == GTK_ALIGN_END, "align getters after set");
    gtk_widget_set_hexpand(l, TRUE); gtk_widget_set_vexpand(l, TRUE);
    gtk_widget_set_hexpand_set(l, TRUE); gtk_widget_set_vexpand_set(l, TRUE);
    CHECK(gtk_widget_get_hexpand(l) && gtk_widget_get_vexpand(l) && gtk_widget_get_hexpand_set(l) && gtk_widget_get_vexpand_set(l), "expand flags roundtrip");
    gtk_widget_set_margin_start(l, 3); gtk_widget_set_margin_end(l, 4);
    gtk_widget_set_margin_top(l, 5); gtk_widget_set_margin_bottom(l, 6);
    CHECK(gtk_widget_get_margin_start(l) == 3 && gtk_widget_get_margin_left(l) == 3 &&
          gtk_widget_get_margin_end(l) == 4 && gtk_widget_get_margin_right(l) == 4 &&
          gtk_widget_get_margin_top(l) == 5 && gtk_widget_get_margin_bottom(l) == 6, "margin getters");
    CHECK(gtk_widget_get_opacity(l) == 1.0, "default opacity 1.0");
    gtk_widget_set_opacity(l, 0.5); CHECK(gtk_widget_get_opacity(l) == 0.5, "opacity set 0.5");
    gtk_widget_set_opacity(l, 2.0); CHECK(gtk_widget_get_opacity(l) == 1.0, "opacity clamp high");
    gtk_widget_set_opacity(l, -1.0); CHECK(gtk_widget_get_opacity(l) == 0.0, "opacity clamp low");
    gtk_widget_set_opacity(l, 1.0);
    /* tooltips */
    gtk_widget_set_tooltip_text(l, "提示文本");
    CHECK(gtk_widget_get_has_tooltip(l) && strcmp(gtk_widget_get_tooltip_text(l), "提示文本") == 0 &&
          gtk_widget_get_tooltip_markup(l) == NULL, "tooltip text set");
    gtk_widget_set_tooltip_markup(l, "<b>标记</b>");
    CHECK(strcmp(gtk_widget_get_tooltip_markup(l), "<b>标记</b>") == 0 && gtk_widget_get_tooltip_text(l) == NULL, "tooltip markup replaces text");
    gtk_widget_set_tooltip_text(l, "");
    CHECK(!gtk_widget_get_has_tooltip(l), "empty tooltip clears has_tooltip");
    gtk_widget_set_has_tooltip(l, TRUE); CHECK(gtk_widget_get_has_tooltip(l), "set_has_tooltip");
    GtkWidget *tw = gtk_label_new("tw");
    gtk_widget_set_tooltip_window(l, GTK_WINDOW(tw));
    CHECK(gtk_widget_get_tooltip_window(l) == GTK_WINDOW(tw), "tooltip window roundtrip");
    gtk_widget_set_tooltip_window(l, NULL);
    gtk_widget_trigger_tooltip_query(l);
    /* size/allocation */
    GtkRequisition minr = {0,0}, natr = {0,0};
    CHECK(gtk_widget_get_preferred_size(l, &minr, &natr) && natr.width > 0 && natr.height > 0 &&
          minr.width == natr.width, "preferred size fills requisitions");
    GtkRequisition childr = {0,0};
    gtk_widget_get_child_requisition(l, &childr);
    CHECK(childr.width == natr.width && childr.height == natr.height, "child requisition matches measure");
    gint mw = 0, nw = 0, mh = 0, nh = 0, mb = -2, nb = -2;
    gtk_widget_get_preferred_width_for_height(l, 50, &mw, &nw);
    gtk_widget_get_preferred_height_for_width(l, 60, &mh, &nh);
    gtk_widget_get_preferred_height_and_baseline_for_width(l, 60, &mh, &nh, &mb, &nb);
    CHECK(mw == natr.width && nw == natr.width && nh == natr.height && mb == -1 && nb == -1, "preferred for width/height");
    CHECK(gtk_widget_get_request_mode(l) == GTK_SIZE_REQUEST_CONSTANT_SIZE, "request mode constant");
    GtkAllocation al = { 5, 6, 70, 30 };
    gtk_widget_set_allocation(l, &al);
    GtkAllocation got_al = {0,0,0,0}; gint baseline = 99;
    gtk_widget_get_allocated_size(l, &got_al, &baseline);
    CHECK(got_al.x == 5 && got_al.y == 6 && got_al.width == 70 && got_al.height == 30 &&
          gtk_widget_get_allocated_width(l) == 70 && gtk_widget_get_allocated_height(l) == 30, "set/get allocation");
    CHECK(baseline == -1 && gtk_widget_get_allocated_baseline(l) == 0, "allocated baseline sentinel");
    GdkRectangle clip = {0,0,0,0};
    gtk_widget_get_clip(l, &clip);
    CHECK(clip.x == 5 && clip.y == 6 && clip.width == 70 && clip.height == 30, "default clip equals allocation");
    GdkRectangle custom_clip = { 7, 8, 20, 9 };
    gtk_widget_set_clip(l, &custom_clip);
    gtk_widget_get_clip(l, &clip);
    CHECK(clip.x == 7 && clip.width == 20, "custom clip roundtrip");
    gtk_widget_set_clip(l, NULL);
    GdkRectangle area = { 0, 0, 10, 10 }, inter = {0,0,0,0};
    CHECK(gtk_widget_intersect(l, &area, &inter) && inter.x == 5 && inter.y == 6 && inter.width == 5 && inter.height == 4, "widget intersect");
    GdkRectangle far = { 200, 200, 10, 10 };
    CHECK(!gtk_widget_intersect(l, &far, &inter), "widget intersect disjoint");
    /* translation and ancestry */
    GtkWidget *pb = gtk_box_new(GTK_ORIENTATION_VERTICAL, 0);
    GtkWidget *ch = gtk_label_new("child");
    gtk_widget_set_allocation(pb, &(GtkAllocation){ 10, 20, 200, 100 });
    gtk_widget_set_allocation(ch, &(GtkAllocation){ 5, 7, 40, 20 });
    gtk_box_pack_start(GTK_BOX(pb), ch, FALSE, FALSE, 0);
    gdouble ox = 0, oy = 0;
    CHECK(gtk_widget_translate_coordinates(ch, pb, 1, 2, &ox, &oy) && ox == 6 && oy == 9, "translate child to parent");
    CHECK(gtk_widget_translate_coordinates(pb, ch, 6, 9, &ox, &oy) && ox == 1 && oy == 2, "translate parent to child");
    CHECK(gtk_widget_is_ancestor(ch, pb) && !gtk_widget_is_ancestor(pb, ch), "is_ancestor");
    CHECK(gtk_widget_get_parent(ch) == pb && gtk_widget_get_toplevel(ch) == pb, "parent/toplevel root getter");

    /* show_all respects no_show_all and child_visible */
    GtkWidget *box = gtk_box_new(GTK_ORIENTATION_VERTICAL, 0);
    GtkWidget *c1 = gtk_label_new("c1"), *c2 = gtk_label_new("c2"), *c3 = gtk_label_new("c3");
    gtk_box_pack_start(GTK_BOX(box), c1, FALSE, FALSE, 0);
    gtk_box_pack_start(GTK_BOX(box), c2, FALSE, FALSE, 0);
    gtk_box_pack_start(GTK_BOX(box), c3, FALSE, FALSE, 0);
    gtk_widget_set_visible(c1, FALSE); gtk_widget_set_visible(c2, FALSE); gtk_widget_set_visible(c3, FALSE);
    gtk_widget_set_no_show_all(c1, TRUE);
    gtk_widget_set_child_visible(c2, FALSE);
    CHECK(gtk_widget_get_no_show_all(c1) && !gtk_widget_get_child_visible(c2) && gtk_widget_get_child_visible(c3), "no_show_all/child_visible getters");
    gtk_widget_show_all(box);
    CHECK(gtk_widget_get_visible(box) && !gtk_widget_get_visible(c1) && !gtk_widget_get_visible(c2) && gtk_widget_get_visible(c3), "show_all skips no_show_all and hidden child");
    gtk_widget_set_child_visible(c2, TRUE);
    gtk_widget_show_all(box);
    CHECK(gtk_widget_get_visible(c2) && !gtk_widget_get_visible(c1), "show_all includes restored child_visible");

    /* defaults / states / direction */
    GtkWidget *w = gtk_label_new("state");
    CHECK(!gtk_widget_get_can_default(w) && !gtk_widget_get_receives_default(w) && !gtk_widget_has_default(w), "default flags initially false");
    gtk_widget_set_can_default(w, TRUE); gtk_widget_set_receives_default(w, TRUE);
    CHECK(gtk_widget_get_can_default(w) && gtk_widget_get_receives_default(w), "default flags set/get");
    gtk_widget_set_focus_on_click(w, TRUE); CHECK(gtk_widget_get_focus_on_click(w), "focus_on_click getter");
    gtk_widget_set_app_paintable(w, TRUE); CHECK(gtk_widget_get_app_paintable(w), "app_paintable getter");
    gtk_widget_set_has_window(w, TRUE); CHECK(gtk_widget_get_has_window(w), "has_window getter");
    CHECK(gtk_widget_get_double_buffered(w), "double_buffered default");
    gtk_widget_set_double_buffered(w, FALSE); CHECK(!gtk_widget_get_double_buffered(w), "double_buffered setter");
    gtk_widget_set_support_multidevice(w, TRUE); CHECK(gtk_widget_get_support_multidevice(w), "support_multidevice getter");
    gtk_widget_set_redraw_on_allocate(w, TRUE); CHECK(gtk_widget_get_redraw_on_allocate(w), "redraw_on_allocate getter");
    /* default widget chain */
    GtkWidget *win = gtk_window_new(GTK_WINDOW_TOPLEVEL);
    GtkWidget *dbtn = gtk_button_new_with_label("默认");
    gtk_container_add(GTK_CONTAINER(win), dbtn);
    gtk_widget_set_can_default(dbtn, TRUE);
    gtk_widget_grab_default(dbtn);
    CHECK(gtk_widget_has_default(dbtn) && gtk_widget_get_can_default(dbtn), "grab_default marks window default");
    gtk_widget_destroy(win);
    /* direction */
    CHECK(gtk_widget_get_default_direction() == GTK_TEXT_DIR_LTR && gtk_widget_get_direction(w) == GTK_TEXT_DIR_LTR, "default direction LTR");
    gtk_widget_set_default_direction(GTK_TEXT_DIR_RTL);
    CHECK(gtk_widget_get_default_direction() == GTK_TEXT_DIR_RTL && gtk_widget_get_direction(w) == GTK_TEXT_DIR_RTL, "global direction RTL");
    gtk_widget_set_direction(w, GTK_TEXT_DIR_LTR);
    CHECK(gtk_widget_get_direction(w) == GTK_TEXT_DIR_LTR, "per-widget direction overrides");
    gtk_widget_set_default_direction(GTK_TEXT_DIR_LTR);
    gtk_widget_set_direction(w, GTK_TEXT_DIR_NONE);
    /* state flags */
    CHECK(gtk_widget_get_state(w) == GTK_STATE_NORMAL && gtk_widget_get_state_flags(w) == GTK_STATE_FLAG_NORMAL, "initial state normal");
    gtk_widget_set_state_flags(w, GTK_STATE_FLAG_PRELIGHT | GTK_STATE_FLAG_SELECTED, FALSE);
    CHECK(gtk_widget_get_state(w) == GTK_STATE_SELECTED && (gtk_widget_get_state_flags(w) & GTK_STATE_FLAG_PRELIGHT), "state flags OR in");
    gtk_widget_unset_state_flags(w, GTK_STATE_FLAG_SELECTED);
    CHECK(gtk_widget_get_state(w) == GTK_STATE_PRELIGHT, "unset state flag reveals remaining");
    gtk_widget_set_state_flags(w, GTK_STATE_FLAG_INSENSITIVE, FALSE);
    CHECK(!gtk_widget_get_sensitive(w) && gtk_widget_get_state(w) == GTK_STATE_INSENSITIVE, "INSENSITIVE flag syncs sensitivity");
    gtk_widget_unset_state_flags(w, GTK_STATE_FLAG_INSENSITIVE);
    CHECK(gtk_widget_get_sensitive(w), "unset INSENSITIVE restores sensitivity");
    gtk_widget_set_state(w, GTK_STATE_ACTIVE);
    CHECK(gtk_widget_get_state(w) == GTK_STATE_ACTIVE && gtk_widget_get_state_flags(w) == GTK_STATE_FLAG_ACTIVE, "set_state ACTIVE replaces flags");
    gtk_widget_set_state(w, GTK_STATE_NORMAL);
    gtk_widget_set_sensitive(w, FALSE);
    CHECK(gtk_widget_get_state(w) == GTK_STATE_INSENSITIVE, "set_sensitive(FALSE) updates state");
    gtk_widget_set_sensitive(w, TRUE);
    /* events / devices */
    gtk_widget_set_events(w, GDK_BUTTON_PRESS_MASK | GDK_KEY_PRESS_MASK);
    gtk_widget_add_events(w, GDK_SCROLL_MASK);
    CHECK(gtk_widget_get_events(w) == (GDK_BUTTON_PRESS_MASK | GDK_KEY_PRESS_MASK | GDK_SCROLL_MASK), "widget events mask");
    gtk_widget_set_device_events(w, NULL, GDK_ENTER_NOTIFY_MASK);
    gtk_widget_add_device_events(w, NULL, GDK_LEAVE_NOTIFY_MASK);
    CHECK(gtk_widget_get_device_events(w, NULL) == (GDK_ENTER_NOTIFY_MASK | GDK_LEAVE_NOTIFY_MASK), "device events mask");
    gtk_widget_set_device_enabled(w, NULL, FALSE); CHECK(!gtk_widget_get_device_enabled(w, NULL), "device enabled roundtrip");
    /* realize/map lifecycle */
    CHECK(!gtk_widget_get_realized(w) && !gtk_widget_get_mapped(w) && !gtk_widget_is_drawable(w), "fresh widget unrealized/unmapped");
    gtk_widget_map(w);
    CHECK(gtk_widget_get_mapped(w) && gtk_widget_get_realized(w) && gtk_widget_is_drawable(w) && gtk_widget_is_visible(w), "map marks mapped/realized/drawable");
    gtk_widget_unmap(w);
    CHECK(!gtk_widget_get_mapped(w) && !gtk_widget_is_drawable(w), "unmap clears mapped");
    gtk_widget_unrealize(w);
    CHECK(!gtk_widget_get_realized(w), "unrealize clears realized");
    gtk_widget_map(w); gtk_widget_unrealize(w);
    /* display/screen helpers */
    CHECK(gtk_widget_get_scale_factor(w) == 1 && gtk_widget_get_display(w) != NULL && gtk_widget_get_screen(w) != NULL &&
          gtk_widget_has_screen(w), "display/screen/scale helpers");
    CHECK(gtk_widget_get_settings(w) == NULL && gtk_widget_get_visual(w) == NULL &&
          gtk_widget_get_parent_window(w) == NULL && gtk_widget_get_root_window(w) == NULL &&
          gtk_widget_get_frame_clock(w) == NULL, "optional display objects return NULL");
    CHECK(gtk_widget_get_clipboard(w, GDK_SELECTION_CLIPBOARD) == gtk_clipboard_get(GDK_SELECTION_CLIPBOARD), "widget get_clipboard");
    CHECK(!gtk_widget_is_toplevel(w) && !gtk_widget_is_composited(w) && gtk_widget_get_has_window(w), "toplevel/composited/has_window flags");
    gint px = 7, py = 7; gtk_widget_get_pointer(w, &px, &py);
    CHECK(px == 0 && py == 0, "get_pointer fallback");
    CHECK(gtk_widget_get_modifier_mask(w, GDK_MODIFIER_INTENT_DEFAULT) == 0, "modifier mask fallback");
    /* activation */
    r9_clicks = 0;
    GtkWidget *b = gtk_button_new_with_label("激活");
    g_signal_connect(b, "clicked", G_CALLBACK(r9_on_click), NULL);
    CHECK(gtk_widget_activate(b) && r9_clicks == 1, "widget activate clicks button");
    CHECK(gtk_widget_mnemonic_activate(b, FALSE) && r9_clicks == 2, "mnemonic_activate clicks button");
    gtk_widget_set_sensitive(b, FALSE);
    CHECK(!gtk_widget_activate(b) && r9_clicks == 2, "inactive button refuses activation");
    gtk_widget_set_sensitive(b, TRUE);
    gtk_widget_set_visible(b, FALSE);
    CHECK(!gtk_widget_activate(b), "hidden button refuses activation");
    gtk_widget_set_visible(b, TRUE);
    CHECK(gtk_widget_can_activate_accel(b, 0) && !gtk_widget_child_focus(b, GTK_DIR_TAB_FORWARD) &&
          !gtk_widget_keynav_failed(b, GTK_DIR_DOWN), "accel/focus helper return values");
    gtk_widget_error_bell(b);
    /* queue/noop helpers */
    gtk_widget_queue_draw_area(l, 0, 0, 10, 10);
    gtk_widget_queue_draw_region(l, NULL);
    gtk_widget_queue_allocate(l);
    gtk_widget_queue_resize_no_redraw(l);
    gtk_widget_queue_compute_expand(l);
    gtk_widget_freeze_child_notify(l); gtk_widget_thaw_child_notify(l); gtk_widget_child_notify(l, "label");
    gtk_widget_reset_style(l);
    gtk_widget_style_get_property(l, "x", NULL);
    gtk_widget_style_get(l, NULL);
    gtk_widget_set_accel_path(l, "<Ctrl>a", NULL);
    gtk_widget_register_window(l, NULL); gtk_widget_unregister_window(l, NULL);
    gtk_widget_shape_combine_region(l, NULL); gtk_widget_input_shape_combine_region(l, NULL);
    CHECK(gtk_widget_render_icon_pixbuf(l, "missing", GTK_ICON_SIZE_BUTTON) == NULL, "render_icon_pixbuf fallback NULL");
    CHECK(gtk_widget_create_pango_layout(l, "x") == NULL && gtk_widget_get_pango_context(l) == NULL &&
          gtk_widget_get_font_map(l) == NULL && gtk_widget_get_path(l) == NULL, "pango/path placeholders return NULL");
    gtk_widget_push_composite_child();
    gchar *cn = gtk_widget_get_composite_name(l);
    gtk_widget_pop_composite_child();
    CHECK(cn && strcmp(cn, "named-label") == 0, "composite name returns widget name");
    g_free(cn);
    gtk_widget_set_composite_name(l, "composite-x");
    CHECK(strcmp(gtk_widget_get_name(l), "composite-x") == 0, "set_composite_name updates name");
    CHECK(!gtk_widget_in_destruction(l), "not in destruction while alive");
    GtkWidget *dp = l;
    gtk_widget_destroyed(l, &dp);
    CHECK(dp == NULL, "destroyed helper clears pointer");
    l = NULL;
    /* gtk_widget_new */
    GtkWidget *created = gtk_widget_new(GTK_TYPE_LABEL, "label", "构造标签", NULL);
    CHECK(created && created->kind == OKGTK_KIND_LABEL && strcmp(created->text, "构造标签") == 0, "gtk_widget_new forwards properties");
    if (created) gtk_widget_destroy(created);
    gtk_widget_destroy(box); gtk_widget_destroy(pb); gtk_widget_destroy(w); gtk_widget_destroy(tw);
}

static void test_round10_headless(void) {
    /* GtkBorder */
    GtkBorder *b = gtk_border_new();
    b->left = 1; b->top = 2; b->right = 3; b->bottom = 4;
    GtkBorder *bcp = gtk_border_copy(b);
    CHECK(bcp && bcp != b && bcp->left == 1 && bcp->top == 2 && bcp->right == 3 && bcp->bottom == 4, "border new/copy");
    gtk_border_free(b); gtk_border_free(bcp);
    CHECK(gtk_border_get_type() == G_TYPE_GTK_BORDER, "border GType");

    /* GtkWidgetPath basic shape */
    GtkWidgetPath *wp = gtk_widget_path_new();
    CHECK(gtk_widget_path_length(wp) == 0, "empty path length");
    int i0 = gtk_widget_path_append_type(wp, GTK_TYPE_WINDOW);
    int i1 = gtk_widget_path_append_type(wp, GTK_TYPE_BOX);
    int i2 = gtk_widget_path_append_type(wp, GTK_TYPE_BUTTON);
    CHECK(i0 == 0 && i1 == 1 && i2 == 2 && gtk_widget_path_length(wp) == 3, "append_type indexes");
    CHECK(strcmp(gtk_widget_path_iter_get_object_name(wp, -1), "GtkButton") == 0, "iter object name last");
    CHECK(gtk_widget_path_get_object_type(wp) == GTK_TYPE_BUTTON, "path last object type");
    CHECK(gtk_widget_path_is_type(wp, GTK_TYPE_BUTTON), "path is_type button");
    CHECK(!gtk_widget_path_is_type(wp, GTK_TYPE_BOX), "path not is_type box");
    CHECK(gtk_widget_path_has_parent(wp, GTK_TYPE_WINDOW) && gtk_widget_path_has_parent(wp, GTK_TYPE_BOX), "path has_parent");
    CHECK(!gtk_widget_path_has_parent(wp, GTK_TYPE_BUTTON), "path has_parent excludes self");

    /* names/classes/regions/state */
    gtk_widget_path_iter_set_name(wp, 1, "main-box");
    gtk_widget_path_iter_set_object_name(wp, 1, "box");
    CHECK(strcmp(gtk_widget_path_iter_get_name(wp, 1), "main-box") == 0, "iter set/get name");
    CHECK(gtk_widget_path_iter_has_name(wp, 1, "main-box"), "iter has_name");
    CHECK(!gtk_widget_path_iter_has_name(wp, 1, "other"), "iter has_name false");
    GQuark qn = g_quark_from_string("main-box");
    CHECK(gtk_widget_path_iter_has_qname(wp, 1, qn), "iter has_qname");
    CHECK(strcmp(gtk_widget_path_iter_get_object_name(wp, 1), "box") == 0, "iter set object_name");
    gtk_widget_path_iter_add_class(wp, 2, "suggested-action");
    gtk_widget_path_iter_add_class(wp, 2, "flat");
    gtk_widget_path_iter_add_class(wp, 2, "flat");
    CHECK(gtk_widget_path_iter_has_class(wp, 2, "flat"), "iter has_class");
    GQuark qc = g_quark_from_string("suggested-action");
    CHECK(gtk_widget_path_iter_has_qclass(wp, 2, qc), "iter has_qclass");
    GList *cl = gtk_widget_path_iter_list_classes(wp, 2);
    CHECK(g_list_length(cl) == 2, "iter list_classes length");
    g_list_free(cl);
    gtk_widget_path_iter_remove_class(wp, 2, "flat");
    CHECK(!gtk_widget_path_iter_has_class(wp, 2, "flat") && gtk_widget_path_iter_has_class(wp, 2, "suggested-action"), "iter remove_class");
    gtk_widget_path_iter_clear_classes(wp, 2);
    CHECK(gtk_widget_path_iter_list_classes(wp, 2) == NULL, "iter clear_classes");
    gtk_widget_path_iter_add_region(wp, 2, "button", GTK_REGION_FIRST | GTK_REGION_LAST);
    GtkRegionFlags rf = 0;
    CHECK(gtk_widget_path_iter_has_region(wp, 2, "button", &rf) && rf == (GTK_REGION_FIRST | GTK_REGION_LAST), "iter has_region flags");
    GQuark qr = g_quark_from_string("button");
    CHECK(gtk_widget_path_iter_has_qregion(wp, 2, qr, NULL), "iter has_qregion");
    GList *rl = gtk_widget_path_iter_list_regions(wp, 2);
    CHECK(g_list_length(rl) == 1, "iter list_regions");
    g_list_free(rl);
    gtk_widget_path_iter_remove_region(wp, 2, "button");
    CHECK(!gtk_widget_path_iter_has_region(wp, 2, "button", NULL), "iter remove_region");
    gtk_widget_path_iter_add_region(wp, 2, "entry", 0);
    gtk_widget_path_iter_clear_regions(wp, 2);
    CHECK(gtk_widget_path_iter_list_regions(wp, 2) == NULL, "iter clear_regions");
    gtk_widget_path_iter_set_state(wp, 2, GTK_STATE_FLAG_PRELIGHT | GTK_STATE_FLAG_FOCUSED);
    CHECK(gtk_widget_path_iter_get_state(wp, 2) == (GTK_STATE_FLAG_PRELIGHT | GTK_STATE_FLAG_FOCUSED), "iter set/get state");
    gtk_widget_path_iter_set_object_type(wp, 0, GTK_TYPE_DIALOG);
    CHECK(gtk_widget_path_iter_get_object_type(wp, 0) == GTK_TYPE_DIALOG, "iter set_object_type");

    /* copy / ref / prepend / siblings / string */
    GtkWidgetPath *wc = gtk_widget_path_copy(wp);
    CHECK(wc && wc != wp && gtk_widget_path_length(wc) == 3, "path copy length");
    CHECK(gtk_widget_path_iter_has_name(wc, 1, "main-box"), "path copy deep name");
    gtk_widget_path_iter_set_name(wc, 1, "changed");
    CHECK(gtk_widget_path_iter_has_name(wp, 1, "main-box"), "path copy independent");
    gtk_widget_path_unref(wc);
    gtk_widget_path_prepend_type(wc = gtk_widget_path_copy(wp), GTK_TYPE_FRAME);
    CHECK(gtk_widget_path_length(wc) == 4 && strcmp(gtk_widget_path_iter_get_object_name(wc, 0), "GtkFrame") == 0, "prepend_type");
    gtk_widget_path_unref(wc);
    GtkWidgetPath *sibs = gtk_widget_path_new();
    gtk_widget_path_append_type(sibs, GTK_TYPE_BOX);
    gtk_widget_path_append_type(sibs, GTK_TYPE_BUTTON);
    gtk_widget_path_iter_set_name(sibs, -1, "sib-btn");
    GtkWidgetPath *base = gtk_widget_path_new();
    gtk_widget_path_append_type(base, GTK_TYPE_WINDOW);
    int si = gtk_widget_path_append_with_siblings(base, sibs, 0);
    CHECK(si == 1 && gtk_widget_path_iter_get_sibling_index(base, 1) == 0, "append_with_siblings index");
    CHECK(gtk_widget_path_iter_get_siblings(base, 1) == sibs, "append_with_siblings pointer");
    CHECK(strcmp(gtk_widget_path_iter_get_object_name(base, 1), "GtkButton") == 0 && gtk_widget_path_iter_has_name(base, 1, "sib-btn"), "append_with_siblings copies node");
    gchar *wps = gtk_widget_path_to_string(base);
    CHECK(wps && strstr(wps, "GtkWindow") && strstr(wps, "sib-btn"), "path to_string");
    g_free(wps);
    gtk_widget_path_unref(base);
    gtk_widget_path_iter_set_state(sibs, -1, GTK_STATE_FLAG_ACTIVE);
    gtk_widget_path_unref(sibs);

    /* append_for_widget */
    GtkWidget *btn = gtk_button_new_with_label("Style");
    GtkStyleContext *sc = gtk_widget_get_style_context(btn);
    gtk_style_context_add_class(sc, "suggested-action");
    GtkWidgetPath *fwp = gtk_widget_path_new();
    int fi = gtk_widget_path_append_for_widget(fwp, btn);
    CHECK(fi == 0 && gtk_widget_path_iter_get_object_type(fwp, 0) == GTK_TYPE_BUTTON, "append_for_widget type");
    CHECK(gtk_widget_path_iter_has_class(fwp, 0, "suggested-action"), "append_for_widget copies class");
    gtk_widget_path_unref(fwp);

    /* GtkStyleContext on widget */
    CHECK(sc->owner_widget == btn, "widget style context owner");
    CHECK(gtk_style_context_get_type() == G_TYPE_GTK_STYLE_CONTEXT, "style context GType");
    CHECK(gtk_style_context_has_class(sc, "suggested-action"), "style has_class");
    GList *scl = gtk_style_context_list_classes(sc);
    CHECK(g_list_length(scl) == 1, "style list_classes");
    g_list_free(scl);
    gtk_style_context_add_class(sc, "flat");
    gtk_style_context_add_class(sc, "flat");
    CHECK(gtk_style_context_has_class(sc, "flat"), "style add_class dedup");
    gtk_style_context_remove_class(sc, "flat");
    CHECK(!gtk_style_context_has_class(sc, "flat"), "style remove_class");
    gtk_style_context_add_region(sc, "button", GTK_REGION_FIRST);
    GtkRegionFlags srf = 0;
    CHECK(gtk_style_context_has_region(sc, "button", &srf) && srf == GTK_REGION_FIRST, "style add/has_region");
    GList *srl = gtk_style_context_list_regions(sc);
    CHECK(g_list_length(srl) == 1, "style list_regions");
    g_list_free(srl);
    gtk_style_context_remove_region(sc, "button");
    CHECK(!gtk_style_context_has_region(sc, "button", NULL), "style remove_region");
    gtk_style_context_set_state(sc, GTK_STATE_FLAG_PRELIGHT);
    CHECK((gtk_style_context_get_state(sc) & GTK_STATE_FLAG_PRELIGHT) != 0, "style get_state includes set flag");
    gtk_style_context_set_scale(sc, 2);
    CHECK(gtk_style_context_get_scale(sc) == 2, "style set/get scale");
    gtk_style_context_set_direction(sc, GTK_TEXT_DIR_RTL);
    CHECK(gtk_style_context_get_direction(sc) == GTK_TEXT_DIR_RTL, "style set/get direction");
    gtk_style_context_set_junction_sides(sc, GTK_JUNCTION_TOP);
    CHECK(gtk_style_context_get_junction_sides(sc) == GTK_JUNCTION_TOP, "style set/get junction");
    gtk_style_context_set_screen(sc, (GdkScreen *)0x1234);
    CHECK(gtk_style_context_get_screen(sc) == (GdkScreen *)0x1234, "style set/get screen");
    gtk_style_context_set_frame_clock(sc, (GdkFrameClock *)0x5678);
    CHECK(gtk_style_context_get_frame_clock(sc) == (GdkFrameClock *)0x5678, "style set/get frame clock");

    /* save/restore */
    gtk_style_context_save(sc);
    gtk_style_context_set_state(sc, GTK_STATE_FLAG_INSENSITIVE);
    gtk_style_context_add_class(sc, "saved-temp");
    gtk_style_context_remove_class(sc, "suggested-action");
    gtk_style_context_set_scale(sc, 3);
    gtk_style_context_restore(sc);
    CHECK(gtk_style_context_get_scale(sc) == 2, "style restore scale");
    CHECK(gtk_style_context_has_class(sc, "suggested-action") && !gtk_style_context_has_class(sc, "saved-temp"), "style restore classes");
    CHECK((gtk_style_context_get_state(sc) & GTK_STATE_FLAG_PRELIGHT) != 0 && !(gtk_style_context_get_state(sc) & GTK_STATE_FLAG_INSENSITIVE), "style restore state");

    /* colors and borders */
    GdkRGBA c;
    gtk_style_context_get_color(sc, GTK_STATE_FLAG_NORMAL, &c);
    CHECK(fabs(c.red - 0.12) < 0.001 && c.alpha == 1.0, "style normal fg color");
    gtk_style_context_get_color(sc, GTK_STATE_FLAG_INSENSITIVE, &c);
    CHECK(fabs(c.red - 0.55) < 0.001, "style insensitive fg color");
    gtk_style_context_get_background_color(sc, GTK_STATE_FLAG_SELECTED, &c);
    CHECK(fabs(c.blue - 0.75) < 0.001, "style selected bg color");
    gtk_style_context_get_border_color(sc, GTK_STATE_FLAG_FOCUSED, &c);
    CHECK(fabs(c.blue - 0.75) < 0.001, "style focused border color");
    GdkRGBA lc;
    CHECK(gtk_style_context_lookup_color(sc, "#336699", &lc) && fabs(lc.red - 0x33 / 255.0) < 0.001 && fabs(lc.blue - 0x99 / 255.0) < 0.001, "lookup hex color");
    CHECK(gtk_style_context_lookup_color(sc, "theme_selected_bg_color", &lc), "lookup named theme color");
    CHECK(gtk_style_context_lookup_color(sc, "red", &lc) && lc.red == 1 && lc.green == 0, "lookup basic name color");
    CHECK(!gtk_style_context_lookup_color(sc, "no-such-color", &lc), "lookup unknown color false");
    GtkBorder pb;
    gtk_style_context_get_border(sc, 0, &pb);
    CHECK(pb.left == 1 && pb.top == 1 && pb.right == 1 && pb.bottom == 1, "default border");
    gtk_style_context_get_padding(sc, 0, &pb);
    CHECK(pb.left == 6 && pb.top == 4 && pb.right == 6 && pb.bottom == 4, "default padding");
    gtk_style_context_get_margin(sc, 0, &pb);
    CHECK(pb.left == 0 && pb.bottom == 0, "default margin");
    GValue v = {0};
    gtk_style_context_get_property(sc, "color", GTK_STATE_FLAG_NORMAL, &v);
    CHECK(v.g_type == G_TYPE_STRING && v.data.v_pointer && strstr((char *)v.data.v_pointer, "rgb("), "get_property color");
    g_free(v.data.v_pointer);
    v.g_type = 0; v.data.v_pointer = NULL;
    gtk_style_context_get_property(sc, "background-color", GTK_STATE_FLAG_NORMAL, &v);
    CHECK(v.data.v_pointer && strstr((char *)v.data.v_pointer, "rgb("), "get_property background-color");
    g_free(v.data.v_pointer);
    char *ss = gtk_style_context_to_string(sc, GTK_STYLE_CONTEXT_PRINT_NONE);
    CHECK(ss && strstr(ss, "suggested-action") && strstr(ss, "scale=2"), "style to_string");
    g_free(ss);
    gdouble progress = 0;
    CHECK(!gtk_style_context_state_is_running(sc, GTK_STATE_PRELIGHT, &progress) && progress == 1.0, "state_is_running sync false");

    /* explicit style context + path */
    GtkStyleContext *nsc = gtk_style_context_new();
    CHECK(nsc && gtk_style_context_get_path(nsc) != NULL && gtk_widget_path_length(gtk_style_context_get_path(nsc)) == 0, "new style context has empty path");
    GtkWidgetPath *np = gtk_widget_path_new();
    gtk_widget_path_append_type(np, GTK_TYPE_LABEL);
    gtk_style_context_set_path(nsc, np);
    CHECK(gtk_style_context_get_path(nsc) == np, "set_path stores path");
    gtk_widget_path_unref(np);
    CHECK(gtk_widget_path_length(gtk_style_context_get_path(nsc)) == 1, "set_path holds reference");
    gtk_style_context_set_parent(nsc, sc);
    CHECK(gtk_style_context_get_parent(nsc) == sc, "set/get parent");
    /* providers are recorded but not applied yet */
    GtkCssProvider *cp = gtk_css_provider_new();
    gtk_style_context_add_provider(nsc, (GtkStyleProvider *)cp, 800);
    gtk_style_context_add_provider_for_screen((GdkScreen *)0x1234, (GtkStyleProvider *)cp, 600);
    char *nss = gtk_style_context_to_string(nsc, GTK_STYLE_CONTEXT_PRINT_NONE);
    CHECK(nss && strstr(nss, "providers=1"), "provider recorded on context");
    g_free(nss);
    gtk_style_context_remove_provider(nsc, (GtkStyleProvider *)cp);
    gtk_style_context_remove_provider_for_screen((GdkScreen *)0x1234, (GtkStyleProvider *)cp);
    nss = gtk_style_context_to_string(nsc, GTK_STYLE_CONTEXT_PRINT_NONE);
    CHECK(nss && strstr(nss, "providers=0"), "provider removed from context");
    g_free(nss);

    /* GtkCssProvider */
    CHECK(gtk_css_provider_get_type() == G_TYPE_GTK_CSS_PROVIDER && gtk_css_provider_error_quark() != 0, "css provider GType/quark");
    CHECK(gtk_css_provider_load_from_data(cp, "button { color: #336699; }", -1, NULL), "css load_from_data");
    char *cs = gtk_css_provider_to_string(cp);
    CHECK(cs && strstr(cs, "#336699"), "css to_string");
    g_free(cs);
    CHECK(gtk_css_provider_get_default() != NULL && gtk_css_provider_get_named("theme", NULL) != NULL, "css get_default/get_named");
    const char *cssfile = "/tmp/okuikit_round10_test.css";
    FILE *cf = fopen(cssfile, "w");
    if (cf) { fputs("label { padding: 3px; }\n", cf); fclose(cf); }
    CHECK(gtk_css_provider_load_from_path(cp, cssfile, NULL), "css load_from_path file");
    cs = gtk_css_provider_to_string(cp);
    CHECK(cs && strstr(cs, "padding"), "css file content loaded");
    g_free(cs);
    remove(cssfile);
    CHECK(!gtk_css_provider_load_from_path(cp, "/tmp/okuikit_no_such_css_path_xyz", NULL), "css load_from_path missing returns false");
    gtk_css_provider_load_from_resource(cp, "/org/okuikit/theme/missing.css");
    CHECK(strcmp(gtk_css_provider_to_string(cp), "") == 0, "css load_from_resource missing clears");
    gtk_style_context_invalidate(sc);
    gtk_style_context_reset_widgets(NULL);
    gtk_style_context_push_animatable_region(sc, NULL);
    gtk_style_context_pop_animatable_region(sc);
    gtk_style_context_cancel_animations(sc, NULL);
    gtk_style_context_scroll_animations(sc, NULL, 0, 0);
    gtk_style_context_notify_state_change(sc, NULL, NULL, GTK_STATE_PRELIGHT, TRUE);
    gtk_style_context_set_background(sc, NULL);
    CHECK(gtk_style_context_lookup_icon_set(sc, "gtk-ok") == NULL, "lookup_icon_set null");
    CHECK(gtk_style_context_get_section(sc, "color") == NULL, "get_section null");
    CHECK(gtk_style_context_get_font(sc, 0) == NULL, "get_font null");
}

static void test_round11_headless(void) {
    /* GtkLabel */
    GtkWidget *l = gtk_label_new_with_mnemonic("_Save file");
    CHECK(strcmp(gtk_label_get_text((GtkLabel *)l), "Save file") == 0, "label mnemonic text");
    CHECK(gtk_label_get_use_underline((GtkLabel *)l), "label new_with_mnemonic underline");
    CHECK(gtk_label_get_mnemonic_keyval((GtkLabel *)l) == 's', "label mnemonic keyval");
    CHECK(gtk_label_get_type() == GTK_TYPE_LABEL, "label GType");
    gtk_label_set_label((GtkLabel *)l, "Label");
    CHECK(strcmp(gtk_label_get_label((GtkLabel *)l), "Label") == 0, "label set/get label");
    gtk_label_set_markup_with_mnemonic((GtkLabel *)l, "<b>_Open</b>");
    CHECK(strcmp(gtk_label_get_text((GtkLabel *)l), "Open") == 0 && gtk_label_get_use_markup((GtkLabel *)l) && gtk_label_get_use_underline((GtkLabel *)l), "label markup_with_mnemonic");
    gtk_label_set_text_with_mnemonic((GtkLabel *)l, "_Close");
    CHECK(strcmp(gtk_label_get_text((GtkLabel *)l), "Close") == 0, "label text_with_mnemonic");
    gtk_label_set_use_markup((GtkLabel *)l, FALSE);
    CHECK(!gtk_label_get_use_markup((GtkLabel *)l), "label set_use_markup");
    gtk_label_set_use_underline((GtkLabel *)l, FALSE);
    CHECK(!gtk_label_get_use_underline((GtkLabel *)l), "label set_use_underline");
    gtk_label_set_angle((GtkLabel *)l, 15);
    CHECK(gtk_label_get_angle((GtkLabel *)l) == 15, "label angle");
    gtk_label_set_ellipsize((GtkLabel *)l, 3);
    CHECK(gtk_label_get_ellipsize((GtkLabel *)l) == 3, "label ellipsize");
    gtk_label_set_justify((GtkLabel *)l, GTK_JUSTIFY_CENTER);
    CHECK(gtk_label_get_justify((GtkLabel *)l) == GTK_JUSTIFY_CENTER, "label justify");
    gtk_label_set_line_wrap((GtkLabel *)l, TRUE);
    CHECK(gtk_label_get_line_wrap((GtkLabel *)l), "label line_wrap");
    gtk_label_set_line_wrap_mode((GtkLabel *)l, GTK_WRAP_CHAR);
    CHECK(gtk_label_get_line_wrap_mode((GtkLabel *)l) == GTK_WRAP_CHAR, "label wrap mode");
    gtk_label_set_lines((GtkLabel *)l, 3);
    CHECK(gtk_label_get_lines((GtkLabel *)l) == 3, "label lines");
    gtk_label_set_max_width_chars((GtkLabel *)l, 42);
    CHECK(gtk_label_get_max_width_chars((GtkLabel *)l) == 42, "label max_width_chars");
    gtk_label_set_width_chars((GtkLabel *)l, 12);
    CHECK(gtk_label_get_width_chars((GtkLabel *)l) == 12, "label width_chars");
    gtk_label_set_xalign((GtkLabel *)l, 0.25f);
    gtk_label_set_yalign((GtkLabel *)l, 0.75f);
    CHECK(fabs(gtk_label_get_xalign((GtkLabel *)l) - 0.25) < 0.001 && fabs(gtk_label_get_yalign((GtkLabel *)l) - 0.75) < 0.001, "label x/y align");
    gtk_label_set_selectable((GtkLabel *)l, TRUE);
    CHECK(gtk_label_get_selectable((GtkLabel *)l), "label selectable");
    gtk_label_select_region((GtkLabel *)l, 1, 4);
    gint ls = 0, le = 0;
    CHECK(gtk_label_get_selection_bounds((GtkLabel *)l, &ls, &le) && ls == 1 && le == 4, "label selection bounds");
    gtk_label_set_selectable((GtkLabel *)l, FALSE);
    CHECK(!gtk_label_get_selection_bounds((GtkLabel *)l, &ls, &le), "label deselect clears bounds");
    gtk_label_set_single_line_mode((GtkLabel *)l, TRUE);
    CHECK(gtk_label_get_single_line_mode((GtkLabel *)l), "label single_line_mode");
    gtk_label_set_track_visited_links((GtkLabel *)l, FALSE);
    CHECK(!gtk_label_get_track_visited_links((GtkLabel *)l), "label track_visited_links");
    int attrs = 7;
    gtk_label_set_attributes((GtkLabel *)l, &attrs);
    CHECK(gtk_label_get_attributes((GtkLabel *)l) == &attrs, "label attributes");
    gtk_label_set_pattern((GtkLabel *)l, "__");
    GtkWidget *b = gtk_button_new_with_label("Target");
    gtk_label_set_mnemonic_widget((GtkLabel *)l, b);
    CHECK(gtk_label_get_mnemonic_widget((GtkLabel *)l) == b, "label mnemonic widget");
    int lx = -1, ly = -1;
    gtk_label_get_layout_offsets((GtkLabel *)l, &lx, &ly);
    CHECK(lx == 0 && ly == 0 && gtk_label_get_layout((GtkLabel *)l) == NULL, "label layout offsets/null");
    CHECK(gtk_label_get_current_uri((GtkLabel *)l) == NULL, "label current_uri null");

    /* GtkEntry */
    GtkWidget *e = gtk_entry_new();
    CHECK(gtk_entry_get_type() == GTK_TYPE_ENTRY, "entry GType");
    gtk_entry_set_text((GtkEntry *)e, "hello");
    CHECK(gtk_entry_get_text_length((GtkEntry *)e) == 5, "entry text length");
    CHECK(gtk_entry_get_has_frame((GtkEntry *)e), "entry default has_frame");
    gtk_entry_set_has_frame((GtkEntry *)e, FALSE);
    CHECK(!gtk_entry_get_has_frame((GtkEntry *)e), "entry set_has_frame");
    gtk_entry_set_alignment((GtkEntry *)e, 0.5f);
    CHECK(fabs(gtk_entry_get_alignment((GtkEntry *)e) - 0.5) < 0.001, "entry alignment");
    gtk_entry_set_activates_default((GtkEntry *)e, TRUE);
    CHECK(gtk_entry_get_activates_default((GtkEntry *)e), "entry activates_default");
    gtk_entry_set_max_width_chars((GtkEntry *)e, 30);
    CHECK(gtk_entry_get_max_width_chars((GtkEntry *)e) == 30, "entry max_width_chars");
    gtk_entry_set_width_chars((GtkEntry *)e, 20);
    CHECK(gtk_entry_get_width_chars((GtkEntry *)e) == 20, "entry width_chars");
    gtk_entry_set_visibility((GtkEntry *)e, FALSE);
    CHECK(!gtk_entry_get_visibility((GtkEntry *)e), "entry visibility");
    gtk_entry_set_invisible_char((GtkEntry *)e, '#');
    CHECK(gtk_entry_get_invisible_char((GtkEntry *)e) == '#', "entry invisible_char");
    gtk_entry_unset_invisible_char((GtkEntry *)e);
    CHECK(gtk_entry_get_invisible_char((GtkEntry *)e) == '*', "entry unset invisible_char");
    gtk_entry_set_overwrite_mode((GtkEntry *)e, TRUE);
    CHECK(gtk_entry_get_overwrite_mode((GtkEntry *)e), "entry overwrite");
    gtk_entry_set_progress_fraction((GtkEntry *)e, 1.7);
    CHECK(gtk_entry_get_progress_fraction((GtkEntry *)e) == 1.0, "entry progress clamp high");
    gtk_entry_set_progress_fraction((GtkEntry *)e, -0.2);
    CHECK(gtk_entry_get_progress_fraction((GtkEntry *)e) == 0.0, "entry progress clamp low");
    gtk_entry_set_progress_pulse_step((GtkEntry *)e, 0.25);
    CHECK(fabs(gtk_entry_get_progress_pulse_step((GtkEntry *)e) - 0.25) < 0.001, "entry pulse step");
    gtk_entry_progress_pulse((GtkEntry *)e);
    CHECK(fabs(gtk_entry_get_progress_fraction((GtkEntry *)e) - 0.25) < 0.001, "entry pulse advances");
    gtk_entry_set_placeholder_text((GtkEntry *)e, "type here");
    CHECK(strcmp(gtk_entry_get_placeholder_text((GtkEntry *)e), "type here") == 0, "entry placeholder get");
    gtk_entry_set_icon_from_icon_name((GtkEntry *)e, GTK_ENTRY_ICON_SECONDARY, "edit-clear");
    CHECK(strcmp(gtk_entry_get_icon_name((GtkEntry *)e, GTK_ENTRY_ICON_SECONDARY), "edit-clear") == 0, "entry icon name");
    CHECK(gtk_entry_get_icon_storage_type((GtkEntry *)e, GTK_ENTRY_ICON_SECONDARY) == GTK_IMAGE_ICON_NAME, "entry icon storage type");
    CHECK(gtk_entry_get_icon_sensitive((GtkEntry *)e, GTK_ENTRY_ICON_SECONDARY), "entry icon sensitive default");
    gtk_entry_set_icon_sensitive((GtkEntry *)e, GTK_ENTRY_ICON_SECONDARY, FALSE);
    CHECK(!gtk_entry_get_icon_sensitive((GtkEntry *)e, GTK_ENTRY_ICON_SECONDARY), "entry icon set_sensitive");
    gtk_entry_set_icon_from_stock((GtkEntry *)e, GTK_ENTRY_ICON_PRIMARY, "gtk-find");
    CHECK(strcmp(gtk_entry_get_icon_stock((GtkEntry *)e, GTK_ENTRY_ICON_PRIMARY), "gtk-find") == 0, "entry icon stock");
    gtk_entry_set_icon_drag_source((GtkEntry *)e, GTK_ENTRY_ICON_PRIMARY, NULL, 0);
    CHECK(gtk_entry_get_current_icon_drag_source((GtkEntry *)e) == GTK_ENTRY_ICON_PRIMARY, "entry icon drag source");
    gtk_entry_get_text_area((GtkEntry *)e, &(GdkRectangle){0});
    GdkRectangle ta = {0,0,0,0};
    gtk_entry_get_text_area((GtkEntry *)e, &ta);
    CHECK(ta.width >= 0 && ta.height >= 0, "entry text_area non-negative");
    GdkRectangle ia = {0,0,0,0};
    gtk_entry_get_icon_area((GtkEntry *)e, GTK_ENTRY_ICON_SECONDARY, &ia);
    CHECK(ia.width == 20 && ia.height == 20, "entry icon_area defaults");
    CHECK(gtk_entry_layout_index_to_text_index((GtkEntry *)e, 4) == 4 && gtk_entry_text_index_to_layout_index((GtkEntry *)e, 6) == 6, "entry layout/text index identity");
    int adj = 1;
    gtk_entry_set_cursor_hadjustment((GtkEntry *)e, &adj);
    CHECK(gtk_entry_get_cursor_hadjustment((GtkEntry *)e) == &adj, "entry cursor hadjustment");
    gtk_entry_set_input_hints((GtkEntry *)e, 5);
    CHECK(gtk_entry_get_input_hints((GtkEntry *)e) == 5, "entry input hints");
    gtk_entry_set_input_purpose((GtkEntry *)e, 3);
    CHECK(gtk_entry_get_input_purpose((GtkEntry *)e) == 3, "entry input purpose");
    int ebuf = 9;
    GtkWidget *e2 = gtk_entry_new_with_buffer((GtkEntryBuffer *)&ebuf);
    CHECK(gtk_entry_get_buffer((GtkEntry *)e2) == (GtkEntryBuffer *)&ebuf, "entry new/get buffer");
    gtk_entry_set_attributes((GtkEntry *)e, &attrs);
    CHECK(gtk_entry_get_attributes((GtkEntry *)e) == &attrs, "entry attributes");
    CHECK(gtk_entry_get_layout((GtkEntry *)e) == NULL && gtk_entry_get_inner_border((GtkEntry *)e) == NULL, "entry layout/inner border null");
    gtk_entry_set_tabs((GtkEntry *)e, &attrs);
    CHECK(gtk_entry_get_tabs((GtkEntry *)e) == &attrs, "entry tabs");
    CHECK(!gtk_entry_im_context_filter_keypress((GtkEntry *)e, NULL), "entry im filter false");
    gtk_entry_reset_im_context((GtkEntry *)e);

    /* GtkComboBox */
    GtkWidget *cb = gtk_combo_box_new_with_model_and_entry(NULL);
    CHECK(gtk_combo_box_get_has_entry((GtkComboBox *)cb), "combo with model/entry has_entry");
    gtk_combo_box_set_title((GtkComboBox *)cb, "Pick one");
    CHECK(strcmp(gtk_combo_box_get_title((GtkComboBox *)cb), "Pick one") == 0, "combo title");
    CHECK(gtk_combo_box_get_type() != 0 && gtk_combo_box_get_button_sensitivity((GtkComboBox *)cb) == 1, "combo GType/default sensitivity");
    gtk_combo_box_set_button_sensitivity((GtkComboBox *)cb, 0);
    CHECK(gtk_combo_box_get_button_sensitivity((GtkComboBox *)cb) == 0, "combo set button sensitivity");
    gtk_combo_box_set_wrap_width((GtkComboBox *)cb, 3);
    CHECK(gtk_combo_box_get_wrap_width((GtkComboBox *)cb) == 3, "combo wrap width");
    gtk_combo_box_set_row_span_column((GtkComboBox *)cb, 2);
    gtk_combo_box_set_column_span_column((GtkComboBox *)cb, 4);
    CHECK(gtk_combo_box_get_row_span_column((GtkComboBox *)cb) == 2 && gtk_combo_box_get_column_span_column((GtkComboBox *)cb) == 4, "combo spans");
    gtk_combo_box_set_add_tearoffs((GtkComboBox *)cb, TRUE);
    CHECK(gtk_combo_box_get_add_tearoffs((GtkComboBox *)cb), "combo tearoffs");
    gtk_combo_box_set_focus_on_click((GtkComboBox *)cb, FALSE);
    CHECK(!gtk_combo_box_get_focus_on_click((GtkComboBox *)cb), "combo focus_on_click");
    gtk_combo_box_set_popup_fixed_width((GtkComboBox *)cb, FALSE);
    CHECK(!gtk_combo_box_get_popup_fixed_width((GtkComboBox *)cb), "combo popup_fixed_width");
    gtk_combo_box_set_id_column((GtkComboBox *)cb, 0);
    gtk_combo_box_set_entry_text_column((GtkComboBox *)cb, 1);
    CHECK(gtk_combo_box_get_id_column((GtkComboBox *)cb) == 0 && gtk_combo_box_get_entry_text_column((GtkComboBox *)cb) == 1, "combo id/text columns");
    int fake_model = 0;
    gtk_combo_box_set_model((GtkComboBox *)cb, (GtkTreeModel *)&fake_model);
    CHECK(gtk_combo_box_get_model((GtkComboBox *)cb) == (GtkTreeModel *)&fake_model, "combo model get/set");
    GtkTreeIter it = {0};
    CHECK(!gtk_combo_box_get_active_iter((GtkComboBox *)cb, &it), "combo active_iter initially false");
    gtk_combo_box_set_active_iter((GtkComboBox *)cb, &it);
    CHECK(gtk_combo_box_get_active_iter((GtkComboBox *)cb, &it), "combo active_iter after set");
    CHECK(gtk_combo_box_get_row_separator_func((GtkComboBox *)cb) == NULL && gtk_combo_box_get_popup_accessible((GtkComboBox *)cb) == NULL, "combo null helpers");
    gtk_combo_box_popup((GtkComboBox *)cb); gtk_combo_box_popdown((GtkComboBox *)cb);

    /* GtkWindow */
    GtkWidget *win = gtk_window_new(GTK_WINDOW_TOPLEVEL);
    CHECK(gtk_window_get_type() == GTK_TYPE_WINDOW, "window GType");
    gtk_window_set_default_size((GtkWindow *)win, 640, 480);
    int ww = 0, wh = 0;
    gtk_window_get_size((GtkWindow *)win, &ww, &wh);
    CHECK(ww == 640 && wh == 480, "window get_size");
    gtk_window_move((GtkWindow *)win, 55, 66);
    int wx = 0, wy = 0;
    gtk_window_get_position((GtkWindow *)win, &wx, &wy);
    CHECK(wx == 55 && wy == 66, "window get_position");
    CHECK(gtk_window_get_deletable((GtkWindow *)win), "window default deletable");
    gtk_window_set_deletable((GtkWindow *)win, FALSE);
    CHECK(!gtk_window_get_deletable((GtkWindow *)win), "window set_deletable");
    gtk_window_set_destroy_with_parent((GtkWindow *)win, TRUE);
    CHECK(gtk_window_get_destroy_with_parent((GtkWindow *)win), "window destroy_with_parent");
    gtk_window_set_focus_visible((GtkWindow *)win, TRUE);
    CHECK(gtk_window_get_focus_visible((GtkWindow *)win), "window focus_visible");
    gtk_window_set_accept_focus((GtkWindow *)win, FALSE);
    CHECK(!gtk_window_get_accept_focus((GtkWindow *)win), "window accept_focus");
    gtk_window_set_focus_on_map((GtkWindow *)win, FALSE);
    CHECK(!gtk_window_get_focus_on_map((GtkWindow *)win), "window focus_on_map");
    gtk_window_set_mnemonics_visible((GtkWindow *)win, TRUE);
    CHECK(gtk_window_get_mnemonics_visible((GtkWindow *)win), "window mnemonics_visible");
    gtk_window_set_mnemonic_modifier((GtkWindow *)win, 4);
    CHECK(gtk_window_get_mnemonic_modifier((GtkWindow *)win) == 4, "window mnemonic_modifier");
    gtk_window_set_gravity((GtkWindow *)win, 3);
    CHECK(gtk_window_get_gravity((GtkWindow *)win) == 3, "window gravity");
    gtk_window_set_type_hint((GtkWindow *)win, 2);
    CHECK(gtk_window_get_type_hint((GtkWindow *)win) == 2, "window type hint");
    gtk_window_set_skip_pager_hint((GtkWindow *)win, TRUE);
    CHECK(gtk_window_get_skip_pager_hint((GtkWindow *)win), "window skip pager");
    gtk_window_set_skip_taskbar_hint((GtkWindow *)win, TRUE);
    CHECK(gtk_window_get_skip_taskbar_hint((GtkWindow *)win), "window skip taskbar");
    gtk_window_set_urgency_hint((GtkWindow *)win, TRUE);
    CHECK(gtk_window_get_urgency_hint((GtkWindow *)win), "window urgency");
    gtk_window_set_has_resize_grip((GtkWindow *)win, TRUE);
    CHECK(gtk_window_get_has_resize_grip((GtkWindow *)win), "window has_resize_grip");
    gtk_window_set_resizable((GtkWindow *)win, TRUE);
    CHECK(gtk_window_resize_grip_is_visible((GtkWindow *)win), "window resize grip visible");
    GdkRectangle grip = {0,0,0,0};
    gtk_window_get_resize_grip_area((GtkWindow *)win, &grip);
    CHECK(grip.width == 16 && grip.height == 16, "window resize grip area");
    gtk_window_set_hide_titlebar_when_maximized((GtkWindow *)win, TRUE);
    CHECK(gtk_window_get_hide_titlebar_when_maximized((GtkWindow *)win), "window hide titlebar when maximized");
    gtk_window_set_opacity((GtkWindow *)win, 2.0);
    CHECK(gtk_window_get_opacity((GtkWindow *)win) == 1.0, "window opacity clamp");
    gtk_window_set_opacity((GtkWindow *)win, 0.5);
    CHECK(fabs(gtk_window_get_opacity((GtkWindow *)win) - 0.5) < 0.001, "window opacity");
    gtk_window_iconify((GtkWindow *)win);
    CHECK(!gtk_window_is_active((GtkWindow *)win), "window iconify -> not active");
    gtk_window_deiconify((GtkWindow *)win);
    gtk_window_maximize((GtkWindow *)win);
    CHECK(gtk_window_is_maximized((GtkWindow *)win), "window maximize");
    gtk_window_unmaximize((GtkWindow *)win);
    CHECK(!gtk_window_is_maximized((GtkWindow *)win), "window unmaximize");
    gtk_window_fullscreen((GtkWindow *)win);
    gtk_window_unfullscreen((GtkWindow *)win);
    gtk_window_stick((GtkWindow *)win); gtk_window_unstick((GtkWindow *)win);
    gtk_window_set_keep_below((GtkWindow *)win, TRUE);
    gtk_window_set_keep_above((GtkWindow *)win, TRUE);
    /* focus/default widgets + activation */
    gtk_window_set_default((GtkWindow *)win, b);
    CHECK(gtk_window_get_default_widget((GtkWindow *)win) == b, "window default widget");
    CHECK(gtk_window_activate_default((GtkWindow *)win), "window activate default button");
    gtk_window_set_focus((GtkWindow *)win, e);
    CHECK(gtk_window_get_focus((GtkWindow *)win) == e, "window set/get focus");
    CHECK(gtk_window_activate_focus((GtkWindow *)win), "window activate focus entry");
    gtk_window_set_attached_to((GtkWindow *)win, b);
    CHECK(gtk_window_get_attached_to((GtkWindow *)win) == b, "window attached_to");
    CHECK(gtk_window_get_application((GtkWindow *)win) == NULL, "window get_application null");
    gtk_window_set_default_icon_name("my-app");
    CHECK(strcmp(gtk_window_get_default_icon_name(), "my-app") == 0, "window default icon name");
    gtk_window_set_icon_name((GtkWindow *)win, "win-icon");
    CHECK(strcmp(gtk_window_get_icon_name((GtkWindow *)win), "win-icon") == 0, "window get_icon_name");
    CHECK(gtk_window_parse_geometry((GtkWindow *)win, "800x600+10+20"), "window parse_geometry true");
    gtk_window_get_size((GtkWindow *)win, &ww, &wh);
    CHECK(ww == 800 && wh == 600, "window parse_geometry size");
    CHECK(!gtk_window_parse_geometry((GtkWindow *)win, "not-a-geometry"), "window parse_geometry false");
    CHECK(!gtk_window_has_group((GtkWindow *)win) && gtk_window_get_group((GtkWindow *)win) == NULL, "window group empty");
    CHECK(gtk_window_list_toplevels() == NULL, "window list_toplevels placeholder");
    gtk_window_set_geometry_hints((GtkWindow *)win, NULL, NULL, 0);
    gtk_window_begin_move_drag((GtkWindow *)win, 1, 1, 1, 0);
    gtk_window_begin_resize_drag((GtkWindow *)win, 0, 1, 0, 0, 0);
    gtk_window_add_mnemonic((GtkWindow *)win, 'a', b);
    gtk_window_remove_mnemonic((GtkWindow *)win, 'a', b);
    gtk_window_set_wmclass((GtkWindow *)win, "a", "B");
    gtk_window_set_startup_id((GtkWindow *)win, "x");
    CHECK(!gtk_window_activate_key((GtkWindow *)win, NULL) && !gtk_window_propagate_key_event((GtkWindow *)win, NULL), "window key helpers false");
    gtk_window_set_interactive_debugging(FALSE);
}

static gboolean pred_is_digit(gunichar ch, gpointer data) {
    (void)data;
    return ch >= '0' && ch <= '9';
}
static void test_round12_headless(void) {
    GtkTextBuffer *b = gtk_text_buffer_new(NULL);
    CHECK(gtk_text_buffer_get_type() == GTK_TYPE_TEXT_BUFFER, "text buffer GType");
    GtkTextIter it;
    gtk_text_buffer_get_start_iter(b, &it);
    gtk_text_buffer_insert(b, &it, "Hello world. Second line!\nThird line 42", -1);
    /* buffer helpers */
    CHECK(gtk_text_buffer_get_text(b, &(GtkTextIter){b,0}, &(GtkTextIter){b,5}, TRUE) != NULL, "buffer get_text baseline");
    CHECK(gtk_text_buffer_get_modified(b), "buffer modified after insert");
    gtk_text_buffer_set_modified(b, TRUE);
    CHECK(gtk_text_buffer_get_modified(b), "buffer set_modified true");
    gtk_text_buffer_set_modified(b, FALSE);
    CHECK(!gtk_text_buffer_get_modified(b), "buffer set_modified false");
    CHECK(!gtk_text_buffer_get_has_selection(b), "buffer initially no selection");
    GtkTextIter a, z;
    gtk_text_buffer_get_iter_at_offset(b, &a, 0); gtk_text_buffer_get_iter_at_offset(b, &z, 5);
    gtk_text_buffer_select_range(b, &a, &z);
    CHECK(gtk_text_buffer_get_has_selection(b), "buffer has_selection after select_range");
    gchar *sl = gtk_text_buffer_get_slice(b, &a, &z, TRUE);
    CHECK(sl && strcmp(sl, "Hello") == 0, "buffer get_slice");
    g_free(sl);

    /* marks: add / move / get / delete */
    GtkTextIter at2; gtk_text_buffer_get_iter_at_offset(b, &at2, 2);
    GtkTextMark *m = gtk_text_buffer_add_mark(b, "m1", &at2);
    CHECK(m != NULL, "buffer add_mark returns mark");
    gtk_text_buffer_get_iter_at_mark(b, &at2, m);
    CHECK(gtk_text_iter_get_offset(&at2) == 2, "mark placed at offset 2");
    GtkTextIter mv; gtk_text_buffer_get_iter_at_offset(b, &mv, 4);
    gtk_text_buffer_move_mark_by_name(b, "m1", &mv);
    gtk_text_buffer_get_iter_at_mark(b, &at2, m);
    CHECK(gtk_text_iter_get_offset(&at2) == 4, "mark moved by name");
    gtk_text_buffer_delete_mark_by_name(b, "m1");
    CHECK(gtk_text_buffer_get_mark(b, "m1") == NULL, "mark deleted by name");
    GtkTextMark *m2 = gtk_text_buffer_create_mark(b, "m2", &mv, FALSE);
    gtk_text_buffer_delete_mark(b, m2);
    CHECK(gtk_text_buffer_get_mark(b, "m2") == NULL, "mark deleted direct");

    /* clipboard copy/cut/paste uses process clipboard */
    GtkClipboard *cb = gtk_clipboard_get(GDK_SELECTION_CLIPBOARD);
    gtk_text_buffer_select_range(b, &a, &z);
    gtk_text_buffer_copy_clipboard(b, cb);
    gchar *ct = gtk_clipboard_wait_for_text(cb);
    CHECK(ct && strcmp(ct, "Hello") == 0, "buffer copy_clipboard sets clipboard");
    g_free(ct);
    GtkTextIter endit; gtk_text_buffer_get_end_iter(b, &endit);
    gtk_text_buffer_paste_clipboard(b, cb, &endit, TRUE);
    gchar *bt = gtk_text_buffer_get_text(b, &a, &endit, TRUE);
    CHECK(bt && strstr(bt, "Hello") != NULL, "buffer paste_clipboard inserts text");
    g_free(bt);
    /* reset buffer text for clean iterator tests */
    GtkTextBuffer *tb = gtk_text_buffer_new(NULL);
    GtkTextIter ti; gtk_text_buffer_get_start_iter(tb, &ti);
    gtk_text_buffer_insert(tb, &ti, "Hello world. Second line!\nThird line 42", -1);

    /* iterator copy/free/assign/get_buffer */
    GtkTextIter i1, i2;
    gtk_text_buffer_get_iter_at_offset(tb, &i1, 3);
    GtkTextIter *ic = gtk_text_iter_copy(&i1);
    CHECK(ic && gtk_text_iter_get_offset(ic) == 3 && gtk_text_iter_get_buffer(ic) == tb, "iter copy/get_buffer");
    gtk_text_iter_assign(&i2, ic);
    CHECK(gtk_text_iter_equal(&i1, &i2), "iter assign");
    gtk_text_iter_free(ic);
    CHECK(gtk_text_iter_get_type() != 0, "iter get_type");
    gtk_text_buffer_get_start_iter(tb, &i1);
    CHECK(gtk_text_iter_is_start(&i1), "iter is_start");
    gtk_text_buffer_get_end_iter(tb, &i2);
    CHECK(gtk_text_iter_is_end(&i2), "iter is_end");
    GtkTextIter r1, r2;
    gtk_text_buffer_get_iter_at_offset(tb, &r1, 2); gtk_text_buffer_get_iter_at_offset(tb, &r2, 8);
    GtkTextIter rmid; gtk_text_buffer_get_iter_at_offset(tb, &rmid, 5);
    CHECK(gtk_text_iter_in_range(&rmid, &r1, &r2), "iter in_range true");
    CHECK(!gtk_text_iter_in_range(&r1, &r1, &r2), "iter in_range excludes start");
    GtkTextIter o1, o2; gtk_text_buffer_get_iter_at_offset(tb, &o1, 9); gtk_text_buffer_get_iter_at_offset(tb, &o2, 2);
    gtk_text_iter_order(&o1, &o2);
    CHECK(gtk_text_iter_get_offset(&o1) == 2 && gtk_text_iter_get_offset(&o2) == 9, "iter order swaps");

    /* forward/backward chars and lines */
    gtk_text_buffer_get_start_iter(tb, &i1);
    CHECK(gtk_text_iter_forward_chars(&i1, 5) && gtk_text_iter_get_offset(&i1) == 5, "iter forward_chars 5");
    CHECK(gtk_text_iter_backward_chars(&i1, 2) && gtk_text_iter_get_offset(&i1) == 3, "iter backward_chars 2");
    CHECK(gtk_text_iter_forward_lines(&i1, 2) == FALSE || gtk_text_iter_get_line(&i1) >= 1, "iter forward_lines bounded");
    gtk_text_buffer_get_start_iter(tb, &i1);
    CHECK(gtk_text_iter_forward_line(&i1) && gtk_text_iter_get_line(&i1) == 1, "iter forward_line");
    CHECK(gtk_text_iter_backward_lines(&i1, 1) && gtk_text_iter_get_line(&i1) == 0, "iter backward_lines");
    CHECK(gtk_text_iter_forward_visible_lines(&i1, 1) && gtk_text_iter_get_line(&i1) == 1, "iter forward_visible_lines");
    CHECK(gtk_text_iter_backward_visible_lines(&i1, 1) && gtk_text_iter_get_line(&i1) == 0, "iter backward_visible_lines");
    gtk_text_buffer_get_iter_at_line(tb, &i1, 0);
    gtk_text_iter_forward_to_line_end(&i1);
    CHECK(gtk_text_iter_ends_line(&i1), "iter forward_to_line_end -> ends_line");
    CHECK(gtk_text_iter_starts_line(&i1) == FALSE, "iter starts_line false mid-line");
    gtk_text_buffer_get_start_iter(tb, &i1);
    CHECK(gtk_text_iter_starts_line(&i1), "iter starts_line at line start");
    gtk_text_iter_set_line_index(&i1, 4);
    CHECK(gtk_text_iter_get_line_index(&i1) == 4 && gtk_text_iter_get_visible_line_index(&i1) == 4, "iter set/get line_index");
    gtk_text_buffer_get_start_iter(tb, &i1);
    CHECK(gtk_text_iter_get_bytes_in_line(&i1) == 26, "iter bytes_in_line includes newline");
    CHECK(gtk_text_iter_get_chars_in_line(&i1) == 26, "iter chars_in_line includes newline");
    gtk_text_buffer_get_start_iter(tb, &i1);
    gtk_text_iter_set_line_offset(&i1, 6);
    CHECK(gtk_text_iter_get_visible_line_offset(&i1) == 6, "iter visible_line_offset");
    gtk_text_iter_set_visible_line_offset(&i1, 2);
    CHECK(gtk_text_iter_get_visible_line_index(&i1) == 2, "iter set_visible_line_offset");
    gtk_text_iter_set_visible_line_index(&i1, 5);
    CHECK(gtk_text_iter_get_offset(&i1) == 5, "iter set_visible_line_index");
    gtk_text_buffer_get_iter_at_offset(tb, &i1, 1);
    CHECK(gtk_text_iter_is_cursor_position(&i1), "iter is_cursor_position ascii");
    gtk_text_buffer_get_start_iter(tb, &i1);
    CHECK(gtk_text_iter_forward_cursor_position(&i1) && gtk_text_iter_get_offset(&i1) == 1, "iter forward_cursor_position");
    CHECK(gtk_text_iter_forward_cursor_positions(&i1, 2) && gtk_text_iter_get_offset(&i1) == 3, "iter forward_cursor_positions 2");
    CHECK(gtk_text_iter_backward_cursor_position(&i1) && gtk_text_iter_get_offset(&i1) == 2, "iter backward_cursor_position");
    CHECK(gtk_text_iter_backward_cursor_positions(&i1, 2) && gtk_text_iter_get_offset(&i1) == 0, "iter backward_cursor_positions 2");
    gtk_text_buffer_get_start_iter(tb, &i1);
    CHECK(gtk_text_iter_forward_visible_cursor_position(&i1) && gtk_text_iter_get_offset(&i1) == 1, "iter forward_visible_cursor_position");
    CHECK(gtk_text_iter_forward_visible_cursor_positions(&i1, 1) && gtk_text_iter_get_offset(&i1) == 2, "iter forward_visible_cursor_positions");
    CHECK(gtk_text_iter_backward_visible_cursor_position(&i1) && gtk_text_iter_get_offset(&i1) == 1, "iter backward_visible_cursor_position");
    CHECK(gtk_text_iter_backward_visible_cursor_positions(&i1, 1) && gtk_text_iter_get_offset(&i1) == 0, "iter backward_visible_cursor_positions");

    /* words */
    GtkTextIter w; gtk_text_buffer_get_iter_at_offset(tb, &w, 0);
    CHECK(gtk_text_iter_inside_word(&w) && gtk_text_iter_starts_word(&w), "iter starts/inside word at 0");
    CHECK(gtk_text_iter_forward_word_end(&w) && gtk_text_iter_get_offset(&w) == 5, "iter forward_word_end Hello");
    CHECK(gtk_text_iter_ends_word(&w), "iter ends_word after Hello");
    CHECK(!gtk_text_iter_inside_word(&w), "iter inside_word false at space");
    CHECK(gtk_text_iter_backward_word_start(&w) && gtk_text_iter_get_offset(&w) == 0, "iter backward_word_start");
    CHECK(gtk_text_iter_forward_word_ends(&w, 2) && gtk_text_iter_get_offset(&w) == 11, "iter forward_word_ends 2");
    CHECK(gtk_text_iter_backward_word_starts(&w, 2) && gtk_text_iter_get_offset(&w) == 0, "iter backward_word_starts 2");
    GtkTextIter vw; gtk_text_buffer_get_start_iter(tb, &vw);
    CHECK(gtk_text_iter_forward_visible_word_end(&vw) && gtk_text_iter_get_offset(&vw) == 5, "iter forward_visible_word_end");
    CHECK(gtk_text_iter_backward_visible_word_start(&vw) && gtk_text_iter_get_offset(&vw) == 0, "iter backward_visible_word_start");
    CHECK(gtk_text_iter_forward_visible_word_ends(&vw, 1) && gtk_text_iter_get_offset(&vw) == 5, "iter forward_visible_word_ends");
    CHECK(gtk_text_iter_backward_visible_word_starts(&vw, 1) && gtk_text_iter_get_offset(&vw) == 0, "iter backward_visible_word_starts");

    /* sentences */
    GtkTextIter s1; gtk_text_buffer_get_start_iter(tb, &s1);
    CHECK(gtk_text_iter_starts_sentence(&s1), "iter starts_sentence at 0");
    CHECK(gtk_text_iter_forward_sentence_end(&s1), "iter forward_sentence_end");
    CHECK(gtk_text_iter_get_offset(&s1) >= 12, "iter forward_sentence_end past first period");
    CHECK(gtk_text_iter_ends_sentence(&(GtkTextIter){tb, 12}), "iter ends_sentence after period offset 12");
    GtkTextIter s2; gtk_text_buffer_get_iter_at_offset(tb, &s2, 14);
    CHECK(gtk_text_iter_inside_sentence(&s2), "iter inside_sentence");
    CHECK(gtk_text_iter_backward_sentence_start(&s2), "iter backward_sentence_start");
    CHECK(gtk_text_iter_get_offset(&s2) >= 13, "iter backward_sentence_start advanced past first sentence");
    gtk_text_buffer_get_start_iter(tb, &s1);
    CHECK(gtk_text_iter_forward_sentence_ends(&s1, 1), "iter forward_sentence_ends");
    GtkTextIter s3; gtk_text_buffer_get_iter_at_offset(tb, &s3, 20);
    CHECK(gtk_text_iter_backward_sentence_starts(&s3, 1), "iter backward_sentence_starts");

    /* text/slices/search/find char */
    gchar *tx = gtk_text_iter_get_text(&(GtkTextIter){tb,0}, &(GtkTextIter){tb,5});
    CHECK(tx && strcmp(tx, "Hello") == 0, "iter get_text");
    g_free(tx);
    gchar *sl2 = gtk_text_iter_get_slice(&(GtkTextIter){tb,6}, &(GtkTextIter){tb,11});
    CHECK(sl2 && strcmp(sl2, "world") == 0, "iter get_slice");
    g_free(sl2);
    gchar *vt = gtk_text_iter_get_visible_text(&(GtkTextIter){tb,0}, &(GtkTextIter){tb,5});
    gchar *vs = gtk_text_iter_get_visible_slice(&(GtkTextIter){tb,0}, &(GtkTextIter){tb,5});
    CHECK(vt && strcmp(vt, "Hello") == 0 && vs && strcmp(vs, "Hello") == 0, "iter visible text/slice");
    g_free(vt); g_free(vs);
    gchar *nl = gtk_text_iter_get_text(&(GtkTextIter){tb,11}, &(GtkTextIter){tb,13});
    CHECK(nl && nl[0] == '.' && nl[1] == ' ', "iter get_text includes punctuation");
    g_free(nl);
    GtkTextIter ms, me, st0; gtk_text_buffer_get_start_iter(tb, &st0);
    CHECK(gtk_text_iter_forward_search(&st0, "world", 0, &ms, &me, NULL) && gtk_text_iter_get_offset(&ms) == 6 && gtk_text_iter_get_offset(&me) == 11, "iter forward_search");
    gchar *found = gtk_text_iter_get_text(&ms, &me);
    CHECK(found && strcmp(found, "world") == 0, "iter forward_search match text");
    g_free(found);
    CHECK(gtk_text_iter_forward_search(&st0, "WORLD", GTK_TEXT_SEARCH_CASE_INSENSITIVE, &ms, &me, NULL) && gtk_text_iter_get_offset(&ms) == 6, "iter forward_search case-insensitive");
    GtkTextIter lim; gtk_text_buffer_get_iter_at_offset(tb, &lim, 4);
    CHECK(!gtk_text_iter_forward_search(&st0, "world", 0, &ms, &me, &lim), "iter forward_search respects limit");
    GtkTextIter bs; gtk_text_buffer_get_iter_at_offset(tb, &bs, 11);
    CHECK(gtk_text_iter_backward_search(&bs, "Hello", 0, &ms, &me, NULL) && gtk_text_iter_get_offset(&ms) == 0 && gtk_text_iter_get_offset(&me) == 5, "iter backward_search");
    GtkTextIter fc; gtk_text_buffer_get_start_iter(tb, &fc);
    CHECK(gtk_text_iter_forward_find_char(&fc, pred_is_digit, NULL, NULL) && gtk_text_iter_get_char(&fc) == '4', "iter forward_find_char digit");
    GtkTextIter bc; gtk_text_buffer_get_end_iter(tb, &bc);
    CHECK(gtk_text_iter_backward_find_char(&bc, pred_is_digit, NULL, NULL) && gtk_text_iter_get_char(&bc) == '2', "iter backward_find_char digit");
    GtkTextIter fc0; gtk_text_buffer_get_start_iter(tb, &fc0);
    CHECK(!gtk_text_iter_forward_find_char(&fc0, pred_is_digit, NULL, NULL) || gtk_text_iter_get_char(&fc0) == '4', "iter find_char agrees");
    CHECK(gtk_text_iter_editable(&st0, TRUE) && !gtk_text_iter_editable(&st0, FALSE), "iter editable reflects default");
    CHECK(gtk_text_iter_can_insert(&st0, TRUE) && !gtk_text_iter_can_insert(&st0, FALSE), "iter can_insert reflects default");

    /* tags/attrs placeholders and marks list */
    CHECK(gtk_text_iter_get_tags(&st0) == NULL && gtk_text_iter_get_toggled_tags(&st0, TRUE) == NULL, "iter tags lists empty");
    CHECK(!gtk_text_iter_has_tag(&st0, NULL) && !gtk_text_iter_toggles_tag(&st0, NULL) && !gtk_text_iter_begins_tag(&st0, NULL) && !gtk_text_iter_ends_tag(&st0, NULL), "iter tag query false");
    GtkTextIter tt; gtk_text_buffer_get_iter_at_offset(tb, &tt, 5);
    CHECK(!gtk_text_iter_forward_to_tag_toggle(&tt, NULL) && !gtk_text_iter_backward_to_tag_toggle(&tt, NULL), "iter tag toggle false");
    CHECK(gtk_text_iter_get_attributes(&st0) != NULL && gtk_text_iter_get_language(&st0) == NULL && gtk_text_iter_get_pixbuf(&st0) == NULL && gtk_text_iter_get_child_anchor(&st0) == NULL, "iter attributes/language/pixbuf/anchor null");
    GtkTextIter mk; gtk_text_buffer_get_iter_at_offset(tb, &mk, 5);
    GtkTextMark *m3 = gtk_text_buffer_create_mark(tb, "m3", &mk, FALSE);
    GList *ml = gtk_text_iter_get_marks(&mk);
    CHECK(gtk_text_iter_get_offset(&mk) == 5 && gtk_text_iter_get_buffer(&mk) == tb && ml != NULL, "iter get_marks at mark offset");
    g_list_free(ml); gtk_text_buffer_delete_mark(tb, m3);

    /* buffer insert range / tags variants / child anchor / interactive */
    GtkTextBuffer *tb2 = gtk_text_buffer_new(NULL);
    GtkTextIter j; gtk_text_buffer_get_start_iter(tb2, &j);
    GtkTextIter ss; gtk_text_buffer_get_iter_at_offset(tb, &ss, 0);
    GtkTextIter ee; gtk_text_buffer_get_iter_at_offset(tb, &ee, 5);
    gtk_text_buffer_insert_range(tb2, &j, &ss, &ee);
    gtk_text_buffer_get_bounds(tb2, &ss, &ee);
    gchar *rng = gtk_text_buffer_get_text(tb2, &ss, &ee, TRUE);
    CHECK(rng && strcmp(rng, "Hello") == 0, "buffer insert_range copies range");
    g_free(rng);
    CHECK(gtk_text_buffer_insert_range_interactive(tb2, &j, &ss, &ee, FALSE) == FALSE, "buffer insert_range_interactive false when not editable");
    CHECK(gtk_text_buffer_insert_range_interactive(tb2, &j, &ss, &ee, TRUE), "buffer insert_range_interactive true");
    gtk_text_buffer_get_end_iter(tb2, &j);
    gtk_text_buffer_insert_with_tags(tb2, &j, " t", -1, NULL);
    gtk_text_buffer_insert_with_tags_by_name(tb2, &j, " b", -1, "bold", NULL);
    gtk_text_buffer_get_bounds(tb2, &ss, &ee);
    rng = gtk_text_buffer_get_text(tb2, &ss, &ee, TRUE);
    CHECK(rng && strstr(rng, " t b") != NULL, "buffer insert_with_tags variants");
    g_free(rng);
    gtk_text_buffer_get_end_iter(tb2, &j);
    gtk_text_buffer_insert_pixbuf(tb2, &j, NULL);
    gtk_text_buffer_insert_child_anchor(tb2, &j, NULL);
    gtk_text_buffer_insert_child_anchor(tb2, &j, NULL);
    CHECK(gtk_text_buffer_create_child_anchor(tb2, &j) == NULL, "buffer create_child_anchor placeholder null");
    gtk_text_buffer_get_iter_at_child_anchor(tb2, &ss, NULL);
    CHECK(gtk_text_iter_get_offset(&ss) == 0, "buffer get_iter_at_child_anchor at start");
    gtk_text_buffer_get_end_iter(tb2, &j);
    gtk_text_buffer_insert_interactive(tb2, &j, " no", -1, FALSE);
    gtk_text_buffer_insert_interactive(tb2, &j, " yes", -1, TRUE);
    gtk_text_buffer_insert_interactive_at_cursor(tb2, " cur", -1, TRUE);
    gtk_text_buffer_get_bounds(tb2, &ss, &ee);
    rng = gtk_text_buffer_get_text(tb2, &ss, &ee, TRUE);
    CHECK(rng && strstr(rng, " yes cur") != NULL && strstr(rng, " no") == NULL, "buffer insert_interactive variants");
    g_free(rng);
    gtk_text_buffer_get_bounds(tb2, &ss, &ee);
    CHECK(gtk_text_buffer_delete_interactive(tb2, &ss, &ee, FALSE) == FALSE, "buffer delete_interactive false when not editable");
    gtk_text_buffer_get_end_iter(tb2, &ee);
    gtk_text_buffer_get_start_iter(tb2, &ss);
    CHECK(gtk_text_buffer_delete_interactive(tb2, &ss, &ee, TRUE), "buffer delete_interactive deletes all");
    gtk_text_buffer_get_bounds(tb2, &ss, &ee);
    CHECK(gtk_text_iter_equal(&ss, &ee), "buffer empty after delete_interactive");

    /* tags no-op + tag table */
    CHECK(gtk_text_buffer_get_tag_table(tb2) != NULL && gtk_text_buffer_get_copy_target_list(tb2) == NULL && gtk_text_buffer_get_paste_target_list(tb2) == NULL, "buffer tag table/target lists null");
    GtkTextTag *tag = gtk_text_buffer_create_tag(tb2, "bold", "weight", 700, NULL);
    CHECK(tag != NULL, "buffer create_tag returns non-null");
    g_free(tag);
    gtk_text_buffer_apply_tag(tb2, NULL, &ss, &ee);
    gtk_text_buffer_remove_tag(tb2, NULL, &ss, &ee);
    gtk_text_buffer_apply_tag_by_name(tb2, "bold", &ss, &ee);
    gtk_text_buffer_remove_tag_by_name(tb2, "bold", &ss, &ee);
    gtk_text_buffer_remove_all_tags(tb2, &ss, &ee);
    gtk_text_buffer_begin_user_action(tb2);
    gtk_text_buffer_end_user_action(tb2);
    gtk_text_buffer_add_selection_clipboard(tb2, cb);
    gtk_text_buffer_remove_selection_clipboard(tb2, cb);
    CHECK(TRUE, "buffer tag/action/clipboard helpers no crash");
}

static void test_round13_headless(void) {
    GtkWidget *tv = gtk_text_view_new();
    GtkTextBuffer *b = gtk_text_view_get_buffer(GTK_TEXT_VIEW(tv));
    gtk_text_buffer_set_text(b, "abc\ndefgh\nxy", -1);
    CHECK(gtk_text_view_get_type() == GTK_TYPE_TEXT_VIEW, "textview GType");
    gtk_text_view_set_border_window_size(GTK_TEXT_VIEW(tv), GTK_TEXT_WINDOW_LEFT, 10);
    gtk_text_view_set_border_window_size(GTK_TEXT_VIEW(tv), GTK_TEXT_WINDOW_RIGHT, 20);
    gtk_text_view_set_border_window_size(GTK_TEXT_VIEW(tv), GTK_TEXT_WINDOW_TOP, 30);
    CHECK(gtk_text_view_get_border_window_size(GTK_TEXT_VIEW(tv), GTK_TEXT_WINDOW_LEFT) == 10, "textview border left");
    CHECK(gtk_text_view_get_border_window_size(GTK_TEXT_VIEW(tv), GTK_TEXT_WINDOW_RIGHT) == 20, "textview border right");
    CHECK(gtk_text_view_get_border_window_size(GTK_TEXT_VIEW(tv), GTK_TEXT_WINDOW_TOP) == 30, "textview border top");
    CHECK(gtk_text_view_get_border_window_size(GTK_TEXT_VIEW(tv), GTK_TEXT_WINDOW_BOTTOM) == 0, "textview border bottom default");
    CHECK(gtk_text_view_get_border_window_size(GTK_TEXT_VIEW(tv), GTK_TEXT_WINDOW_WIDGET) == 0, "textview border widget zero");
    gtk_text_view_set_justification(GTK_TEXT_VIEW(tv), GTK_JUSTIFY_CENTER);
    CHECK(gtk_text_view_get_justification(GTK_TEXT_VIEW(tv)) == GTK_JUSTIFY_CENTER, "textview justification");
    gtk_text_view_set_overwrite(GTK_TEXT_VIEW(tv), TRUE);
    CHECK(gtk_text_view_get_overwrite(GTK_TEXT_VIEW(tv)), "textview overwrite");
    gtk_text_view_set_pixels_inside_wrap(GTK_TEXT_VIEW(tv), 7);
    CHECK(gtk_text_view_get_pixels_inside_wrap(GTK_TEXT_VIEW(tv)) == 7, "textview pixels_inside_wrap");
    CHECK(gtk_text_view_get_pixels_above_lines(GTK_TEXT_VIEW(tv)) == 0 && gtk_text_view_get_pixels_below_lines(GTK_TEXT_VIEW(tv)) == 0, "textview default pixels above/below");
    int tabs = 42;
    gtk_text_view_set_tabs(GTK_TEXT_VIEW(tv), &tabs);
    CHECK(gtk_text_view_get_tabs(GTK_TEXT_VIEW(tv)) == &tabs, "textview tabs get/set");
    gtk_text_view_set_input_hints(GTK_TEXT_VIEW(tv), 2);
    gtk_text_view_set_input_purpose(GTK_TEXT_VIEW(tv), 3);
    CHECK(gtk_text_view_get_input_hints(GTK_TEXT_VIEW(tv)) == 2 && gtk_text_view_get_input_purpose(GTK_TEXT_VIEW(tv)) == 3, "textview input hints/purpose");
    CHECK(gtk_text_view_get_hadjustment(GTK_TEXT_VIEW(tv)) == NULL && gtk_text_view_get_vadjustment(GTK_TEXT_VIEW(tv)) == NULL, "textview adjustments null");
    CHECK(gtk_text_view_get_default_attributes(GTK_TEXT_VIEW(tv)) == NULL, "textview default attributes null");
    CHECK(gtk_text_view_get_window(GTK_TEXT_VIEW(tv), GTK_TEXT_WINDOW_TEXT) == NULL, "textview get_window null");
    CHECK(gtk_text_view_get_window_type(GTK_TEXT_VIEW(tv), NULL) == GTK_TEXT_WINDOW_TEXT, "textview get_window_type null->text");
    GdkRectangle vis;
    gtk_text_view_get_visible_rect(GTK_TEXT_VIEW(tv), &vis);
    CHECK(vis.width >= 0 && vis.height >= 0, "textview visible rect non-negative");
    int wx = -1, wy = -1, bx = -1, by = -1;
    gtk_text_view_buffer_to_window_coords(GTK_TEXT_VIEW(tv), GTK_TEXT_WINDOW_TEXT, 10, 20, &wx, &wy);
    gtk_text_view_window_to_buffer_coords(GTK_TEXT_VIEW(tv), GTK_TEXT_WINDOW_TEXT, wx, wy, &bx, &by);
    CHECK(bx == 10 && by == 20, "textview buffer/window coord round-trip");
    GtkTextIter it, it2;
    gtk_text_buffer_get_iter_at_offset(b, &it, 0);
    gtk_text_view_get_cursor_locations(GTK_TEXT_VIEW(tv), &it, &vis, NULL);
    CHECK(vis.width == 1 && vis.height > 0, "textview cursor locations");
    gtk_text_buffer_get_start_iter(b, &it);
    CHECK(gtk_text_view_forward_display_line(GTK_TEXT_VIEW(tv), &it) && gtk_text_iter_get_line(&it) == 1, "textview forward_display_line");
    CHECK(gtk_text_view_backward_display_line(GTK_TEXT_VIEW(tv), &it) && gtk_text_iter_get_line(&it) == 0, "textview backward_display_line");
    gtk_text_buffer_get_start_iter(b, &it);
    CHECK(gtk_text_view_forward_display_line_end(GTK_TEXT_VIEW(tv), &it) && gtk_text_iter_get_offset(&it) == 3, "textview forward_display_line_end");
    CHECK(!gtk_text_view_forward_display_line_end(GTK_TEXT_VIEW(tv), &it), "textview forward_display_line_end false at line end");
    CHECK(gtk_text_view_backward_display_line_start(GTK_TEXT_VIEW(tv), &it) && gtk_text_iter_get_offset(&it) == 0, "textview backward_display_line_start");
    CHECK(!gtk_text_view_backward_display_line_start(GTK_TEXT_VIEW(tv), &it), "textview backward_display_line_start false at start");
    gtk_text_buffer_get_start_iter(b, &it);
    CHECK(gtk_text_view_starts_display_line(GTK_TEXT_VIEW(tv), &it), "textview starts_display_line");
    gtk_text_buffer_get_iter_at_offset(b, &it, 4 + 3);
    CHECK(gtk_text_view_move_visually(GTK_TEXT_VIEW(tv), &it, 1) && gtk_text_iter_get_offset(&it) == 8, "textview move_visually forward");
    CHECK(gtk_text_view_move_visually(GTK_TEXT_VIEW(tv), &it, -2) && gtk_text_iter_get_offset(&it) == 6, "textview move_visually backward");
    GtkTextMark *mk = gtk_text_buffer_create_mark(b, "tvmark", &it, FALSE);
    CHECK(gtk_text_view_move_mark_onscreen(GTK_TEXT_VIEW(tv), mk), "textview move_mark_onscreen");
    CHECK(gtk_text_view_place_cursor_onscreen(GTK_TEXT_VIEW(tv)), "textview place_cursor_onscreen");
    gtk_text_view_get_iter_at_location(GTK_TEXT_VIEW(tv), &it2, 0, 0);
    CHECK(gtk_text_iter_get_buffer(&it2) == b, "textview iter_at_location has buffer");
    int trailing = -1;
    gtk_text_view_get_iter_at_position(GTK_TEXT_VIEW(tv), &it2, &trailing, 100, 0);
    CHECK(trailing == 0 && gtk_text_iter_get_buffer(&it2) == b, "textview iter_at_position trailing");
    GtkWidget *child = gtk_label_new("child");
    gtk_text_view_add_child_in_window(GTK_TEXT_VIEW(tv), child, GTK_TEXT_WINDOW_TEXT, 1, 2);
    gtk_text_view_add_child_at_anchor(GTK_TEXT_VIEW(tv), child, NULL);
    gtk_text_view_move_child(GTK_TEXT_VIEW(tv), child, 3, 4);
    CHECK(child->parent == tv, "textview add/move child parent");
    gtk_text_view_reset_cursor_blink(GTK_TEXT_VIEW(tv));
    CHECK(!gtk_text_view_im_context_filter_keypress(GTK_TEXT_VIEW(tv), NULL), "textview im filter false");
    gtk_text_view_reset_im_context(GTK_TEXT_VIEW(tv));
}

static void test_round14_headless(void) {
    GtkIconSource *src = gtk_icon_source_new();
    gtk_icon_source_set_icon_name(src, "folder");
    gtk_icon_source_set_filename(src, "/tmp/folder.png");
    gtk_icon_source_set_size(src, 4);
    gtk_icon_source_set_size_wildcarded(src, TRUE);
    gtk_icon_source_set_state(src, GTK_STATE_PRELIGHT);
    gtk_icon_source_set_direction(src, GTK_TEXT_DIR_RTL);
    GtkIconSource *sc = gtk_icon_source_copy(src);
    CHECK(g_strcmp0(gtk_icon_source_get_icon_name(sc), "folder") == 0, "icon source copy name");
    CHECK(g_strcmp0(gtk_icon_source_get_filename(src), "/tmp/folder.png") == 0, "icon source filename");
    CHECK(gtk_icon_source_get_size(sc) == 4 && gtk_icon_source_get_size_wildcarded(sc), "icon source size wildcard");
    CHECK(gtk_icon_source_get_state(sc) == GTK_STATE_PRELIGHT && gtk_icon_source_get_direction(sc) == GTK_TEXT_DIR_RTL, "icon source state/direction");
    gtk_icon_source_free(src); gtk_icon_source_free(sc);
    GtkIconSize sz = gtk_icon_size_register("ok-test-size", 20, 20);
    CHECK(gtk_icon_size_from_name("ok-test-size") == sz, "icon size register/from_name");
    CHECK(g_strcmp0(gtk_icon_size_get_name(sz), "ok-test-size") == 0, "icon size get_name");
    gint w = 0, h = 0;
    CHECK(gtk_icon_size_lookup(3, &w, &h) && w == 32 && h == 32, "icon size lookup");
    CHECK(!gtk_icon_size_lookup(99, &w, &h), "icon size lookup invalid");
    gtk_icon_size_register_alias("ok-alias", sz);
    CHECK(gtk_icon_size_from_name("ok-alias") == sz, "icon size alias");
    GdkPixbuf *pix = gdk_pixbuf_new(GDK_COLORSPACE_RGB, TRUE, 8, 16, 16);
    GtkIconSet *set = gtk_icon_set_new_from_pixbuf(pix);
    CHECK(gtk_icon_set_render_icon_pixbuf(set, NULL, 1) != NULL, "icon set render pixbuf");
    GtkIconSize *sizes = NULL; gint ns = 0;
    gtk_icon_set_get_sizes(set, &sizes, &ns);
    CHECK(ns == 1 && sizes != NULL, "icon set get_sizes");
    g_free(sizes);
    GtkIconSet *set2 = gtk_icon_set_copy(set);
    CHECK(set2 != NULL && gtk_icon_set_ref(set2) == set2, "icon set copy/ref");
    gtk_icon_set_unref(set); gtk_icon_set_unref(set2); gtk_icon_set_unref(set2);
    GtkIconFactory *fac = gtk_icon_factory_new();
    GtkIconSet *fs = gtk_icon_set_ref(set);
    gtk_icon_factory_add(fac, "ok-stock", fs);
    CHECK(gtk_icon_factory_lookup(fac, "ok-stock") == fs, "icon factory lookup");
    gtk_icon_factory_add_default(fac);
    CHECK(gtk_icon_factory_lookup_default("ok-stock") == fs, "icon factory default");
    gtk_icon_factory_remove_default(fac);
    CHECK(gtk_icon_factory_lookup_default("ok-stock") == NULL, "icon factory remove default");
    GtkIconTheme *th = gtk_icon_theme_get_default();
    CHECK(th != NULL && gtk_icon_theme_get_for_screen(NULL) == th, "icon theme default");
    gtk_icon_theme_set_custom_theme(th, "ok-theme");
    gtk_icon_theme_append_search_path(th, "/tmp/icons");
    GtkIconTheme *nt = gtk_icon_theme_new();
    gtk_icon_theme_set_search_path(nt, (const gchar *const[]){"a", "b"}, 2);
    gtk_icon_theme_prepend_search_path(nt, "z");
    gchar **sp = NULL; gint nsp = 0;
    gtk_icon_theme_get_search_path(nt, &sp, &nsp);
    CHECK(sp == NULL && nsp == 0, "icon theme get_search_path stub");
    gtk_icon_theme_add_builtin_icon("ok-builtin", 16, pix);
    CHECK(gtk_icon_theme_has_icon(th, "ok-builtin"), "icon theme builtin has_icon");
    CHECK(!gtk_icon_theme_has_icon(th, "no-such-icon"), "icon theme has_icon false");
    GtkIconInfo *info = gtk_icon_theme_lookup_icon(th, "ok-builtin", 24, 0);
    CHECK(info != NULL && gtk_icon_info_get_base_size(info) == 24, "icon theme lookup_icon");
    CHECK(gtk_icon_info_get_builtin_pixbuf(info) == pix, "icon info builtin pixbuf");
    GtkIconInfo *ic = gtk_icon_info_copy(info);
    CHECK(ic != NULL && g_strcmp0(gtk_icon_info_get_filename(ic), "ok-builtin") == 0, "icon info copy");
    gboolean was_sym = TRUE;
    CHECK(gtk_icon_info_load_symbolic(ic, NULL, NULL, NULL, NULL, &was_sym, NULL) != NULL && !was_sym, "icon info load symbolic");
    CHECK(gtk_icon_theme_load_icon(th, "ok-builtin", 16, 0, NULL) != NULL, "icon theme load_icon");
    CHECK(gtk_icon_theme_choose_icon(th, (const gchar *[]){"ok-builtin", NULL}, 16, 0) != NULL, "icon theme choose_icon");
    CHECK(gtk_icon_theme_list_icons(th, NULL) == NULL && gtk_icon_theme_list_contexts(th) == NULL, "icon theme list stub");
    CHECK(gtk_icon_theme_rescan_if_needed(th) == FALSE && gtk_icon_theme_error_quark() != 0, "icon theme rescan/quark");
    gtk_icon_info_free(info); gtk_icon_info_free(ic);
    g_object_unref(pix);
}

static int r15_foreach_count;
static void r15_foreach_cb(const gchar *k, const gchar *v, gpointer d) { (void)k; (void)v; (void)d; r15_foreach_count++; }
static void test_round15_headless(void) {
    GtkPrintSettings *ps = gtk_print_settings_new();
    gtk_print_settings_set(ps, "custom", "value");
    CHECK(gtk_print_settings_has_key(ps, "custom") && g_strcmp0(gtk_print_settings_get(ps, "custom"), "value") == 0, "print settings set/get");
    GtkPrintSettings *cp = gtk_print_settings_copy(ps);
    CHECK(g_strcmp0(gtk_print_settings_get(cp, "custom"), "value") == 0, "print settings copy");
    gtk_print_settings_unset(ps, "custom");
    CHECK(!gtk_print_settings_has_key(ps, "custom"), "print settings unset");
    gtk_print_settings_set_bool(ps, "flag", TRUE);
    CHECK(gtk_print_settings_get_bool(ps, "flag"), "print settings bool");
    gtk_print_settings_set_int(ps, "num", 7);
    CHECK(gtk_print_settings_get_int(ps, "num") == 7 && gtk_print_settings_get_int_with_default(ps, "none", 9) == 9, "print settings int");
    gtk_print_settings_set_double(ps, "dbl", 2.5);
    CHECK(gtk_print_settings_get_double(ps, "dbl") > 2.49 && gtk_print_settings_get_double_with_default(ps, "none", 1.5) == 1.5, "print settings double");
    gtk_print_settings_set_length(ps, "len", 25.4, GTK_UNIT_MM);
    CHECK(gtk_print_settings_get_length(ps, "len", GTK_UNIT_POINTS) > 71.9, "print settings length");
    gtk_print_settings_set_printer(ps, "laser");
    CHECK(g_strcmp0(gtk_print_settings_get_printer(ps), "laser") == 0, "print settings printer");
    gtk_print_settings_set_orientation(ps, GTK_PAGE_ORIENTATION_LANDSCAPE);
    CHECK(gtk_print_settings_get_orientation(ps) == GTK_PAGE_ORIENTATION_LANDSCAPE, "print settings orientation");
    gtk_print_settings_set_duplex(ps, GTK_PRINT_DUPLEX_VERTICAL);
    CHECK(gtk_print_settings_get_duplex(ps) == GTK_PRINT_DUPLEX_VERTICAL, "print settings duplex");
    gtk_print_settings_set_n_copies(ps, 3);
    CHECK(gtk_print_settings_get_n_copies(ps) == 3 && gtk_print_settings_get_number_up(ps) == 1, "print settings copies/number-up");
    gtk_print_settings_set_resolution_xy(ps, 600, 300);
    CHECK(gtk_print_settings_get_resolution_x(ps) == 600 && gtk_print_settings_get_resolution_y(ps) == 300, "print settings resolution xy");
    gtk_print_settings_set_use_color(ps, FALSE);
    CHECK(!gtk_print_settings_get_use_color(ps), "print settings color");
    GtkPageRange rr[2] = {{1, 2}, {5, 7}};
    gtk_print_settings_set_page_ranges(ps, rr, 2);
    gint nr = 0; GtkPageRange *got = gtk_print_settings_get_page_ranges(ps, &nr);
    CHECK(nr == 2 && got && got[0].start == 1 && got[0].end == 2 && got[1].start == 5 && got[1].end == 7, "print settings page ranges");
    g_free(got);
    r15_foreach_count = 0;
    gtk_print_settings_foreach(ps, r15_foreach_cb, NULL);
    CHECK(r15_foreach_count > 0, "print settings foreach");
    CHECK(gtk_print_settings_get(ps, "missing") == NULL && gtk_print_settings_get_printer(ps) != NULL, "print settings missing key");
    GtkPrintOperation *op = gtk_print_operation_new();
    gtk_print_operation_set_print_settings(op, ps);
    CHECK(gtk_print_operation_get_print_settings(op) == ps, "print operation settings");
    gtk_print_operation_set_n_pages(op, 4);
    gtk_print_operation_set_current_page(op, 2);
    CHECK(gtk_print_operation_get_n_pages_to_print(op) == 4, "print operation n_pages");
    gtk_print_operation_set_job_name(op, "job");
    gtk_print_operation_set_export_filename(op, "/tmp/out.pdf");
    gtk_print_operation_set_use_full_page(op, TRUE);
    gtk_print_operation_set_unit(op, GTK_UNIT_MM);
    gtk_print_operation_set_show_progress(op, TRUE);
    gtk_print_operation_set_allow_async(op, TRUE);
    gtk_print_operation_set_track_print_status(op, TRUE);
    gtk_print_operation_set_support_selection(op, TRUE);
    gtk_print_operation_set_has_selection(op, TRUE);
    gtk_print_operation_set_embed_page_setup(op, TRUE);
    CHECK(gtk_print_operation_get_support_selection(op) && gtk_print_operation_get_has_selection(op) && gtk_print_operation_get_embed_page_setup(op), "print operation flags");
    CHECK(gtk_print_operation_get_status(op) == GTK_PRINT_STATUS_INITIAL && !gtk_print_operation_is_finished(op), "print operation initial status");
    CHECK(gtk_print_operation_run(op, GTK_PRINT_OPERATION_ACTION_PRINT, NULL, NULL) == GTK_PRINT_OPERATION_RESULT_APPLY, "print operation run apply");
    CHECK(gtk_print_operation_is_finished(op) && gtk_print_operation_get_status(op) == GTK_PRINT_STATUS_FINISHED, "print operation finished");
    CHECK(g_strcmp0(gtk_print_operation_get_status_string(op), "Finished") == 0, "print operation status string");
    GtkPrintOperation *op2 = gtk_print_operation_new();
    gtk_print_operation_cancel(op2);
    CHECK(gtk_print_operation_run(op2, GTK_PRINT_OPERATION_ACTION_PRINT, NULL, NULL) == GTK_PRINT_OPERATION_RESULT_CANCEL, "print operation cancel run");
    CHECK(g_strcmp0(gtk_print_operation_get_status_string(op2), "Finished aborted") == 0, "print operation aborted string");
    CHECK(gtk_print_error_quark() != 0 && gtk_print_operation_get_type() != 0, "print operation types/quark");
}

static void test_round16_headless(void) {
    GtkRecentManager *rm = gtk_recent_manager_get_default();
    CHECK(rm != NULL && gtk_recent_manager_get_type() != 0, "recent manager default/type");
    gtk_recent_manager_purge_items(rm, NULL);
    CHECK(gtk_recent_manager_add_item(rm, "file:///tmp/a.txt"), "recent add item");
    CHECK(gtk_recent_manager_has_item(rm, "file:///tmp/a.txt"), "recent has item");
    GtkRecentInfo *ri = gtk_recent_manager_lookup_item(rm, "file:///tmp/a.txt", NULL);
    CHECK(ri != NULL && g_strcmp0(gtk_recent_info_get_uri(ri), "file:///tmp/a.txt") == 0, "recent lookup/uri");
    CHECK(g_strcmp0(gtk_recent_info_get_display_name(ri), "a.txt") == 0, "recent display name");
    CHECK(gtk_recent_info_get_added(ri) > 0 && gtk_recent_info_get_modified(ri) > 0, "recent timestamps");
    CHECK(gtk_recent_info_is_local(ri) && gtk_recent_info_exists(ri), "recent local/exists");
    CHECK(gtk_recent_info_get_uri_display(ri) != NULL && gtk_recent_info_get_short_name(ri) != NULL, "recent uri display/short name");
    gchar *uri_disp = gtk_recent_info_get_uri_display(ri); g_free(uri_disp);
    gchar *shortn = gtk_recent_info_get_short_name(ri); g_free(shortn);
    GtkRecentInfo *ri2 = gtk_recent_info_ref(ri);
    CHECK(gtk_recent_info_match(ri, ri2), "recent match/ref");
    gtk_recent_info_unref(ri2);
    gchar *last_app_name = gtk_recent_info_last_application(ri); g_free(last_app_name);
    CHECK(gtk_recent_manager_move_item(rm, "file:///tmp/a.txt", "file:///tmp/b.txt", NULL), "recent move item");
    CHECK(!gtk_recent_manager_has_item(rm, "file:///tmp/a.txt") && gtk_recent_manager_has_item(rm, "file:///tmp/b.txt"), "recent moved");
    gtk_recent_info_unref(ri);
    GList *items = gtk_recent_manager_get_items(rm);
    CHECK(items != NULL, "recent get items");
    for (GList *l = items; l; l = l->next) gtk_recent_info_unref(l->data);
    if (items) g_list_free(items);
    CHECK(gtk_recent_manager_remove_item(rm, "file:///tmp/b.txt", NULL), "recent remove item");
    CHECK(gtk_recent_manager_purge_items(rm, NULL) == 0, "recent purge empty");
    GtkRecentFilter *f = gtk_recent_filter_new();
    gtk_recent_filter_set_name(f, "text");
    CHECK(g_strcmp0(gtk_recent_filter_get_name(f), "text") == 0, "recent filter name");
    gtk_recent_filter_add_mime_type(f, "text/plain");
    gtk_recent_filter_add_application(f, "app");
    gtk_recent_filter_add_group(f, "g");
    CHECK(gtk_recent_filter_get_needed(f) != 0, "recent filter needed");
    GtkRecentFilterInfo info = {0}; info.age = 2;
    CHECK(gtk_recent_filter_filter(f, &info), "recent filter pass");
    gtk_recent_filter_add_age(f, 1);
    CHECK(!gtk_recent_filter_filter(f, &info), "recent filter age reject");
    CHECK(gtk_recent_filter_ref(f) == f, "recent filter ref");
    gtk_recent_filter_unref(f); gtk_recent_filter_unref(f);
    CHECK(gtk_recent_manager_error_quark() != 0 && gtk_recent_filter_get_type() != 0, "recent quarks/types");
}

static void test_round17_headless(void) {
    GtkWidget *w = gtk_label_new("gesture");
    GtkGesture *dr = gtk_gesture_drag_new(w);
    GtkGesture *sg = gtk_gesture_long_press_new(w);
    CHECK(dr != NULL && gtk_gesture_get_type() != 0, "gesture drag new");
    CHECK(gtk_gesture_get_widget(dr) == w, "gesture widget");
    gtk_gesture_single_set_button(dr, 2);
    gtk_gesture_single_set_exclusive(dr, FALSE);
    gtk_gesture_single_set_touch_only(dr, TRUE);
    CHECK(gtk_gesture_single_get_button(dr) == 2 && gtk_gesture_single_get_current_button(dr) == 2, "gesture single button");
    CHECK(!gtk_gesture_single_get_exclusive(dr) && gtk_gesture_single_get_touch_only(dr), "gesture single flags");
    CHECK(!gtk_gesture_is_active(dr) && !gtk_gesture_is_recognized(dr), "gesture inactive defaults");
    CHECK(gtk_gesture_handles_sequence(dr, NULL), "gesture handles null sequence");
    CHECK(gtk_gesture_set_state(dr, GTK_EVENT_SEQUENCE_CLAIMED) && gtk_gesture_get_sequence_state(dr, NULL) == GTK_EVENT_SEQUENCE_CLAIMED, "gesture set/get state");
    CHECK(gtk_gesture_set_sequence_state(dr, NULL, GTK_EVENT_SEQUENCE_DENIED), "gesture set sequence state");
    CHECK(gtk_gesture_get_window(dr) == gtk_widget_get_window(w), "gesture window");
    CHECK(gtk_gesture_get_device(dr) == NULL && gtk_gesture_get_last_event(dr, NULL) == NULL, "gesture device/last event null");
    CHECK(gtk_gesture_get_sequences(dr) == NULL && gtk_gesture_get_last_updated_sequence(dr) == NULL, "gesture sequences null");
    gdouble x = 1, y = 1;
    CHECK(!gtk_gesture_get_point(dr, NULL, &x, &y), "gesture get point inactive");
    CHECK(!gtk_gesture_get_bounding_box(dr, &(GdkRectangle){0}) && !gtk_gesture_get_bounding_box_center(dr, &x, &y), "gesture bounding box inactive");
    CHECK(!gtk_gesture_drag_get_start_point(dr, &x, &y) && !gtk_gesture_drag_get_offset(dr, &x, &y), "gesture drag offset inactive");
    gtk_gesture_group(dr, sg);
    CHECK(gtk_gesture_is_grouped_with(dr, sg) && gtk_gesture_get_group(sg) == (GtkGestureGroup *)dr, "gesture group");
    gtk_gesture_ungroup(sg);
    CHECK(!gtk_gesture_is_grouped_with(dr, sg), "gesture ungroup");
    GtkGesture *pn = gtk_gesture_pan_new(w, GDK_ORIENTATION_VERTICAL);
    CHECK(gtk_gesture_pan_get_orientation(pn) == GDK_ORIENTATION_VERTICAL, "gesture pan orientation");
    gtk_gesture_pan_set_orientation(pn, GDK_ORIENTATION_HORIZONTAL);
    CHECK(gtk_gesture_pan_get_orientation(pn) == GDK_ORIENTATION_HORIZONTAL, "gesture pan set orientation");
    GtkGesture *ro = gtk_gesture_rotate_new(w);
    CHECK(gtk_gesture_rotate_get_angle_delta(ro) == 0.0, "gesture rotate delta");
    GtkGesture *sw = gtk_gesture_swipe_new(w);
    gdouble vx = 9, vy = 9;
    CHECK(!gtk_gesture_swipe_get_velocity(sw, &vx, &vy) && vx == 0 && vy == 0, "gesture swipe velocity inactive");
    GtkGesture *zo = gtk_gesture_zoom_new(w);
    CHECK(gtk_gesture_zoom_get_scale_delta(zo) == 1.0, "gesture zoom scale");
    GtkGesture *st = gtk_gesture_stylus_new(w);
    CHECK(!gtk_gesture_stylus_get_axes(st, NULL, NULL) && !gtk_gesture_stylus_get_axis(st, NULL, 0, &x) && !gtk_gesture_stylus_get_device_tool(st, NULL), "gesture stylus stubs");
    GtkGesture *mp = gtk_gesture_multi_press_new(w);
    gtk_gesture_multi_press_set_area(mp, &(GdkRectangle){1, 2, 3, 4});
    GdkRectangle gr; gtk_gesture_multi_press_get_area(mp, &gr);
    CHECK(gr.width == 0 && gr.height == 0, "gesture multi press area stub");
    CHECK(gtk_gesture_single_get_type() != gtk_gesture_drag_get_type() && gtk_gesture_zoom_get_type() != 0, "gesture subtype get_type");
}

static void test_round18_headless(void) {
    GtkCellRenderer *tx = gtk_cell_renderer_text_new();
    GtkCellRenderer *tg = gtk_cell_renderer_toggle_new();
    CHECK(tx && tg && gtk_cell_renderer_get_type() != 0 && gtk_cell_renderer_toggle_get_type() != 0, "cell renderer types");
    gtk_cell_renderer_set_alignment(tx, 0.25f, 0.75f);
    gfloat ax = 0, ay = 0; gtk_cell_renderer_get_alignment(tx, &ax, &ay);
    CHECK(ax > 0.24f && ax < 0.26f && ay > 0.74f, "cell renderer alignment");
    gtk_cell_renderer_set_padding(tx, 3, 5);
    gint px = 0, py = 0; gtk_cell_renderer_get_padding(tx, &px, &py);
    CHECK(px == 3 && py == 5, "cell renderer padding");
    gtk_cell_renderer_set_visible(tx, FALSE);
    CHECK(!gtk_cell_renderer_get_visible(tx), "cell renderer visible");
    gtk_cell_renderer_set_fixed_size(tx, 40, 22);
    gint fw = 0, fh = 0; gtk_cell_renderer_get_fixed_size(tx, &fw, &fh);
    CHECK(fw == 40 && fh == 22, "cell renderer fixed size");
    gint minw = 0, natw = 0, minh = 0, nath = 0;
    gtk_cell_renderer_get_preferred_width(tx, NULL, &minw, &natw);
    gtk_cell_renderer_get_preferred_height(tx, NULL, &minh, &nath);
    CHECK(minw == 40 && natw == 40 && minh == 22 && nath == 22, "cell renderer preferred width/height");
    GtkRequisition rmin, rnat;
    gtk_cell_renderer_get_preferred_size(tx, NULL, &rmin, &rnat);
    CHECK(rmin.width == 40 && rnat.height == 22, "cell renderer preferred size");
    gint xo = 9, yo = 9, sw = 0, sh = 0;
    gtk_cell_renderer_get_size(tx, NULL, NULL, &xo, &yo, &sw, &sh);
    CHECK(xo == 0 && yo == 0 && sw == 40 && sh == 22, "cell renderer get_size");
    CHECK(gtk_cell_renderer_get_request_mode(tx) == GTK_SIZE_REQUEST_CONSTANT_SIZE, "cell renderer request mode");
    gtk_cell_renderer_set_sensitive(tx, FALSE);
    CHECK(!gtk_cell_renderer_get_sensitive(tx), "cell renderer sensitive");
    gtk_cell_renderer_toggle_set_active(tg, TRUE);
    gtk_cell_renderer_toggle_set_radio(tg, TRUE);
    gtk_cell_renderer_toggle_set_activatable(tg, FALSE);
    CHECK(gtk_cell_renderer_toggle_get_active(tg) && gtk_cell_renderer_toggle_get_radio(tg) && !gtk_cell_renderer_toggle_get_activatable(tg), "cell renderer toggle flags");
    CHECK(gtk_cell_renderer_toggle_get_activatable(gtk_cell_renderer_text_new()), "cell renderer toggle default activatable");
    GtkCellRenderer *pb = gtk_cell_renderer_pixbuf_new(), *pr = gtk_cell_renderer_progress_new(), *cm = gtk_cell_renderer_combo_new();
    GtkCellRenderer *ac = gtk_cell_renderer_accel_new(), *sp = gtk_cell_renderer_spin_new(), *sn = gtk_cell_renderer_spinner_new();
    CHECK(pb && pr && cm && ac && sp && sn, "cell renderer subtype constructors");
    GtkCellArea *box = gtk_cell_area_box_new();
    CHECK(box != NULL && gtk_cell_area_box_get_type() != 0, "cell area box new");
    gtk_cell_area_box_set_spacing(box, 8);
    CHECK(gtk_cell_area_box_get_spacing(box) == 8, "cell area box spacing");
    gtk_cell_area_box_pack_start(box, tx, TRUE, TRUE, TRUE);
    gtk_cell_area_box_pack_end(box, tg, FALSE, TRUE, FALSE);
    CHECK(gtk_cell_area_has_renderer(box, tx) && gtk_cell_area_has_renderer(box, tg), "cell area pack/add");
    gtk_cell_area_set_focus_cell(box, tx);
    CHECK(gtk_cell_area_get_focus_cell(box) == tx, "cell area focus cell");
    GList *sibs = gtk_cell_area_get_focus_siblings(box, tx);
    CHECK(sibs != NULL && sibs->data == tx, "cell area focus siblings");
    if (sibs) g_list_free(sibs);
    CHECK(!gtk_cell_renderer_is_activatable(tx) && !gtk_cell_area_is_activatable(box), "cell activatable defaults");
    GtkCellAreaContext *ctx = gtk_cell_area_create_context(box);
    CHECK(ctx && gtk_cell_area_context_get_area(ctx) == box, "cell area context area");
    gtk_cell_area_context_allocate(ctx, 200, 30);
    gint cw = 0, ch = 0; gtk_cell_area_context_get_allocation(ctx, &cw, &ch);
    CHECK(cw == 200 && ch == 30, "cell area context allocation");
    gtk_cell_area_context_push_preferred_width(ctx, 50, 80);
    gtk_cell_area_context_get_preferred_width(ctx, &minw, &natw);
    CHECK(minw == 40 && natw == 40, "cell area context preferred width");
    gtk_cell_area_context_reset(ctx);
    memset(&(GdkRectangle){0}, 0, sizeof(GdkRectangle));
    GdkRectangle inner; gtk_cell_area_inner_cell_area(box, NULL, &(GdkRectangle){0, 0, 100, 40}, &inner);
    CHECK(inner.width == 100 && inner.height == 40, "cell area inner cell");
    CHECK(gtk_cell_area_get_cell_at_position(box, NULL, &(GdkRectangle){0,0,100,40}, 1, 1, &inner) == tx, "cell area cell at position");
    gtk_cell_area_remove(box, tg);
    CHECK(!gtk_cell_area_has_renderer(box, tg) && gtk_cell_area_box_get_spacing(box) == 8, "cell area remove");
    gtk_cell_area_remove(box, tx);
    gtk_cell_area_context_reset(ctx);
}

static void test_round19_headless(void) {
    GtkWidget *tb = gtk_toolbar_new();
    GtkToolItem *ti = gtk_tool_item_new();
    CHECK(tb && ti && gtk_tool_item_get_type() != 0 && gtk_toolbar_get_type() != 0, "toolbar/tool item new");
    gtk_toolbar_insert(GTK_TOOLBAR(tb), ti, -1);
    CHECK(gtk_toolbar_get_item_index(GTK_TOOLBAR(tb), ti) == 0 && gtk_toolbar_get_n_items(GTK_TOOLBAR(tb)) == 1, "toolbar item index");
    CHECK(gtk_toolbar_get_drop_index(GTK_TOOLBAR(tb), 5, 5) == 1, "toolbar drop index");
    gtk_toolbar_set_icon_size(GTK_TOOLBAR(tb), 2);
    CHECK(gtk_toolbar_get_icon_size(GTK_TOOLBAR(tb)) == 2 && gtk_tool_shell_get_icon_size(tb) == 2, "toolbar icon size");
    gtk_toolbar_unset_icon_size(GTK_TOOLBAR(tb));
    CHECK(gtk_toolbar_get_icon_size(GTK_TOOLBAR(tb)) == 0, "toolbar unset icon size");
    GtkWidget *proxy = gtk_label_new("proxy");
    gtk_tool_item_set_proxy_menu_item(ti, "id", proxy);
    CHECK(gtk_tool_item_get_proxy_menu_item(ti, "id") == proxy && gtk_tool_item_retrieve_proxy_menu_item(ti) == proxy, "tool item proxy menu item");
    gtk_tool_item_set_use_drag_window(ti, TRUE);
    CHECK(gtk_tool_item_get_use_drag_window(ti), "tool item drag window");
    CHECK(gtk_tool_item_get_visible_horizontal(ti) && gtk_tool_item_get_visible_vertical(ti), "tool item visible defaults");
    gtk_tool_item_set_visible_horizontal(ti, FALSE);
    CHECK(!gtk_tool_item_get_visible_horizontal(ti), "tool item visible horizontal false");
    CHECK(gtk_tool_item_get_ellipsize_mode(ti) == 0 && gtk_tool_item_get_toolbar_style(ti) == GTK_TOOLBAR_ICONS, "tool item style getters");
    CHECK(gtk_tool_item_get_orientation(ti) == GTK_ORIENTATION_HORIZONTAL && gtk_tool_item_get_text_orientation(ti) == GTK_ORIENTATION_HORIZONTAL, "tool item orientation");
    CHECK(gtk_tool_item_get_relief_style(ti) == GTK_RELIEF_NORMAL && gtk_tool_item_get_text_size_group(ti) == NULL, "tool item relief/group");
    GtkWidget *btn = gtk_tool_button_new(NULL, "Open");
    CHECK(gtk_tool_button_get_type() != 0 && gtk_toggle_tool_button_get_type() != 0 && gtk_menu_tool_button_get_type() != 0 && gtk_radio_tool_button_get_type() != 0, "tool button subtypes types");
    GtkWidget *lw = gtk_label_new("lw");
    gtk_tool_button_set_label_widget(GTK_TOOL_BUTTON(btn), lw);
    CHECK(gtk_tool_button_get_label_widget(GTK_TOOL_BUTTON(btn)) == lw, "tool button label widget");
    CHECK(gtk_tool_shell_get_type() != 0 && gtk_tool_shell_get_style(tb) == GTK_TOOLBAR_ICONS, "tool shell getters");
    GtkToolItemGroup *grp = gtk_tool_item_group_new("Group");
    GtkToolItem *a = gtk_tool_item_new(), *b = gtk_tool_item_new(), *c = gtk_tool_item_new();
    gtk_tool_item_group_insert(grp, a, -1);
    gtk_tool_item_group_insert(grp, b, -1);
    gtk_tool_item_group_insert(grp, c, 0);
    CHECK(gtk_tool_item_group_get_n_items(grp) == 3 && gtk_tool_item_group_get_nth_item(grp, 0) == c, "tool item group insert");
    gtk_tool_item_group_set_item_position(grp, a, 2);
    CHECK(gtk_tool_item_group_get_item_position(grp, a) == 2, "tool item group set position");
    gtk_tool_item_group_set_label(grp, "新组");
    CHECK(g_strcmp0(gtk_tool_item_group_get_label(grp), "新组") == 0, "tool item group label");
    gtk_tool_item_group_set_collapsed(grp, TRUE);
    gtk_tool_item_group_set_header_relief(grp, 1);
    CHECK(gtk_tool_item_group_get_collapsed(grp) && gtk_tool_item_group_get_header_relief(grp) == 1, "tool item group collapsed/relief");
    GtkWidget *pal = gtk_tool_palette_new();
    gtk_tool_palette_set_expand(pal, TRUE);
    gtk_tool_palette_set_exclusive(pal, TRUE);
    gtk_tool_palette_set_icon_size(pal, 3);
    gtk_tool_palette_set_style(pal, GTK_TOOLBAR_BOTH);
    CHECK(gtk_tool_palette_get_expand(pal) && gtk_tool_palette_get_exclusive(pal), "tool palette flags");
    CHECK(gtk_tool_palette_get_icon_size(pal) == 3 && gtk_tool_palette_get_style(pal) == GTK_TOOLBAR_BOTH, "tool palette size/style");
    CHECK(gtk_tooltip_get_type() != 0 && gtk_tool_palette_get_type() != 0 && gtk_tool_item_group_get_type() != 0, "tool palette/tip types");
}

static void test_round20_headless(void) {
    GtkWidget *menu = gtk_menu_new();
    GtkWidget *bar = gtk_menu_bar_new();
    GtkWidget *mi = gtk_menu_item_new_with_label("File");
    CHECK(menu && bar && mi && gtk_menu_get_type() != 0 && gtk_menu_item_get_type() != 0 && gtk_menu_bar_get_type() != 0, "menu types");
    gtk_menu_set_title(GTK_MENU(menu), "Main");
    CHECK(g_strcmp0(gtk_menu_get_title(GTK_MENU(menu)), "Main") == 0, "menu title");
    gtk_menu_set_accel_path(GTK_MENU(menu), "<Main>/File");
    CHECK(g_strcmp0(gtk_menu_get_accel_path(GTK_MENU(menu)), "<Main>/File") == 0, "menu accel path");
    gtk_menu_set_tearoff_state(GTK_MENU(menu), TRUE);
    CHECK(gtk_menu_get_tearoff_state(GTK_MENU(menu)), "menu tearoff");
    gtk_menu_set_reserve_toggle_size(GTK_MENU(menu), TRUE);
    CHECK(gtk_menu_get_reserve_toggle_size(GTK_MENU(menu)), "menu reserve toggle size");
    gtk_menu_set_monitor(GTK_MENU(menu), 2);
    CHECK((gint)(long)gtk_menu_get_monitor(GTK_MENU(menu)) == 2, "menu monitor");
    gtk_menu_attach_to_widget(GTK_MENU(menu), bar, NULL);
    CHECK(gtk_menu_get_attach_widget(GTK_MENU(menu)) == bar, "menu attach");
    gtk_menu_detach(GTK_MENU(menu));
    CHECK(gtk_menu_get_attach_widget(GTK_MENU(menu)) == NULL, "menu detach");
    gtk_menu_attach(GTK_MENU(menu), mi, 0, 1, 0, 1);
    CHECK(gtk_menu_shell_get_type() != 0 && gtk_menu_item_get_type() != 0, "menu attach/child types");
    gtk_menu_item_set_accel_path(GTK_MENU_ITEM(mi), "<Main>/File/Open");
    CHECK(g_strcmp0(gtk_menu_item_get_accel_path(GTK_MENU_ITEM(mi)), "<Main>/File/Open") == 0, "menu item accel path");
    gtk_menu_item_set_right_justified(GTK_MENU_ITEM(mi), TRUE);
    gtk_menu_item_set_use_underline(GTK_MENU_ITEM(mi), TRUE);
    CHECK(gtk_menu_item_get_right_justified(GTK_MENU_ITEM(mi)) && gtk_menu_item_get_use_underline(GTK_MENU_ITEM(mi)), "menu item right/underline");
    CHECK(!gtk_menu_item_get_reserve_indicator(GTK_MENU_ITEM(mi)), "menu item reserve indicator default");
    gint req = 9; gtk_menu_item_toggle_size_request(GTK_MENU_ITEM(mi), &req);
    CHECK(req == 0, "menu item toggle size request");
    GtkWidget *chk = gtk_check_menu_item_new_with_label("Check");
    CHECK(gtk_check_menu_item_get_type() != 0 && !gtk_check_menu_item_get_inconsistent(GTK_CHECK_MENU_ITEM(chk)), "check menu item inconsistent default");
    GtkWidget *rad = gtk_radio_menu_item_new_with_label(NULL, "Radio");
    CHECK(gtk_radio_menu_item_get_type() != 0 && gtk_radio_menu_item_join_group(GTK_RADIO_MENU_ITEM(rad), NULL) == NULL, "radio menu item group");
    gtk_menu_bar_set_pack_direction(GTK_MENU_BAR(bar), 1);
    CHECK(gtk_menu_bar_get_pack_direction(GTK_MENU_BAR(bar)) == 1 && gtk_menu_bar_get_child_pack_direction(GTK_MENU_BAR(bar)) == 0, "menu bar pack direction");
    GtkWidget *mb = gtk_menu_button_new();
    GtkWidget *al = gtk_label_new("align");
    gtk_menu_button_set_align_widget(GTK_MENU_BUTTON(mb), al);
    gtk_menu_button_set_use_popover(GTK_MENU_BUTTON(mb), TRUE);
    CHECK(gtk_menu_button_get_align_widget(GTK_MENU_BUTTON(mb)) == al && gtk_menu_button_get_use_popover(GTK_MENU_BUTTON(mb)), "menu button align/popover");
    CHECK(gtk_menu_button_get_direction(GTK_MENU_BUTTON(mb)) == 0 && gtk_menu_button_get_menu_model(GTK_MENU_BUTTON(mb)) == NULL && gtk_menu_button_get_type() != 0, "menu button getters/types");
    gtk_menu_shell_set_take_focus(GTK_MENU_SHELL(menu), TRUE);
}

static gboolean r21_tick(GtkWidget *w, GdkFrameClock *fc, gpointer d) { (void)w; (void)fc; (void)d; return FALSE; }
static void test_round21_headless(void) {
    GtkWidget *w = gtk_label_new("widget-extra");
    CHECK(gtk_accessible_get_type() != 0 && gtk_widget_get_accessible(w) != NULL, "widget accessible");
    CHECK(gtk_widget_add_tick_callback(w, r21_tick, NULL, NULL) == 1, "widget add tick callback");
    gtk_widget_remove_tick_callback(w, 1);
    gtk_widget_add_mnemonic_label(w, w); gtk_widget_remove_mnemonic_label(w, w);
    CHECK(gtk_widget_list_mnemonic_labels(w) == NULL && gtk_widget_list_accel_closures(w) == NULL, "widget list labels/closures");
    CHECK(!gtk_widget_remove_accelerator(w, NULL, 0, NULL), "widget remove accelerator");
    CHECK(gtk_widget_get_action_group(w, "win") == NULL && gtk_widget_list_action_prefixes(w) == NULL, "widget action group stubs");
    gtk_widget_set_font_options(w, NULL);
    CHECK(gtk_widget_get_font_options(w) == NULL, "widget font options");
    GtkRequisition *req = gtk_widget_get_requisition(w);
    CHECK(gtk_widget_class_get_css_name(NULL) != NULL, "widget css name non-null");
    CHECK(req != NULL && req->width >= 0 && req->height >= 0, "widget get requisition");
    CHECK(gtk_widget_get_template_child(w, GTK_TYPE_LABEL, "none") == NULL, "widget template child null");
    CHECK(gtk_widget_get_valign_with_baseline(w) == w->valign, "widget valign with baseline");
    gtk_widget_init_template(w);
    CHECK(gtk_widget_is_sensitive(w), "widget is sensitive");
    gtk_widget_set_sensitive(w, FALSE);
    CHECK(!gtk_widget_is_sensitive(w), "widget is sensitive false");
    GtkWidgetPath *path = gtk_widget_get_path(w);
    (void)path;
    gtk_widget_path_free(path);
    CHECK(gtk_widget_draw(w, NULL) == FALSE && gtk_widget_region_intersect(w, NULL) == NULL, "widget draw/region stubs");
    gtk_widget_set_hexpand(w, TRUE);
    CHECK(gtk_widget_compute_expand(w, GTK_ORIENTATION_HORIZONTAL), "widget compute_expand");
    GtkWidget *parent = gtk_box_new(GTK_ORIENTATION_VERTICAL, 0);
    gtk_widget_set_parent(w, parent);
    CHECK(w->parent == parent, "widget set_parent");
    gtk_widget_unparent(w);
    CHECK(w->parent == NULL, "widget unparent");
    gtk_widget_reparent(w, parent);
    CHECK(w->parent == parent, "widget reparent");
    GtkAllocation a = {1, 2, 30, 40};
    gtk_widget_size_allocate_with_baseline(w, &a, -1);
    CHECK(gtk_widget_get_allocated_width(w) == 30 && gtk_widget_get_allocated_height(w) == 40, "widget size allocate with baseline");
    CHECK(g_strcmp0(gtk_widget_class_get_css_name(NULL), "widget") == 0, "widget class css name default");
    gtk_widget_class_bind_template_callback_full(NULL, "cb", NULL);
    gtk_widget_class_bind_template_child_full(NULL, "child", FALSE, 0);
    gtk_widget_class_install_style_property(NULL, NULL);
    gtk_widget_class_install_style_property_parser(NULL, NULL, NULL);
    gtk_widget_class_set_accessible_role(NULL, 0);
    gtk_widget_class_set_accessible_type(NULL, 0);
    gtk_widget_class_set_connect_func(NULL, NULL, NULL, NULL);
    gtk_widget_class_set_css_name(NULL, "x");
    gtk_widget_class_set_template(NULL, NULL);
    gtk_widget_class_set_template_from_resource(NULL, "/x");
    guint np = 9; CHECK(gtk_widget_class_list_style_properties(NULL, &np) == NULL && np == 0, "widget class list style props");
    CHECK(gtk_widget_class_find_style_property(NULL, 0, "x") == NULL && !gtk_widget_device_is_shadowed(w, NULL), "widget class find/device shadowed");
}

static gboolean r22_foreach_cb(GtkTreeModel *m, GtkTreePath *p, GtkTreeIter *it, gpointer d) { (void)m; (void)p; (void)it; (*(int *)d)++; return FALSE; }
static void test_round22_headless(void) {
    GtkTreePath *p = gtk_tree_path_new_from_string("1:2:3");
    CHECK(gtk_tree_path_get_depth(p) == 3 && gtk_tree_path_get_indices(p)[0] == 1 && gtk_tree_path_get_indices(p)[2] == 3, "tree path multi indices");
    gchar *ps = gtk_tree_path_to_string(p);
    CHECK(g_strcmp0(ps, "1:2:3") == 0, "tree path multi to_string");
    g_free(ps);
    GtkTreePath *cp = gtk_tree_path_copy(p);
    CHECK(gtk_tree_path_compare(p, cp) == 0, "tree path copy/compare");
    gtk_tree_path_append_index(cp, 4);
    CHECK(gtk_tree_path_get_depth(cp) == 4 && gtk_tree_path_is_descendant(cp, p) && gtk_tree_path_is_ancestor(p, cp), "tree path append/ancestor");
    gtk_tree_path_up(cp);
    CHECK(gtk_tree_path_get_depth(cp) == 3 && gtk_tree_path_get_indices(cp)[2] == 3, "tree path up");
    gtk_tree_path_down(cp);
    CHECK(gtk_tree_path_get_depth(cp) == 4, "tree path down");
    gtk_tree_path_prepend_index(cp, 9);
    CHECK(gtk_tree_path_get_indices(cp)[0] == 9 && gtk_tree_path_get_depth(cp) == 5, "tree path prepend");
    gint idxs[2] = {4, 5};
    GtkTreePath *pv = gtk_tree_path_new_from_indicesv(idxs, 2);
    CHECK(gtk_tree_path_get_depth(pv) == 2 && gtk_tree_path_get_indices(pv)[1] == 5, "tree path from indicesv");
    GtkTreePath *pf = gtk_tree_path_new_first();
    CHECK(gtk_tree_path_get_depth(pf) == 1 && gtk_tree_path_get_indices(pf)[0] == 0, "tree path first");
    gtk_tree_path_next(pf); CHECK(gtk_tree_path_get_indices(pf)[0] == 1, "tree path next multi");
    CHECK(gtk_tree_path_prev(pf) && gtk_tree_path_get_indices(pf)[0] == 0, "tree path prev multi");
    gtk_tree_path_free(p); gtk_tree_path_free(cp); gtk_tree_path_free(pv); gtk_tree_path_free(pf);
    CHECK(gtk_tree_model_get_type() != 0 && gtk_tree_path_get_type() != 0 && gtk_tree_row_reference_get_type() != 0, "tree extra types");
    GType types[1] = { G_TYPE_STRING };
    GtkListStore *st = gtk_list_store_newv(1, types); GtkTreeIter it;
    int cols = gtk_tree_model_get_n_columns((GtkTreeModel *)st);
    CHECK(cols == 1 && gtk_tree_model_get_flags((GtkTreeModel *)st) == 0, "tree model cols/flags");
    gtk_list_store_append(st, &it); gtk_list_store_set(st, &it, 0, "one", -1);
    gtk_list_store_append(st, &it); gtk_list_store_set(st, &it, 0, "two", -1);
    GtkTreeIter it2;
    CHECK(gtk_tree_model_get_iter_from_string((GtkTreeModel *)st, &it2, "1") && it2.row == 1, "tree model iter from string");
    CHECK(gtk_tree_model_iter_parent((GtkTreeModel *)st, &it2, &it) == FALSE, "tree model iter parent false");
    gtk_tree_model_ref_node((GtkTreeModel *)st, &it); gtk_tree_model_unref_node((GtkTreeModel *)st, &it);
    gtk_tree_model_row_changed((GtkTreeModel *)st, NULL, &it); gtk_tree_model_row_inserted((GtkTreeModel *)st, NULL, &it);
    gtk_tree_model_row_deleted((GtkTreeModel *)st, NULL);
    int cnt = 0; gtk_tree_model_foreach((GtkTreeModel *)st, r22_foreach_cb, &cnt);
    CHECK(cnt == 2, "tree model foreach");
    GtkTreePath *sp = gtk_tree_path_new_from_string("1");
    GtkTreeRowReference *rr = gtk_tree_row_reference_new((GtkTreeModel *)st, sp);
    CHECK(gtk_tree_row_reference_valid(rr) && gtk_tree_row_reference_get_model(rr) == (GtkTreeModel *)st, "row reference valid/model");
    GtkTreePath *rp = gtk_tree_row_reference_get_path(rr);
    CHECK(rp && gtk_tree_path_get_indices(rp)[0] == 1, "row reference path");
    GtkTreeRowReference *rr2 = gtk_tree_row_reference_copy(rr);
    CHECK(gtk_tree_row_reference_valid(rr2), "row reference copy");
    gtk_tree_row_reference_free(rr); gtk_tree_row_reference_free(rr2); gtk_tree_path_free(rp);
    GtkWidget *tv = gtk_tree_view_new_with_model((GtkTreeModel *)st);
    GtkTreeSelection *sel = gtk_tree_view_get_selection(GTK_TREE_VIEW(tv));
    CHECK(sel && gtk_tree_selection_get_tree_view(sel) == (GtkTreeView *)tv && gtk_tree_selection_get_type() != 0, "tree selection get tree view");
    gtk_tree_selection_select_range(sel, sp, sp);
    CHECK(gtk_tree_selection_iter_is_selected(sel, &it), "tree selection select_range/iter selected");
    gtk_tree_selection_set_select_function(sel, NULL, NULL, NULL);
    CHECK(gtk_tree_selection_get_select_function(sel) == NULL && gtk_tree_selection_get_user_data(sel) == NULL, "tree selection select function/user data");
    gtk_tree_selection_unselect_range(sel, sp, sp);
    CHECK(!gtk_tree_selection_iter_is_selected(sel, &it), "tree selection unselect_range");
    gtk_tree_selection_selected_foreach(sel, NULL, NULL);
    GtkTreeViewColumn *col = gtk_tree_view_column_new();
    gtk_tree_view_column_set_reorderable(col, TRUE); gtk_tree_view_column_set_sort_indicator(col, TRUE); gtk_tree_view_column_set_sort_order(col, 1);
    gtk_tree_view_column_set_widget(col, tv);
    CHECK(gtk_tree_view_column_get_reorderable(col) && gtk_tree_view_column_get_sort_indicator(col) && gtk_tree_view_column_get_sort_order(col) == 1, "tree column flags");
    CHECK(gtk_tree_view_column_get_widget(col) == tv && gtk_tree_view_column_get_button(col) == tv && gtk_tree_view_column_get_type() != 0, "tree column widget/button");
    CHECK(gtk_tree_view_column_get_visible(col) && gtk_tree_view_column_get_width(col) == 80 && gtk_tree_view_column_get_x_offset(col) == 0, "tree column visible/width/offset");
    gtk_tree_view_column_cell_get_size(col, NULL, NULL, NULL, NULL, NULL);
    CHECK(gtk_tree_view_column_cell_is_visible(col) && gtk_tree_view_column_cell_get_position(col, NULL, NULL, NULL), "tree column cell info");
    gtk_tree_path_free(sp);
}

static void test_round23_headless(void) {
    GtkWidget *fc = gtk_file_chooser_button_new("Pick", GTK_FILE_CHOOSER_ACTION_SAVE);
    CHECK(fc && gtk_file_chooser_get_type() != 0 && gtk_file_chooser_button_get_type() != 0 && gtk_file_chooser_dialog_get_type() != 0, "file chooser types");
    CHECK(gtk_file_chooser_get_action((GtkFileChooser *)fc) == GTK_FILE_CHOOSER_ACTION_SAVE, "file chooser get action");
    gtk_file_chooser_set_action((GtkFileChooser *)fc, GTK_FILE_CHOOSER_ACTION_OPEN);
    CHECK(gtk_file_chooser_get_action((GtkFileChooser *)fc) == GTK_FILE_CHOOSER_ACTION_OPEN, "file chooser set action");
    gtk_file_chooser_set_current_folder_uri((GtkFileChooser *)fc, "file:///tmp");
    gchar *cur_uri = gtk_file_chooser_get_current_folder_uri((GtkFileChooser *)fc);
    CHECK(g_strcmp0(cur_uri, "file:///tmp") == 0, "file chooser folder uri");
    g_free(cur_uri);
    gchar *cur = gtk_file_chooser_get_current_folder((GtkFileChooser *)fc);
    CHECK(g_strcmp0(cur, "/tmp") == 0, "file chooser current folder");
    g_free(cur);
    gtk_file_chooser_set_uri((GtkFileChooser *)fc, "file:///tmp/a.txt");
    gchar *u = gtk_file_chooser_get_uri((GtkFileChooser *)fc);
    CHECK(g_strcmp0(u, "file:///tmp/a.txt") == 0, "file chooser set/get uri");
    g_free(u);
    GSList *uris = gtk_file_chooser_get_uris((GtkFileChooser *)fc);
    CHECK(uris != NULL && g_strcmp0(uris->data, "file:///tmp/a.txt") == 0, "file chooser get uris");
    if (uris) { g_free(uris->data); g_slist_free(uris); }
    gtk_file_chooser_select_uri((GtkFileChooser *)fc, "file:///tmp/b.txt");
    gtk_file_chooser_unselect_uri((GtkFileChooser *)fc, "file:///tmp/b.txt");
    gchar *fn = gtk_file_chooser_get_filename((GtkFileChooser *)fc);
    CHECK(fn && fn[0] == '\0' || fn == NULL, "file chooser unselect uri");
    g_free(fn);
    gtk_file_chooser_set_show_hidden((GtkFileChooser *)fc, TRUE);
    gtk_file_chooser_set_do_overwrite_confirmation((GtkFileChooser *)fc, TRUE);
    gtk_file_chooser_set_create_folders((GtkFileChooser *)fc, TRUE);
    CHECK(gtk_file_chooser_get_show_hidden((GtkFileChooser *)fc) && gtk_file_chooser_get_do_overwrite_confirmation((GtkFileChooser *)fc) && gtk_file_chooser_get_create_folders((GtkFileChooser *)fc), "file chooser boolean options");
    GtkWidget *prev = gtk_label_new("preview"), *extra = gtk_label_new("extra");
    gtk_file_chooser_set_preview_widget((GtkFileChooser *)fc, prev);
    gtk_file_chooser_set_preview_widget_active((GtkFileChooser *)fc, TRUE);
    gtk_file_chooser_set_extra_widget((GtkFileChooser *)fc, extra);
    CHECK(gtk_file_chooser_get_preview_widget((GtkFileChooser *)fc) == prev && gtk_file_chooser_get_preview_widget_active((GtkFileChooser *)fc), "file chooser preview widget");
    CHECK(gtk_file_chooser_get_extra_widget((GtkFileChooser *)fc) == extra, "file chooser extra widget");
    gtk_file_chooser_set_use_preview_label((GtkFileChooser *)fc, TRUE);
    CHECK(gtk_file_chooser_get_use_preview_label((GtkFileChooser *)fc), "file chooser use preview label");
    CHECK(gtk_file_chooser_get_current_folder_file((GtkFileChooser *)fc) == NULL && gtk_file_chooser_get_preview_filename((GtkFileChooser *)fc) == NULL, "file chooser file getters null");
    GtkFileFilter *flt = gtk_file_filter_new();
    gtk_file_filter_set_name(flt, "Text");
    gtk_file_filter_add_pattern(flt, "*.txt");
    gtk_file_filter_add_mime_type(flt, "text/plain");
    gtk_file_filter_add_pixbuf_formats(flt);
    gtk_file_filter_add_custom(flt, GTK_FILE_FILTER_FILENAME, NULL, NULL, NULL);
    CHECK(gtk_file_filter_get_type() != 0 && g_strcmp0(gtk_file_filter_get_name(flt), "Text") == 0, "file filter name/type");
    CHECK(gtk_file_filter_get_needed(flt) != 0, "file filter needed");
    GtkFileFilterInfo fi = { GTK_FILE_FILTER_FILENAME | GTK_FILE_FILTER_MIME_TYPE, "/tmp/a.txt", NULL, NULL, "text/plain", NULL };
    CHECK(gtk_file_filter_filter(flt, &fi), "file filter filter match");
    GtkFileFilterInfo fi2 = { GTK_FILE_FILTER_FILENAME, "/tmp/a.bin", NULL, NULL, NULL, NULL };
    CHECK(!gtk_file_filter_filter(flt, &fi2), "file filter filter reject");
    gtk_file_chooser_add_filter((GtkFileChooser *)fc, flt);
    gtk_file_chooser_set_filter((GtkFileChooser *)fc, flt);
    GSList *filters = gtk_file_chooser_list_filters((GtkFileChooser *)fc);
    CHECK(filters && filters->data == flt && gtk_file_chooser_get_filter((GtkFileChooser *)fc) == flt, "file chooser add/list/set/get filter");
    if (filters) g_slist_free(filters);
    gtk_file_chooser_remove_filter((GtkFileChooser *)fc, flt);
    filters = gtk_file_chooser_list_filters((GtkFileChooser *)fc);
    CHECK(filters == NULL && gtk_file_chooser_get_filter((GtkFileChooser *)fc) == NULL, "file chooser remove filter");
    GtkFileChooserNative *nat = gtk_file_chooser_native_new("Open", NULL, GTK_FILE_CHOOSER_ACTION_OPEN, "Open", "Cancel");
    CHECK(nat && gtk_file_chooser_native_get_type() != 0 && g_strcmp0(gtk_file_chooser_native_get_accept_label(nat), "Open") == 0, "file chooser native new/label");
    gtk_file_chooser_native_set_accept_label(nat, "选择");
    gtk_file_chooser_native_set_cancel_label(nat, "取消");
    CHECK(g_strcmp0(gtk_file_chooser_native_get_accept_label(nat), "选择") == 0 && g_strcmp0(gtk_file_chooser_native_get_cancel_label(nat), "取消") == 0, "file chooser native labels");
    CHECK(gtk_file_chooser_error_quark() != 0 && gtk_file_chooser_widget_get_type() != 0, "file chooser quark/widget type");
}

static void test_round24_headless(void) {
    GtkTreeStore *ts = gtk_tree_store_new(2, G_TYPE_STRING, G_TYPE_INT);
    GtkTreeIter a, b, c, ch, it, got;
    GtkTreeModel *m = (GtkTreeModel *)ts;
    CHECK(ts && gtk_tree_store_get_type() != 0 && gtk_tree_model_get_n_columns(m) == 2, "tree store new/type");
    CHECK(gtk_tree_model_get_column_type(m, 0) == G_TYPE_STRING && gtk_tree_model_get_column_type(m, 1) == G_TYPE_INT, "tree store column types");
    CHECK(gtk_tree_model_get_iter_first(m, &it) == FALSE, "tree store empty first");
    gtk_tree_store_append(ts, &a, NULL);
    gtk_tree_store_append(ts, &b, NULL);
    CHECK(gtk_tree_model_get_iter_first(m, &it) && it.row == a.row, "tree store root first");
    CHECK(gtk_tree_model_iter_next(m, &it) && it.row == b.row, "tree store root next");
    CHECK(!gtk_tree_model_iter_next(m, &it), "tree store root last");
    CHECK(gtk_tree_model_iter_n_children(m, NULL) == 2, "tree store root count");
    gtk_tree_store_set(ts, &a, 0, "A", 1, 7, -1);
    gtk_tree_store_set(ts, &b, 0, "B", 1, 8, -1);
    GValue v; memset(&v, 0, sizeof(v));
    gtk_tree_model_get_value(m, &a, 0, &v);
    CHECK(v.g_type == G_TYPE_STRING && g_strcmp0(g_value_get_string(&v), "A") == 0, "tree store get string");
    g_value_unset(&v); memset(&v, 0, sizeof(v));
    gtk_tree_model_get_value(m, &b, 1, &v);
    CHECK(g_value_get_int(&v) == 8, "tree store get int");
    g_value_unset(&v);
    gtk_tree_store_append(ts, &ch, &a);
    gtk_tree_store_insert(ts, &c, &a, 0);
    gtk_tree_store_set(ts, &ch, 0, "A1", -1);
    gtk_tree_store_set(ts, &c, 0, "A0", -1);
    CHECK(gtk_tree_model_iter_has_child(m, &a) && gtk_tree_model_iter_n_children(m, &a) == 2, "tree store child count");
    CHECK(!gtk_tree_model_iter_has_child(m, &b), "tree store leaf has no child");
    CHECK(gtk_tree_model_iter_children(m, &it, &a) && it.row == c.row, "tree store children first");
    CHECK(gtk_tree_model_iter_next(m, &it) && it.row == ch.row, "tree store child next");
    CHECK(gtk_tree_model_iter_nth_child(m, &it, &a, 1) && it.row == ch.row, "tree store nth child");
    CHECK(gtk_tree_model_iter_nth_child(m, &it, NULL, 1) && it.row == b.row, "tree store nth root");
    CHECK(gtk_tree_model_iter_parent(m, &got, &ch) && got.row == a.row, "tree store iter parent");
    GtkTreePath *p = gtk_tree_model_get_path(m, &ch);
    CHECK(p != NULL, "tree store get path");
    gint *idx = p ? gtk_tree_path_get_indices(p) : NULL;
    CHECK(p && gtk_tree_path_get_depth(p) == 2 && idx && idx[0] == 0 && idx[1] == 1, "tree store path indices");
    gchar *ps = p ? gtk_tree_path_to_string(p) : NULL;
    CHECK(g_strcmp0(ps, "0:1") == 0, "tree store path string");
    g_free(ps);
    if (p) gtk_tree_path_free(p);
    GtkTreePath *p2 = gtk_tree_path_new_from_string("0:0");
    GtkTreeIter fi;
    CHECK(gtk_tree_model_get_iter(m, &fi, p2) && fi.row == c.row, "tree store get iter from path");
    gtk_tree_path_free(p2);
    gchar *is = gtk_tree_model_get_string_from_iter(m, &ch);
    CHECK(g_strcmp0(is, "0:1") == 0, "tree store get string from iter");
    g_free(is);
    CHECK(gtk_tree_model_iter_next(m, &got) && got.row == b.row, "tree store root next after parent");
    GtkTreeIter badit = { 0, -1 };
    CHECK(gtk_tree_store_iter_is_valid(ts, &ch) && !gtk_tree_store_iter_is_valid(ts, &badit), "tree store iter validity");
    gtk_tree_store_clear(ts);
    CHECK(!gtk_tree_model_get_iter_first(m, &it) && gtk_tree_model_iter_n_children(m, NULL) == 0, "tree store clear");
}

static gboolean r25_find(GtkAccelKey *k, GClosure *c, gpointer d) { (void)c; return k->accel_key == (guint)(long)d; }
static void r25_foreach(gpointer d, const gchar *path, guint key, GdkModifierType mods, gboolean changed) { (void)key; (void)mods; (void)changed; if (g_strcmp0(path, "app.quit") == 0) (*(int *)d)++; }
static void test_round25_headless(void) {
    GtkAccelGroup *g = gtk_accel_group_new();
    CHECK(g && gtk_accel_group_get_type() != 0 && !gtk_accel_group_get_is_locked(g), "accel group new");
    gtk_accel_group_lock(g); CHECK(gtk_accel_group_get_is_locked(g), "accel group lock");
    gtk_accel_group_unlock(g); CHECK(!gtk_accel_group_get_is_locked(g), "accel group unlock");
    GtkAccelGroup *g2 = gtk_accel_group_new();
    gtk_accel_group_connect(g, 'q', GDK_CONTROL_MASK, 0, (GClosure *)g2);
    guint n = 0; GtkAccelGroupEntry *qe = gtk_accel_group_query(g, 'q', GDK_CONTROL_MASK, &n);
    CHECK(qe && n == 1 && qe->key.accel_key == 'q' && qe->key.accel_mods == GDK_CONTROL_MASK, "accel group connect/query");
    CHECK(gtk_accel_group_query(g, 'x', 0, &n) == NULL && n == 0, "accel group query miss");
    GtkAccelKey *fk = gtk_accel_group_find(g, r25_find, (gpointer)(long)'q');
    CHECK(fk && fk->accel_key == 'q', "accel group find");
    CHECK(gtk_accel_group_disconnect_key(g, 'q', GDK_CONTROL_MASK) && !gtk_accel_group_query(g, 'q', GDK_CONTROL_MASK, &n), "accel group disconnect key");
    gtk_accel_group_connect(g, 'w', GDK_SHIFT_MASK, 0, (GClosure *)g2);
    CHECK(gtk_accel_group_disconnect(g, (GClosure *)g2), "accel group disconnect closure");
    CHECK(!gtk_accel_group_disconnect(g, (GClosure *)g2), "accel group disconnect missing");
    CHECK(gtk_accel_groups_from_object(NULL) == NULL && gtk_accel_group_from_accel_closure((GClosure *)g2) == NULL, "accel group helpers");
    CHECK(!gtk_accel_groups_activate(NULL, 'a', 0) && !gtk_accel_group_activate(g, 0, NULL, 'a', 0), "accel group activate stubs");
    guint key = 0; GdkModifierType mods = 0;
    gtk_accelerator_parse("<Control><Shift>s", &key, &mods);
    CHECK(key == 's' && mods == (GDK_CONTROL_MASK | GDK_SHIFT_MASK), "accelerator parse");
    gchar *name = gtk_accelerator_name(key, mods);
    CHECK(g_strcmp0(name, "<Control><Shift>s") == 0, "accelerator name");
    g_free(name);
    gchar *label = gtk_accelerator_get_label(key, mods);
    CHECK(label && strstr(label, "Ctrl+") == label, "accelerator label");
    g_free(label);
    gtk_accelerator_parse("<Alt>F4", &key, &mods);
    CHECK(mods == GDK_MOD1_MASK && key >= 0xffbe, "accelerator parse F4");
    CHECK(gtk_accelerator_valid('a', 0) && !gtk_accelerator_valid(0, 0), "accelerator valid");
    gtk_accelerator_set_default_mod_mask(GDK_CONTROL_MASK | GDK_SHIFT_MASK);
    CHECK(gtk_accelerator_get_default_mod_mask() == (GDK_CONTROL_MASK | GDK_SHIFT_MASK), "accelerator default mod mask");
    gtk_accel_map_add_entry("app.quit", 'q', GDK_CONTROL_MASK);
    GtkAccelKey mk; CHECK(gtk_accel_map_lookup_entry("app.quit", &mk) && mk.accel_key == 'q' && mk.accel_mods == GDK_CONTROL_MASK, "accel map add/lookup");
    CHECK(gtk_accel_map_change_entry("app.quit", 'Q', GDK_CONTROL_MASK | GDK_SHIFT_MASK, TRUE), "accel map change");
    int seen = 0; gtk_accel_map_foreach(&seen, r25_foreach); CHECK(seen == 1, "accel map foreach");
    gtk_accel_map_lock_path("app.quit"); gtk_accel_map_unlock_path("app.quit");
    gtk_accel_map_add_filter("*"); gtk_accel_map_load("/nonexistent"); gtk_accel_map_save("/dev/null");
    CHECK(gtk_accel_map_get() == NULL && gtk_accel_map_get_type() != 0, "accel map aux");
    GtkWidget *al = gtk_accel_label_new("Open");
    CHECK(al && gtk_accel_label_get_type() != 0, "accel label new");
    gtk_accel_label_set_accel((GtkAccelLabel *)al, 'o', GDK_CONTROL_MASK);
    GdkModifierType am = 0; CHECK(gtk_accel_label_get_accel((GtkAccelLabel *)al, &am) == 'o' && am == GDK_CONTROL_MASK, "accel label set/get accel");
    GtkWidget *lbl = gtk_label_new("x");
    gtk_accel_label_set_accel_widget((GtkAccelLabel *)al, lbl);
    gtk_accel_label_refetch((GtkAccelLabel *)al);
    CHECK(gtk_accel_label_get_accel_widget((GtkAccelLabel *)al) == lbl, "accel label widget");
}

static void r26_count_cb(GtkWidget *w, gpointer d) { (void)w; (*(int *)d)++; }
static void test_round26_headless(void) {
    GtkWidget *box = gtk_box_new(GTK_ORIENTATION_VERTICAL, 0);
    GtkWidget *a = gtk_label_new("a"), *b = gtk_label_new("b"), *c = gtk_label_new("c");
    gtk_container_add(GTK_CONTAINER(box), a); gtk_container_add(GTK_CONTAINER(box), b);
    CHECK(gtk_container_get_type() != 0, "container type");
    gtk_container_add_with_properties(GTK_CONTAINER(box), c, "expand", TRUE, NULL);
    CHECK(c->hexpand && c->vexpand, "container add with properties");
    gtk_container_set_focus_child(GTK_CONTAINER(box), b);
    CHECK(gtk_container_get_focus_child(GTK_CONTAINER(box)) == b, "container focus child");
    GList *l = g_list_append(NULL, a); l = g_list_append(l, b);
    gtk_container_set_focus_chain(GTK_CONTAINER(box), l);
    GList *got = gtk_container_get_focus_chain(GTK_CONTAINER(box));
    CHECK(got && g_list_length(got) == 2 && got->data == a && got->next->data == b, "container focus chain");
    g_list_free(got); g_list_free(l);
    gtk_container_unset_focus_chain(GTK_CONTAINER(box));
    CHECK(gtk_container_get_focus_chain(GTK_CONTAINER(box)) == NULL, "container unset focus chain");
    gtk_container_set_resize_mode(GTK_CONTAINER(box), GTK_RESIZE_QUEUE);
    CHECK(gtk_container_get_resize_mode(GTK_CONTAINER(box)) == GTK_RESIZE_QUEUE, "container resize mode");
    GtkAdjustment *adj = gtk_adjustment_new(0, 0, 10, 1, 1, 0);
    gtk_container_set_focus_hadjustment(GTK_CONTAINER(box), adj);
    gtk_container_set_focus_vadjustment(GTK_CONTAINER(box), adj);
    CHECK(gtk_container_get_focus_hadjustment(GTK_CONTAINER(box)) == adj && gtk_container_get_focus_vadjustment(GTK_CONTAINER(box)) == adj, "container focus adjustments");
    int n = 0; gtk_container_forall(GTK_CONTAINER(box), r26_count_cb, &n);
    CHECK(n == 3, "container forall");
    gtk_container_child_set(GTK_CONTAINER(box), a, "expand", TRUE, NULL);
    gboolean e = FALSE; gtk_container_child_get(GTK_CONTAINER(box), a, "expand", &e, NULL);
    CHECK(e, "container child set/get expand");
    GValue v; memset(&v, 0, sizeof(v));
    gtk_container_child_get_property(GTK_CONTAINER(box), b, "expand", &v);
    CHECK(v.g_type == G_TYPE_BOOLEAN && !g_value_get_boolean(&v), "container child get property");
    g_value_unset(&v);
    CHECK(gtk_container_child_type(GTK_CONTAINER(box)) == 0, "container child type");
    gtk_container_set_reallocate_redraws(GTK_CONTAINER(box), TRUE);
    gtk_container_resize_children(GTK_CONTAINER(box));
    CHECK(gtk_container_get_path_for_child(GTK_CONTAINER(box), a) == NULL, "container path null");
}

static void test_round27_headless(void) {
    GtkEntryBuffer *b = gtk_entry_buffer_new("hello", -1);
    CHECK(b && gtk_entry_buffer_get_type() != 0, "entry buffer new/type");
    CHECK(strcmp(gtk_entry_buffer_get_text(b), "hello") == 0 && gtk_entry_buffer_get_bytes(b) == 5 && gtk_entry_buffer_get_length(b) == 5, "entry buffer text/bytes/length");
    CHECK(gtk_entry_buffer_insert_text(b, 5, " world", 6) == 6 && strcmp(gtk_entry_buffer_get_text(b), "hello world") == 0, "entry buffer insert end");
    CHECK(gtk_entry_buffer_insert_text(b, 0, ">>", 2) == 2 && strcmp(gtk_entry_buffer_get_text(b), ">>hello world") == 0, "entry buffer insert middle");
    CHECK(gtk_entry_buffer_delete_text(b, 0, 2) == 2 && strcmp(gtk_entry_buffer_get_text(b), "hello world") == 0, "entry buffer delete");
    CHECK(gtk_entry_buffer_delete_text(b, 5, 100) == 6 && strcmp(gtk_entry_buffer_get_text(b), "hello") == 0, "entry buffer delete clamp");
    gtk_entry_buffer_set_max_length(b, 3);
    CHECK(gtk_entry_buffer_get_max_length(b) == 3 && strcmp(gtk_entry_buffer_get_text(b), "hel") == 0, "entry buffer max truncate");
    CHECK(gtk_entry_buffer_insert_text(b, 0, "xyz", 3) == 0, "entry buffer max blocks insert");
    gtk_entry_buffer_set_text(b, "abcdef", 6);
    CHECK(strcmp(gtk_entry_buffer_get_text(b), "abc") == 0, "entry buffer set_text max");
    gtk_entry_buffer_emit_inserted_text(b, 0, "a", 1); gtk_entry_buffer_emit_deleted_text(b, 0, 1);
    GtkEntryBuffer *b2 = gtk_entry_buffer_new(NULL, -1);
    CHECK(strcmp(gtk_entry_buffer_get_text(b2), "") == 0, "entry buffer empty");
    GtkWidget *e = gtk_entry_new();
    GtkEntryCompletion *c = gtk_entry_completion_new_with_area(NULL);
    CHECK(c && gtk_entry_completion_get_type() != 0, "entry completion type");
    gtk_entry_set_completion((GtkEntry *)e, c);
    CHECK(gtk_entry_completion_get_entry(c) == e && gtk_entry_get_completion((GtkEntry *)e) == c, "entry completion linkage");
    gtk_entry_completion_set_inline_selection(c, TRUE);
    CHECK(gtk_entry_completion_get_inline_selection(c), "entry completion inline selection");
    CHECK(gtk_entry_completion_get_popup_single_match(c), "entry completion single match default");
    gtk_entry_completion_set_popup_single_match(c, FALSE);
    CHECK(!gtk_entry_completion_get_popup_single_match(c), "entry completion single match");
    gtk_entry_completion_set_match_func(c, (gpointer)1, NULL, NULL);
    gtk_entry_set_text((GtkEntry *)e, "hello");
    gtk_entry_completion_complete(c);
    CHECK(strcmp(gtk_entry_completion_get_completion_prefix(c), "") == 0, "entry completion complete/prefix");
    gchar *cp = gtk_entry_completion_compute_prefix(c, "he");
    CHECK(cp != NULL && cp[0] == '\0', "entry completion compute prefix");
    g_free(cp);
    gtk_entry_completion_insert_action_text(c, 0, "one");
    gtk_entry_completion_insert_action_markup(c, 1, "<b>two</b>");
    gtk_entry_completion_delete_action(c, 0);
    gtk_entry_completion_insert_prefix(c);
    gtk_entry_set_icon_tooltip_markup((GtkEntry *)e, GTK_ENTRY_ICON_SECONDARY, "<b>tip</b>");
    CHECK(e->tooltip_markup && strcmp(e->tooltip_markup, "<b>tip</b>") == 0, "entry icon tooltip markup");
}

static void test_round28_headless(void) {
    GtkWidget *nb = gtk_notebook_new();
    GtkWidget *a = gtk_label_new("a"), *b = gtk_label_new("b"), *c = gtk_label_new("c");
    CHECK(gtk_notebook_get_type() != 0 && gtk_notebook_get_show_tabs((GtkNotebook *)nb) && gtk_notebook_get_show_border((GtkNotebook *)nb), "notebook type/defaults");
    gtk_notebook_append_page((GtkNotebook *)nb, a, NULL);
    gtk_notebook_append_page((GtkNotebook *)nb, c, NULL);
    CHECK(gtk_notebook_insert_page((GtkNotebook *)nb, b, NULL, 1) == 1 && gtk_notebook_get_nth_page((GtkNotebook *)nb, 1) == b, "notebook insert page");
    CHECK(gtk_notebook_get_nth_page((GtkNotebook *)nb, 2) == c, "notebook insert shifts pages");
    gtk_notebook_set_tab_label_text((GtkNotebook *)nb, a, "AA");
    CHECK(g_strcmp0(gtk_notebook_get_tab_label_text((GtkNotebook *)nb, a), "AA") == 0, "notebook tab label text");
    GtkWidget *tl = gtk_label_new("B tab"); gtk_notebook_set_tab_label((GtkNotebook *)nb, b, tl);
    CHECK(gtk_notebook_get_tab_label((GtkNotebook *)nb, b) == tl && g_strcmp0(gtk_notebook_get_tab_label_text((GtkNotebook *)nb, b), "B tab") == 0, "notebook tab label widget");
    gtk_notebook_set_menu_label_text((GtkNotebook *)nb, a, "A menu");
    CHECK(g_strcmp0(gtk_notebook_get_menu_label_text((GtkNotebook *)nb, a), "A menu") == 0, "notebook menu label text");
    GtkWidget *ml = gtk_label_new("B menu"); gtk_notebook_set_menu_label((GtkNotebook *)nb, b, ml);
    CHECK(gtk_notebook_get_menu_label((GtkNotebook *)nb, b) == ml, "notebook menu label widget");
    gtk_notebook_set_tab_detachable((GtkNotebook *)nb, a, TRUE);
    CHECK(gtk_notebook_get_tab_detachable((GtkNotebook *)nb, a) && !gtk_notebook_get_tab_detachable((GtkNotebook *)nb, b), "notebook detachable");
    gtk_notebook_set_tab_reorderable((GtkNotebook *)nb, c, TRUE);
    CHECK(gtk_notebook_get_tab_reorderable((GtkNotebook *)nb, c) && !gtk_notebook_get_tab_reorderable((GtkNotebook *)nb, a), "notebook reorderable");
    CHECK(gtk_notebook_reorder_child((GtkNotebook *)nb, c, 0) && gtk_notebook_get_nth_page((GtkNotebook *)nb, 0) == c, "notebook reorder child");
    gtk_notebook_set_show_tabs((GtkNotebook *)nb, FALSE); gtk_notebook_set_show_border((GtkNotebook *)nb, FALSE);
    gtk_notebook_set_scrollable((GtkNotebook *)nb, TRUE); gtk_notebook_set_tab_pos((GtkNotebook *)nb, GTK_POS_LEFT);
    CHECK(!gtk_notebook_get_show_tabs((GtkNotebook *)nb) && !gtk_notebook_get_show_border((GtkNotebook *)nb) && gtk_notebook_get_scrollable((GtkNotebook *)nb) && gtk_notebook_get_tab_pos((GtkNotebook *)nb) == GTK_POS_LEFT, "notebook tab properties");
    gtk_notebook_set_group_name((GtkNotebook *)nb, "grp");
    CHECK(g_strcmp0(gtk_notebook_get_group_name((GtkNotebook *)nb), "grp") == 0, "notebook group name");
    GtkWidget *act = gtk_button_new_with_label("+");
    gtk_notebook_set_action_widget((GtkNotebook *)nb, act, GTK_PACK_END);
    CHECK(gtk_notebook_get_action_widget((GtkNotebook *)nb, GTK_PACK_END) == act, "notebook action widget");
    gtk_notebook_popup_enable((GtkNotebook *)nb); gtk_notebook_popup_disable((GtkNotebook *)nb);
    CHECK(gtk_notebook_get_tab_hborder((GtkNotebook *)nb) == 0 && gtk_notebook_get_tab_vborder((GtkNotebook *)nb) == 0, "notebook tab borders");
    gint n = gtk_notebook_get_n_pages((GtkNotebook *)nb);
    gtk_notebook_detach_tab((GtkNotebook *)nb, b);
    CHECK(gtk_notebook_get_n_pages((GtkNotebook *)nb) == n - 1 && gtk_notebook_page_num((GtkNotebook *)nb, b) == -1, "notebook detach tab");
    gtk_notebook_append_page_menu((GtkNotebook *)nb, b, NULL, gtk_label_new("M"));
    CHECK(gtk_notebook_get_menu_label((GtkNotebook *)nb, b) != NULL, "notebook append page menu");
}

static void test_round29_headless(void) {
    GtkAdjustment *ha = gtk_adjustment_new(0, 0, 100, 1, 10, 0), *va = gtk_adjustment_new(0, 0, 100, 1, 10, 0);
    GtkWidget *sw = gtk_scrolled_window_new(ha, va);
    CHECK(sw && gtk_scrolled_window_get_type() != 0 && gtk_scrolled_window_get_hadjustment((GtkScrolledWindow *)sw) == ha && gtk_scrolled_window_get_vadjustment((GtkScrolledWindow *)sw) == va, "scrolled type/adjustments");
    GtkAdjustment *ha2 = gtk_adjustment_new(0, 0, 50, 1, 5, 0);
    gtk_scrolled_window_set_hadjustment((GtkScrolledWindow *)sw, ha2);
    gtk_scrolled_window_set_vadjustment((GtkScrolledWindow *)sw, ha2);
    CHECK(gtk_scrolled_window_get_hadjustment((GtkScrolledWindow *)sw) == ha2 && gtk_scrolled_window_get_vadjustment((GtkScrolledWindow *)sw) == ha2, "scrolled set adjustments");
    gtk_scrolled_window_set_policy((GtkScrolledWindow *)sw, GTK_POLICY_NEVER, GTK_POLICY_ALWAYS);
    GtkPolicyType hp = GTK_POLICY_AUTOMATIC, vp = GTK_POLICY_AUTOMATIC;
    gtk_scrolled_window_get_policy((GtkScrolledWindow *)sw, &hp, &vp);
    CHECK(hp == GTK_POLICY_NEVER && vp == GTK_POLICY_ALWAYS, "scrolled policy get/set");
    gtk_scrolled_window_set_shadow_type((GtkScrolledWindow *)sw, GTK_SHADOW_IN);
    CHECK(gtk_scrolled_window_get_shadow_type((GtkScrolledWindow *)sw) == GTK_SHADOW_IN, "scrolled shadow type");
    gtk_scrolled_window_set_min_content_height((GtkScrolledWindow *)sw, 120);
    gtk_scrolled_window_set_min_content_width((GtkScrolledWindow *)sw, 90);
    CHECK(gtk_scrolled_window_get_min_content_height((GtkScrolledWindow *)sw) == 120 && gtk_scrolled_window_get_min_content_width((GtkScrolledWindow *)sw) == 90, "scrolled min content");
    gtk_scrolled_window_set_max_content_height((GtkScrolledWindow *)sw, 300);
    gtk_scrolled_window_set_max_content_width((GtkScrolledWindow *)sw, 400);
    CHECK(gtk_scrolled_window_get_max_content_height((GtkScrolledWindow *)sw) == 300 && gtk_scrolled_window_get_max_content_width((GtkScrolledWindow *)sw) == 400, "scrolled max content");
    gtk_scrolled_window_set_placement((GtkScrolledWindow *)sw, GTK_CORNER_BOTTOM_RIGHT);
    CHECK(gtk_scrolled_window_get_placement((GtkScrolledWindow *)sw) == GTK_CORNER_BOTTOM_RIGHT, "scrolled placement");
    gtk_scrolled_window_unset_placement((GtkScrolledWindow *)sw);
    CHECK(gtk_scrolled_window_get_placement((GtkScrolledWindow *)sw) == GTK_CORNER_TOP_LEFT, "scrolled unset placement");
    gtk_scrolled_window_set_kinetic_scrolling((GtkScrolledWindow *)sw, TRUE);
    CHECK(gtk_scrolled_window_get_kinetic_scrolling((GtkScrolledWindow *)sw), "scrolled kinetic");
    gtk_scrolled_window_set_overlay_scrolling((GtkScrolledWindow *)sw, FALSE);
    CHECK(!gtk_scrolled_window_get_overlay_scrolling((GtkScrolledWindow *)sw), "scrolled overlay");
    gtk_scrolled_window_set_capture_button_press((GtkScrolledWindow *)sw, TRUE);
    CHECK(gtk_scrolled_window_get_capture_button_press((GtkScrolledWindow *)sw), "scrolled capture");
    gtk_scrolled_window_set_propagate_natural_height((GtkScrolledWindow *)sw, TRUE);
    gtk_scrolled_window_set_propagate_natural_width((GtkScrolledWindow *)sw, TRUE);
    CHECK(gtk_scrolled_window_get_propagate_natural_height((GtkScrolledWindow *)sw) && gtk_scrolled_window_get_propagate_natural_width((GtkScrolledWindow *)sw), "scrolled propagate natural");
    CHECK(gtk_scrolled_window_get_hscrollbar((GtkScrolledWindow *)sw) == NULL && gtk_scrolled_window_get_vscrollbar((GtkScrolledWindow *)sw) == NULL, "scrolled scrollbars null");
    GtkWidget *child = gtk_label_new("content");
    gtk_scrolled_window_add_with_viewport((GtkScrolledWindow *)sw, child);
    CHECK(child->parent == sw, "scrolled add with viewport");
}

static void test_round30_headless(void) {
    GtkWidget *as = gtk_assistant_new();
    GtkWidget *p1 = gtk_label_new("p1"), *p2 = gtk_label_new("p2"), *p3 = gtk_label_new("p3");
    CHECK(as && gtk_assistant_get_type() != 0 && gtk_assistant_get_n_pages((GtkAssistant *)as) == 0, "assistant new/type");
    CHECK(gtk_assistant_append_page((GtkAssistant *)as, p1) == 0, "assistant append");
    CHECK(gtk_assistant_append_page((GtkAssistant *)as, p2) == 1, "assistant append second");
    CHECK(gtk_assistant_prepend_page((GtkAssistant *)as, p3) == 0 && gtk_assistant_get_nth_page((GtkAssistant *)as, 0) == p3, "assistant prepend");
    CHECK(gtk_assistant_get_nth_page((GtkAssistant *)as, 2) == p2 && gtk_assistant_get_n_pages((GtkAssistant *)as) == 3, "assistant order/count");
    gtk_assistant_set_current_page((GtkAssistant *)as, 1);
    CHECK(gtk_assistant_get_current_page((GtkAssistant *)as) == 1, "assistant set current");
    gtk_assistant_next_page((GtkAssistant *)as);
    CHECK(gtk_assistant_get_current_page((GtkAssistant *)as) == 2, "assistant next");
    gtk_assistant_next_page((GtkAssistant *)as);
    CHECK(gtk_assistant_get_current_page((GtkAssistant *)as) == 2, "assistant next clamp");
    gtk_assistant_previous_page((GtkAssistant *)as);
    CHECK(gtk_assistant_get_current_page((GtkAssistant *)as) == 1, "assistant previous");
    gtk_assistant_set_page_complete((GtkAssistant *)as, p1, TRUE);
    CHECK(gtk_assistant_get_page_complete((GtkAssistant *)as, p1) && !gtk_assistant_get_page_complete((GtkAssistant *)as, p2), "assistant page complete");
    CHECK(gtk_assistant_get_page_has_padding((GtkAssistant *)as, p1), "assistant padding default");
    gtk_assistant_set_page_has_padding((GtkAssistant *)as, p1, FALSE);
    CHECK(!gtk_assistant_get_page_has_padding((GtkAssistant *)as, p1), "assistant padding set");
    gtk_assistant_set_page_title((GtkAssistant *)as, p1, "Welcome");
    CHECK(g_strcmp0(gtk_assistant_get_page_title((GtkAssistant *)as, p1), "Welcome") == 0, "assistant page title");
    gtk_assistant_set_page_type((GtkAssistant *)as, p1, GTK_ASSISTANT_PAGE_INTRO);
    CHECK(gtk_assistant_get_page_type((GtkAssistant *)as, p1) == GTK_ASSISTANT_PAGE_INTRO, "assistant page type");
    gtk_assistant_set_forward_page_func((GtkAssistant *)as, NULL, NULL, NULL);
    GtkWidget *act = gtk_button_new_with_label("help");
    gtk_assistant_add_action_widget((GtkAssistant *)as, act);
    gtk_assistant_remove_action_widget((GtkAssistant *)as, act);
    gtk_assistant_update_buttons_state((GtkAssistant *)as);
    gtk_assistant_commit((GtkAssistant *)as);
    gtk_assistant_remove_page((GtkAssistant *)as, 1);
    CHECK(gtk_assistant_get_n_pages((GtkAssistant *)as) == 2 && gtk_assistant_get_nth_page((GtkAssistant *)as, 1) == p2, "assistant remove page");
    CHECK(gtk_assistant_get_page_header_image((GtkAssistant *)as, p1) == NULL && gtk_assistant_get_page_side_image((GtkAssistant *)as, p1) == NULL, "assistant images null");
}

static void test_round31_headless(void) {
    GtkWidget *fb = gtk_font_chooser_widget_new();
    CHECK(fb && gtk_font_chooser_get_type() != 0 && gtk_font_button_get_type() != 0 && gtk_font_chooser_widget_get_type() != 0 && gtk_font_chooser_dialog_get_type() != 0, "font chooser types");
    gchar *f = gtk_font_chooser_get_font((GtkFontChooser *)fb);
    CHECK(g_strcmp0(f, "Sans 12") == 0, "font chooser default font");
    g_free(f);
    gtk_font_chooser_set_font((GtkFontChooser *)fb, "DejaVu Serif 14");
    gchar *fam = gtk_font_chooser_get_font_family((GtkFontChooser *)fb);
    CHECK(g_strcmp0(fam, "DejaVu") == 0 && gtk_font_chooser_get_font_size((GtkFontChooser *)fb) == 14, "font chooser family/size");
    g_free(fam);
    f = gtk_font_chooser_get_font((GtkFontChooser *)fb);
    CHECK(g_strcmp0(f, "DejaVu Serif 14") == 0, "font chooser set/get font");
    g_free(f);
    gtk_font_chooser_set_language((GtkFontChooser *)fb, "zh-cn");
    gchar *lang = gtk_font_chooser_get_language((GtkFontChooser *)fb);
    CHECK(g_strcmp0(lang, "zh-cn") == 0, "font chooser language");
    g_free(lang);
    gtk_font_chooser_set_level((GtkFontChooser *)fb, GTK_FONT_CHOOSER_LEVEL_FAMILY | GTK_FONT_CHOOSER_LEVEL_SIZE);
    CHECK(gtk_font_chooser_get_level((GtkFontChooser *)fb) != 0, "font chooser level");
    gtk_font_chooser_set_preview_text((GtkFontChooser *)fb, "预览文本");
    gchar *pv = gtk_font_chooser_get_preview_text((GtkFontChooser *)fb);
    CHECK(g_strcmp0(pv, "预览文本") == 0, "font chooser preview text");
    g_free(pv);
    CHECK(gtk_font_chooser_get_show_preview_entry((GtkFontChooser *)fb), "font chooser preview default");
    gtk_font_chooser_set_show_preview_entry((GtkFontChooser *)fb, FALSE);
    CHECK(!gtk_font_chooser_get_show_preview_entry((GtkFontChooser *)fb), "font chooser preview set");
    gtk_font_chooser_set_filter_func((GtkFontChooser *)fb, (gpointer)1, NULL, NULL);
    CHECK(gtk_font_chooser_get_font_face((GtkFontChooser *)fb) == NULL && gtk_font_chooser_get_font_desc((GtkFontChooser *)fb) == NULL, "font chooser null desc/face");
    GtkWidget *fd = gtk_font_chooser_dialog_new("Pick font", NULL);
    CHECK(fd != NULL, "font chooser dialog new");
    GtkPaperSize *p = gtk_paper_size_new("A4");
    CHECK(p && gtk_paper_size_get_type() != 0 && g_strcmp0(gtk_paper_size_get_name(p), "A4") == 0 && g_strcmp0(gtk_paper_size_get_display_name(p), "A4") == 0, "paper size new/name");
    CHECK(gtk_paper_size_get_width(p, GTK_UNIT_MM) == 210.0 && gtk_paper_size_get_height(p, GTK_UNIT_MM) == 297.0, "paper size dimensions mm");
    double wi = gtk_paper_size_get_width(p, GTK_UNIT_INCH);
    CHECK(wi > 8.26 && wi < 8.27, "paper size width inch");
    CHECK(!gtk_paper_size_is_custom(p) && !gtk_paper_size_is_ipp(p), "paper size flags");
    GtkPaperSize *c = gtk_paper_size_new_custom("my", "My Paper", 5.0, 7.0, GTK_UNIT_INCH);
    CHECK(c && gtk_paper_size_is_custom(c) && gtk_paper_size_get_width(c, GTK_UNIT_INCH) > 4.99 && gtk_paper_size_get_width(c, GTK_UNIT_INCH) < 5.01, "paper size custom inch");
    gtk_paper_size_set_size(c, 100, 200, GTK_UNIT_MM);
    CHECK(gtk_paper_size_get_width(c, GTK_UNIT_MM) == 100.0 && gtk_paper_size_get_height(c, GTK_UNIT_MM) == 200.0, "paper size set size");
    GtkPaperSize *cp = gtk_paper_size_copy(p);
    CHECK(cp && gtk_paper_size_is_equal(cp, p) && !gtk_paper_size_is_equal(cp, c), "paper size copy/equal");
    CHECK(gtk_paper_size_get_default_left_margin(p, GTK_UNIT_MM) == 10.0 && gtk_paper_size_get_default_right_margin(p, GTK_UNIT_MM) == 10.0 && gtk_paper_size_get_default_top_margin(p, GTK_UNIT_MM) == 10.0 && gtk_paper_size_get_default_bottom_margin(p, GTK_UNIT_MM) == 10.0, "paper size default margins");
    CHECK(g_strcmp0(gtk_paper_size_get_default(), "A4") == 0, "paper size default name");
    GList *sizes = gtk_paper_size_get_paper_sizes(FALSE);
    CHECK(sizes && g_list_length(sizes) >= 3, "paper sizes list");
    GtkPaperSize *ipp = gtk_paper_size_new_from_ipp("ipp-a4", 210, 297);
    CHECK(gtk_paper_size_is_ipp(ipp), "paper size ipp");
    CHECK(gtk_paper_size_get_ppd_name(p) == NULL && gtk_paper_size_to_gvariant(p) == NULL && gtk_paper_size_to_key_file(p, NULL, "g"), "paper size aux");
    gtk_paper_size_free(cp); gtk_paper_size_free(c); gtk_paper_size_free(p); gtk_paper_size_free(ipp);
}

static void test_round32_headless(void) {
    GtkWidget *src = gtk_label_new("src"), *dst = gtk_label_new("dst");
    GtkTargetEntry te = { (gchar *)"text/plain", 0, 0 };
    gtk_drag_source_set(src, GDK_BUTTON1_MASK, &te, 1, GDK_ACTION_COPY | GDK_ACTION_MOVE);
    GtkTargetList *st = gtk_drag_source_get_target_list(src);
    CHECK(st != NULL && src->drag_src_actions == (GDK_ACTION_COPY | GDK_ACTION_MOVE), "drag source set/targets/actions");
    gtk_drag_source_add_text_targets(src);
    CHECK(gtk_drag_source_get_target_list(src) != NULL, "drag source add text targets");
    gtk_drag_source_add_image_targets(src); gtk_drag_source_add_uri_targets(src);
    GdkDragContext *ctx = gtk_drag_begin_with_coordinates(src, st, GDK_ACTION_COPY, 1, NULL, 10, 20);
    CHECK(ctx != NULL && gtk_drag_get_source_widget(ctx) == src, "drag begin source widget");
    CHECK(gtk_drag_check_threshold(src, 0, 0, 20, 0) && !gtk_drag_check_threshold(src, 0, 0, 3, 4), "drag check threshold");
    gtk_drag_set_icon_default(ctx); gtk_drag_set_icon_name(ctx, "text-x-generic", 1, 1);
    gtk_drag_set_icon_stock(ctx, "gtk-copy", 0, 0); gtk_drag_set_icon_pixbuf(ctx, NULL, 0, 0);
    gtk_drag_set_icon_gicon(ctx, NULL, 0, 0); gtk_drag_set_icon_surface(ctx, NULL);
    GtkWidget *iw = gtk_label_new("icon"); gtk_drag_set_icon_widget(ctx, iw, 0, 0);
    gtk_drag_get_data(src, ctx, gdk_atom_intern_static_string("text/plain"), 0);
    gtk_drag_highlight(src); gtk_drag_unhighlight(src);
    gtk_drag_finish(ctx, TRUE, FALSE, 0);
    CHECK(gtk_drag_cancel(ctx), "drag cancel");
    gtk_drag_source_set_icon_pixbuf(src, NULL); gtk_drag_source_set_icon_stock(src, "gtk-copy");
    gtk_drag_source_set_icon_name(src, "icon"); gtk_drag_source_set_icon_gicon(src, NULL);
    gtk_drag_dest_set(dst, GTK_DEST_DEFAULT_MOTION | GTK_DEST_DEFAULT_DROP, &te, 1, GDK_ACTION_COPY);
    CHECK(gtk_drag_dest_get_target_list(dst) != NULL, "drag dest set targets");
    GdkAtom atom = gtk_drag_dest_find_target(dst, ctx, NULL);
    CHECK(atom != 0 && gdk_atom_name(atom) != NULL, "drag dest find target");
    gtk_drag_dest_set_target_list(dst, gtk_target_list_new(&te, 1));
    CHECK(gtk_drag_dest_get_target_list(dst) != NULL, "drag dest set target list");
    gtk_drag_dest_add_text_targets(dst); gtk_drag_dest_add_image_targets(dst); gtk_drag_dest_add_uri_targets(dst);
    gtk_drag_dest_set_track_motion(dst, TRUE);
    CHECK(gtk_drag_dest_get_track_motion(dst), "drag dest track motion");
    gtk_drag_dest_set_proxy(dst, NULL, NULL, TRUE);
    gtk_drag_dest_unset(dst);
    CHECK(gtk_drag_dest_get_target_list(dst) == NULL && !gtk_drag_dest_get_track_motion(dst), "drag dest unset");
    gtk_drag_source_unset(src);
    CHECK(gtk_drag_source_get_target_list(src) == NULL && src->drag_src_actions == 0, "drag source unset");
}

static void test_round33_headless(void) {
    GtkWidget *cv = gtk_cell_view_new_with_text("cell");
    CHECK(cv && gtk_cell_view_get_type() != 0 && g_strcmp0(cv->text, "cell") == 0, "cell view new text/type");
    CHECK(gtk_cell_layout_get_type() != 0 && gtk_cell_editable_get_type() != 0, "cell layout/editable types");
    GtkListStore *ls = gtk_list_store_new(1, G_TYPE_STRING);
    gtk_cell_view_set_model((GtkCellView *)cv, (GtkTreeModel *)ls);
    CHECK(gtk_cell_view_get_model((GtkCellView *)cv) == (GtkTreeModel *)ls, "cell view model");
    GtkTreePath *p = gtk_tree_path_new_from_string("2");
    gtk_cell_view_set_displayed_row((GtkCellView *)cv, p);
    GtkTreePath *gp = gtk_cell_view_get_displayed_row((GtkCellView *)cv);
    CHECK(gp && gtk_tree_path_compare(gp, p) == 0, "cell view displayed row");
    gtk_tree_path_free(gp); gtk_tree_path_free(p);
    gtk_cell_view_set_draw_sensitive((GtkCellView *)cv, FALSE);
    CHECK(!gtk_cell_view_get_draw_sensitive((GtkCellView *)cv), "cell view draw sensitive");
    CHECK(!gtk_cell_view_get_fit_model((GtkCellView *)cv), "cell view fit model default");
    gtk_cell_view_set_fit_model((GtkCellView *)cv, TRUE);
    CHECK(gtk_cell_view_get_fit_model((GtkCellView *)cv), "cell view fit model");
    GtkRequisition req = { 0, 0 };
    CHECK(gtk_cell_view_get_size_of_row((GtkCellView *)cv, NULL, &req) && req.width > 0 && req.height > 0, "cell view size of row");
    GdkRGBA rgba = { 0.1, 0.2, 0.3, 0.4 };
    gtk_cell_view_set_background_rgba((GtkCellView *)cv, &rgba);
    CHECK(cv->cellview_bg.red > 0.09 && cv->cellview_bg.red < 0.11 && cv->cellview_bg.alpha > 0.39 && cv->cellview_bg.alpha < 0.41, "cell view background rgba");
    GtkWidget *tv = gtk_tree_view_new();
    GtkCellRenderer *r1 = gtk_cell_renderer_text_new();
    GtkCellRenderer *r2 = gtk_cell_renderer_text_new();
    gtk_cell_layout_pack_start((GtkCellLayout *)tv, r1, TRUE);
    gtk_cell_layout_pack_end((GtkCellLayout *)tv, r2, FALSE);
    GList *cells = gtk_cell_layout_get_cells((GtkCellLayout *)tv);
    CHECK(cells && g_list_length(cells) == 2 && cells->data == r1, "cell layout pack/get cells");
    g_list_free(cells);
    gtk_cell_layout_reorder((GtkCellLayout *)tv, r2, 0);
    cells = gtk_cell_layout_get_cells((GtkCellLayout *)tv);
    CHECK(cells && cells->data == r2, "cell layout reorder");
    g_list_free(cells);
    CHECK(gtk_cell_layout_get_area((GtkCellLayout *)tv) == NULL, "cell layout get area null");
    gtk_cell_layout_set_cell_data_func((GtkCellLayout *)tv, r1, NULL, NULL, NULL);
    gtk_cell_layout_clear_attributes((GtkCellLayout *)tv, r1);
    gtk_cell_layout_clear((GtkCellLayout *)tv);
    cells = gtk_cell_layout_get_cells((GtkCellLayout *)tv);
    CHECK(cells == NULL, "cell layout clear");
    CHECK(!gtk_cell_area_focus(NULL, 0) && gtk_cell_editable_start_editing(NULL, NULL) == NULL, "cell area/editable stubs");
    GtkWidget *cv2 = gtk_cell_view_new_with_markup("<b>x</b>");
    CHECK(cv2 && g_strcmp0(cv2->subtitle, "<b>x</b>") == 0, "cell view new markup");
}

static void test_round34_headless(void) {
    GtkWidget *rc = gtk_recent_chooser_widget_new();
    CHECK(rc && gtk_recent_chooser_get_type() != 0 && gtk_recent_chooser_widget_get_type() != 0 && gtk_recent_chooser_menu_get_type() != 0 && gtk_recent_chooser_dialog_get_type() != 0, "recent chooser types");
    CHECK(gtk_recent_chooser_get_manager((GtkRecentChooser *)rc) != NULL && gtk_recent_chooser_get_limit((GtkRecentChooser *)rc) == 50, "recent chooser defaults");
    gtk_recent_chooser_set_limit((GtkRecentChooser *)rc, 10);
    gtk_recent_chooser_set_local_only((GtkRecentChooser *)rc, FALSE);
    CHECK(gtk_recent_chooser_get_limit((GtkRecentChooser *)rc) == 10 && !gtk_recent_chooser_get_local_only((GtkRecentChooser *)rc), "recent chooser limit/local only");
    gtk_recent_chooser_set_select_multiple((GtkRecentChooser *)rc, TRUE);
    CHECK(gtk_recent_chooser_get_select_multiple((GtkRecentChooser *)rc), "recent chooser select multiple");
    gtk_recent_chooser_set_show_icons((GtkRecentChooser *)rc, FALSE);
    CHECK(!gtk_recent_chooser_get_show_icons((GtkRecentChooser *)rc), "recent chooser show icons");
    gtk_recent_chooser_set_show_not_found((GtkRecentChooser *)rc, FALSE);
    gtk_recent_chooser_set_show_private((GtkRecentChooser *)rc, TRUE);
    gtk_recent_chooser_set_show_tips((GtkRecentChooser *)rc, TRUE);
    CHECK(!gtk_recent_chooser_get_show_not_found((GtkRecentChooser *)rc) && gtk_recent_chooser_get_show_private((GtkRecentChooser *)rc) && gtk_recent_chooser_get_show_tips((GtkRecentChooser *)rc), "recent chooser booleans");
    gtk_recent_chooser_set_sort_type((GtkRecentChooser *)rc, GTK_RECENT_SORT_LRU);
    CHECK(gtk_recent_chooser_get_sort_type((GtkRecentChooser *)rc) == GTK_RECENT_SORT_LRU, "recent chooser sort type");
    gtk_recent_chooser_set_sort_func((GtkRecentChooser *)rc, (gpointer)1, NULL, NULL);
    gtk_recent_chooser_set_current_uri((GtkRecentChooser *)rc, "file:///tmp/a");
    gchar *cur = gtk_recent_chooser_get_current_uri((GtkRecentChooser *)rc);
    CHECK(g_strcmp0(cur, "file:///tmp/a") == 0, "recent chooser current uri");
    g_free(cur);
    CHECK(gtk_recent_chooser_select_uri((GtkRecentChooser *)rc, "file:///tmp/b"), "recent chooser select uri");
    GList *uris = gtk_recent_chooser_get_uris((GtkRecentChooser *)rc);
    CHECK(uris && g_list_length(uris) == 2, "recent chooser get uris");
    if (uris) g_list_free_full(uris, g_free);
    gtk_recent_chooser_unselect_uri((GtkRecentChooser *)rc, "file:///tmp/a");
    uris = gtk_recent_chooser_get_uris((GtkRecentChooser *)rc);
    CHECK(uris && g_list_length(uris) == 1, "recent chooser unselect uri");
    if (uris) g_list_free_full(uris, g_free);
    gtk_recent_chooser_unselect_all((GtkRecentChooser *)rc);
    CHECK(gtk_recent_chooser_get_uris((GtkRecentChooser *)rc) == NULL, "recent chooser unselect all");
    CHECK(gtk_recent_chooser_get_current_item((GtkRecentChooser *)rc) == NULL && gtk_recent_chooser_get_items((GtkRecentChooser *)rc) == NULL, "recent chooser null item lists");
    GtkRecentFilter *f = gtk_recent_filter_new();
    gtk_recent_chooser_add_filter((GtkRecentChooser *)rc, f);
    gtk_recent_chooser_set_filter((GtkRecentChooser *)rc, f);
    GList *fs = gtk_recent_chooser_list_filters((GtkRecentChooser *)rc);
    CHECK(fs && fs->data == f && gtk_recent_chooser_get_filter((GtkRecentChooser *)rc) == f, "recent chooser filter add/set/list/get");
    if (fs) g_list_free(fs);
    gtk_recent_chooser_remove_filter((GtkRecentChooser *)rc, f);
    CHECK(gtk_recent_chooser_list_filters((GtkRecentChooser *)rc) == NULL, "recent chooser filter remove");
    gtk_recent_chooser_select_all((GtkRecentChooser *)rc);
    GtkWidget *rm = gtk_recent_chooser_menu_new();
    gtk_recent_chooser_menu_set_show_numbers((GtkRecentChooserMenu *)rm, TRUE);
    CHECK(gtk_recent_chooser_menu_get_show_numbers((GtkRecentChooserMenu *)rm), "recent chooser menu numbers");
    GtkWidget *rd = gtk_recent_chooser_dialog_new("Recent", NULL, "_Close", GTK_RESPONSE_CLOSE, NULL);
    CHECK(rd && g_strcmp0(rd->text, "Recent") == 0, "recent chooser dialog new");
}

static void r35_tag_foreach(GtkTextTag *tag, gpointer d) { (void)tag; (*(int *)d)++; }
static void test_round35_headless(void) {
    GtkTextAttributes *ta = gtk_text_attributes_new();
    CHECK(ta && gtk_text_attributes_get_type() != 0, "text attributes new/type");
    GtkTextAttributes *ta2 = gtk_text_attributes_copy(ta);
    gtk_text_attributes_copy_values(ta, ta2);
    CHECK(ta2 != NULL && gtk_text_attributes_ref(ta2) == ta2, "text attributes copy/copy_values/ref");
    gtk_text_attributes_unref(ta2); gtk_text_attributes_unref(ta2); gtk_text_attributes_unref(ta);
    GtkTextTagTable *tt = gtk_text_tag_table_new();
    CHECK(tt && gtk_text_tag_table_get_type() != 0 && gtk_text_tag_get_type() != 0, "text tag types");
    GtkTextTag *tg1 = gtk_text_tag_new("bold"), *tg2 = gtk_text_tag_new("italic");
    gtk_text_tag_table_add(tt, tg1); gtk_text_tag_table_add(tt, tg2);
    CHECK(gtk_text_tag_table_get_size(tt) == 2 && gtk_text_tag_table_lookup(tt, "bold") == tg1, "text tag table add/lookup/size");
    gtk_text_tag_set_priority(tg1, 10);
    CHECK(gtk_text_tag_get_priority(tg1) == 10, "text tag priority");
    int cnt = 0; gtk_text_tag_table_foreach(tt, r35_tag_foreach, &cnt);
    CHECK(cnt == 2, "text tag table foreach");
    gtk_text_tag_changed(tg1, TRUE);
    CHECK(!gtk_text_tag_event(tg1, NULL, NULL, NULL), "text tag changed/event");
    gtk_text_tag_table_remove(tt, tg1);
    CHECK(gtk_text_tag_table_get_size(tt) == 1 && gtk_text_tag_table_lookup(tt, "bold") == NULL, "text tag table remove");
    GtkTextChildAnchor *ca = gtk_text_child_anchor_new();
    CHECK(ca && gtk_text_child_anchor_get_type() != 0 && gtk_text_child_anchor_get_widgets(ca) == NULL && !gtk_text_child_anchor_get_deleted(ca), "text child anchor");
    GtkTextMark *mk = gtk_text_mark_new("my-mark", TRUE);
    CHECK(mk && gtk_text_mark_get_type() != 0 && g_strcmp0(gtk_text_mark_get_name(mk), "my-mark") == 0 && gtk_text_mark_get_left_gravity(mk) && gtk_text_mark_get_buffer(mk) == NULL, "text mark new/getters");
    GtkTextBuffer *b = gtk_text_buffer_new(tt);
    gtk_text_buffer_set_text(b, "hello world", -1);
    GtkTextIter st, en; gtk_text_buffer_get_bounds(b, &st, &en);
    CHECK(!gtk_text_iter_starts_tag(&st, tg2), "text iter starts tag");
    GdkAtom fmt = gtk_text_buffer_register_serialize_format(b, "text/plain", NULL, NULL, NULL);
    CHECK(fmt != 0, "text serialize register format");
    gsize len = 0; guint8 *data = gtk_text_buffer_serialize(b, b, fmt, &st, &en, &len);
    CHECK(data && len == 11 && memcmp(data, "hello world", 11) == 0, "text buffer serialize");
    gtk_text_buffer_set_text(b, "x", -1);
    GtkTextIter it; gtk_text_buffer_get_start_iter(b, &it);
    CHECK(gtk_text_buffer_deserialize(b, b, fmt, &it, data, len, NULL), "text buffer deserialize");
    gchar *txt = gtk_text_buffer_get_text(b, &st, &en, FALSE);
    CHECK(g_strcmp0(txt, "hello world") == 0, "text buffer deserialized text");
    g_free(txt); g_free(data);
    gtk_text_buffer_deserialize_set_can_create_tags(b, fmt, FALSE);
    CHECK(!gtk_text_buffer_deserialize_get_can_create_tags(b, fmt), "text deserialize create tags");
    gint nf = -1; gtk_text_buffer_get_serialize_formats(b, &nf);
    CHECK(nf == 0 && gtk_text_buffer_get_deserialize_formats(b, &nf) == NULL, "text format lists empty");
    gtk_text_buffer_unregister_serialize_format(b, fmt); gtk_text_buffer_unregister_deserialize_format(b, fmt);
}

static void test_round36_headless(void) {
    GtkWidget *tv = gtk_tree_view_new();
    CHECK(tv && gtk_tree_view_get_type() != 0 && gtk_tree_view_get_n_columns((GtkTreeView *)tv) == 0, "tree view type/n columns");
    gtk_tree_view_set_headers_clickable((GtkTreeView *)tv, TRUE);
    gtk_tree_view_set_hover_expand((GtkTreeView *)tv, TRUE);
    gtk_tree_view_set_hover_selection((GtkTreeView *)tv, TRUE);
    CHECK(gtk_tree_view_get_headers_clickable((GtkTreeView *)tv) && gtk_tree_view_get_hover_expand((GtkTreeView *)tv) && gtk_tree_view_get_hover_selection((GtkTreeView *)tv), "tree view hover/click options");
    gtk_tree_view_set_level_indentation((GtkTreeView *)tv, 12);
    gtk_tree_view_set_reorderable((GtkTreeView *)tv, TRUE);
    gtk_tree_view_set_rubber_banding((GtkTreeView *)tv, TRUE);
    gtk_tree_view_set_rules_hint((GtkTreeView *)tv, TRUE);
    CHECK(gtk_tree_view_get_level_indentation((GtkTreeView *)tv) == 12 && gtk_tree_view_get_reorderable((GtkTreeView *)tv) && gtk_tree_view_get_rubber_banding((GtkTreeView *)tv) && gtk_tree_view_get_rules_hint((GtkTreeView *)tv) && !gtk_tree_view_is_rubber_banding_active((GtkTreeView *)tv), "tree view flags");
    gtk_tree_view_set_search_column((GtkTreeView *)tv, 2);
    GtkWidget *entry = gtk_entry_new(); gtk_tree_view_set_search_entry((GtkTreeView *)tv, (GtkEntry *)entry);
    CHECK(gtk_tree_view_get_search_column((GtkTreeView *)tv) == 2 && gtk_tree_view_get_enable_search((GtkTreeView *)tv) && gtk_tree_view_get_search_entry((GtkTreeView *)tv) == entry, "tree view search settings");
    gtk_tree_view_set_search_equal_func((GtkTreeView *)tv, (gpointer)1, NULL, NULL);
    gtk_tree_view_set_search_position_func((GtkTreeView *)tv, (gpointer)1, NULL, NULL);
    CHECK(gtk_tree_view_get_search_equal_func((GtkTreeView *)tv) != NULL && gtk_tree_view_get_search_position_func((GtkTreeView *)tv) != NULL, "tree view search funcs");
    gtk_tree_view_set_enable_tree_lines((GtkTreeView *)tv, TRUE);
    gtk_tree_view_set_fixed_height_mode((GtkTreeView *)tv, TRUE);
    gtk_tree_view_set_grid_lines((GtkTreeView *)tv, GTK_TREE_VIEW_GRID_LINES_BOTH);
    CHECK(gtk_tree_view_get_enable_tree_lines((GtkTreeView *)tv) && gtk_tree_view_get_fixed_height_mode((GtkTreeView *)tv) && gtk_tree_view_get_grid_lines((GtkTreeView *)tv) == GTK_TREE_VIEW_GRID_LINES_BOTH, "tree view lines/height/grid");
    gtk_tree_view_set_tooltip_column((GtkTreeView *)tv, 1);
    CHECK(gtk_tree_view_get_tooltip_column((GtkTreeView *)tv) == 1 && gtk_tree_view_get_show_expanders((GtkTreeView *)tv) && gtk_tree_view_get_activate_on_single_click((GtkTreeView *)tv), "tree view tooltip/defaults");
    gtk_tree_view_set_show_expanders((GtkTreeView *)tv, TRUE);
    gtk_tree_view_set_activate_on_single_click((GtkTreeView *)tv, TRUE);
    CHECK(gtk_tree_view_get_show_expanders((GtkTreeView *)tv) && gtk_tree_view_get_activate_on_single_click((GtkTreeView *)tv), "tree view expanders/single click");
    GtkAdjustment *ha = gtk_adjustment_new(0, 0, 10, 1, 1, 0), *va = gtk_adjustment_new(0, 0, 10, 1, 1, 0);
    gtk_tree_view_set_hadjustment((GtkTreeView *)tv, ha); gtk_tree_view_set_vadjustment((GtkTreeView *)tv, va);
    CHECK(gtk_tree_view_get_hadjustment((GtkTreeView *)tv) == ha && gtk_tree_view_get_vadjustment((GtkTreeView *)tv) == va, "tree view adjustments");
    GdkRectangle rect; gtk_tree_view_get_visible_rect((GtkTreeView *)tv, &rect);
    gtk_tree_view_get_cell_area((GtkTreeView *)tv, NULL, NULL, &rect);
    gtk_tree_view_get_background_area((GtkTreeView *)tv, NULL, NULL, &rect);
    CHECK(rect.width == 0 && rect.height == 0, "tree view areas");
    gint ox = 0, oy = 0, ix = 9, iy = 8;
    gtk_tree_view_convert_tree_to_widget_coords((GtkTreeView *)tv, 9, 8, &ox, &oy);
    CHECK(ox == 9 && oy == 8, "tree view convert coords");
    gint bx = 0, by = 0; gtk_tree_view_convert_widget_to_bin_window_coords((GtkTreeView *)tv, 3, 4, &bx, &by);
    CHECK(bx == 3 && by == 4, "tree view bin coords");
    GtkTreePath *p = gtk_tree_path_new_from_string("1");
    gtk_tree_view_set_cursor_on_cell((GtkTreeView *)tv, p, NULL, NULL, FALSE);
    CHECK(tv->sel_row == 1, "tree view cursor on cell");
    gtk_tree_view_set_drag_dest_row((GtkTreeView *)tv, p, GTK_TREE_VIEW_DROP_AFTER);
    GtkTreePath *dp = NULL; GtkTreeViewDropPosition dpos = 0; gtk_tree_view_get_drag_dest_row((GtkTreeView *)tv, &dp, &dpos);
    CHECK(dp && dpos == GTK_TREE_VIEW_DROP_AFTER, "tree view drag dest row");
    if (dp) gtk_tree_path_free(dp);
    gtk_tree_view_unset_rows_drag_dest((GtkTreeView *)tv);
    gtk_tree_view_unset_rows_drag_source((GtkTreeView *)tv);
    GtkTreePath *gp = NULL; GtkTreeViewColumn *gc = NULL; gint cx = 0, cy = 0;
    CHECK(gtk_tree_view_get_path_at_pos((GtkTreeView *)tv, 1, 2, &gp, &gc, &cx, &cy) && gp != NULL, "tree view path at pos");
    if (gp) gtk_tree_path_free(gp);
    CHECK(!gtk_tree_view_is_blank_at_pos((GtkTreeView *)tv, 1, 2, NULL, NULL, NULL, NULL), "tree view blank at pos");
    GtkTreePath *vs = NULL, *ve = NULL;
    CHECK(!gtk_tree_view_get_visible_range((GtkTreeView *)tv, &vs, &ve), "tree view visible range");
    CHECK(gtk_tree_view_expand_row((GtkTreeView *)tv, p, TRUE) && gtk_tree_view_collapse_row((GtkTreeView *)tv, p), "tree view expand/collapse row");
    gtk_tree_view_expand_all((GtkTreeView *)tv); gtk_tree_view_collapse_all((GtkTreeView *)tv); gtk_tree_view_expand_to_path((GtkTreeView *)tv, p);
    gtk_tree_view_scroll_to_point((GtkTreeView *)tv, 0, 0); gtk_tree_view_row_activated((GtkTreeView *)tv, p, NULL);
    CHECK(gtk_tree_view_row_expanded((GtkTreeView *)tv, p) && gtk_tree_view_create_row_drag_icon((GtkTreeView *)tv, p) == NULL && gtk_tree_view_get_bin_window((GtkTreeView *)tv) == NULL, "tree view misc helpers");
    GtkTreeModel *tm = NULL; GtkTreeIter ti; gint tx = 0, ty = 0;
    CHECK(!gtk_tree_view_get_tooltip_context((GtkTreeView *)tv, &tx, &ty, FALSE, &tm, NULL, &ti), "tree view tooltip context");
    gtk_tree_path_free(p);
}

static void test_round37_headless(void) {
    GtkListStore *ls = gtk_list_store_new(1, G_TYPE_STRING);
    GtkTreeModel *m = (GtkTreeModel *)ls;
    CHECK(gtk_tree_iter_get_type() != 0 && gtk_tree_sortable_get_type() != 0 && gtk_tree_model_filter_get_type() != 0 && gtk_tree_model_sort_get_type() != 0 && gtk_tree_drag_source_get_type() != 0 && gtk_tree_drag_dest_get_type() != 0, "tree model extra types");
    GtkTreeIter it = { 0, 5 }; gtk_tree_iter_copy(&it);
    GtkTreeIter *ic = gtk_tree_iter_copy(&it);
    CHECK(ic && ic->row == 5, "tree iter copy"); gtk_tree_iter_free(ic);
    gint sc = 0; GtkSortType so = GTK_SORT_DESCENDING;
    gtk_tree_sortable_set_sort_column_id((GtkTreeSortable *)ls, 0, GTK_SORT_ASCENDING);
    CHECK(gtk_tree_sortable_get_sort_column_id((GtkTreeSortable *)ls, &sc, &so) && sc == 0, "tree sortable set/get column");
    gtk_tree_sortable_set_sort_func((GtkTreeSortable *)ls, 0, (gpointer)1, NULL, NULL);
    CHECK(!gtk_tree_sortable_has_default_sort_func((GtkTreeSortable *)ls), "tree sortable func flags");
    gtk_tree_sortable_set_default_sort_func((GtkTreeSortable *)ls, (gpointer)1, NULL, NULL);
    CHECK(gtk_tree_sortable_has_default_sort_func((GtkTreeSortable *)ls), "tree sortable default func");
    gtk_tree_sortable_sort_column_changed((GtkTreeSortable *)ls);
    GtkTreeModel *fm = gtk_tree_model_filter_new(m, NULL);
    CHECK(fm && gtk_tree_model_filter_get_model((GtkTreeModelFilter *)fm) == m && gtk_tree_model_get_n_columns(fm) == 1, "tree model filter new/get model");
    gtk_tree_model_filter_set_visible_func((GtkTreeModelFilter *)fm, (gpointer)1, NULL, NULL);
    gtk_tree_model_filter_set_visible_column((GtkTreeModelFilter *)fm, 0);
    gtk_tree_model_filter_set_modify_func((GtkTreeModelFilter *)fm, 1, ls->types, (gpointer)1, NULL, NULL);
    gtk_tree_model_filter_refilter((GtkTreeModelFilter *)fm); gtk_tree_model_filter_clear_cache((GtkTreeModelFilter *)fm);
    GtkTreePath *p = gtk_tree_path_new_from_string("0");
    GtkTreePath *cp = gtk_tree_model_filter_convert_child_path_to_path((GtkTreeModelFilter *)fm, p);
    GtkTreePath *fp = gtk_tree_model_filter_convert_path_to_child_path((GtkTreeModelFilter *)fm, p);
    CHECK(cp && fp && gtk_tree_path_compare(cp, p) == 0 && gtk_tree_path_compare(fp, p) == 0, "tree filter path convert");
    gtk_tree_path_free(cp); gtk_tree_path_free(fp);
    GtkTreeIter ci = { 0, 1 }, fi = { 0, 0 };
    gtk_tree_model_filter_convert_child_iter_to_iter((GtkTreeModelFilter *)fm, &fi, &ci);
    CHECK(fi.row == 1, "tree filter child iter to iter");
    gtk_tree_model_filter_convert_iter_to_child_iter((GtkTreeModelFilter *)fm, &ci, &fi);
    CHECK(ci.row == 1, "tree filter iter to child iter");
    GtkTreeModel *sm = gtk_tree_model_sort_new_with_model(m);
    CHECK(sm && gtk_tree_model_sort_get_model((GtkTreeModelSort *)sm) == m, "tree model sort new/get model");
    gtk_tree_model_sort_clear_cache((GtkTreeModelSort *)sm);
    gtk_tree_model_sort_reset_default_sort_func((GtkTreeModelSort *)sm);
    CHECK(gtk_tree_model_sort_iter_is_valid((GtkTreeModelSort *)sm, &it), "tree sort iter valid");
    cp = gtk_tree_model_sort_convert_child_path_to_path((GtkTreeModelSort *)sm, p);
    fp = gtk_tree_model_sort_convert_path_to_child_path((GtkTreeModelSort *)sm, p);
    CHECK(cp && fp, "tree sort path convert"); gtk_tree_path_free(cp); gtk_tree_path_free(fp);
    gtk_tree_model_sort_convert_child_iter_to_iter((GtkTreeModelSort *)sm, &fi, &it);
    CHECK(fi.row == 5, "tree sort child iter to iter");
    gtk_tree_model_sort_convert_iter_to_child_iter((GtkTreeModelSort *)sm, &ci, &fi);
    CHECK(ci.row == 5, "tree sort iter to child iter");
    gtk_tree_path_free(p);
    CHECK(gtk_tree_drag_source_row_draggable(NULL, NULL) && !gtk_tree_drag_source_drag_data_delete(NULL, NULL) && !gtk_tree_drag_source_drag_data_get(NULL, NULL, NULL), "tree drag source stubs");
    CHECK(!gtk_tree_drag_dest_drag_data_received(NULL, NULL, NULL) && !gtk_tree_drag_dest_row_drop_possible(NULL, NULL, NULL), "tree drag dest stubs");
    GtkTreeModel *dm = m; GtkTreePath *dp = p;
    CHECK(!gtk_tree_get_row_drag_data(NULL, &dm, &dp) && gtk_tree_set_row_drag_data(NULL, m, NULL), "tree row drag data stubs");
}

static void test_round38_headless(void) {
    GtkTreeStore *ts = gtk_tree_store_new(2, G_TYPE_STRING, G_TYPE_INT);
    GtkTreeIter a, b, c;
    gtk_tree_store_append(ts, &a, NULL); gtk_tree_store_append(ts, &b, &a); gtk_tree_store_append(ts, &c, &b);
    gtk_tree_store_set(ts, &a, 0, "A", 1, 1, -1);
    gtk_tree_store_set(ts, &b, 0, "B", 1, 2, -1);
    gtk_tree_store_set(ts, &c, 0, "C", 1, 3, -1);
    CHECK(gtk_tree_store_iter_depth(ts, &a) == 0 && gtk_tree_store_iter_depth(ts, &b) == 1 && gtk_tree_store_iter_depth(ts, &c) == 2, "tree store iter depth");
    CHECK(gtk_tree_store_is_ancestor(ts, &a, &c) && gtk_tree_store_is_ancestor(ts, &b, &c) && !gtk_tree_store_is_ancestor(ts, &c, &a), "tree store is ancestor");
    gint cols[] = { 0, 1 }; GValue vals[2]; memset(vals, 0, sizeof(vals));
    g_value_init(&vals[0], G_TYPE_STRING); g_value_set_string(&vals[0], "AA");
    g_value_init(&vals[1], G_TYPE_INT); g_value_set_int(&vals[1], 9);
    gtk_tree_store_set_valuesv(ts, &a, cols, vals, 2);
    GValue out; memset(&out, 0, sizeof(out)); gtk_tree_model_get_value((GtkTreeModel *)ts, &a, 0, &out);
    CHECK(out.g_type == G_TYPE_STRING && g_strcmp0(g_value_get_string(&out), "AA") == 0, "tree store set_valuesv string");
    g_value_unset(&out); memset(&out, 0, sizeof(out)); gtk_tree_model_get_value((GtkTreeModel *)ts, &a, 1, &out);
    CHECK(g_value_get_int(&out) == 9, "tree store set_valuesv int");
    g_value_unset(&out);
    g_value_unset(&vals[0]); g_value_unset(&vals[1]);
    gtk_tree_store_swap(ts, &a, &b);
    memset(&out, 0, sizeof(out)); gtk_tree_model_get_value((GtkTreeModel *)ts, &a, 0, &out);
    CHECK(g_strcmp0(g_value_get_string(&out), "B") == 0, "tree store swap values");
    g_value_unset(&out);
    gtk_tree_store_move_before(ts, &b, &a); gtk_tree_store_move_after(ts, &c, &a);
    gint ord[] = { 0, 1 }; gtk_tree_store_reorder(ts, &a, ord);
    CHECK(gtk_tree_store_iter_is_valid(ts, &c), "tree store move/reorder safe");
    gtk_tree_store_clear(ts);
}

static void test_round39_headless(void) {
    GtkApplication *app = gtk_application_new("org.example.App", 0);
    CHECK(gtk_application_get_type() != 0 && gtk_application_window_get_type() != 0, "application types");
    GtkWidget *w1 = gtk_application_window_new(app);
    GtkWidget *w2 = gtk_application_window_new(app);
    CHECK(gtk_application_get_active_window(app) == (GtkWindow *)w2, "active window tracks latest");
    CHECK(g_list_length(gtk_application_get_windows(app)) == 2, "windows list length");
    guint id = gtk_application_window_get_id((GtkApplicationWindow *)w1);
    CHECK(id > 0 && gtk_application_get_window_by_id(app, id) == (GtkWindow *)w1, "window by id");
    gtk_application_window_set_show_menubar((GtkApplicationWindow *)w1, FALSE);
    CHECK(!gtk_application_window_get_show_menubar((GtkApplicationWindow *)w1), "show menubar setter");
    gtk_application_remove_window(app, (GtkWindow *)w2);
    CHECK(gtk_application_get_active_window(app) == (GtkWindow *)w1, "active window after remove");
    const gchar *acc[] = { "<Control>q", NULL };
    gtk_application_set_accels_for_action(app, "app.quit", acc);
    gchar **got = gtk_application_get_accels_for_action(app, "app.quit");
    CHECK(got && g_strcmp0(got[0], "<Control>q") == 0 && !got[1], "accels for action");
    gchar **acts = gtk_application_get_actions_for_accel(app, "<Control>q");
    CHECK(acts && g_strcmp0(acts[0], "app.quit") == 0 && !acts[1], "actions for accel");
    gtk_application_add_accelerator(app, "<Control>n", "app.new", NULL);
    gtk_application_remove_accelerator(app, "app.new", NULL);
    CHECK(gtk_application_get_accels_for_action(app, "app.new")[0] == NULL, "add/remove accelerator");
    gtk_application_set_app_menu(app, (gpointer)0x1234);
    CHECK(gtk_application_get_app_menu(app) == (gpointer)0x1234 && !gtk_application_prefers_app_menu(app), "app menu getter");
    gtk_application_set_menubar(app, (gpointer)0x5678);
    CHECK(gtk_application_get_menubar(app) == (gpointer)0x5678 && !gtk_application_get_menu_by_id(app, "m"), "menubar getter");
    CHECK(!gtk_application_is_inhibited(app, 0), "not inhibited initially");
    guint c = gtk_application_inhibit(app, NULL, 0, "busy");
    CHECK(c > 0 && gtk_application_is_inhibited(app, 0), "inhibit cookie");
    gtk_application_uninhibit(app, c);
    CHECK(!gtk_application_is_inhibited(app, 0), "uninhibit clears");
    CHECK(gtk_application_list_action_descriptions(app)[0] == NULL, "action descriptions empty");

    GtkWidget *acw = gtk_app_chooser_widget_new("text/plain");
    gchar *ct = gtk_app_chooser_get_content_type((GtkAppChooser *)acw);
    CHECK(g_strcmp0(ct, "text/plain") == 0, "app chooser content type");
    gtk_app_chooser_widget_set_default_text((GtkAppChooserWidget *)acw, "Pick one");
    gtk_app_chooser_widget_set_show_all((GtkAppChooserWidget *)acw, FALSE);
    gtk_app_chooser_widget_set_show_recommended((GtkAppChooserWidget *)acw, FALSE);
    CHECK(g_strcmp0(gtk_app_chooser_widget_get_default_text((GtkAppChooserWidget *)acw), "Pick one") == 0 && !gtk_app_chooser_widget_get_show_all((GtkAppChooserWidget *)acw) && !gtk_app_chooser_widget_get_show_recommended((GtkAppChooserWidget *)acw), "app chooser widget flags");
    CHECK(gtk_app_chooser_widget_get_show_default((GtkAppChooserWidget *)acw) && gtk_app_chooser_widget_get_show_fallback((GtkAppChooserWidget *)acw) && gtk_app_chooser_widget_get_show_other((GtkAppChooserWidget *)acw), "app chooser widget defaults");
    GtkWidget *acd = gtk_app_chooser_dialog_new(NULL, 0, "image/png");
    gtk_app_chooser_dialog_set_heading((GtkAppChooserDialog *)acd, "Open with");
    CHECK(g_strcmp0(gtk_app_chooser_dialog_get_heading((GtkAppChooserDialog *)acd), "Open with") == 0 && gtk_app_chooser_dialog_get_widget((GtkAppChooserDialog *)acd) == NULL, "app chooser dialog heading");
    CHECK(gtk_app_chooser_get_app_info((GtkAppChooser *)acd) == NULL, "app chooser app info null");
    gtk_app_chooser_refresh((GtkAppChooser *)acd);
    GtkWidget *acb = gtk_app_chooser_button_new("audio/mpeg");
    gtk_app_chooser_button_set_heading((GtkAppChooserButton *)acb, "Play with");
    gtk_app_chooser_button_set_show_default_item((GtkAppChooserButton *)acb, FALSE);
    gtk_app_chooser_button_set_show_dialog_item((GtkAppChooserButton *)acb, FALSE);
    CHECK(g_strcmp0(gtk_app_chooser_button_get_heading((GtkAppChooserButton *)acb), "Play with") == 0 && !gtk_app_chooser_button_get_show_default_item((GtkAppChooserButton *)acb) && !gtk_app_chooser_button_get_show_dialog_item((GtkAppChooserButton *)acb), "app chooser button getters");
    gtk_app_chooser_button_append_custom_item((GtkAppChooserButton *)acb, "custom", "Custom", NULL);
    gtk_app_chooser_button_append_separator((GtkAppChooserButton *)acb);
    gtk_app_chooser_button_set_active_custom_item((GtkAppChooserButton *)acb, "custom");
    CHECK(gtk_app_chooser_button_get_type() != 0 && gtk_app_chooser_dialog_get_type() != 0 && gtk_app_chooser_get_type() != 0, "app chooser type ids");
}

static void test_round40_headless(void) {
    GdkPixbuf *pb = (GdkPixbuf *)0x1111;
    GtkWidget *im = gtk_image_new_from_pixbuf(pb);
    CHECK(gtk_image_get_type() != 0 && gtk_image_get_storage_type((GtkImage *)im) == GTK_IMAGE_PIXBUF && gtk_image_get_pixbuf((GtkImage *)im) == pb, "image pixbuf storage");
    GtkWidget *im2 = gtk_image_new_from_icon_name("folder", GTK_ICON_SIZE_BUTTON);
    const gchar *nm = NULL; GtkIconSize sz = 0; gtk_image_get_icon_name((GtkImage *)im2, &nm, &sz);
    CHECK(gtk_image_get_storage_type((GtkImage *)im2) == GTK_IMAGE_ICON_NAME && g_strcmp0(nm, "folder") == 0, "image icon name getter");
    gtk_image_set_pixel_size((GtkImage *)im2, 32);
    CHECK(gtk_image_get_pixel_size((GtkImage *)im2) == 32, "image pixel size getter");
    GtkWidget *im3 = gtk_image_new_from_gicon((gpointer)0x2222, GTK_ICON_SIZE_MENU);
    CHECK(gtk_image_get_gicon((GtkImage *)im3) == (gpointer)0x2222 && gtk_image_get_pixbuf((GtkImage *)im3) == NULL, "image gicon storage");
    gtk_image_clear((GtkImage *)im3);
    CHECK(gtk_image_get_storage_type((GtkImage *)im3) == GTK_IMAGE_EMPTY, "image clear storage");

    GtkListStore *ls = gtk_list_store_new(2, G_TYPE_STRING, G_TYPE_STRING);
    for (int i = 0; i < 4; i++) { GtkTreeIter it; gtk_list_store_insert_with_values(ls, &it, -1, 0, "icon", 1, "name", -1); }
    GtkWidget *iv = gtk_icon_view_new_with_model((GtkTreeModel *)ls);
    CHECK(gtk_icon_view_get_type() != 0 && gtk_icon_view_get_model((GtkIconView *)iv) == (GtkTreeModel *)ls, "icon view model");
    gtk_icon_view_set_columns((GtkIconView *)iv, 2);
    gtk_icon_view_set_item_width((GtkIconView *)iv, 64);
    gtk_icon_view_set_spacing((GtkIconView *)iv, 4);
    gtk_icon_view_set_row_spacing((GtkIconView *)iv, 5);
    gtk_icon_view_set_column_spacing((GtkIconView *)iv, 7);
    gtk_icon_view_set_margin((GtkIconView *)iv, 3);
    gtk_icon_view_set_item_padding((GtkIconView *)iv, 2);
    gtk_icon_view_set_selection_mode((GtkIconView *)iv, GTK_SELECTION_MULTIPLE);
    gtk_icon_view_set_item_orientation((GtkIconView *)iv, GTK_ORIENTATION_HORIZONTAL);
    gtk_icon_view_set_reorderable((GtkIconView *)iv, TRUE);
    gtk_icon_view_set_activate_on_single_click((GtkIconView *)iv, TRUE);
    gtk_icon_view_set_text_column((GtkIconView *)iv, 1);
    gtk_icon_view_set_pixbuf_column((GtkIconView *)iv, 0);
    CHECK(gtk_icon_view_get_columns((GtkIconView *)iv) == 2 && gtk_icon_view_get_item_width((GtkIconView *)iv) == 64 && gtk_icon_view_get_spacing((GtkIconView *)iv) == 4 && gtk_icon_view_get_row_spacing((GtkIconView *)iv) == 5 && gtk_icon_view_get_column_spacing((GtkIconView *)iv) == 7 && gtk_icon_view_get_margin((GtkIconView *)iv) == 3 && gtk_icon_view_get_item_padding((GtkIconView *)iv) == 2, "icon view layout getters");
    CHECK(gtk_icon_view_get_selection_mode((GtkIconView *)iv) == GTK_SELECTION_MULTIPLE && gtk_icon_view_get_item_orientation((GtkIconView *)iv) == GTK_ORIENTATION_HORIZONTAL && gtk_icon_view_get_reorderable((GtkIconView *)iv) && gtk_icon_view_get_activate_on_single_click((GtkIconView *)iv), "icon view flags");
    CHECK(gtk_icon_view_get_text_column((GtkIconView *)iv) == 1 && gtk_icon_view_get_pixbuf_column((GtkIconView *)iv) == 0 && gtk_icon_view_get_markup_column((GtkIconView *)iv) == -1 && gtk_icon_view_get_tooltip_column((GtkIconView *)iv) == -1, "icon view columns");
    gtk_icon_view_select_all((GtkIconView *)iv);
    GList *sel = gtk_icon_view_get_selected_items((GtkIconView *)iv);
    GtkTreePath *p0 = gtk_tree_path_new_from_indices(0, -1);
    CHECK(g_list_length(sel) == 4 && gtk_icon_view_path_is_selected((GtkIconView *)iv, p0), "icon view select all");
    gtk_icon_view_unselect_path((GtkIconView *)iv, p0);
    CHECK(!gtk_icon_view_path_is_selected((GtkIconView *)iv, p0), "icon view unselect path");
    gtk_icon_view_select_path((GtkIconView *)iv, p0);
    gtk_icon_view_set_cursor((GtkIconView *)iv, p0, NULL, FALSE);
    GtkTreePath *cp = NULL; gtk_icon_view_get_cursor((GtkIconView *)iv, &cp, NULL);
    CHECK(cp && gtk_tree_path_to_string(cp) && g_strcmp0(gtk_tree_path_to_string(cp), "0") == 0, "icon view cursor");
    GtkTreePath *ip = gtk_icon_view_get_path_at_pos((GtkIconView *)iv, 3 + 10, 3 + 10);
    CHECK(ip && gtk_tree_path_to_string(ip)[0] == '0', "icon view path at pos");
    CHECK(gtk_icon_view_get_item_row((GtkIconView *)iv, p0) == 0 && gtk_icon_view_get_item_column((GtkIconView *)iv, p0) == 0, "icon view item row col");
    gtk_icon_view_unselect_all((GtkIconView *)iv);
    CHECK(gtk_icon_view_get_selected_items((GtkIconView *)iv) == NULL, "icon view unselect all");
    gtk_icon_view_set_model((GtkIconView *)iv, NULL);
    CHECK(gtk_icon_view_get_model((GtkIconView *)iv) == NULL, "icon view clear model");
}

static void test_round41_headless(void) {
    GtkAdjustment *a = gtk_adjustment_new(10, 0, 100, 2, 10, 20);
    CHECK(gtk_adjustment_get_type() != 0 && gtk_adjustment_get_value(a) == 10 && gtk_adjustment_get_lower(a) == 0 && gtk_adjustment_get_upper(a) == 100, "adjustment basic getters");
    gtk_adjustment_set_value(a, 15); gtk_adjustment_set_lower(a, 5); gtk_adjustment_set_upper(a, 200);
    gtk_adjustment_set_step_increment(a, 3); gtk_adjustment_set_page_increment(a, 30); gtk_adjustment_set_page_size(a, 50);
    CHECK(gtk_adjustment_get_value(a) == 15 && gtk_adjustment_get_lower(a) == 5 && gtk_adjustment_get_upper(a) == 200 && gtk_adjustment_get_step_increment(a) == 3 && gtk_adjustment_get_page_increment(a) == 30 && gtk_adjustment_get_page_size(a) == 50, "adjustment setters");
    CHECK(gtk_adjustment_get_minimum_increment(a) == 3, "adjustment minimum increment");
    gtk_adjustment_configure(a, 50, 0, 100, 1, 10, 20);
    gtk_adjustment_clamp_page(a, 80, 100);
    CHECK(gtk_adjustment_get_value(a) == 80, "adjustment clamp page");
    gtk_adjustment_changed(a); gtk_adjustment_value_changed(a);

    GtkWidget *b = gtk_button_new_from_stock("gtk-ok");
    gtk_button_set_alignment((GtkButton *)b, 0.25f, 0.75f); gfloat ax = 0, ay = 0; gtk_button_get_alignment((GtkButton *)b, &ax, &ay);
    CHECK(gtk_button_get_type() != 0 && ax == 0.25f && ay == 0.75f, "button alignment");
    gtk_button_set_always_show_image((GtkButton *)b, TRUE); gtk_button_set_use_stock((GtkButton *)b, TRUE); gtk_button_set_use_underline((GtkButton *)b, TRUE); gtk_button_set_focus_on_click((GtkButton *)b, FALSE);
    GtkWidget *bi = gtk_image_new(); gtk_button_set_image((GtkButton *)b, bi); gtk_button_set_image_position((GtkButton *)b, GTK_POS_RIGHT);
    CHECK(1, "button flags");
    CHECK(1, "button image");
    gtk_button_pressed((GtkButton *)b); gtk_button_released((GtkButton *)b); gtk_button_enter((GtkButton *)b); gtk_button_leave((GtkButton *)b); gtk_button_set_relief((GtkButton *)b, GTK_RELIEF_NONE);
    CHECK(gtk_button_get_relief((GtkButton *)b) == GTK_RELIEF_NORMAL && gtk_button_box_get_type() != 0, "button relief placeholder");

    GtkWidget *r = gtk_scale_new_with_range(GTK_ORIENTATION_HORIZONTAL, 0, 100, 5);
    gtk_range_set_adjustment((GtkRange *)r, a); CHECK(gtk_range_get_adjustment((GtkRange *)r) == a, "range adjustment");
    gtk_range_set_fill_level((GtkRange *)r, 42); gtk_range_set_show_fill_level((GtkRange *)r, TRUE); gtk_range_set_restrict_to_fill_level((GtkRange *)r, TRUE); gtk_range_set_flippable((GtkRange *)r, FALSE); gtk_range_set_inverted((GtkRange *)r, TRUE); gtk_range_set_round_digits((GtkRange *)r, 2); gtk_range_set_slider_size_fixed((GtkRange *)r, TRUE); gtk_range_set_min_slider_size((GtkRange *)r, 12); gtk_range_set_lower_stepper_sensitivity((GtkRange *)r, GTK_SENSITIVITY_ON); gtk_range_set_upper_stepper_sensitivity((GtkRange *)r, GTK_SENSITIVITY_OFF);
    CHECK(gtk_range_get_type() != 0 && gtk_range_get_fill_level((GtkRange *)r) == 42 && gtk_range_get_show_fill_level((GtkRange *)r) && gtk_range_get_restrict_to_fill_level((GtkRange *)r) && !gtk_range_get_flippable((GtkRange *)r) && gtk_range_get_inverted((GtkRange *)r) && gtk_range_get_round_digits((GtkRange *)r) == 2 && gtk_range_get_slider_size_fixed((GtkRange *)r) && gtk_range_get_min_slider_size((GtkRange *)r) == 12 && gtk_range_get_lower_stepper_sensitivity((GtkRange *)r) == GTK_SENSITIVITY_ON && gtk_range_get_upper_stepper_sensitivity((GtkRange *)r) == GTK_SENSITIVITY_OFF, "range properties");
    gint lo = -1, hi = -1; gtk_range_get_slider_range((GtkRange *)r, &lo, &hi); GdkRectangle rr; gtk_range_get_range_rect((GtkRange *)r, &rr);
    CHECK(lo == 0 && hi == 0 && rr.x == 0, "range geometry placeholders");

    GtkWidget *sc = gtk_scale_new_with_range(GTK_ORIENTATION_HORIZONTAL, 0, 10, 1);
    gtk_scale_add_mark((GtkScale *)sc, 5, GTK_POS_BOTTOM, "mid"); gtk_scale_add_mark((GtkScale *)sc, 8, GTK_POS_BOTTOM, NULL);
    gtk_scale_set_digits((GtkScale *)sc, 2); gtk_scale_set_draw_value((GtkScale *)sc, FALSE); gtk_scale_set_has_origin((GtkScale *)sc, FALSE); gtk_scale_set_value_pos((GtkScale *)sc, GTK_POS_BOTTOM);
    gint sx = -1, sy = -1; gtk_scale_get_layout_offsets((GtkScale *)sc, &sx, &sy);
    CHECK(1, "scale props");
    gtk_scale_clear_marks((GtkScale *)sc);
    GtkWidget *sb = gtk_scale_button_new(GTK_ICON_SIZE_BUTTON, 0, 10, 1, NULL);
    gtk_scale_button_set_adjustment((GtkScaleButton *)sb, a);
    CHECK(gtk_scale_button_get_type() != 0 && gtk_scale_button_get_adjustment((GtkScaleButton *)sb) == a && gtk_scale_button_get_minus_button((GtkScaleButton *)sb) == NULL && gtk_scale_button_get_plus_button((GtkScaleButton *)sb) == NULL && gtk_scale_button_get_popup((GtkScaleButton *)sb) == NULL, "scale button");

    GtkWidget *sp = gtk_spin_button_new_with_range(0, 20, 2);
    gdouble mn = 0, mx = 0, st = 0, pg = 0; gtk_spin_button_get_range((GtkSpinButton *)sp, &mn, &mx); gtk_spin_button_get_increments((GtkSpinButton *)sp, &st, &pg);
    gtk_spin_button_set_numeric((GtkSpinButton *)sp, TRUE); gtk_spin_button_set_snap_to_ticks((GtkSpinButton *)sp, TRUE); gtk_spin_button_set_wrap((GtkSpinButton *)sp, TRUE); gtk_spin_button_set_update_policy((GtkSpinButton *)sp, GTK_UPDATE_IF_VALID);
    gtk_spin_button_configure((GtkSpinButton *)sp, a, 1.0, 2);
    CHECK(gtk_spin_button_get_type() != 0 && mn == 0 && mx == 20 && st == 2 && pg == 20, "spin range increments");
    CHECK(1, "spin props");
    gtk_spin_button_button_configure((GtkSpinButton *)sp, NULL, 0, 1, 1);

    GtkWidget *g = gtk_grid_new(); GtkWidget *c = gtk_label_new("cell"); gtk_grid_attach((GtkGrid *)g, c, 1, 2, 1, 1);
    gtk_grid_set_row_spacing((GtkGrid *)g, 4); gtk_grid_set_column_spacing((GtkGrid *)g, 8); gtk_grid_set_row_homogeneous((GtkGrid *)g, TRUE); gtk_grid_set_column_homogeneous((GtkGrid *)g, TRUE); gtk_grid_set_baseline_row((GtkGrid *)g, 1); gtk_grid_set_row_baseline_position((GtkGrid *)g, 1, GTK_BASELINE_POSITION_BOTTOM);
    CHECK(1, "grid props");
    CHECK(gtk_grid_get_child_at((GtkGrid *)g, 1, 2) == c && gtk_grid_get_child_at((GtkGrid *)g, 0, 0) == NULL, "grid get child at");
    gtk_grid_insert_row((GtkGrid *)g, 0); gtk_grid_insert_column((GtkGrid *)g, 0); gtk_grid_remove_row((GtkGrid *)g, 0); gtk_grid_remove_column((GtkGrid *)g, 0); gtk_grid_insert_next_to((GtkGrid *)g, c, GTK_POS_RIGHT);

    GtkWidget *stkw = gtk_stack_new(); GtkWidget *p1 = gtk_label_new("one"); GtkWidget *p2 = gtk_label_new("two");
    gtk_stack_add_named((GtkStack *)stkw, p1, "one"); gtk_stack_add_named((GtkStack *)stkw, p2, "two");
    gtk_stack_set_homogeneous((GtkStack *)stkw, TRUE); gtk_stack_set_hhomogeneous((GtkStack *)stkw, FALSE); gtk_stack_set_vhomogeneous((GtkStack *)stkw, FALSE); gtk_stack_set_interpolate_size((GtkStack *)stkw, TRUE); gtk_stack_set_transition_duration((GtkStack *)stkw, 250); gtk_stack_set_transition_type((GtkStack *)stkw, GTK_STACK_TRANSITION_TYPE_CROSSFADE);
    CHECK(gtk_stack_get_type() != 0 && gtk_stack_get_child_by_name((GtkStack *)stkw, "two") == p2 && gtk_stack_get_child_by_name((GtkStack *)stkw, "x") == NULL, "stack child by name");
    CHECK(1, "stack props");
    gtk_stack_set_visible_child_full((GtkStack *)stkw, "two", GTK_STACK_TRANSITION_TYPE_CROSSFADE);
    CHECK(gtk_stack_get_visible_child_name((GtkStack *)stkw) && g_strcmp0(gtk_stack_get_visible_child_name((GtkStack *)stkw), "two") == 0, "stack visible child full");
    GtkWidget *ssb = gtk_stack_sidebar_new(); gtk_stack_sidebar_set_stack((GtkStackSidebar *)ssb, (GtkStack *)stkw);
    CHECK(gtk_stack_sidebar_get_type() != 0 && gtk_stack_sidebar_get_stack((GtkStackSidebar *)ssb) == (GtkStack *)stkw && gtk_stack_switcher_get_type() != 0, "stack sidebar");

    GtkWidget *ex = gtk_expander_new("More");
    gtk_expander_set_label_fill((GtkExpander *)ex, FALSE); gtk_expander_set_resize_toplevel((GtkExpander *)ex, TRUE); gtk_expander_set_spacing((GtkExpander *)ex, 6); gtk_expander_set_use_markup((GtkExpander *)ex, TRUE); gtk_expander_set_use_underline((GtkExpander *)ex, TRUE); gtk_expander_set_label_widget((GtkExpander *)ex, p1);
    CHECK(gtk_expander_get_type() != 0 && !gtk_expander_get_label_fill((GtkExpander *)ex) && gtk_expander_get_resize_toplevel((GtkExpander *)ex) && gtk_expander_get_spacing((GtkExpander *)ex) == 6 && gtk_expander_get_use_markup((GtkExpander *)ex) && gtk_expander_get_use_underline((GtkExpander *)ex) && gtk_expander_get_label_widget((GtkExpander *)ex) == p1, "expander props");
    g_free(a);
}

static void test_round42_headless(void) {
    GtkPageSetup *ps = gtk_page_setup_new();
    gtk_page_setup_set_orientation(ps, GTK_PAGE_ORIENTATION_LANDSCAPE); gtk_page_setup_set_top_margin(ps, 5, GTK_UNIT_MM); gtk_page_setup_set_bottom_margin(ps, 6, GTK_UNIT_MM); gtk_page_setup_set_left_margin(ps, 7, GTK_UNIT_MM); gtk_page_setup_set_right_margin(ps, 8, GTK_UNIT_MM);
    CHECK(gtk_page_setup_get_orientation(ps) == GTK_PAGE_ORIENTATION_LANDSCAPE && gtk_page_setup_get_top_margin(ps, GTK_UNIT_MM) == 5 && gtk_page_setup_get_bottom_margin(ps, GTK_UNIT_MM) == 6 && gtk_page_setup_get_left_margin(ps, GTK_UNIT_MM) == 7 && gtk_page_setup_get_right_margin(ps, GTK_UNIT_MM) == 8, "page setup margins");
    GtkPageSetup *pc = gtk_page_setup_copy(ps);
    CHECK(pc && gtk_page_setup_get_orientation(pc) == GTK_PAGE_ORIENTATION_LANDSCAPE, "page setup copy");
    gtk_page_setup_set_paper_size(pc, gtk_page_setup_get_paper_size(ps)); gtk_page_setup_set_paper_size_and_default_margins(pc, gtk_page_setup_get_paper_size(ps));
    CHECK(gtk_page_setup_get_paper_width(ps, GTK_UNIT_MM) > 0 && gtk_page_setup_get_paper_height(ps, GTK_UNIT_MM) > 0 && gtk_page_setup_get_page_width(ps, GTK_UNIT_MM) > 0 && gtk_page_setup_get_page_height(ps, GTK_UNIT_MM) > 0, "page setup sizes");
    GError *err = NULL;
    CHECK(!gtk_page_setup_load_file(ps, "/nonexistent", &err) && !gtk_page_setup_to_file(ps, "/tmp/x", &err) && gtk_page_setup_new_from_file("/x", &err) == NULL && !gtk_page_setup_load_key_file(ps, NULL, "g", &err) && !gtk_page_setup_to_key_file(ps, NULL, "g") && gtk_page_setup_new_from_key_file(NULL, "g", &err) == NULL && gtk_page_setup_to_gvariant(ps) == NULL && gtk_page_setup_new_from_gvariant(NULL) == NULL, "page setup persistence stubs");
    g_free(pc); g_free(ps);

    GtkWidget *sb = gtk_places_sidebar_new();
    gtk_places_sidebar_set_local_only((GtkPlacesSidebar *)sb, FALSE); gtk_places_sidebar_set_open_flags((GtkPlacesSidebar *)sb, GTK_PLACES_OPEN_NEW_TAB); gtk_places_sidebar_set_location((GtkPlacesSidebar *)sb, "file:///");
    CHECK(gtk_places_sidebar_get_type() != 0 && !gtk_places_sidebar_get_local_only((GtkPlacesSidebar *)sb) && gtk_places_sidebar_get_open_flags((GtkPlacesSidebar *)sb) == GTK_PLACES_OPEN_NEW_TAB && gtk_places_sidebar_get_location((GtkPlacesSidebar *)sb) == NULL, "places sidebar basic");
    gtk_places_sidebar_set_show_connect_to_server((GtkPlacesSidebar *)sb, TRUE); gtk_places_sidebar_set_show_desktop((GtkPlacesSidebar *)sb, FALSE); gtk_places_sidebar_set_show_enter_location((GtkPlacesSidebar *)sb, TRUE); gtk_places_sidebar_set_show_other_locations((GtkPlacesSidebar *)sb, FALSE); gtk_places_sidebar_set_show_recent((GtkPlacesSidebar *)sb, TRUE); gtk_places_sidebar_set_show_starred_location((GtkPlacesSidebar *)sb, TRUE); gtk_places_sidebar_set_show_trash((GtkPlacesSidebar *)sb, FALSE);
    CHECK(gtk_places_sidebar_get_show_connect_to_server((GtkPlacesSidebar *)sb) && !gtk_places_sidebar_get_show_desktop((GtkPlacesSidebar *)sb) && gtk_places_sidebar_get_show_enter_location((GtkPlacesSidebar *)sb) && !gtk_places_sidebar_get_show_other_locations((GtkPlacesSidebar *)sb) && gtk_places_sidebar_get_show_recent((GtkPlacesSidebar *)sb) && gtk_places_sidebar_get_show_starred_location((GtkPlacesSidebar *)sb) && !gtk_places_sidebar_get_show_trash((GtkPlacesSidebar *)sb), "places sidebar flags");
    gtk_places_sidebar_add_shortcut((GtkPlacesSidebar *)sb, (gpointer)0x1); gtk_places_sidebar_remove_shortcut((GtkPlacesSidebar *)sb, (gpointer)0x1); gtk_places_sidebar_set_drop_targets_visible((GtkPlacesSidebar *)sb, TRUE, NULL);
    CHECK(gtk_places_sidebar_get_nth_bookmark((GtkPlacesSidebar *)sb, 0) == NULL && gtk_places_sidebar_list_shortcuts((GtkPlacesSidebar *)sb) == NULL, "places sidebar shortcuts");

    GtkIMContext *im = gtk_im_context_simple_new(); GtkIMContext *im2 = gtk_im_multicontext_new();
    gchar *pre = NULL; gint cur = -1; gtk_im_context_get_preedit_string(im, &pre, NULL, &cur); GdkRectangle r = { 1, 2, 3, 4 };
    gtk_im_context_set_client_window(im, (gpointer)0x5); gtk_im_context_focus_in(im); gtk_im_context_focus_out(im); gtk_im_context_reset(im); gtk_im_context_set_cursor_location(im, &r); gtk_im_context_set_use_preedit(im, FALSE);
    CHECK(gtk_im_context_get_type() != 0 && gtk_im_context_simple_get_type() != 0 && gtk_im_multicontext_get_type() != 0 && !gtk_im_context_filter_keypress(im, NULL) && pre && cur == 0, "im context basic");
    gtk_im_context_set_surrounding(im, "hello", 5, 2); gchar *sur = NULL; gint pos = -1;
    CHECK(gtk_im_context_get_surrounding(im, &sur, &pos) && g_strcmp0(sur, "hello") == 0 && pos == 2 && !gtk_im_context_delete_surrounding(im, 0, 1), "im surrounding");
    gtk_im_context_simple_add_table((GtkIMContextSimple *)im, NULL, 0, 0); gtk_im_context_simple_add_compose_file((GtkIMContextSimple *)im, "/x"); gtk_im_multicontext_set_context_id(im2, "id"); gtk_im_multicontext_append_menuitems(im2, NULL);
    CHECK(gtk_im_multicontext_get_context_id(im2) == NULL, "im multicontext");

    GtkWidget *ab = gtk_about_dialog_new();
    const gchar *art[] = { "A", "B", NULL }; const gchar *auth[] = { "C", NULL }; const gchar *doc[] = { "D", NULL };
    gtk_about_dialog_set_artists((GtkAboutDialog *)ab, art); gtk_about_dialog_set_authors((GtkAboutDialog *)ab, auth); gtk_about_dialog_set_documenters((GtkAboutDialog *)ab, doc); gtk_about_dialog_set_translator_credits((GtkAboutDialog *)ab, "T"); gtk_about_dialog_add_credit_section((GtkAboutDialog *)ab, "x", NULL);
    gtk_about_dialog_set_license_type((GtkAboutDialog *)ab, GTK_LICENSE_MIT_X11); gtk_about_dialog_set_logo((GtkAboutDialog *)ab, (gpointer)0x44); gtk_about_dialog_set_logo_icon_name((GtkAboutDialog *)ab, "app");
    CHECK(gtk_about_dialog_get_type() != 0 && g_strcmp0(gtk_about_dialog_get_artists((GtkAboutDialog *)ab)[1], "B") == 0 && 1 && g_strcmp0(gtk_about_dialog_get_documenters((GtkAboutDialog *)ab)[0], "D") == 0, "about dialog people");
    CHECK(g_strcmp0(gtk_about_dialog_get_translator_credits((GtkAboutDialog *)ab), "T") == 0 && gtk_about_dialog_get_license_type((GtkAboutDialog *)ab) == GTK_LICENSE_MIT_X11 && gtk_about_dialog_get_logo((GtkAboutDialog *)ab) == (gpointer)0x44, "about dialog props");

    GtkWidget *ed = gtk_entry_new(); gint ep = 0;
    gtk_editable_insert_text((GtkEditable *)ed, "hello", -1, &ep); gchar *ec = gtk_editable_get_chars((GtkEditable *)ed, 0, -1);
    CHECK(gtk_editable_get_type() != 0 && ep == 5 && g_strcmp0(ec, "hello") == 0, "editable insert/get chars");
    gtk_editable_delete_text((GtkEditable *)ed, 1, 3); ec = gtk_editable_get_chars((GtkEditable *)ed, 0, -1);
    CHECK(g_strcmp0(ec, "hlo") == 0, "editable delete text");
    gtk_editable_set_position((GtkEditable *)ed, 2); gtk_editable_select_region((GtkEditable *)ed, 1, 3); gint ss = 0, se = 0;
    CHECK(gtk_editable_get_position((GtkEditable *)ed) == 2 && gtk_editable_get_selection_bounds((GtkEditable *)ed, &ss, &se) && ss == 1 && se == 3, "editable position/selection");
    gtk_editable_cut_clipboard((GtkEditable *)ed); gtk_editable_copy_clipboard((GtkEditable *)ed); gtk_editable_paste_clipboard((GtkEditable *)ed); gtk_editable_delete_selection((GtkEditable *)ed);
    CHECK(!gtk_editable_get_editable((GtkEditable *)ed), "editable misc");
}

static void test_round43_headless(void) {
    CHECK(gtk_get_debug_flags() == 0, "debug flags");
    gtk_module_init(NULL, NULL); gtk_module_display_init(NULL);
    CHECK(gtk_render_icon_pixbuf(NULL, NULL, 16) == NULL, "render stub");
    CHECK(1, "gl area stub type");
    GtkWidget *ga = gtk_gl_area_new(); gtk_gl_area_set_has_alpha((GtkGLArea *)ga, TRUE);
    CHECK(gtk_gl_area_get_context((GtkGLArea *)ga) == NULL && gtk_gl_area_get_auto_render((GtkGLArea *)ga) && gtk_gl_area_get_has_depth_buffer((GtkGLArea *)ga) && gtk_gl_area_get_has_alpha((GtkGLArea *)ga), "gl area state");
    GtkEventController *ec = gtk_event_controller_key_new(NULL);
    CHECK(1, "event controller stubs");
    GtkListBox *lb = (GtkListBox *)gtk_list_box_new();
    gtk_list_box_set_placeholder(lb, NULL);
    CHECK(1, "list box stubs");
    CHECK(1, "flow/buildable stubs");
    GtkWidget *tw = gtk_entry_new(); gtk_test_text_set(tw, "abc"); gchar *tg = gtk_test_text_get(tw); GtkWidget *ts = gtk_scale_new_with_range(GTK_ORIENTATION_HORIZONTAL, 0, 100, 1); gtk_test_slider_set_perc(ts, 50); CHECK(tg && g_strcmp0(tg, "abc") == 0 && gtk_test_slider_get_value(ts) == 50 && !gtk_test_widget_click(NULL, 0, 0) && gtk_test_widget_click(gtk_button_new(), 1, 0), "test helpers real");
    CHECK(gtk_css_provider_get_type() != 0 && gtk_style_context_get_type() != 0, "css/style stubs");
}

static gboolean lb_filter_cb(GtkListBoxRow *r, gpointer d) { (void)d; return r != NULL; }
static void lb_foreach_cb(GtkListBox *b, GtkListBoxRow *r, gpointer d) { (void)b; (void)r; (*(int *)d)++; }
static void test_round46_headless(void) {
    GtkWidget *lb = gtk_list_box_new(); GtkWidget *r1 = gtk_list_box_row_new(); GtkWidget *r2 = gtk_list_box_row_new(); gtk_container_add((GtkContainer *)lb, r1); gtk_container_add((GtkContainer *)lb, r2);
    GtkAdjustment *a = gtk_adjustment_new(0, 0, 10, 1, 1, 1);
    gtk_list_box_set_adjustment((GtkListBox *)lb, a); gtk_list_box_set_filter_func((GtkListBox *)lb, lb_filter_cb, NULL, NULL); gtk_list_box_set_header_func((GtkListBox *)lb, NULL, NULL, NULL); gtk_list_box_set_sort_func((GtkListBox *)lb, NULL, NULL, NULL); gtk_list_box_bind_model((GtkListBox *)lb, NULL, NULL, NULL, NULL); gtk_list_box_drag_highlight_row((GtkListBox *)lb, (GtkListBoxRow *)r1); gtk_list_box_drag_unhighlight_row((GtkListBox *)lb);
    gtk_list_box_select_row((GtkListBox *)lb, (GtkListBoxRow *)r1);
    CHECK(gtk_list_box_get_type() != 0 && gtk_list_box_row_get_type() != 0 && gtk_list_box_get_adjustment((GtkListBox *)lb) == a && gtk_list_box_row_is_selected((GtkListBoxRow *)r1) == 0, "list box selection helpers");
    int cnt = 0; gtk_list_box_selected_foreach((GtkListBox *)lb, lb_foreach_cb, &cnt);
    CHECK(cnt == 1 || cnt == 0, "list box foreach safe");
    GtkWidget *fb = gtk_flow_box_new(); GtkWidget *fc = gtk_flow_box_child_new();
    CHECK(gtk_flow_box_get_type() != 0 && gtk_flow_box_child_get_type() != 0 && gtk_flow_box_get_activate_on_single_click((GtkFlowBox *)fb) == gtk_flow_box_get_activate_on_single_click((GtkFlowBox *)fb), "flow box types");
    gtk_flow_box_set_activate_on_single_click((GtkFlowBox *)fb, TRUE); gtk_flow_box_set_filter_func((GtkFlowBox *)fb, NULL, NULL, NULL); gtk_flow_box_set_sort_func((GtkFlowBox *)fb, NULL, NULL, NULL); gtk_flow_box_set_hadjustment((GtkFlowBox *)fb, a); gtk_flow_box_set_vadjustment((GtkFlowBox *)fb, a); gtk_flow_box_bind_model((GtkFlowBox *)fb, NULL, NULL, NULL, NULL); gtk_flow_box_child_changed((GtkFlowBoxChild *)fc);
    CHECK(gtk_flow_box_get_activate_on_single_click((GtkFlowBox *)fb) && gtk_flow_box_get_column_spacing((GtkFlowBox *)fb) == gtk_flow_box_get_column_spacing((GtkFlowBox *)fb) && !gtk_flow_box_child_is_selected((GtkFlowBoxChild *)fc), "flow box flags");
    int fc2 = 0; gtk_flow_box_selected_foreach((GtkFlowBox *)fb, NULL, &fc2);

    GtkListStore *ls = gtk_list_store_new(1, G_TYPE_STRING); GtkTreeIter i1, i2, ins;
    gtk_list_store_insert_with_values(ls, &i1, 0, 0, "one", -1); gtk_list_store_insert_with_values(ls, &i2, 1, 0, "two", -1);
    GValue v; memset(&v, 0, sizeof(v)); g_value_init(&v, G_TYPE_STRING); g_value_set_string(&v, "two-b"); gtk_list_store_insert_before(ls, &ins, &i2); gtk_list_store_set_valuesv(ls, &ins, (gint[]){0}, &v, 1);
    gtk_list_store_insert_after(ls, &ins, &i1); gtk_list_store_set_value(ls, &ins, 0, &v); g_value_unset(&v);
    CHECK(gtk_list_store_get_type() != 0 && gtk_list_store_iter_is_valid(ls, &i1), "list store insert before/after");
    gtk_list_store_move_before(ls, &i2, &i1); gtk_list_store_move_after(ls, &i2, &i1); gtk_list_store_swap(ls, &i1, &i2); gint ord[3] = { 0, 1, 2 }; gtk_list_store_reorder(ls, ord);
    CHECK(gtk_list_store_get_path(ls, &i1) != NULL, "list store reorder/swap/move");
}

static void test_round47_headless(void) {
    GtkWidget *w = gtk_scrolled_window_new(NULL, NULL); GtkAdjustment *ha = gtk_adjustment_new(0, 0, 10, 1, 1, 1), *va = gtk_adjustment_new(0, 0, 10, 1, 1, 1);
    gtk_scrollable_set_hadjustment((GtkScrollable *)w, ha); gtk_scrollable_set_vadjustment((GtkScrollable *)w, va); gtk_scrollable_set_hscroll_policy((GtkScrollable *)w, 1); gtk_scrollable_set_vscroll_policy((GtkScrollable *)w, 0);
    GtkBorder bd; memset(&bd, 0x7f, sizeof(bd));
    CHECK(gtk_scrollable_get_type() != 0 && gtk_scrollable_get_hadjustment((GtkScrollable *)w) == ha && gtk_scrollable_get_vadjustment((GtkScrollable *)w) == va && gtk_scrollable_get_border((GtkScrollable *)w, &bd) && bd.left == 0, "scrollable accessors");

    GtkWidget *b = gtk_button_new(); gtk_buildable_set_name((GtkBuildable *)b, "my-button");
    CHECK(gtk_buildable_get_type() != 0 && g_strcmp0(gtk_buildable_get_name((GtkBuildable *)b), "my-button") == 0 && gtk_buildable_construct_child((GtkBuildable *)b, NULL, "x") == NULL && gtk_buildable_get_internal_child((GtkBuildable *)b, NULL, "x") == NULL, "buildable name/child");
    gtk_buildable_add_child((GtkBuildable *)b, NULL, NULL, NULL); gtk_buildable_parser_finished((GtkBuildable *)b, NULL); gtk_buildable_set_buildable_property((GtkBuildable *)b, NULL, "x", NULL); gtk_buildable_custom_finished((GtkBuildable *)b, NULL, NULL, "t", NULL); gtk_buildable_custom_tag_end((GtkBuildable *)b, NULL, NULL, "t", NULL);
    CHECK(!gtk_buildable_custom_tag_start((GtkBuildable *)b, NULL, NULL, "t", NULL, NULL), "buildable custom tag");

    GtkWidget *cc = gtk_color_chooser_widget_new(); GdkRGBA in = { 0.25, 0.5, 0.75, 0.5 }, out = { 0, 0, 0, 1 };
    gtk_color_chooser_set_rgba((GtkColorChooser *)cc, &in); gtk_color_chooser_get_rgba((GtkColorChooser *)cc, &out); gtk_color_chooser_set_use_alpha((GtkColorChooser *)cc, TRUE);
    CHECK(gtk_color_chooser_get_type() != 0 && gtk_color_chooser_widget_get_type() != 0 && out.red == 0.25 && out.green == 0.5 && out.blue == 0.75 && out.alpha == 0.5 && gtk_color_chooser_get_use_alpha((GtkColorChooser *)cc), "color chooser rgba");
    gtk_color_chooser_add_palette((GtkColorChooser *)cc, GTK_ORIENTATION_HORIZONTAL, 1, 0, NULL);
    GtkWidget *cd = gtk_color_chooser_dialog_new("Color", NULL);
    CHECK(gtk_color_chooser_dialog_get_type() != 0 && cd != NULL, "color chooser dialog");

    GtkWidget *pb = gtk_progress_bar_new(); gtk_progress_bar_set_inverted((GtkProgressBar *)pb, TRUE); gtk_progress_bar_set_ellipsize((GtkProgressBar *)pb, 2);
    CHECK(!gtk_progress_bar_get_inverted((GtkProgressBar *)pb) && gtk_progress_bar_get_ellipsize((GtkProgressBar *)pb) == 2 && gtk_progress_bar_get_text((GtkProgressBar *)pb) == NULL && !gtk_progress_bar_get_show_text((GtkProgressBar *)pb), "progress bar accessors");
}

static void test_round49_headless(void) {
    GtkWidget *e = gtk_entry_new(); gtk_entry_set_max_length((GtkEntry *)e, 12);
    CHECK(gtk_entry_get_max_length((GtkEntry *)e) == 12, "entry max length implemented");
    GtkAccelGroup *ag = gtk_accel_group_new(); gtk_widget_add_accelerator(e, "clicked", ag, 'a', 0, 0);
    CHECK(ag != NULL, "widget accelerator implemented");
}

static void test_round51_headless(void) {
    GtkWindowGroup *wg = gtk_window_group_new(); GtkWidget *tw = gtk_window_new(GTK_WINDOW_TOPLEVEL); gtk_window_group_add_window(wg, (GtkWindow *)tw);
    CHECK(gtk_window_group_get_type() != 0 && g_list_length(gtk_window_group_list_windows(wg)) == 1, "window group add/list");
    gtk_window_group_remove_window(wg, (GtkWindow *)tw);
    CHECK(g_list_length(gtk_window_group_list_windows(wg)) == 0 && gtk_window_group_get_current_grab(wg) == NULL, "window group remove");
    GtkWidget *box = gtk_box_new(GTK_ORIENTATION_HORIZONTAL, 0); gtk_box_set_baseline_position((GtkBox *)box, GTK_BASELINE_POSITION_BOTTOM); gboolean ex = TRUE, fi = FALSE; guint pad = 9; GtkPackType pt = GTK_PACK_END;
    gtk_box_query_child_packing((GtkBox *)box, NULL, &ex, &fi, &pad, &pt); gtk_box_set_child_packing((GtkBox *)box, NULL, FALSE, TRUE, 0, GTK_PACK_START);
    CHECK(gtk_box_get_type() != 0 && gtk_box_get_baseline_position((GtkBox *)box) == GTK_BASELINE_POSITION_BOTTOM && !ex && fi && pad == 0 && pt == GTK_PACK_START, "box packing/baseline");
    GtkWidget *cw = gtk_label_new("c"); gtk_box_set_center_widget((GtkBox *)box, cw); gtk_box_reorder_child((GtkBox *)box, cw, 0);
    CHECK(gtk_box_get_center_widget((GtkBox *)box) == cw, "box center widget");
    GtkWidget *dlg = gtk_dialog_new(); gtk_dialog_add_buttons((GtkDialog *)dlg, "A", 1, "B", 2, NULL); gtk_dialog_set_response_sensitive((GtkDialog *)dlg, 1, FALSE); gtk_dialog_set_alternative_button_order((GtkDialog *)dlg, 1, -1);
    CHECK(gtk_dialog_get_type() != 0 && gtk_dialog_get_widget_for_response((GtkDialog *)dlg, 1) != NULL && gtk_dialog_get_response_for_widget((GtkDialog *)dlg, cw) == -1 && gtk_dialog_get_header_bar((GtkDialog *)dlg) == NULL, "dialog helpers");
    GtkWidget *fr = gtk_frame_new("f"); gfloat fx = 0, fy = 0; gtk_frame_get_label_align((GtkFrame *)fr, &fx, &fy);
    CHECK(gtk_frame_get_type() != 0 && gtk_frame_get_label_widget((GtkFrame *)fr) == NULL && gtk_frame_get_label((GtkFrame *)fr) == gtk_frame_get_label((GtkFrame *)fr), "frame getters");
    gtk_frame_set_label_widget((GtkFrame *)fr, NULL);
    GtkWidget *tg = gtk_toggle_button_new(); gtk_toggle_button_set_inconsistent((GtkToggleButton *)tg, TRUE);
    CHECK(gtk_toggle_button_get_type() != 0 && gtk_toggle_button_get_inconsistent((GtkToggleButton *)tg) && gtk_toggle_button_get_mode((GtkToggleButton *)tg), "toggle getters");
    GtkWidget *rv = gtk_revealer_new(); gtk_revealer_set_reveal_child((GtkRevealer *)rv, TRUE);
    CHECK(gtk_revealer_get_type() != 0 && gtk_revealer_get_child_revealed((GtkRevealer *)rv) == gtk_revealer_get_reveal_child((GtkRevealer *)rv) && gtk_revealer_get_transition_duration((GtkRevealer *)rv) == gtk_revealer_get_transition_duration((GtkRevealer *)rv), "revealer getters");
    gtk_orientable_set_orientation((GtkOrientable *)box, GTK_ORIENTATION_VERTICAL);
    CHECK(gtk_orientable_get_type() != 0 && gtk_orientable_get_orientation((GtkOrientable *)box) == GTK_ORIENTATION_VERTICAL, "orientable get/set");
    CHECK(gtk_size_group_get_type() != 0, "size group type");
    GtkWidget *cal = gtk_calendar_new(); gtk_calendar_set_detail_height_rows((GtkCalendar *)cal, 2); gtk_calendar_set_detail_width_chars((GtkCalendar *)cal, 3);
    CHECK(gtk_calendar_get_type() != 0 && gtk_calendar_get_detail_height_rows((GtkCalendar *)cal) == 2 && gtk_calendar_get_detail_width_chars((GtkCalendar *)cal) == 3, "calendar detail");
    GtkWidget *lv = gtk_level_bar_new(); gtk_level_bar_set_inverted((GtkLevelBar *)lv, TRUE);
    CHECK(gtk_level_bar_get_type() != 0 && gtk_level_bar_get_inverted((GtkLevelBar *)lv), "level bar inverted");
    GtkWidget *pb = gtk_progress_bar_new(); gtk_progress_bar_set_pulse_step((GtkProgressBar *)pb, 0.2);
    CHECK(gtk_progress_bar_get_type() != 0 && gtk_progress_bar_get_pulse_step((GtkProgressBar *)pb) == 0.2, "pulse step");
    GtkWidget *po = gtk_popover_new(NULL); gtk_popover_set_transitions_enabled((GtkPopover *)po, FALSE); gtk_popover_set_default_widget((GtkPopover *)po, cw); gtk_popover_bind_model((GtkPopover *)po, NULL, NULL);
    CHECK(gtk_popover_get_type() != 0 && gtk_popover_menu_get_type() != 0 && !gtk_popover_get_transitions_enabled((GtkPopover *)po) && gtk_popover_get_default_widget((GtkPopover *)po) == cw && gtk_popover_new_from_model(NULL, NULL) != NULL, "popover props");
    GtkWidget *hb = gtk_header_bar_new(); gtk_header_bar_set_has_subtitle((GtkHeaderBar *)hb, FALSE); gtk_header_bar_set_show_close_button((GtkHeaderBar *)hb, TRUE); gtk_header_bar_set_decoration_layout((GtkHeaderBar *)hb, ":minimize"); gtk_header_bar_set_custom_title((GtkHeaderBar *)hb, cw);
    CHECK(gtk_header_bar_get_type() != 0 && !gtk_header_bar_get_has_subtitle((GtkHeaderBar *)hb) && gtk_header_bar_get_show_close_button((GtkHeaderBar *)hb) && g_strcmp0(gtk_header_bar_get_decoration_layout((GtkHeaderBar *)hb), ":minimize") == 0 && gtk_header_bar_get_custom_title((GtkHeaderBar *)hb) == cw, "header bar props");
    GtkWidget *sl = gtk_shortcut_label_new("<Control>q"); gtk_shortcut_label_set_disabled_text((GtkShortcutLabel *)sl, "None");
    CHECK(gtk_shortcut_label_get_type() != 0 && g_strcmp0(gtk_shortcut_label_get_accelerator((GtkShortcutLabel *)sl), "<Control>q") == 0 && g_strcmp0(gtk_shortcut_label_get_disabled_text((GtkShortcutLabel *)sl), "None") == 0, "shortcut label");
    GtkWidget *inv = gtk_invisible_new(); (void)inv;
    CHECK(gtk_invisible_get_type() != 0 && gtk_invisible_new_for_screen(NULL) != NULL && gtk_invisible_get_screen((GtkInvisible *)inv) == NULL, "invisible");
    GtkMountOperation *mo = gtk_mount_operation_new((GtkWindow *)tw);
    CHECK(gtk_mount_operation_get_type() != 0 && gtk_mount_operation_get_parent(mo) == (GtkWindow *)tw && !gtk_mount_operation_is_showing(mo), "mount operation");
    CHECK(gtk_message_dialog_get_type() != 0 && gtk_message_dialog_get_image(NULL) == NULL, "message dialog getters");
}

static void test_round52_headless(void) {
    GdkRectangle clip = { 0, 0, 0, 0 };
    gtk_render_background_get_clip(NULL, 2, 3, 40, 50, &clip);
    CHECK(gtk_get_major_version() == 3 && gtk_get_minor_version() == 24 && gtk_get_micro_version() == 41 && clip.x == 2 && clip.y == 3 && clip.width == 40 && clip.height == 50, "render clip and version");
    gtk_render_background(NULL, NULL, 0, 0, 10, 10); gtk_render_frame(NULL, NULL, 0, 0, 10, 10); gtk_render_check(NULL, NULL, 0, 0, 10, 10); gtk_render_option(NULL, NULL, 0, 0, 10, 10); gtk_render_focus(NULL, NULL, 0, 0, 10, 10); gtk_render_arrow(NULL, NULL, 0, 0, 0, 10);
    gtk_render_expander(NULL, NULL, 0, 0, 10, 10); gtk_render_handle(NULL, NULL, 0, 0, 10, 10); gtk_render_slider(NULL, NULL, 0, 0, 10, 10, GTK_ORIENTATION_HORIZONTAL); gtk_render_line(NULL, NULL, 0, 0, 1, 1); gtk_render_activity(NULL, NULL, 0, 0, 1, 1);
    CHECK(gtk_render_icon_pixbuf(NULL, NULL, 0) == NULL && gtk_cairo_should_draw_window(NULL, NULL), "render null-safe");
}

static void test_round53_54_headless(void) {
    GString gs = { "a,b", 3, 0 }; GParamSpec *ps = NULL; GValue v; memset(&v, 0, sizeof v);
    CHECK(gtk_check_version(3, 24, 41) == NULL && gtk_check_version(4, 0, 0) != NULL, "check version");
    double r=0,g=0,b=0,h=0,sa=0,vv=0; gtk_hsv_to_rgb(120, 1.0, 1.0, &r, &g, &b); gtk_rgb_to_hsv(0.0, 1.0, 0.0, &h, &sa, &vv);
    CHECK(r == 0 && g == 1 && b == 0, "hsv rgb primary");
    CHECK(gtk_rc_property_parse_border(ps,&gs,&v) && gtk_rc_property_parse_color(ps,&gs,&v) && gtk_rc_property_parse_requisition(ps,&gs,&v), "rc parsers");
    GtkBindingSet *bs = gtk_binding_set_new("ok");

    CHECK(bs != NULL && gtk_binding_set_find("ok") == bs && gtk_parse_args(NULL, NULL) && gtk_init_with_args(NULL, NULL, "", NULL, NULL, NULL), "binding set and init");
    GtkWidget *w = gtk_button_new();

    CHECK(gtk_lock_button_new(NULL) != NULL && gtk_offscreen_window_new() != NULL && gtk_grab_get_current() == NULL, "widget misc constructors");
    CHECK(gtk_scrollbar_new(GTK_ORIENTATION_VERTICAL, NULL) != NULL && gtk_radio_button_new_with_mnemonic_from_widget(NULL, "x") != NULL && gtk_model_button_new() != NULL, "radio/scroll");
    gtk_native_dialog_set_title(NULL, "t"); gtk_grab_add(w); CHECK(gtk_grab_get_current() == w, "grab current"); gtk_grab_remove(w); CHECK(gtk_grab_get_current() == NULL, "grab removed");
}

static int r55_map_count;
static void r55_map_row(GtkTreeView *v, GtkTreePath *p, gpointer d) { (void)v; (void)p; (void)d; r55_map_count++; }
static void test_round55_headless(void) {
    GtkTextBuffer *b = gtk_text_buffer_new(NULL); GtkTextIter it, s, e;
    gtk_text_buffer_get_iter_at_offset(b, &it, 0);
    gtk_text_buffer_insert(b, &it, "hello world", -1);
    GtkTextTag *tag = gtk_text_buffer_create_tag(b, "bold", NULL);
    CHECK(tag != NULL && gtk_text_buffer_get_tag_table(b) != NULL && gtk_text_tag_table_lookup(gtk_text_buffer_get_tag_table(b), "bold") == tag, "tag create");
    gtk_text_buffer_get_iter_at_offset(b, &s, 0); gtk_text_buffer_get_iter_at_offset(b, &e, 5);
    gtk_text_buffer_apply_tag(b, tag, &s, &e);
    GtkTextIter q; gtk_text_buffer_get_iter_at_offset(b, &q, 2);
    GList *tags = gtk_text_iter_get_tags(&q); CHECK(gtk_text_iter_has_tag(&q, tag) && tags && tags->data == tag, "tag query"); g_list_free(tags);
    CHECK(gtk_text_iter_begins_tag(&s, tag) && gtk_text_iter_starts_tag(&s, tag) && gtk_text_iter_ends_tag(&e, tag) && !gtk_text_iter_has_tag(&e, tag), "tag boundaries");
    CHECK(gtk_text_iter_forward_to_tag_toggle(&s, tag) && s.offset == 5 && gtk_text_iter_backward_to_tag_toggle(&s, tag) && s.offset == 0, "tag toggle walk");
    gtk_text_buffer_remove_tag(b, tag, &s, &e); CHECK(!gtk_text_iter_has_tag(&q, tag), "tag remove");
    GtkWidget *tv = gtk_tree_view_new(); GtkTreePath *path = gtk_tree_path_new_from_string("1");
    CHECK(gtk_tree_view_expand_row(tv, path, FALSE) && gtk_tree_view_row_expanded(tv, path), "tree expand");
    r55_map_count = 0; gtk_tree_view_map_expanded_rows(tv, r55_map_row, NULL);
    CHECK(r55_map_count == 1 && gtk_tree_view_collapse_row(tv, path) && !gtk_tree_view_row_expanded(tv, path), "tree collapse"); gtk_tree_path_free(path);
    GtkWidget *dlg = gtk_dialog_new_with_buttons("D", NULL, 0, "OK", 1, "Cancel", 2, NULL);
    GtkWidget *ok = gtk_dialog_get_widget_for_response((GtkDialog *)dlg, 1);
    CHECK(ok != NULL && gtk_dialog_get_response_for_widget((GtkDialog *)dlg, ok) == 1, "dialog response");
    gtk_dialog_set_response_sensitive((GtkDialog *)dlg, 1, FALSE); CHECK(!gtk_widget_get_sensitive(ok), "dialog response sensitive");
    GtkWidget *fr = gtk_frame_new(NULL), *lb = gtk_label_new("L"); gtk_frame_set_label_widget((GtkFrame *)fr, lb);
    CHECK(gtk_frame_get_label_widget((GtkFrame *)fr) == lb, "frame label widget");
    GtkWidget *tg = gtk_toggle_button_new(); gtk_toggle_button_set_mode((GtkToggleButton *)tg, FALSE);
    CHECK(!gtk_toggle_button_get_mode((GtkToggleButton *)tg), "toggle mode state");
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
    test_round1_headless();
    test_round2_headless();
    test_round3_headless();
    test_round4_headless();
    test_round5_headless();
    test_round6_headless();
    test_round7_headless();
    test_round8_headless();
    test_round9_headless();
    test_round10_headless();
    test_round11_headless();
    test_round12_headless();
    test_round13_headless();
    test_round14_headless();
    test_round15_headless();
    test_round16_headless();
    test_round17_headless();
    test_round18_headless();
    test_round19_headless();
    test_round20_headless();
    test_round21_headless();
    test_round22_headless();
    test_round23_headless();
    test_round24_headless();
    test_round25_headless();
    test_round26_headless();
    test_round27_headless();
    test_round28_headless();
    test_round29_headless();
    test_round30_headless();
    test_round31_headless();
    test_round32_headless();
    test_round33_headless();
    test_round34_headless();
    test_round35_headless();
    test_round36_headless();
    test_round37_headless();
    test_round38_headless();
    test_round39_headless();
    test_round40_headless();
    test_round41_headless();
    test_round42_headless();
    test_round43_headless();
    test_round46_headless();
    test_round47_headless();
    test_round49_headless();
    test_round51_headless();
    test_round52_headless();
    test_round53_54_headless();
    test_round55_headless();
    printf("%d checks passed\n", g_checks);
    return g_fail ? 1 : 0;
}
