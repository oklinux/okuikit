/* test_std.c - tests for the okuikit standard ok_* API layer (2000 wrappers) */
#include "okuikit.h"
#include <stdio.h>
#include <string.h>

static int g_checks = 0;
static int g_fail = 0;
#define CHECK(cond, msg) do { \
    g_checks++; \
    if (!(cond)) { g_fail++; fprintf(stderr, "FAIL: %s (%s:%d)\n", msg, __FILE__, __LINE__); } \
} while (0)

static void test_version_and_init(void) {
    CHECK(OK_MAJOR_VERSION == 3, "OK_MAJOR_VERSION");
    CHECK(OK_CHECK_VERSION(3, 24, 0), "OK_CHECK_VERSION");
    CHECK(ok_init_check(NULL, NULL), "ok_init_check");
}

static void test_window_and_widgets(void) {
    OkWidget *win = ok_window_new(OK_WINDOW_TOPLEVEL);
    CHECK(win != NULL, "ok_window_new");
    ok_window_set_title(win, "okuikit-std");
    CHECK(strcmp(ok_window_get_title(win), "okuikit-std") == 0, "ok_window_get_title");
    ok_window_set_default_size(win, 320, 200);
    int w = 0, h = 0;
    ok_window_get_default_size(win, &w, &h);
    CHECK(w == 320 && h == 200, "ok_window_get_default_size");

    OkWidget *box = ok_box_new(OK_ORIENTATION_VERTICAL, 4);
    CHECK(box != NULL, "ok_box_new");
    OkWidget *label = ok_label_new("hello");
    CHECK(strcmp(ok_label_get_text((OkLabel *)label), "hello") == 0, "ok_label_get_text");
    OkWidget *button = ok_button_new_with_label("Go");
    ok_button_clicked((OkButton *)button);
    OkWidget *entry = ok_entry_new();
    ok_entry_set_text((OkEntry *)entry, "abc");
    CHECK(strcmp(ok_entry_get_text((OkEntry *)entry), "abc") == 0, "ok_entry_get_text");
    OkWidget *check = ok_check_button_new_with_label("Enable");
    ok_toggle_button_set_active((OkToggleButton *)check, 1);
    CHECK(ok_toggle_button_get_active((OkToggleButton *)check) == 1, "ok_toggle_button_get_active");
    OkWidget *spin = ok_spin_button_new_with_range(0, 10, 1);
    ok_spin_button_set_value((OkSpinButton *)spin, 4.0);
    CHECK(ok_spin_button_get_value((OkSpinButton *)spin) == 4.0, "ok_spin_button_get_value");
    OkWidget *scale = ok_scale_new_with_range(OK_ORIENTATION_HORIZONTAL, 0, 100, 1);
    ok_range_set_value((OkRange *)scale, 42);
    CHECK(ok_range_get_value((OkRange *)scale) == 42, "ok_range_get_value");
    OkWidget *progress = ok_progress_bar_new();
    ok_progress_bar_set_fraction((OkProgressBar *)progress, 0.25);
    CHECK(ok_progress_bar_get_fraction((OkProgressBar *)progress) == 0.25, "ok_progress_bar_get_fraction");

    ok_box_pack_start((OkBox *)box, label, 0, 0, 0);
    ok_box_pack_start((OkBox *)box, button, 0, 0, 0);
    ok_box_pack_start((OkBox *)box, entry, 0, 0, 0);
    OkGList *children = ok_container_get_children((OkContainer *)box);
    CHECK(children != NULL, "ok_container_get_children");
    ok_g_list_free(children);
    ok_container_add((OkContainer *)win, box);
    ok_widget_set_sensitive(box, 0);
    CHECK(ok_widget_get_sensitive(box) == 0, "ok_widget_set_sensitive");
    ok_widget_set_sensitive(box, 1);
    ok_widget_set_size_request(label, 80, 20);
    int sw = 0, sh = 0;
    ok_widget_get_size_request(label, &sw, &sh);
    CHECK(sw == 80 && sh == 20, "ok_widget_get_size_request/ok_widget_get_size_request");
    ok_widget_show_all(win);
    CHECK(ok_widget_get_visible(label) != 0, "ok_widget_show_all/ok_widget_get_visible");
    ok_widget_destroy(win);
}

static void test_containers_and_selection(void) {
    OkWidget *frame = ok_frame_new("Title");
    CHECK(strcmp(ok_frame_get_label((OkFrame *)frame), "Title") == 0, "ok_frame_get_label");

    OkWidget *grid = ok_grid_new();
    OkWidget *l1 = ok_label_new("g1");
    OkWidget *l2 = ok_label_new("g2");
    ok_grid_attach((OkGrid *)grid, l1, 0, 0, 1, 1);
    ok_grid_attach((OkGrid *)grid, l2, 1, 0, 1, 1);
    ok_container_add((OkContainer *)frame, grid);

    OkWidget *notebook = ok_notebook_new();
    OkWidget *page1 = ok_label_new("p1");
    OkWidget *page2 = ok_label_new("p2");
    int p1 = ok_notebook_append_page((OkNotebook *)notebook, page1, ok_label_new("Tab1"));
    int p2 = ok_notebook_append_page((OkNotebook *)notebook, page2, ok_label_new("Tab2"));
    CHECK(p1 >= 0 && p2 >= 0, "ok_notebook_append_page");
    CHECK(ok_notebook_get_n_pages((OkNotebook *)notebook) == 2, "ok_notebook_get_n_pages");

    OkWidget *combo = ok_combo_box_text_new();
    ok_combo_box_text_append_text((OkComboBoxText *)combo, "one");
    ok_combo_box_text_append_text((OkComboBoxText *)combo, "two");
    ok_combo_box_set_active((OkComboBox *)combo, 1);
    CHECK(ok_combo_box_get_active((OkComboBox *)combo) == 1, "ok_combo_box_set/get_active");
    char *active = ok_combo_box_text_get_active_text((OkComboBoxText *)combo);
    CHECK(active && strcmp(active, "two") == 0, "ok_combo_box_text_get_active_text");
    ok_g_free(active);

    ok_widget_destroy(frame);
    ok_widget_destroy(notebook);
    ok_widget_destroy(combo);
}

static void test_models_and_text(void) {
    OkGType types[1] = { OK_TYPE_STRING };
    OkListStore *store = ok_list_store_newv(1, types);
    CHECK(store != NULL, "ok_list_store_newv");
    OkTreeIter it;
    ok_list_store_append(store, &it);
    ok_list_store_append(store, &it);
    CHECK(ok_tree_model_iter_n_children((OkTreeModel *)store, NULL) == 2, "ok_list_store_append/iter_n_children");
    OkWidget *view = ok_tree_view_new_with_model((OkTreeModel *)store);
    CHECK(view != NULL, "ok_tree_view_new_with_model");
    CHECK(ok_tree_view_get_model((OkTreeView *)view) == (OkTreeModel *)store, "ok_tree_view_get_model");

    OkTextBuffer *buf = ok_text_buffer_new(NULL);
    CHECK(buf != NULL, "ok_text_buffer_new");
    ok_text_buffer_set_text(buf, "hello", -1);
    OkTextIter start, end;
    ok_text_buffer_get_bounds(buf, &start, &end);
    char *text = ok_text_buffer_get_text(buf, &start, &end, 0);
    CHECK(text && strcmp(text, "hello") == 0, "ok_text_buffer_set_text/get_text");
    ok_g_free(text);
    OkWidget *tv = ok_text_view_new_with_buffer(buf);
    CHECK(tv != NULL, "ok_text_view_new_with_buffer");
    CHECK(ok_text_view_get_buffer((OkTextView *)tv) == buf, "ok_text_view_get_buffer");
    ok_widget_destroy(view);
    ok_widget_destroy(tv);
}

static void test_misc_helpers(void) {
    char *s = ok_g_strdup("okuikit");
    CHECK(s && strcmp(s, "okuikit") == 0, "ok_g_strdup");
    ok_g_free(s);
    OkWidget *area = ok_drawing_area_new();
    CHECK(area != NULL, "ok_drawing_area_new");
    ok_widget_destroy(area);
}

int main(void) {
    test_version_and_init();
    test_window_and_widgets();
    test_containers_and_selection();
    test_models_and_text();
    test_misc_helpers();
    printf("test_std: %d checks, %d failed\n", g_checks, g_fail);
    return g_fail ? 1 : 0;
}