/* gtk_round11.c — GtkLabel / GtkEntry / GtkComboBox / GtkWindow extra property demo. */
#include <gtk/gtk.h>
#include <stdio.h>
#include <string.h>

static GtkWidget *g_entry, *g_label, *g_combo, *g_status;
static GtkWidget *g_win;

static void refresh(const char *lead) {
    gint ww = 0, wh = 0, wx = 0, wy = 0;
    gtk_window_get_size(GTK_WINDOW(g_win), &ww, &wh);
    gtk_window_get_position(GTK_WINDOW(g_win), &wx, &wy);
    gint s = 0, e = 0;
    gboolean sel = gtk_label_get_selection_bounds(GTK_LABEL(g_label), &s, &e);
    char buf[640];
    snprintf(buf, sizeof(buf),
             "%s｜窗口 %dx%d@%d,%d 透明度=%.2f 最大化=%d｜标签 角度=%.0f 换行=%d 行数=%d 选区=%d(%d,%d)｜输入框 帧=%d 对齐=%.2f 进度=%.2f 长度=%d｜下拉 标题=%s 入口=%d 行跨度=%d",
             lead, ww, wh, wx, wy, gtk_window_get_opacity(GTK_WINDOW(g_win)),
             gtk_window_is_maximized(GTK_WINDOW(g_win)),
             gtk_label_get_angle(GTK_LABEL(g_label)), gtk_label_get_line_wrap(GTK_LABEL(g_label)),
             gtk_label_get_lines(GTK_LABEL(g_label)), sel, s, e,
             gtk_entry_get_has_frame(GTK_ENTRY(g_entry)), gtk_entry_get_alignment(GTK_ENTRY(g_entry)),
             gtk_entry_get_progress_fraction(GTK_ENTRY(g_entry)), gtk_entry_get_text_length(GTK_ENTRY(g_entry)),
             gtk_combo_box_get_title(GTK_COMBO_BOX(g_combo)), gtk_combo_box_get_has_entry(GTK_COMBO_BOX(g_combo)),
             gtk_combo_box_get_row_span_column(GTK_COMBO_BOX(g_combo)));
    gtk_label_set_text(GTK_LABEL(g_status), buf);
}
static void on_label_style(GtkButton *b, gpointer d) {
    (void)b; (void)d;
    gtk_label_set_markup_with_mnemonic(GTK_LABEL(g_label), "<i>标签：_已更新</i>");
    gtk_label_set_angle(GTK_LABEL(g_label), 0);
    gtk_label_set_line_wrap(GTK_LABEL(g_label), FALSE);
    gtk_label_set_selectable(GTK_LABEL(g_label), TRUE);
    gtk_label_select_region(GTK_LABEL(g_label), 3, 6);
    refresh("已更新标签：markup+mnemonic、选区 3..6");
}
static void on_entry_props(GtkButton *b, gpointer d) {
    (void)b; (void)d;
    gboolean frame = gtk_entry_get_has_frame(GTK_ENTRY(g_entry));
    gtk_entry_set_has_frame(GTK_ENTRY(g_entry), !frame);
    gtk_entry_set_alignment(GTK_ENTRY(g_entry), frame ? 0.5f : 0.0f);
    double p = gtk_entry_get_progress_fraction(GTK_ENTRY(g_entry));
    gtk_entry_set_progress_fraction(GTK_ENTRY(g_entry), p >= 0.99 ? 0.0 : p + 0.25);
    refresh(frame ? "输入框：去边框、居中、进度 -0.25" : "输入框：加边框、左对齐、进度 +0.25");
}
static void on_combo_props(GtkButton *b, gpointer d) {
    (void)b; (void)d;
    gtk_combo_box_set_title(GTK_COMBO_BOX(g_combo), "已选标题");
    gtk_combo_box_set_wrap_width(GTK_COMBO_BOX(g_combo), 2);
    gtk_combo_box_set_row_span_column(GTK_COMBO_BOX(g_combo), 2);
    gtk_combo_box_set_button_sensitivity(GTK_COMBO_BOX(g_combo), 0);
    refresh("下拉：标题=已选标题 换行宽=2 行跨度=2 灵敏度=0");
}
static void on_window_props(GtkButton *b, gpointer d) {
    (void)b; (void)d;
    gboolean max = gtk_window_is_maximized(GTK_WINDOW(g_win));
    gtk_window_maximize(GTK_WINDOW(g_win));
    if (max) gtk_window_unmaximize(GTK_WINDOW(g_win));
    double op = gtk_window_get_opacity(GTK_WINDOW(g_win)) > 0.8 ? 0.92 : 1.0;
    gtk_window_set_opacity(GTK_WINDOW(g_win), op);
    gtk_window_set_deletable(GTK_WINDOW(g_win), !gtk_window_get_deletable(GTK_WINDOW(g_win)));
    refresh(max ? "窗口：取消最大化、恢复透明度" : "窗口：最大化（状态标志）、降低透明度、切换可删除");
}
static void on_geometry(GtkButton *b, gpointer d) {
    (void)b; (void)d;
    gtk_window_parse_geometry(GTK_WINDOW(g_win), "920x560+40+30");
    refresh("窗口：parse_geometry 920x560+40+30");
}

int main(int argc, char **argv) {
    gtk_init(&argc, &argv);
    g_win = gtk_window_new(GTK_WINDOW_TOPLEVEL);
    gtk_window_set_title(GTK_WINDOW(g_win), "标签/输入框/下拉/窗口属性示例");
    gtk_window_set_default_size(GTK_WINDOW(g_win), 900, 520);
    GtkWidget *root = gtk_box_new(GTK_ORIENTATION_VERTICAL, 10);
    gtk_widget_set_margin_start(root, 16); gtk_widget_set_margin_end(root, 16);
    gtk_widget_set_margin_top(root, 14); gtk_widget_set_margin_bottom(root, 14);
    gtk_container_add(GTK_CONTAINER(g_win), root);

    g_label = gtk_label_new_with_mnemonic("_标签：初始");
    gtk_box_pack_start(GTK_BOX(root), g_label, FALSE, FALSE, 0);
    gtk_label_set_max_width_chars(GTK_LABEL(g_label), 40);
    gtk_label_set_width_chars(GTK_LABEL(g_label), 20);

    g_entry = gtk_entry_new();
    gtk_entry_set_text(GTK_ENTRY(g_entry), "okuikit demo");
    gtk_entry_set_width_chars(GTK_ENTRY(g_entry), 24);
    gtk_entry_set_placeholder_text(GTK_ENTRY(g_entry), "占位提示");
    gtk_entry_set_activates_default(GTK_ENTRY(g_entry), TRUE);
    gtk_entry_set_icon_from_icon_name(GTK_ENTRY(g_entry), GTK_ENTRY_ICON_SECONDARY, "edit-clear");
    gtk_box_pack_start(GTK_BOX(root), g_entry, FALSE, FALSE, 0);

    g_combo = gtk_combo_box_new_with_entry();
    gtk_combo_box_text_append_text(GTK_COMBO_BOX_TEXT(g_combo), "第一项");
    gtk_combo_box_text_append_text(GTK_COMBO_BOX_TEXT(g_combo), "第二项");
    gtk_combo_box_set_active(GTK_COMBO_BOX(g_combo), 0);
    gtk_box_pack_start(GTK_BOX(root), g_combo, FALSE, FALSE, 0);

    GtkWidget *grid = gtk_grid_new();
    gtk_grid_set_column_spacing(GTK_GRID(grid), 8);
    gtk_grid_set_row_spacing(GTK_GRID(grid), 8);
    gtk_box_pack_start(GTK_BOX(root), grid, FALSE, FALSE, 0);
    const char *labels[] = {"更新标签样式/选区", "输入框：边框/对齐/进度", "下拉：标题/跨度/灵敏度", "窗口：最大化/透明度/可删除", "parse_geometry 改尺寸"};
    void (*cbs[])(GtkButton *, gpointer) = {on_label_style, on_entry_props, on_combo_props, on_window_props, on_geometry};
    for (int i = 0; i < 5; i++) {
        GtkWidget *bt = gtk_button_new_with_label(labels[i]);
        gtk_grid_attach(GTK_GRID(grid), bt, i % 3, i / 3, 1, 1);
        g_signal_connect(bt, "clicked", G_CALLBACK(cbs[i]), NULL);
    }

    g_status = gtk_label_new("尚未操作");
    gtk_widget_set_margin_top(g_status, 10);
    gtk_box_pack_start(GTK_BOX(root), g_status, FALSE, FALSE, 0);

    gtk_widget_show_all(g_win);
    refresh("初始状态");
    g_signal_connect(g_win, "destroy", G_CALLBACK(gtk_main_quit), NULL);
    gtk_main();
    return 0;
}
