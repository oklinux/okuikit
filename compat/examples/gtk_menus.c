/* gtk_menus.c — standard GTK3 API demo for Round-2 menu and toolbar widgets */
#include <gtk/gtk.h>

static GtkWidget *g_status;
static GtkWidget *g_text;
static GtkTextBuffer *g_buffer;
static guint g_ctx;
static char g_log[4096];

static void log_action(const char *msg) {
    size_t len = strlen(g_log);
    if (len > sizeof(g_log) - 160) len = 0;
    g_snprintf(g_log + len, sizeof(g_log) - len, "%s%s", len ? "\n" : "", msg);
    gtk_text_buffer_set_text(g_buffer, g_log, -1);
    gtk_statusbar_push(GTK_STATUSBAR(g_status), g_ctx, msg);
}

static void on_menu_action(GtkMenuItem *item, gpointer data) {
    (void)item;
    char buf[160];
    g_snprintf(buf, sizeof(buf), "%s", (const char *)data);
    log_action(buf);
}
static void on_check_action(GtkCheckMenuItem *item, gpointer data) {
    char buf[160];
    g_snprintf(buf, sizeof(buf), "%s：%s", (const char *)data,
               gtk_check_menu_item_get_active(item) ? "开" : "关");
    log_action(buf);
}
static void on_toggle_tool(GtkToggleToolButton *btn, gpointer data) {
    char buf[160];
    g_snprintf(buf, sizeof(buf), "工具栏「%s」：%s", (const char *)data,
               gtk_toggle_tool_button_get_active(btn) ? "按下" : "弹起");
    log_action(buf);
}
static void on_tool_click(GtkToolButton *btn, gpointer data) {
    (void)btn;
    char buf[160];
    g_snprintf(buf, sizeof(buf), "工具栏：%s", (const char *)data);
    log_action(buf);
}

static GtkWidget *make_item(GtkWidget *menu, const char *label, const char *action) {
    GtkWidget *it = gtk_menu_item_new_with_label(label);
    g_signal_connect(it, "activate", G_CALLBACK(on_menu_action), (gpointer)action);
    gtk_menu_shell_append(GTK_MENU_SHELL(menu), it);
    return it;
}
static GtkWidget *make_check(GtkWidget *menu, const char *label, gboolean active) {
    GtkWidget *it = gtk_check_menu_item_new_with_label(label);
    gtk_check_menu_item_set_active(GTK_CHECK_MENU_ITEM(it), active);
    g_signal_connect(it, "toggled", G_CALLBACK(on_check_action), (gpointer)label);
    gtk_menu_shell_append(GTK_MENU_SHELL(menu), it);
    return it;
}

static void on_activate(GtkApplication *app, gpointer data) {
    (void)data;
    GtkWidget *win = gtk_application_window_new(app);
    gtk_window_set_title(GTK_WINDOW(win), "okuikit GTK3 · 菜单与工具栏");
    gtk_window_set_default_size(GTK_WINDOW(win), 900, 560);

    GtkWidget *root = gtk_box_new(GTK_ORIENTATION_VERTICAL, 0);

    /* Menu bar */
    GtkWidget *bar = gtk_menu_bar_new();

    GtkWidget *file_menu = gtk_menu_new();
    GtkWidget *new_item = make_item(file_menu, "新建", "菜单：文件 / 新建");
    GtkWidget *file_top = gtk_menu_item_new_with_label("文件");
    gtk_menu_item_set_submenu(GTK_MENU_ITEM(file_top), file_menu);
    gtk_menu_shell_append(GTK_MENU_SHELL(bar), file_top);
    /* 在 file_top 入栏后追加菜单项，验证动态追加 */
    make_item(file_menu, "打开", "菜单：文件 / 打开");
    make_item(file_menu, "保存", "菜单：文件 / 保存");
    gtk_menu_shell_append(GTK_MENU_SHELL(file_menu), gtk_separator_menu_item_new());
    make_check(file_menu, "自动保存", TRUE);
    make_check(file_menu, "只读模式", FALSE);
    gtk_menu_shell_append(GTK_MENU_SHELL(file_menu), gtk_separator_menu_item_new());
    make_item(file_menu, "退出", "菜单：文件 / 退出（演示未关闭窗口）");
    (void)new_item;

    GtkWidget *edit_menu = gtk_menu_new();
    make_item(edit_menu, "撤销", "菜单：编辑 / 撤销");
    make_item(edit_menu, "重做", "菜单：编辑 / 重做");
    gtk_menu_shell_append(GTK_MENU_SHELL(edit_menu), gtk_separator_menu_item_new());
    GSList *theme_group = NULL;
    GtkWidget *r1 = gtk_radio_menu_item_new_with_label(theme_group, "浅色主题");
    theme_group = gtk_radio_menu_item_get_group(GTK_RADIO_MENU_ITEM(r1));
    gtk_check_menu_item_set_active(GTK_CHECK_MENU_ITEM(r1), TRUE);
    g_signal_connect(r1, "toggled", G_CALLBACK(on_check_action), (gpointer)"编辑 / 浅色主题");
    gtk_menu_shell_append(GTK_MENU_SHELL(edit_menu), r1);
    GtkWidget *r2 = gtk_radio_menu_item_new_with_label(theme_group, "深色主题");
    g_signal_connect(r2, "toggled", G_CALLBACK(on_check_action), (gpointer)"编辑 / 深色主题");
    gtk_menu_shell_append(GTK_MENU_SHELL(edit_menu), r2);
    GtkWidget *r3 = gtk_radio_menu_item_new_with_label(theme_group, "跟随系统");
    g_signal_connect(r3, "toggled", G_CALLBACK(on_check_action), (gpointer)"编辑 / 跟随系统");
    gtk_menu_shell_append(GTK_MENU_SHELL(edit_menu), r3);
    GtkWidget *edit_top = gtk_menu_item_new_with_label("编辑");
    gtk_menu_item_set_submenu(GTK_MENU_ITEM(edit_top), edit_menu);
    gtk_menu_shell_append(GTK_MENU_SHELL(bar), edit_top);

    GtkWidget *view_menu = gtk_menu_new();
    make_item(view_menu, "放大", "菜单：视图 / 放大");
    make_item(view_menu, "缩小", "菜单：视图 / 缩小");
    gtk_menu_shell_append(GTK_MENU_SHELL(view_menu), gtk_separator_menu_item_new());
    make_check(view_menu, "显示工具栏", TRUE);
    make_check(view_menu, "显示状态栏", TRUE);
    GtkWidget *view_top = gtk_menu_item_new_with_label("视图");
    gtk_menu_item_set_submenu(GTK_MENU_ITEM(view_top), view_menu);
    gtk_menu_shell_append(GTK_MENU_SHELL(bar), view_top);

    GtkWidget *help_menu = gtk_menu_new();
    make_item(help_menu, "快捷键", "菜单：帮助 / 快捷键");
    make_item(help_menu, "关于", "菜单：帮助 / 关于 okuikit");
    GtkWidget *help_top = gtk_menu_item_new_with_label("帮助");
    gtk_menu_item_set_submenu(GTK_MENU_ITEM(help_top), help_menu);
    gtk_menu_shell_append(GTK_MENU_SHELL(bar), help_top);

    gtk_box_pack_start(GTK_BOX(root), bar, FALSE, FALSE, 0);

    /* Shared popup menus for buttons */
    GtkWidget *more_menu = gtk_menu_new();
    make_item(more_menu, "刷新", "更多操作 / 刷新");
    make_item(more_menu, "清空日志", "更多操作 / 清空日志");
    gtk_menu_shell_append(GTK_MENU_SHELL(more_menu), gtk_separator_menu_item_new());
    make_item(more_menu, "导出日志", "更多操作 / 导出日志");

    GtkWidget *theme_tool_menu = gtk_menu_new();
    make_item(theme_tool_menu, "经典蓝", "主题 / 经典蓝");
    make_item(theme_tool_menu, "暖灰", "主题 / 暖灰");

    /* Toolbar */
    GtkWidget *toolbar = gtk_toolbar_new();
    gtk_toolbar_set_style(GTK_TOOLBAR(toolbar), GTK_TOOLBAR_BOTH_HORIZ);
    GtkWidget *tb_new = gtk_tool_button_new(NULL, "新建");
    GtkWidget *tb_open = gtk_tool_button_new(NULL, "打开");
    GtkWidget *tb_save = gtk_tool_button_new(NULL, "保存");
    g_signal_connect(tb_new, "clicked", G_CALLBACK(on_tool_click), (gpointer)"新建");
    g_signal_connect(tb_open, "clicked", G_CALLBACK(on_tool_click), (gpointer)"打开");
    g_signal_connect(tb_save, "clicked", G_CALLBACK(on_tool_click), (gpointer)"保存");
    gtk_toolbar_insert(GTK_TOOLBAR(toolbar), tb_new, -1);
    gtk_toolbar_insert(GTK_TOOLBAR(toolbar), tb_open, -1);
    gtk_toolbar_insert(GTK_TOOLBAR(toolbar), tb_save, -1);
    gtk_toolbar_insert(GTK_TOOLBAR(toolbar), gtk_separator_tool_item_new(), -1);
    GtkWidget *tb_bold = gtk_toggle_tool_button_new();
    gtk_tool_button_set_label(GTK_TOOL_BUTTON(tb_bold), "加粗");
    g_signal_connect(tb_bold, "toggled", G_CALLBACK(on_toggle_tool), (gpointer)"加粗");
    gtk_toolbar_insert(GTK_TOOLBAR(toolbar), tb_bold, -1);
    GtkWidget *tb_italic = gtk_toggle_tool_button_new();
    gtk_tool_button_set_label(GTK_TOOL_BUTTON(tb_italic), "斜体");
    g_signal_connect(tb_italic, "toggled", G_CALLBACK(on_toggle_tool), (gpointer)"斜体");
    gtk_toolbar_insert(GTK_TOOLBAR(toolbar), tb_italic, -1);
    gtk_toolbar_insert(GTK_TOOLBAR(toolbar), gtk_separator_tool_item_new(), -1);
    GtkWidget *tb_theme = gtk_menu_tool_button_new(NULL, "主题");
    gtk_menu_tool_button_set_menu(GTK_MENU_TOOL_BUTTON(tb_theme), theme_tool_menu);
    gtk_toolbar_insert(GTK_TOOLBAR(toolbar), tb_theme, -1);
    gtk_box_pack_start(GTK_BOX(root), toolbar, FALSE, FALSE, 0);

    /* Header strip with menu button */
    GtkWidget *strip = gtk_box_new(GTK_ORIENTATION_HORIZONTAL, 12);
    gtk_widget_set_margin_start(strip, 12); gtk_widget_set_margin_end(strip, 12);
    gtk_widget_set_margin_top(strip, 10); gtk_widget_set_margin_bottom(strip, 8);
    GtkWidget *title = gtk_label_new("菜单栏、工具栏与弹出菜单协作演示");
    gtk_widget_set_hexpand(title, TRUE);
    gtk_widget_set_halign(title, GTK_ALIGN_START);
    gtk_box_pack_start(GTK_BOX(strip), title, TRUE, TRUE, 0);
    GtkWidget *more_btn = gtk_menu_button_new();
    gtk_menu_button_set_label(GTK_MENU_BUTTON(more_btn), "更多操作");
    gtk_menu_button_set_popup(GTK_MENU_BUTTON(more_btn), more_menu);
    gtk_box_pack_end(GTK_BOX(strip), more_btn, FALSE, FALSE, 0);
    gtk_box_pack_start(GTK_BOX(root), strip, FALSE, FALSE, 0);

    /* Log view */
    g_buffer = gtk_text_buffer_new(NULL);
    g_text = gtk_text_view_new_with_buffer(g_buffer);
    gtk_text_view_set_editable(GTK_TEXT_VIEW(g_text), FALSE);
    gtk_text_view_set_left_margin(GTK_TEXT_VIEW(g_text), 8);
    gtk_text_view_set_top_margin(GTK_TEXT_VIEW(g_text), 6);
    gtk_widget_set_size_request(g_text, -1, 300);
    gtk_text_buffer_set_text(g_buffer, "操作记录将显示在这里：点击菜单项、勾选项、切换型工具按钮或“更多操作”。", -1);
    gtk_box_pack_start(GTK_BOX(root), g_text, TRUE, TRUE, 0);

    /* Status bar */
    g_status = gtk_statusbar_new();
    g_ctx = gtk_statusbar_get_context_id(GTK_STATUSBAR(g_status), "menu-demo");
    gtk_statusbar_push(GTK_STATUSBAR(g_status), g_ctx, "就绪：菜单与工具栏已加载");
    gtk_box_pack_end(GTK_BOX(root), g_status, FALSE, FALSE, 0);

    gtk_container_add(GTK_CONTAINER(win), root);
    gtk_widget_show_all(win);
}

int main(int argc, char **argv) {
    GtkApplication *app = gtk_application_new("org.okuikit.gtk.menus", G_APPLICATION_FLAGS_NONE);
    g_signal_connect(app, "activate", G_CALLBACK(on_activate), NULL);
    int status = g_application_run(G_APPLICATION(app), argc, argv);
    g_object_unref(app);
    return status;
}
