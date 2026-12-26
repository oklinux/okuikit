/* gtk_round6.c — standard GTK3 API demo for Round-6 additions
 * GtkLayout, GtkEntry icons / completion, GtkFileChooserDialog,
 * GtkFileChooserButton, GtkFileFilter and extra GtkWindow helpers.
 */
#include <gtk/gtk.h>
#include <stdio.h>

static GtkWidget *g_status;
static guint g_ctx;
static GtkWidget *g_result;
static GtkWidget *g_fcbtn;
static GtkWidget *g_fcbtn_label;

static void set_status(const char *msg) {
    gtk_statusbar_push(GTK_STATUSBAR(g_status), g_ctx, msg);
}
static void show_result(const char *prefix, char *path) {
    char buf[512];
    if (path && path[0]) g_snprintf(buf, sizeof(buf), "%s：%s", prefix, path);
    else g_snprintf(buf, sizeof(buf), "%s：已取消", prefix);
    gtk_label_set_text(GTK_LABEL(g_result), buf);
    set_status(buf);
    g_free(path);
}
static void on_open_file(GtkButton *btn, gpointer data) {
    (void)btn; (void)data;
    GtkWidget *dlg = gtk_file_chooser_dialog_new("打开文件", NULL, GTK_FILE_CHOOSER_ACTION_OPEN,
        "取消", GTK_RESPONSE_CANCEL, "打开", GTK_RESPONSE_ACCEPT, NULL);
    gtk_file_chooser_set_current_folder((GtkFileChooser *)dlg, "/tmp");
    GtkFileFilter *filter = gtk_file_filter_new();
    gtk_file_filter_set_name(filter, "所有文件");
    gtk_file_filter_add_pattern(filter, "*");
    gtk_file_chooser_add_filter((GtkFileChooser *)dlg, filter);
    gtk_file_chooser_set_select_multiple((GtkFileChooser *)dlg, TRUE);
    gtk_file_chooser_set_local_only((GtkFileChooser *)dlg, TRUE);
    int resp = gtk_dialog_run(GTK_DIALOG(dlg));
    if (resp == GTK_RESPONSE_ACCEPT || resp == GTK_RESPONSE_OK)
        show_result("打开文件", gtk_file_chooser_get_filename((GtkFileChooser *)dlg));
    else
        show_result("打开文件", NULL);
    gtk_widget_destroy(dlg);
}
static void on_save_file(GtkButton *btn, gpointer data) {
    (void)btn; (void)data;
    GtkWidget *dlg = gtk_file_chooser_dialog_new("保存文件", NULL, GTK_FILE_CHOOSER_ACTION_SAVE,
        "取消", GTK_RESPONSE_CANCEL, "保存", GTK_RESPONSE_ACCEPT, NULL);
    gtk_file_chooser_set_current_folder((GtkFileChooser *)dlg, "/tmp");
    gtk_file_chooser_set_current_name((GtkFileChooser *)dlg, "新文档.txt");
    int resp = gtk_dialog_run(GTK_DIALOG(dlg));
    if (resp == GTK_RESPONSE_ACCEPT || resp == GTK_RESPONSE_OK)
        show_result("保存文件", gtk_file_chooser_get_filename((GtkFileChooser *)dlg));
    else
        show_result("保存文件", NULL);
    gtk_widget_destroy(dlg);
}
static void on_select_folder(GtkButton *btn, gpointer data) {
    (void)btn; (void)data;
    GtkWidget *dlg = gtk_file_chooser_dialog_new("选择文件夹", NULL, GTK_FILE_CHOOSER_ACTION_SELECT_FOLDER,
        "取消", GTK_RESPONSE_CANCEL, "选择", GTK_RESPONSE_ACCEPT, NULL);
    gtk_file_chooser_set_current_folder((GtkFileChooser *)dlg, "/tmp");
    int resp = gtk_dialog_run(GTK_DIALOG(dlg));
    if (resp == GTK_RESPONSE_ACCEPT || resp == GTK_RESPONSE_OK)
        show_result("选择文件夹", gtk_file_chooser_get_filename((GtkFileChooser *)dlg));
    else
        show_result("选择文件夹", NULL);
    gtk_widget_destroy(dlg);
}
static void on_fc_button_file_set(GtkWidget *w, gpointer data) {
    (void)data;
    char *fn = gtk_file_chooser_get_filename((GtkFileChooser *)w);
    char buf[512];
    g_snprintf(buf, sizeof(buf), "GtkFileChooserButton 已选：%s", fn && fn[0] ? fn : "（空）");
    gtk_label_set_text(GTK_LABEL(g_fcbtn_label), buf);
    set_status(buf);
    g_free(fn);
}

static void on_activate(GtkApplication *app, gpointer data) {
    (void)data;
    GtkWidget *win = gtk_application_window_new(app);
    gtk_window_set_title(GTK_WINDOW(win), "okuikit GTK3 · 文件选择与布局（Round 6）");
    gtk_window_set_default_size(GTK_WINDOW(win), 900, 580);

    GtkWidget *header = gtk_header_bar_new();
    gtk_header_bar_set_title(GTK_HEADER_BAR(header), "文件选择与布局（Round 6）");
    gtk_header_bar_set_subtitle(GTK_HEADER_BAR(header),
        "Layout / Entry icons & completion / FileChooserDialog / FileChooserButton / FileFilter / Window helpers");
    gtk_header_bar_set_show_close_button(GTK_HEADER_BAR(header), TRUE);
    gtk_window_set_titlebar(GTK_WINDOW(win), header);

    GtkWidget *root = gtk_vbox_new(FALSE, 12);
    gtk_widget_set_margin_start(root, 20);
    gtk_widget_set_margin_end(root, 20);
    gtk_widget_set_margin_top(root, 14);
    gtk_widget_set_margin_bottom(root, 12);
    gtk_container_add(GTK_CONTAINER(win), root);

    /* GtkLayout with absolutely positioned children */
    GtkWidget *frame = gtk_frame_new("GtkLayout（绝对坐标布局，320×110）");
    GtkWidget *lay = gtk_layout_new(NULL, NULL);
    gtk_layout_set_size(GTK_LAYOUT(lay), 320, 110);
    gtk_widget_set_size_request(lay, 320, 110);
    GtkWidget *l1 = gtk_button_new_with_label("放在 (16, 14)");
    GtkWidget *l2 = gtk_label_new("标签在 (150, 22)");
    GtkWidget *l3 = gtk_button_new_with_label("右下角 (190, 66)");
    gtk_layout_put(GTK_LAYOUT(lay), l1, 16, 14);
    gtk_layout_put(GTK_LAYOUT(lay), l2, 150, 22);
    gtk_layout_put(GTK_LAYOUT(lay), l3, 190, 66);
    gtk_container_add(GTK_CONTAINER(frame), lay);
    gtk_widget_set_halign(frame, GTK_ALIGN_START);
    gtk_box_pack_start(GTK_BOX(root), frame, FALSE, FALSE, 0);

    /* Entry with icons + completion */
    GtkWidget *erow = gtk_hbox_new(FALSE, 10);
    GtkWidget *elabel = gtk_label_new("带图标与补全的输入框：");
    GtkWidget *entry = gtk_entry_new();
    gtk_widget_set_size_request(entry, 360, 30);
    gtk_entry_set_placeholder_text(GTK_ENTRY(entry), "输入关键词…");
    gtk_entry_set_text(GTK_ENTRY(entry), "okuikit");
    gtk_entry_set_icon_from_icon_name(GTK_ENTRY(entry), GTK_ENTRY_ICON_PRIMARY, "edit-find");
    gtk_entry_set_icon_from_icon_name(GTK_ENTRY(entry), GTK_ENTRY_ICON_SECONDARY, "edit-clear");
    GtkListStore *store = gtk_list_store_new(1, G_TYPE_STRING);
    GtkTreeIter it;
    const char *items[] = { "okuikit", "ok-de", "okwsh", "okshareserver", NULL };
    for (int i = 0; items[i]; i++) {
        gtk_list_store_append(store, &it);
        gtk_list_store_set(store, &it, 0, items[i], -1);
    }
    GtkEntryCompletion *comp = gtk_entry_completion_new();
    gtk_entry_completion_set_model(comp, GTK_TREE_MODEL(store));
    gtk_entry_completion_set_text_column(comp, 0);
    gtk_entry_completion_set_minimum_key_length(comp, 2);
    gtk_entry_set_completion(GTK_ENTRY(entry), comp);
    gtk_box_pack_start(GTK_BOX(erow), elabel, FALSE, FALSE, 0);
    gtk_box_pack_start(GTK_BOX(erow), entry, FALSE, FALSE, 0);
    gtk_box_pack_start(GTK_BOX(root), erow, FALSE, FALSE, 0);

    /* File chooser buttons */
    GtkWidget *brow = gtk_hbox_new(FALSE, 10);
    GtkWidget *ob = gtk_button_new_with_label("打开文件（FileChooserDialog）");
    GtkWidget *sb = gtk_button_new_with_label("保存文件…");
    GtkWidget *db = gtk_button_new_with_label("选择文件夹…");
    g_signal_connect(ob, "clicked", G_CALLBACK(on_open_file), NULL);
    g_signal_connect(sb, "clicked", G_CALLBACK(on_save_file), NULL);
    g_signal_connect(db, "clicked", G_CALLBACK(on_select_folder), NULL);
    gtk_box_pack_start(GTK_BOX(brow), ob, FALSE, FALSE, 0);
    gtk_box_pack_start(GTK_BOX(brow), sb, FALSE, FALSE, 0);
    gtk_box_pack_start(GTK_BOX(brow), db, FALSE, FALSE, 0);
    gtk_box_pack_start(GTK_BOX(root), brow, FALSE, FALSE, 0);

    GtkWidget *brow2 = gtk_hbox_new(FALSE, 10);
    g_fcbtn = gtk_file_chooser_button_new("选择附件（FileChooserButton）", GTK_FILE_CHOOSER_ACTION_OPEN);
    gtk_file_chooser_button_set_width_chars(GTK_FILE_CHOOSER_BUTTON(g_fcbtn), 24);
    gtk_file_chooser_set_current_folder((GtkFileChooser *)g_fcbtn, "/tmp");
    g_signal_connect(g_fcbtn, "file-set", G_CALLBACK(on_fc_button_file_set), NULL);
    g_fcbtn_label = gtk_label_new("GtkFileChooserButton 未选择");
    gtk_box_pack_start(GTK_BOX(brow2), g_fcbtn, FALSE, FALSE, 0);
    gtk_box_pack_start(GTK_BOX(brow2), g_fcbtn_label, FALSE, FALSE, 0);
    gtk_box_pack_start(GTK_BOX(root), brow2, FALSE, FALSE, 0);

    g_result = gtk_label_new("文件对话框结果会显示在这里");
    gtk_widget_set_halign(g_result, GTK_ALIGN_START);
    gtk_box_pack_start(GTK_BOX(root), g_result, FALSE, FALSE, 0);

    g_status = gtk_statusbar_new();
    g_ctx = gtk_statusbar_get_context_id(GTK_STATUSBAR(g_status), "r6");
    gtk_statusbar_push(GTK_STATUSBAR(g_status), g_ctx, "就绪：试试打开文件、选择文件夹或 GtkFileChooserButton");
    gtk_box_pack_end(GTK_BOX(root), g_status, FALSE, FALSE, 0);

    gtk_widget_show_all(win);
    (void)comp;
    (void)store;
}

int main(int argc, char **argv) {
    GtkApplication *app = gtk_application_new("org.okuikit.Round6", G_APPLICATION_FLAGS_NONE);
    g_signal_connect(app, "activate", G_CALLBACK(on_activate), NULL);
    int status = g_application_run(G_APPLICATION(app), argc, argv);
    g_object_unref(app);
    return status;
}
