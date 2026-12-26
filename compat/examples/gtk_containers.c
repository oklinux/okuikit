/* gtk_containers.c — standard GTK3 API demo for Round-1 container/feedback widgets */
#include <gtk/gtk.h>

static GtkWidget *g_status;
static guint g_ctx;
static GtkWidget *g_spinner;

static void on_info_response(GtkInfoBar *bar, gint response, gpointer data) {
    (void)bar; (void)data;
    const char *msg = response == GTK_RESPONSE_CLOSE ? "提示条已关闭" : "提示条：已确认";
    gtk_statusbar_push(GTK_STATUSBAR(g_status), g_ctx, msg);
}
static void on_row_selected(GtkListBox *box, GtkListBoxRow *row, gpointer data) {
    (void)box; (void)data;
    if (!row) return;
    char buf[80];
    g_snprintf(buf, sizeof(buf), "已选中列表项 #%d", gtk_list_box_row_get_index(row) + 1);
    gtk_statusbar_push(GTK_STATUSBAR(g_status), g_ctx, buf);
}
static void on_flow_activated(GtkFlowBox *box, GtkFlowBoxChild *child, gpointer data) {
    (void)box; (void)data;
    char buf[80];
    g_snprintf(buf, sizeof(buf), "已打开磁贴 #%d", gtk_flow_box_child_get_index(child) + 1);
    gtk_statusbar_push(GTK_STATUSBAR(g_status), g_ctx, buf);
}
static void on_refresh(GtkButton *btn, gpointer data) {
    (void)btn; (void)data;
    gtk_level_bar_set_value(GTK_LEVEL_BAR(data), 100.0);
    gtk_statusbar_push(GTK_STATUSBAR(g_status), g_ctx, "刷新完成：进度 100%");
}
static void on_toggle_spin(GtkButton *btn, gpointer data) {
    (void)btn; (void)data;
    gboolean sp = gtk_spinner_get_spinning(GTK_SPINNER(g_spinner));
    gtk_spinner_set_spinning(GTK_SPINNER(g_spinner), !sp);
    gtk_statusbar_push(GTK_STATUSBAR(g_status), g_ctx, sp ? "同步已暂停" : "同步中…");
}

static void on_activate(GtkApplication *app, gpointer data) {
    (void)data;
    GtkWidget *win = gtk_application_window_new(app);
    gtk_window_set_title(GTK_WINDOW(win), "okuikit GTK3 · 容器与反馈控件");
    gtk_window_set_default_size(GTK_WINDOW(win), 960, 620);

    GtkWidget *header = gtk_header_bar_new();
    gtk_header_bar_set_title(GTK_HEADER_BAR(header), "容器与反馈控件");
    gtk_header_bar_set_subtitle(GTK_HEADER_BAR(header), "Paned / ListBox / FlowBox / ActionBar / InfoBar / SearchBar / Spinner / LevelBar");
    gtk_header_bar_set_show_close_button(GTK_HEADER_BAR(header), TRUE);
    gtk_window_set_titlebar(GTK_WINDOW(win), header);

    GtkWidget *root = gtk_box_new(GTK_ORIENTATION_VERTICAL, 0);
    gtk_container_add(GTK_CONTAINER(win), root);

    /* InfoBar */
    GtkWidget *info = gtk_info_bar_new_with_buttons("知道了", GTK_RESPONSE_OK, NULL);
    gtk_info_bar_set_message_type(GTK_INFO_BAR(info), GTK_MESSAGE_INFO);
    gtk_info_bar_set_show_close_button(GTK_INFO_BAR(info), TRUE);
    gtk_container_add(GTK_CONTAINER(gtk_info_bar_get_content_area(GTK_INFO_BAR(info))),
                      gtk_label_new("这是一个 GtkInfoBar：左侧色条表示消息类型，右侧提供响应按钮与关闭按钮。"));
    g_signal_connect(info, "response", G_CALLBACK(on_info_response), NULL);
    gtk_box_pack_start(GTK_BOX(root), info, FALSE, FALSE, 0);

    /* SearchBar */
    GtkWidget *sbar = gtk_search_bar_new();
    gtk_search_bar_connect_entry(GTK_SEARCH_BAR(sbar), gtk_search_bar_get_entry(GTK_SEARCH_BAR(sbar)));
    gtk_search_entry_set_placeholder_text(GTK_SEARCH_ENTRY(gtk_search_bar_get_entry(GTK_SEARCH_BAR(sbar))), "搜索示例内容…");
    gtk_box_pack_start(GTK_BOX(root), sbar, FALSE, FALSE, 0);

    /* Paned: left ListBox, right content column */
    GtkWidget *paned = gtk_paned_new(GTK_ORIENTATION_HORIZONTAL);
    gtk_paned_set_position(GTK_PANED(paned), 230);
    gtk_widget_set_vexpand(paned, TRUE);
    gtk_box_pack_start(GTK_BOX(root), paned, TRUE, TRUE, 0);

    GtkWidget *list = gtk_list_box_new();
    const char *items[] = { "收件箱", "草稿箱", "已发送", "垃圾邮件", "回收站" };
    for (int i = 0; i < 5; i++) {
        GtkWidget *row = gtk_list_box_row_new();
        GtkWidget *lbl = gtk_label_new(items[i]);
        gtk_label_set_xalign(GTK_LABEL(lbl), 0.0f);
        gtk_list_box_row_set_child(GTK_LIST_BOX_ROW(row), lbl);
        gtk_list_box_append(GTK_LIST_BOX(list), row);
    }
    g_signal_connect(list, "row-selected", G_CALLBACK(on_row_selected), NULL);
    gtk_paned_add1(GTK_PANED(paned), list);

    GtkWidget *right = gtk_box_new(GTK_ORIENTATION_VERTICAL, 6);
    gtk_container_set_border_width(GTK_CONTAINER(right), 10);
    gtk_paned_add2(GTK_PANED(paned), right);

    GtkWidget *flow = gtk_flow_box_new();
    gtk_flow_box_set_selection_mode(GTK_FLOW_BOX(flow), GTK_SELECTION_SINGLE);
    gtk_flow_box_set_column_spacing(GTK_FLOW_BOX(flow), 8);
    gtk_flow_box_set_row_spacing(GTK_FLOW_BOX(flow), 8);
    gtk_widget_set_size_request(flow, -1, 150);
    const char *tiles[] = { "项目", "文档", "图片", "音乐", "视频", "下载", "桌面", "回收站" };
    for (int i = 0; i < 8; i++) {
        GtkWidget *fc = gtk_flow_box_child_new();
        GtkWidget *lbl = gtk_label_new(tiles[i]);
        gtk_flow_box_child_set_child(GTK_FLOW_BOX_CHILD(fc), lbl);
        gtk_flow_box_append(GTK_FLOW_BOX(flow), fc);
    }
    g_signal_connect(flow, "child-activated", G_CALLBACK(on_flow_activated), NULL);
    gtk_box_pack_start(GTK_BOX(right), flow, FALSE, FALSE, 0);

    /* LevelBar + spinner row */
    GtkWidget *grid = gtk_grid_new();
    gtk_grid_set_row_spacing(GTK_GRID(grid), 8);
    gtk_grid_set_column_spacing(GTK_GRID(grid), 10);
    GtkWidget *level = gtk_level_bar_new_for_interval(0.0, 100.0);
    gtk_level_bar_set_mode(GTK_LEVEL_BAR(level), GTK_LEVEL_BAR_MODE_CONTINUOUS);
    gtk_level_bar_add_offset_value(GTK_LEVEL_BAR(level), "target", 80.0);
    gtk_level_bar_set_value(GTK_LEVEL_BAR(level), 65.0);
    gtk_widget_set_hexpand(level, TRUE);
    gtk_grid_attach(GTK_GRID(grid), gtk_label_new("同步进度"), 0, 0, 1, 1);
    gtk_grid_attach(GTK_GRID(grid), level, 1, 0, 1, 1);

    g_spinner = gtk_spinner_new();
    gtk_spinner_start(GTK_SPINNER(g_spinner));
    GtkWidget *spinrow = gtk_box_new(GTK_ORIENTATION_HORIZONTAL, 8);
    gtk_box_pack_start(GTK_BOX(spinrow), g_spinner, FALSE, FALSE, 0);
    gtk_box_pack_start(GTK_BOX(spinrow), gtk_label_new("正在同步 42 个文件…"), FALSE, FALSE, 0);
    gtk_grid_attach(GTK_GRID(grid), spinrow, 0, 1, 1, 1);
    GtkWidget *toggle = gtk_button_new_with_label("暂停 / 继续同步");
    g_signal_connect(toggle, "clicked", G_CALLBACK(on_toggle_spin), NULL);
    gtk_grid_attach(GTK_GRID(grid), toggle, 1, 1, 1, 1);
    gtk_box_pack_start(GTK_BOX(right), grid, FALSE, FALSE, 0);

    /* ActionBar */
    GtkWidget *abar = gtk_action_bar_new();
    GtkWidget *newbtn = gtk_button_new_with_label("新建");
    GtkWidget *refresh = gtk_button_new_with_label("刷新进度");
    g_signal_connect(refresh, "clicked", G_CALLBACK(on_refresh), level);
    gtk_action_bar_pack_start(GTK_ACTION_BAR(abar), newbtn);
    gtk_action_bar_pack_end(GTK_ACTION_BAR(abar), refresh);
    gtk_action_bar_set_center_widget(GTK_ACTION_BAR(abar), gtk_label_new("GtkActionBar"));
    gtk_box_pack_end(GTK_BOX(right), abar, FALSE, FALSE, 0);

    /* Statusbar */
    g_status = gtk_statusbar_new();
    g_ctx = gtk_statusbar_get_context_id(GTK_STATUSBAR(g_status), "demo");
    gtk_statusbar_push(GTK_STATUSBAR(g_status), g_ctx, "就绪：点击左侧列表、磁贴或“刷新进度”查看状态栏变化");
    gtk_box_pack_end(GTK_BOX(root), g_status, FALSE, FALSE, 0);

    gtk_widget_show_all(win);
}

int main(int argc, char **argv) {
    GtkApplication *app = gtk_application_new("org.okuikit.Containers", G_APPLICATION_FLAGS_NONE);
    g_signal_connect(app, "activate", G_CALLBACK(on_activate), NULL);
    int status = g_application_run(G_APPLICATION(app), argc, argv);
    g_object_unref(app);
    return status;
}
