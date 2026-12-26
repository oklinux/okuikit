/* gtk_settings.c — a settings-center style demo written against standard GTK3 API.
 * Compile with the okuikit compatibility pkg-config entry to run on okuikit:
 *   gcc gtk_settings.c $(pkg-config --cflags --libs gtk+-3.0 okuikit) -o gtk-settings
 */
#include <gtk/gtk.h>
#include <stdio.h>
#include <stdlib.h>

typedef struct AppState {
    GtkWidget *window;
    GtkWidget *status;
    GtkWidget *combo_lang;
    GtkWidget *combo_theme;
    GtkWidget *entry_nick;
    GtkWidget *entry_pass;
    GtkWidget *progress;
    GtkWidget *scale;
    GtkWidget *scale_label;
    GtkWidget *switch_detail;
    GtkWidget *check_restore;
    GtkWidget *check_tray;
    GtkWidget *toggle_pin;
    GtkWidget *radio_click;
    GtkWidget *radio_double;
    GtkWidget *radio_system;
    GtkWidget *notebook;
} AppState;

static void set_status(AppState *st, const char *text) {
    gtk_label_set_text(GTK_LABEL(st->status), text);
}

static void on_lang_changed(GtkComboBox *combo, gpointer user_data) {
    AppState *st = user_data;
    gchar *id = gtk_combo_box_get_active_id(combo);
    gchar *text = gtk_combo_box_text_get_active_text(GTK_COMBO_BOX_TEXT(combo));
    char buf[160];
    g_snprintf(buf, sizeof(buf), "界面语言已切换为 %s (%s)", text ? text : "?", id ? id : "?");
    set_status(st, buf);
    g_free(id);
    g_free(text);
}

static void on_theme_changed(GtkComboBox *combo, gpointer user_data) {
    AppState *st = user_data;
    gchar *text = gtk_combo_box_text_get_active_text(GTK_COMBO_BOX_TEXT(combo));
    char buf[160];
    g_snprintf(buf, sizeof(buf), "窗口主题：%s（模拟层固定使用 ok-de 主题令牌）", text ? text : "?");
    set_status(st, buf);
    g_free(text);
}

static gboolean on_switch_state(GtkSwitch *sw, gboolean state, gpointer user_data) {
    AppState *st = user_data;
    (void)sw;
    set_status(st, state ? "已开启详细提示" : "已关闭详细提示");
    return FALSE;
}

static void on_check_toggled(GtkToggleButton *btn, gpointer user_data) {
    AppState *st = user_data;
    if (btn == (GtkToggleButton *)st->check_restore)
        set_status(st, gtk_toggle_button_get_active(btn) ? "启动时恢复上次会话：开" : "启动时恢复上次会话：关");
    else if (btn == (GtkToggleButton *)st->check_tray)
        set_status(st, gtk_toggle_button_get_active(btn) ? "托盘显示：开" : "托盘显示：关");
    else if (btn == (GtkToggleButton *)st->toggle_pin)
        set_status(st, gtk_toggle_button_get_active(btn) ? "已固定到任务栏" : "已取消固定");
}

static void on_radio_toggled(GtkToggleButton *btn, gpointer user_data) {
    AppState *st = user_data;
    if (!gtk_toggle_button_get_active(btn)) return;
    if (btn == (GtkToggleButton *)st->radio_click) set_status(st, "打开方式：单击打开文件");
    else if (btn == (GtkToggleButton *)st->radio_double) set_status(st, "打开方式：双击打开文件");
    else if (btn == (GtkToggleButton *)st->radio_system) set_status(st, "打开方式：按系统设置");
}

static void on_scale_changed(GtkRange *range, gpointer user_data) {
    AppState *st = user_data;
    int v = (int)gtk_range_get_value(range);
    char buf[64];
    g_snprintf(buf, sizeof(buf), "字号：%d px", v);
    gtk_label_set_text(GTK_LABEL(st->scale_label), buf);
}

static void on_markup_entry(GtkEditable *editable, gpointer user_data) {
    (void)editable; (void)user_data;
    /* placeholder: keeps the entry "changed" signal connected without side effects */
}

static void on_apply_clicked(GtkButton *btn, gpointer user_data) {
    AppState *st = user_data;
    (void)btn;
    const char *nick = gtk_entry_get_text(GTK_ENTRY(st->entry_nick));
    const char *pass = gtk_entry_get_text(GTK_ENTRY(st->entry_pass));
    char buf[200];
    g_snprintf(buf, sizeof(buf), "已应用：昵称「%s」，密码长度 %d，进度 %d%%",
               nick && nick[0] ? nick : "未填写",
               pass ? (int)g_utf8_strlen(pass, -1) : 0,
               (int)(gtk_progress_bar_get_fraction(GTK_PROGRESS_BAR(st->progress)) * 100 + 0.5));
    set_status(st, buf);
    gtk_progress_bar_set_fraction(GTK_PROGRESS_BAR(st->progress), 1.0);
}

static void on_reset_clicked(GtkButton *btn, gpointer user_data) {
    AppState *st = user_data;
    (void)btn;
    gtk_entry_set_text(GTK_ENTRY(st->entry_nick), "");
    gtk_entry_set_text(GTK_ENTRY(st->entry_pass), "");
    gtk_progress_bar_set_fraction(GTK_PROGRESS_BAR(st->progress), 0.0);
    set_status(st, "已重置表单");
}

static void on_page_switched(GtkNotebook *nb, GtkWidget *page, guint num, gpointer user_data) {
    AppState *st = user_data;
    (void)nb; (void)page;
    char buf[64];
    g_snprintf(buf, sizeof(buf), "已切换到第 %u 个页面", num + 1);
    set_status(st, buf);
}

static void on_info_clicked(GtkButton *btn, gpointer user_data) {
    AppState *st = user_data;
    (void)btn;
    GtkWidget *msg = gtk_message_dialog_new(GTK_WINDOW(st->window),
                                            GTK_DIALOG_MODAL | GTK_DIALOG_DESTROY_WITH_PARENT,
                                            GTK_MESSAGE_INFO, GTK_BUTTONS_OK,
                                            "okuikit GTK3 兼容层\n\n这是用标准 GTK3 API 编写的示例程序，\n源码无需修改即可在本兼容层上编译运行。");
    int resp = gtk_dialog_run(GTK_DIALOG(msg));
    gtk_widget_destroy(msg);
    if (resp == GTK_RESPONSE_OK) set_status(st, "信息对话框已确认");
}

static void on_dialog_entry_activate(GtkEntry *entry, gpointer user_data) {
    GtkWidget *dlg = user_data;
    (void)entry;
    gtk_dialog_response(GTK_DIALOG(dlg), GTK_RESPONSE_OK);
}

static void on_confirm_clicked(GtkButton *btn, gpointer user_data) {
    AppState *st = user_data;
    (void)btn;
    GtkWidget *dlg = gtk_dialog_new_with_buttons("修改昵称", GTK_WINDOW(st->window),
                                                 GTK_DIALOG_MODAL | GTK_DIALOG_DESTROY_WITH_PARENT,
                                                 "取消", GTK_RESPONSE_CANCEL,
                                                 "确定", GTK_RESPONSE_OK,
                                                 NULL);
    gtk_window_set_default_size(GTK_WINDOW(dlg), 380, 150);
    GtkWidget *area = gtk_dialog_get_content_area(GTK_DIALOG(dlg));
    GtkWidget *label = gtk_label_new("请输入新的昵称：");
    gtk_label_set_xalign(GTK_LABEL(label), 0.0);
    GtkWidget *entry = gtk_entry_new();
    gtk_entry_set_placeholder_text(GTK_ENTRY(entry), "新的昵称");
    gtk_entry_set_text(GTK_ENTRY(entry), gtk_entry_get_text(GTK_ENTRY(st->entry_nick)));
    gtk_entry_set_activates_default(GTK_ENTRY(entry), TRUE);
    GtkWidget *row = gtk_box_new(GTK_ORIENTATION_HORIZONTAL, 8);
    gtk_box_pack_start(GTK_BOX(row), label, FALSE, FALSE, 0);
    gtk_box_pack_start(GTK_BOX(row), entry, TRUE, TRUE, 0);
    gtk_box_pack_start(GTK_BOX(area), row, FALSE, FALSE, 0);
    g_signal_connect(entry, "activate", G_CALLBACK(on_dialog_entry_activate), dlg);
    int resp = gtk_dialog_run(GTK_DIALOG(dlg));
    if (resp == GTK_RESPONSE_OK) {
        gtk_entry_set_text(GTK_ENTRY(st->entry_nick), gtk_entry_get_text(GTK_ENTRY(entry)));
        set_status(st, "昵称已更新");
    } else {
        set_status(st, "已取消修改昵称");
    }
    gtk_widget_destroy(dlg);
}

static void on_quit_clicked(GtkButton *btn, gpointer user_data) {
    AppState *st = user_data;
    (void)btn;
    gtk_widget_destroy(st->window);
}

static GtkWidget *make_label(const char *text, float xalign) {
    GtkWidget *l = gtk_label_new(text);
    gtk_label_set_xalign(GTK_LABEL(l), xalign);
    return l;
}

static GtkWidget *build_general_page(AppState *st) {
    GtkWidget *page = gtk_box_new(GTK_ORIENTATION_VERTICAL, 10);
    gtk_container_set_border_width(GTK_CONTAINER(page), 12);

    /* --- display frame --- */
    GtkWidget *frame_display = gtk_frame_new("显示");
    GtkWidget *grid = gtk_grid_new();
    gtk_grid_set_row_spacing(GTK_GRID(grid), 8);
    gtk_grid_set_column_spacing(GTK_GRID(grid), 12);
    gtk_widget_set_margin_start(grid, 12);
    gtk_widget_set_margin_end(grid, 12);
    gtk_widget_set_margin_top(grid, 12);
    gtk_widget_set_margin_bottom(grid, 12);

    gtk_grid_attach(GTK_GRID(grid), make_label("界面语言", 0.0f), 0, 0, 1, 1);
    st->combo_lang = gtk_combo_box_text_new();
    gtk_combo_box_text_append(GTK_COMBO_BOX_TEXT(st->combo_lang), "zh_CN", "简体中文");
    gtk_combo_box_text_append(GTK_COMBO_BOX_TEXT(st->combo_lang), "en_US", "English");
    gtk_combo_box_text_append(GTK_COMBO_BOX_TEXT(st->combo_lang), "ja_JP", "日本語");
    gtk_combo_box_set_active(GTK_COMBO_BOX(st->combo_lang), 0);
    gtk_widget_set_hexpand(st->combo_lang, TRUE);
    gtk_grid_attach(GTK_GRID(grid), st->combo_lang, 1, 0, 1, 1);

    gtk_grid_attach(GTK_GRID(grid), make_label("窗口样式", 0.0f), 0, 1, 1, 1);
    st->combo_theme = gtk_combo_box_text_new();
    gtk_combo_box_text_append(GTK_COMBO_BOX_TEXT(st->combo_theme), "redflag", "红旗经典");
    gtk_combo_box_text_append(GTK_COMBO_BOX_TEXT(st->combo_theme), "classic", "经典蓝");
    gtk_combo_box_set_active(GTK_COMBO_BOX(st->combo_theme), 0);
    gtk_widget_set_hexpand(st->combo_theme, TRUE);
    gtk_grid_attach(GTK_GRID(grid), st->combo_theme, 1, 1, 1, 1);

    gtk_grid_attach(GTK_GRID(grid), make_label("显示详细提示", 0.0f), 0, 2, 1, 1);
    st->switch_detail = gtk_switch_new();
    gtk_switch_set_active(GTK_SWITCH(st->switch_detail), TRUE);
    gtk_widget_set_halign(st->switch_detail, GTK_ALIGN_START);
    gtk_grid_attach(GTK_GRID(grid), st->switch_detail, 1, 2, 1, 1);

    gtk_grid_attach(GTK_GRID(grid), make_label("字体大小", 0.0f), 0, 3, 1, 1);
    GtkWidget *scale_row = gtk_box_new(GTK_ORIENTATION_HORIZONTAL, 8);
    st->scale = gtk_scale_new_with_range(GTK_ORIENTATION_HORIZONTAL, 10, 24, 1);
    gtk_range_set_value(GTK_RANGE(st->scale), 14);
    gtk_widget_set_hexpand(st->scale, TRUE);
    st->scale_label = gtk_label_new("字号：14 px");
    gtk_box_pack_start(GTK_BOX(scale_row), st->scale, TRUE, TRUE, 0);
    gtk_box_pack_start(GTK_BOX(scale_row), st->scale_label, FALSE, FALSE, 0);
    gtk_grid_attach(GTK_GRID(grid), scale_row, 1, 3, 1, 1);

    gtk_container_add(GTK_CONTAINER(frame_display), grid);
    gtk_box_pack_start(GTK_BOX(page), frame_display, FALSE, FALSE, 0);

    /* --- behavior frame --- */
    GtkWidget *frame_behavior = gtk_frame_new("行为");
    GtkWidget *vbox_b = gtk_box_new(GTK_ORIENTATION_VERTICAL, 8);
    gtk_widget_set_margin_start(vbox_b, 12);
    gtk_widget_set_margin_end(vbox_b, 12);
    gtk_widget_set_margin_top(vbox_b, 12);
    gtk_widget_set_margin_bottom(vbox_b, 12);

    st->check_restore = gtk_check_button_new_with_label("启动时恢复上次会话");
    gtk_toggle_button_set_active(GTK_TOGGLE_BUTTON(st->check_restore), TRUE);
    st->check_tray = gtk_check_button_new_with_label("在托盘中显示图标");
    gtk_box_pack_start(GTK_BOX(vbox_b), st->check_restore, FALSE, FALSE, 0);
    gtk_box_pack_start(GTK_BOX(vbox_b), st->check_tray, FALSE, FALSE, 0);

    GtkWidget *radio_row = gtk_box_new(GTK_ORIENTATION_HORIZONTAL, 18);
    st->radio_click = gtk_radio_button_new_with_label(NULL, "单击打开文件");
    st->radio_double = gtk_radio_button_new_with_label_from_widget(GTK_RADIO_BUTTON(st->radio_click), "双击打开文件");
    st->radio_system = gtk_radio_button_new_with_label_from_widget(GTK_RADIO_BUTTON(st->radio_click), "按系统设置");
    gtk_toggle_button_set_active(GTK_TOGGLE_BUTTON(st->radio_double), TRUE);
    gtk_box_pack_start(GTK_BOX(radio_row), st->radio_click, FALSE, FALSE, 0);
    gtk_box_pack_start(GTK_BOX(radio_row), st->radio_double, FALSE, FALSE, 0);
    gtk_box_pack_start(GTK_BOX(radio_row), st->radio_system, FALSE, FALSE, 0);
    gtk_box_pack_start(GTK_BOX(vbox_b), radio_row, FALSE, FALSE, 0);

    st->toggle_pin = gtk_toggle_button_new_with_label("固定到任务栏");
    gtk_widget_set_halign(st->toggle_pin, GTK_ALIGN_START);
    gtk_box_pack_start(GTK_BOX(vbox_b), st->toggle_pin, FALSE, FALSE, 0);

    gtk_container_add(GTK_CONTAINER(frame_behavior), vbox_b);
    gtk_box_pack_start(GTK_BOX(page), frame_behavior, FALSE, FALSE, 0);
    return page;
}

static GtkWidget *build_editor_page(AppState *st) {
    GtkWidget *page = gtk_box_new(GTK_ORIENTATION_VERTICAL, 10);
    gtk_container_set_border_width(GTK_CONTAINER(page), 12);
    GtkWidget *frame = gtk_frame_new("个人资料");
    GtkWidget *grid = gtk_grid_new();
    gtk_grid_set_row_spacing(GTK_GRID(grid), 8);
    gtk_grid_set_column_spacing(GTK_GRID(grid), 12);
    gtk_widget_set_margin_start(grid, 12);
    gtk_widget_set_margin_end(grid, 12);
    gtk_widget_set_margin_top(grid, 12);
    gtk_widget_set_margin_bottom(grid, 12);

    gtk_grid_attach(GTK_GRID(grid), make_label("昵称", 0.0f), 0, 0, 1, 1);
    st->entry_nick = gtk_entry_new();
    gtk_entry_set_placeholder_text(GTK_ENTRY(st->entry_nick), "请输入昵称");
    gtk_entry_set_width_chars(GTK_ENTRY(st->entry_nick), 18);
    gtk_widget_set_hexpand(st->entry_nick, TRUE);
    gtk_grid_attach(GTK_GRID(grid), st->entry_nick, 1, 0, 2, 1);

    gtk_grid_attach(GTK_GRID(grid), make_label("密码", 0.0f), 0, 1, 1, 1);
    st->entry_pass = gtk_entry_new();
    gtk_entry_set_placeholder_text(GTK_ENTRY(st->entry_pass), "请输入密码");
    gtk_entry_set_visibility(GTK_ENTRY(st->entry_pass), FALSE);
    gtk_widget_set_hexpand(st->entry_pass, TRUE);
    gtk_grid_attach(GTK_GRID(grid), st->entry_pass, 1, 1, 1, 1);
    GtkWidget *btn_confirm = gtk_button_new_with_label("修改昵称…");
    gtk_grid_attach(GTK_GRID(grid), btn_confirm, 2, 0, 1, 1);

    gtk_grid_attach(GTK_GRID(grid), make_label("配置同步进度", 0.0f), 0, 2, 1, 1);
    st->progress = gtk_progress_bar_new();
    gtk_progress_bar_set_fraction(GTK_PROGRESS_BAR(st->progress), 0.65);
    gtk_progress_bar_set_show_text(GTK_PROGRESS_BAR(st->progress), TRUE);
    gtk_widget_set_hexpand(st->progress, TRUE);
    gtk_grid_attach(GTK_GRID(grid), st->progress, 1, 2, 2, 1);

    GtkWidget *btn_row = gtk_box_new(GTK_ORIENTATION_HORIZONTAL, 8);
    GtkWidget *btn_apply = gtk_button_new_with_label("应用");
    GtkWidget *btn_reset = gtk_button_new_with_label("重置");
    gtk_box_pack_start(GTK_BOX(btn_row), btn_apply, FALSE, FALSE, 0);
    gtk_box_pack_start(GTK_BOX(btn_row), btn_reset, FALSE, FALSE, 0);
    gtk_grid_attach(GTK_GRID(grid), btn_row, 0, 3, 3, 1);

    gtk_container_add(GTK_CONTAINER(frame), grid);
    gtk_box_pack_start(GTK_BOX(page), frame, FALSE, FALSE, 0);

    GtkWidget *tip = gtk_label_new("提示：在输入框中按 Enter 触发 activate，点击下拉框可展开选项列表。");
    gtk_label_set_xalign(GTK_LABEL(tip), 0.0f);
    gtk_box_pack_start(GTK_BOX(page), tip, FALSE, FALSE, 0);

    g_signal_connect(st->entry_nick, "activate", G_CALLBACK(on_apply_clicked), st);
    g_signal_connect(st->entry_pass, "activate", G_CALLBACK(on_apply_clicked), st);
    g_signal_connect(btn_apply, "clicked", G_CALLBACK(on_apply_clicked), st);
    g_signal_connect(btn_reset, "clicked", G_CALLBACK(on_reset_clicked), st);
    g_signal_connect(btn_confirm, "clicked", G_CALLBACK(on_confirm_clicked), st);
    g_signal_connect(st->entry_nick, "changed", G_CALLBACK(on_markup_entry), NULL);
    return page;
}

static GtkWidget *build_about_page(AppState *st) {
    (void)st;
    GtkWidget *page = gtk_box_new(GTK_ORIENTATION_VERTICAL, 10);
    gtk_container_set_border_width(GTK_CONTAINER(page), 16);
    GtkWidget *row = gtk_box_new(GTK_ORIENTATION_HORIZONTAL, 14);
    GtkWidget *img = gtk_image_new_from_icon_name("preferences-system", GTK_ICON_SIZE_DIALOG);
    gtk_image_set_pixel_size(GTK_IMAGE(img), 48);
    gtk_widget_set_valign(img, GTK_ALIGN_START);
    GtkWidget *text_box = gtk_box_new(GTK_ORIENTATION_VERTICAL, 6);
    GtkWidget *title = gtk_label_new("okuikit GTK3 兼容层");
    gtk_label_set_xalign(GTK_LABEL(title), 0.0f);
    GtkWidget *line1 = gtk_label_new("GTK3 模拟 API 层：源码级兼容，不提供二进制 ABI。");
    gtk_label_set_xalign(GTK_LABEL(line1), 0.0f);
    GtkWidget *line2 = gtk_label_new("控件由轻量 C 核心绘制，主题沿用 ok-de 令牌。");
    gtk_label_set_xalign(GTK_LABEL(line2), 0.0f);
    GtkWidget *line3 = gtk_label_new("支持：窗口、布局、标签、按钮、开关、输入框、进度条、滑块、下拉框、分页、对话框。");
    gtk_label_set_xalign(GTK_LABEL(line3), 0.0f);
    gtk_box_pack_start(GTK_BOX(text_box), title, FALSE, FALSE, 0);
    gtk_box_pack_start(GTK_BOX(text_box), line1, FALSE, FALSE, 0);
    gtk_box_pack_start(GTK_BOX(text_box), line2, FALSE, FALSE, 0);
    gtk_box_pack_start(GTK_BOX(text_box), line3, FALSE, FALSE, 0);
    gtk_box_pack_start(GTK_BOX(row), img, FALSE, FALSE, 0);
    gtk_box_pack_start(GTK_BOX(row), text_box, TRUE, TRUE, 0);
    gtk_box_pack_start(GTK_BOX(page), row, FALSE, FALSE, 0);
    return page;
}

static void on_activate(GtkApplication *app, gpointer user_data) {
    (void)user_data;
    AppState *st = g_malloc0(sizeof(AppState));
    GtkWidget *window = gtk_application_window_new(app);
    st->window = window;
    gtk_window_set_title(GTK_WINDOW(window), "okuikit GTK3 兼容层 · 设置中心");
    gtk_window_set_default_size(GTK_WINDOW(window), 860, 560);

    GtkWidget *root = gtk_box_new(GTK_ORIENTATION_VERTICAL, 8);
    gtk_container_set_border_width(GTK_CONTAINER(root), 12);

    /* header */
    GtkWidget *header = gtk_box_new(GTK_ORIENTATION_HORIZONTAL, 8);
    GtkWidget *badge = gtk_image_new_from_icon_name("applications-system", GTK_ICON_SIZE_BUTTON);
    GtkWidget *header_label = gtk_label_new("设置中心 · GTK3 模拟 API 示例");
    gtk_label_set_xalign(GTK_LABEL(header_label), 0.0f);
    gtk_box_pack_start(GTK_BOX(header), badge, FALSE, FALSE, 0);
    gtk_box_pack_start(GTK_BOX(header), header_label, TRUE, TRUE, 0);
    gtk_box_pack_start(GTK_BOX(root), header, FALSE, FALSE, 0);
    gtk_box_pack_start(GTK_BOX(root), gtk_separator_new(GTK_ORIENTATION_HORIZONTAL), FALSE, FALSE, 0);

    /* notebook */
    st->notebook = gtk_notebook_new();
    gtk_widget_set_vexpand(st->notebook, TRUE);
    gtk_widget_set_hexpand(st->notebook, TRUE);
    GtkWidget *page1 = build_general_page(st);
    GtkWidget *page2 = build_editor_page(st);
    GtkWidget *page3 = build_about_page(st);
    gtk_notebook_append_page(GTK_NOTEBOOK(st->notebook), page1, gtk_label_new("常规"));
    gtk_notebook_append_page(GTK_NOTEBOOK(st->notebook), page2, gtk_label_new("编辑"));
    gtk_notebook_append_page(GTK_NOTEBOOK(st->notebook), page3, gtk_label_new("关于"));
    gtk_box_pack_start(GTK_BOX(root), st->notebook, TRUE, TRUE, 0);

    /* status + actions */
    GtkWidget *bottom = gtk_box_new(GTK_ORIENTATION_HORIZONTAL, 8);
    st->status = gtk_label_new("就绪");
    gtk_label_set_xalign(GTK_LABEL(st->status), 0.0f);
    gtk_widget_set_hexpand(st->status, TRUE);
    GtkWidget *btn_info = gtk_button_new_with_label("显示信息");
    GtkWidget *btn_quit = gtk_button_new_with_label("退出");
    gtk_box_pack_start(GTK_BOX(bottom), st->status, TRUE, TRUE, 0);
    gtk_box_pack_start(GTK_BOX(bottom), btn_info, FALSE, FALSE, 0);
    gtk_box_pack_start(GTK_BOX(bottom), btn_quit, FALSE, FALSE, 0);
    gtk_box_pack_start(GTK_BOX(root), bottom, FALSE, FALSE, 0);

    gtk_container_add(GTK_CONTAINER(window), root);

    /* signals */
    g_signal_connect(st->combo_lang, "changed", G_CALLBACK(on_lang_changed), st);
    g_signal_connect(st->combo_theme, "changed", G_CALLBACK(on_theme_changed), st);
    g_signal_connect(st->switch_detail, "state-set", G_CALLBACK(on_switch_state), st);
    g_signal_connect(st->check_restore, "toggled", G_CALLBACK(on_check_toggled), st);
    g_signal_connect(st->check_tray, "toggled", G_CALLBACK(on_check_toggled), st);
    g_signal_connect(st->toggle_pin, "toggled", G_CALLBACK(on_check_toggled), st);
    g_signal_connect(st->radio_click, "toggled", G_CALLBACK(on_radio_toggled), st);
    g_signal_connect(st->radio_double, "toggled", G_CALLBACK(on_radio_toggled), st);
    g_signal_connect(st->radio_system, "toggled", G_CALLBACK(on_radio_toggled), st);
    g_signal_connect(st->scale, "value-changed", G_CALLBACK(on_scale_changed), st);
    g_signal_connect(st->notebook, "switch-page", G_CALLBACK(on_page_switched), st);
    g_signal_connect(btn_info, "clicked", G_CALLBACK(on_info_clicked), st);
    g_signal_connect(btn_quit, "clicked", G_CALLBACK(on_quit_clicked), st);

    gtk_widget_show_all(window);
}

int main(int argc, char **argv) {
    GtkApplication *app = gtk_application_new("org.oklinux.OkuikitGtkDemo", G_APPLICATION_DEFAULT_FLAGS);
    g_signal_connect(app, "activate", G_CALLBACK(on_activate), NULL);
    int status = g_application_run(G_APPLICATION(app), argc, argv);
    g_object_unref(app);
    return status;
}