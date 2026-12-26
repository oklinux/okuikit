/* gtk_editor.c — standard GTK3 API demo for GtkListStore / GtkTreeView / GtkTextView */
#include <gtk/gtk.h>
#include <string.h>

enum {
    COL_NAME = 0,
    COL_LINES,
    COL_KIND,
    N_COLS
};

typedef struct {
    const char *name;
    const char *kind;
    const char *content;
} SampleFile;

static const SampleFile g_files[] = {
    {
        "notes.txt", "文本",
        "okuikit 文本编辑器示例\n"
        "\n"
        "左侧列表使用 GtkListStore + GtkTreeView 实现，\n"
        "三列分别绑定名称、行数与类型；双击或按 Enter 可打开文件。\n"
        "\n"
        "右侧编辑区使用 GtkTextBuffer + GtkTextView 实现，\n"
        "支持输入、回车换行、方向键与 Home/End，鼠标点击可定位光标。"
    },
    {
        "hello.c", "C 源码",
        "#include <gtk/gtk.h>\n"
        "\n"
        "static void on_activate(GtkApplication *app, gpointer data)\n"
        "{\n"
        "    GtkWidget *window = gtk_application_window_new(app);\n"
        "    gtk_window_set_title(GTK_WINDOW(window), \"Hello\");\n"
        "    gtk_widget_show_all(window);\n"
        "}\n"
    },
    {
        "README.md", "Markdown",
        "# okuikit\n"
        "\n"
        "轻量化图形库：X11 + FreeType，纯 C 控件与主题令牌。\n"
        "GTK3 兼容层提供常用 GLib / GObject / GTK API 子集，\n"
        "标准 GTK3 源码只需调整构建参数即可编译运行。"
    },
    {
        "changelog.txt", "文本",
        "0.1  初始版本：窗口、布局与基础控件\n"
        "0.2  增加对话框、Notebook 与 GTK3 兼容层\n"
        "0.3  增加 HeaderBar / Stack / Expander / SpinButton\n"
        "0.4  增加 TreeView / ListStore 与 TextView / TextBuffer\n"
    }
};

#define FILE_COUNT ((int)(sizeof(g_files) / sizeof(g_files[0])))

typedef struct {
    GtkWidget *window;
    GtkWidget *tree;
    GtkListStore *store;
    GtkWidget *text;
    GtkTextBuffer *buffer;
    GtkWidget *status;
    GtkWidget *readonly;
    GtkWidget *header;
} App;

static int count_lines(const char *text) {
    int lines = 1;
    for (const char *p = text ? text : ""; *p; p++) if (*p == '\n') lines++;
    return lines;
}

static void set_status(App *app, const char *text) {
    gtk_label_set_text(GTK_LABEL(app->status), text);
}

static void update_edit_status(App *app, const char *prefix) {
    char buf[192];
    g_snprintf(buf, sizeof(buf), "%s · 字符：%d · 行数：%d",
               prefix, gtk_text_buffer_get_char_count(app->buffer),
               gtk_text_buffer_get_line_count(app->buffer));
    set_status(app, buf);
}

static void on_buffer_changed(GtkTextBuffer *buffer, gpointer data) {
    (void)buffer;
    App *app = data;
    update_edit_status(app, "已编辑");
}

static void on_selection_changed(GtkTreeSelection *selection, gpointer data) {
    App *app = data;
    GtkTreeModel *model = NULL;
    GtkTreeIter iter;
    if (!gtk_tree_selection_get_selected(selection, &model, &iter)) return;
    gchar *name = NULL, *kind = NULL;
    gint lines = 0;
    gtk_tree_model_get(model, &iter, COL_NAME, &name, COL_LINES, &lines, COL_KIND, &kind, -1);
    char buf[160];
    g_snprintf(buf, sizeof(buf), "已选中：%s（%s，%d 行）", name ? name : "", kind ? kind : "", lines);
    set_status(app, buf);
    g_free(name);
    g_free(kind);
}

static void on_row_activated(GtkTreeView *tree, GtkTreePath *path, GtkTreeViewColumn *col, gpointer data) {
    (void)tree; (void)col;
    App *app = data;
    int row = path ? gtk_tree_path_get_indices(path)[0] : -1;
    if (row < 0 || row >= FILE_COUNT) return;
    const SampleFile *f = &g_files[row];
    gtk_text_buffer_set_text(app->buffer, f->content, -1);
    GtkTextIter it;
    gtk_text_buffer_get_start_iter(app->buffer, &it);
    gtk_text_buffer_place_cursor(app->buffer, &it);
    int lines = count_lines(f->content);
    GtkTreeIter siter;
    gtk_list_store_get_iter(app->store, &siter, path);
    gtk_list_store_set(app->store, &siter, COL_LINES, lines, -1);
    char buf[160];
    g_snprintf(buf, sizeof(buf), "已打开 %s（%d 行）", f->name, lines);
    gtk_header_bar_set_subtitle(GTK_HEADER_BAR(app->header), buf);
    update_edit_status(app, f->name);
    gtk_widget_grab_focus(app->text);
}

static void on_readonly_toggled(GtkToggleButton *btn, gpointer data) {
    App *app = data;
    gboolean ro = gtk_toggle_button_get_active(btn);
    gtk_text_view_set_editable(GTK_TEXT_VIEW(app->text), !ro);
    set_status(app, ro ? "只读模式已开启" : "只读模式已关闭");
}

static void on_clear(GtkButton *btn, gpointer data) {
    (void)btn;
    App *app = data;
    gtk_text_buffer_set_text(app->buffer, "", -1);
    set_status(app, "编辑器已清空");
    gtk_widget_grab_focus(app->text);
}

static void on_update_lines(GtkButton *btn, gpointer data) {
    (void)btn;
    App *app = data;
    GtkTreeSelection *sel = gtk_tree_view_get_selection(GTK_TREE_VIEW(app->tree));
    GtkTreeModel *model = NULL;
    GtkTreeIter iter;
    if (!gtk_tree_selection_get_selected(sel, &model, &iter)) {
        set_status(app, "请先在左侧选择一个文件");
        return;
    }
    gchar *name = NULL;
    gtk_tree_model_get(model, &iter, COL_NAME, &name, -1);
    int lines = gtk_text_buffer_get_line_count(app->buffer);
    gtk_list_store_set(app->store, &iter, COL_LINES, lines, -1);
    char buf[160];
    g_snprintf(buf, sizeof(buf), "已更新 %s 的行数：%d", name ? name : "", lines);
    set_status(app, buf);
    g_free(name);
}

static void on_about(GtkButton *btn, gpointer data) {
    (void)btn;
    App *app = data;
    GtkWidget *dlg = gtk_message_dialog_new(GTK_WINDOW(app->window), GTK_DIALOG_MODAL,
                                            GTK_MESSAGE_INFO, GTK_BUTTONS_OK,
                                            "okuikit GTK3 编辑器示例\n\n"
                                            "本窗口使用标准 GTK3 API 编写，\n"
                                            "包含 GtkListStore、GtkTreeView、\n"
                                            "GtkTextBuffer 与 GtkTextView。");
    gtk_dialog_run(GTK_DIALOG(dlg));
    gtk_widget_destroy(dlg);
    set_status(app, "已关闭关于对话框");
}

static void populate_store(App *app) {
    for (int i = 0; i < FILE_COUNT; i++) {
        GtkTreeIter iter;
        gtk_list_store_append(app->store, &iter);
        gtk_list_store_set(app->store, &iter,
                           COL_NAME, g_files[i].name,
                           COL_LINES, count_lines(g_files[i].content),
                           COL_KIND, g_files[i].kind,
                           -1);
    }
}

static void build_tree(App *app) {
    app->tree = gtk_tree_view_new_with_model(GTK_TREE_MODEL(app->store));
    gtk_widget_set_size_request(app->tree, 280, -1);

    GtkCellRenderer *r0 = gtk_cell_renderer_text_new();
    GtkTreeViewColumn *c0 = gtk_tree_view_column_new_with_attributes("文件", r0, "text", COL_NAME, NULL);
    gtk_tree_view_column_set_min_width(c0, 128);
    gtk_tree_view_append_column(GTK_TREE_VIEW(app->tree), c0);

    GtkCellRenderer *r1 = gtk_cell_renderer_text_new();
    GtkTreeViewColumn *c1 = gtk_tree_view_column_new_with_attributes("行数", r1, "text", COL_LINES, NULL);
    gtk_tree_view_column_set_fixed_width(c1, 58);
    gtk_tree_view_append_column(GTK_TREE_VIEW(app->tree), c1);

    GtkCellRenderer *r2 = gtk_cell_renderer_text_new();
    gtk_tree_view_insert_column_with_attributes(GTK_TREE_VIEW(app->tree), -1,
                                                "类型", r2, "text", COL_KIND, NULL);
    GtkTreeViewColumn *c2 = gtk_tree_view_get_column(GTK_TREE_VIEW(app->tree), 2);
    gtk_tree_view_column_set_expand(c2, TRUE);

    g_signal_connect(gtk_tree_view_get_selection(GTK_TREE_VIEW(app->tree)), "changed",
                     G_CALLBACK(on_selection_changed), app);
    g_signal_connect(app->tree, "row-activated", G_CALLBACK(on_row_activated), app);
}

static void on_activate(GtkApplication *gapp, gpointer data) {
    App *app = data;
    (void)gapp;
    app->store = gtk_list_store_new(N_COLS, G_TYPE_STRING, G_TYPE_INT, G_TYPE_STRING);
    populate_store(app);

    app->window = gtk_application_window_new(gapp);
    gtk_window_set_title(GTK_WINDOW(app->window), "okuikit GTK3 · 编辑器");
    gtk_window_set_default_size(GTK_WINDOW(app->window), 900, 560);

    GtkWidget *header = gtk_header_bar_new();
    gtk_header_bar_set_title(GTK_HEADER_BAR(header), "okuikit 文本编辑器");
    app->header = header;
    gtk_header_bar_set_subtitle(GTK_HEADER_BAR(header), "TreeView / ListStore / TextView");
    gtk_header_bar_set_show_close_button(GTK_HEADER_BAR(header), TRUE);
    GtkWidget *clear = gtk_button_new_with_label("清空");
    GtkWidget *update = gtk_button_new_with_label("更新行数");
    GtkWidget *about = gtk_button_new_with_label("关于…");
    gtk_header_bar_pack_start(GTK_HEADER_BAR(header), clear);
    gtk_header_bar_pack_end(GTK_HEADER_BAR(header), about);
    gtk_header_bar_pack_end(GTK_HEADER_BAR(header), update);
    gtk_window_set_titlebar(GTK_WINDOW(app->window), header);
    g_signal_connect(clear, "clicked", G_CALLBACK(on_clear), app);
    g_signal_connect(update, "clicked", G_CALLBACK(on_update_lines), app);
    g_signal_connect(about, "clicked", G_CALLBACK(on_about), app);

    GtkWidget *root = gtk_box_new(GTK_ORIENTATION_VERTICAL, 8);
    gtk_container_set_border_width(GTK_CONTAINER(root), 12);
    gtk_container_add(GTK_CONTAINER(app->window), root);

    GtkWidget *mainbox = gtk_box_new(GTK_ORIENTATION_HORIZONTAL, 10);
    gtk_box_pack_start(GTK_BOX(root), mainbox, TRUE, TRUE, 0);

    GtkWidget *left = gtk_box_new(GTK_ORIENTATION_VERTICAL, 6);
    GtkWidget *left_title = gtk_label_new("示例文件");
    gtk_label_set_xalign(GTK_LABEL(left_title), 0.0f);
    gtk_box_pack_start(GTK_BOX(left), left_title, FALSE, FALSE, 0);
    build_tree(app);
    gtk_box_pack_start(GTK_BOX(left), app->tree, TRUE, TRUE, 0);
    gtk_box_pack_start(GTK_BOX(mainbox), left, FALSE, FALSE, 0);

    GtkWidget *right = gtk_box_new(GTK_ORIENTATION_VERTICAL, 6);
    gtk_widget_set_hexpand(right, TRUE);
    gtk_box_pack_start(GTK_BOX(mainbox), right, TRUE, TRUE, 0);

    GtkWidget *tools = gtk_box_new(GTK_ORIENTATION_HORIZONTAL, 10);
    app->readonly = gtk_check_button_new_with_label("只读");
    gtk_box_pack_start(GTK_BOX(tools), app->readonly, FALSE, FALSE, 0);
    GtkWidget *hint = gtk_label_new("双击左侧文件可在编辑区打开；编辑内容后点击“更新行数”同步列表");
    gtk_label_set_xalign(GTK_LABEL(hint), 0.0f);
    gtk_box_pack_start(GTK_BOX(tools), hint, FALSE, FALSE, 0);
    gtk_box_pack_start(GTK_BOX(right), tools, FALSE, FALSE, 0);
    g_signal_connect(app->readonly, "toggled", G_CALLBACK(on_readonly_toggled), app);

    app->buffer = gtk_text_buffer_new(NULL);
    app->text = gtk_text_view_new_with_buffer(app->buffer);
    gtk_text_view_set_left_margin(GTK_TEXT_VIEW(app->text), 6);
    gtk_text_view_set_top_margin(GTK_TEXT_VIEW(app->text), 4);
    gtk_text_view_set_monospace(GTK_TEXT_VIEW(app->text), TRUE);
    g_signal_connect(app->buffer, "changed", G_CALLBACK(on_buffer_changed), app);
    GtkWidget *scroll = gtk_scrolled_window_new(NULL, NULL);
    gtk_scrolled_window_set_policy(GTK_SCROLLED_WINDOW(scroll), GTK_POLICY_AUTOMATIC, GTK_POLICY_AUTOMATIC);
    gtk_container_add(GTK_CONTAINER(scroll), app->text);
    gtk_box_pack_start(GTK_BOX(right), scroll, TRUE, TRUE, 0);

    GtkWidget *sep = gtk_separator_new(GTK_ORIENTATION_HORIZONTAL);
    app->status = gtk_label_new("就绪");
    gtk_label_set_xalign(GTK_LABEL(app->status), 0.0f);
    gtk_box_pack_start(GTK_BOX(root), sep, FALSE, FALSE, 0);
    gtk_box_pack_start(GTK_BOX(root), app->status, FALSE, FALSE, 0);

    gtk_widget_show_all(app->window);

    /* Select and load the first sample after realization. */
    GtkTreeIter first;
    GtkTreePath *path = gtk_tree_path_new_from_string("0");
    if (gtk_tree_model_get_iter(GTK_TREE_MODEL(app->store), &first, path)) {
        gtk_tree_selection_select_iter(gtk_tree_view_get_selection(GTK_TREE_VIEW(app->tree)), &first);
    }
    gtk_tree_path_free(path);
    GtkTreePath *p0 = gtk_tree_path_new_from_string("0");
    on_row_activated(GTK_TREE_VIEW(app->tree), p0, NULL, app);
    gtk_tree_path_free(p0);
}

int main(int argc, char **argv) {
    App app;
    memset(&app, 0, sizeof(app));
    GtkApplication *gapp = gtk_application_new("org.okuikit.Editor", G_APPLICATION_FLAGS_NONE);
    g_signal_connect(gapp, "activate", G_CALLBACK(on_activate), &app);
    int status = g_application_run(G_APPLICATION(gapp), argc, argv);
    g_object_unref(gapp);
    return status;
}
