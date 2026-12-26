/* gtk_round5.c — standard GTK3 API demo for Round-5 widgets
 * GtkEventBox, GtkViewport, GtkArrow, GtkSizeGroup, GtkScaleButton,
 * GtkVolumeButton, GtkRadioToolButton, GtkPopoverMenu, GtkMenuButton popover,
 * GtkEntryCompletion and GtkAboutDialog.
 */
#include <gtk/gtk.h>

static GtkWidget *g_status;
static guint g_ctx;
static GtkWidget *g_about_btn;

static void set_status(const char *msg) {
    gtk_statusbar_push(GTK_STATUSBAR(g_status), g_ctx, msg);
}
static void on_scale_changed(GtkScaleButton *btn, gpointer data) {
    (void)data;
    char buf[96];
    g_snprintf(buf, sizeof(buf), "数值：%.0f", gtk_scale_button_get_value(btn));
    set_status(buf);
}
static void on_radio_toggled(GtkWidget *w, gpointer data) {
    (void)data;
    const char *txt = gtk_button_get_label(GTK_BUTTON(w));
    char buf[96];
    g_snprintf(buf, sizeof(buf), "工具单选：%s", txt ? txt : "");
    set_status(buf);
}
static void on_popover_item(GtkButton *btn, gpointer data) {
    (void)data;
    char buf[128];
    g_snprintf(buf, sizeof(buf), "浮层菜单：%s", gtk_button_get_label(btn));
    set_status(buf);
    if (!g_strcmp0(gtk_button_get_label(btn), "关于本程序") && g_about_btn) {
        /* close popover then open about dialog from the button below */
    }
}
static void on_about_clicked(GtkButton *btn, gpointer data) {
    (void)btn; (void)data;
    GtkWidget *dlg = gtk_about_dialog_new();
    gtk_about_dialog_set_program_name(GTK_ABOUT_DIALOG(dlg), "okuikit");
    gtk_about_dialog_set_version(GTK_ABOUT_DIALOG(dlg), "0.4");
    gtk_about_dialog_set_comments(GTK_ABOUT_DIALOG(dlg), "零依赖纯 C 轻量图形库，源码级模拟 GTK3 API。");
    gtk_about_dialog_set_copyright(GTK_ABOUT_DIALOG(dlg), "Copyright 2026 okuikit contributors");
    gtk_about_dialog_set_website(GTK_ABOUT_DIALOG(dlg), "https://github.com/oklinux/okuikit");
    gtk_about_dialog_set_website_label(GTK_ABOUT_DIALOG(dlg), "项目主页");
    gtk_about_dialog_set_license(GTK_ABOUT_DIALOG(dlg), "MIT");
    const char *authors[] = { "okuikit 开发组", NULL };
    gtk_about_dialog_set_authors(GTK_ABOUT_DIALOG(dlg), authors);
    gtk_dialog_run(GTK_DIALOG(dlg));
    gtk_widget_destroy(dlg);
}
static void on_toolbar_menu_item(GtkMenuItem *item, gpointer data) {
    (void)data;
    char buf[128];
    g_snprintf(buf, sizeof(buf), "下拉菜单：%s", gtk_menu_item_get_label(item));
    set_status(buf);
}

static void on_activate(GtkApplication *app, gpointer data) {
    (void)data;
    GtkWidget *win = gtk_application_window_new(app);
    gtk_window_set_title(GTK_WINDOW(win), "okuikit GTK3 · 其他控件（Round 5）");
    gtk_window_set_default_size(GTK_WINDOW(win), 880, 560);

    GtkWidget *header = gtk_header_bar_new();
    gtk_header_bar_set_title(GTK_HEADER_BAR(header), "其他控件（Round 5）");
    gtk_header_bar_set_subtitle(GTK_HEADER_BAR(header),
        "EventBox / Viewport / Arrow / SizeGroup / ScaleButton / VolumeButton / RadioToolButton / PopoverMenu / AboutDialog");
    gtk_header_bar_set_show_close_button(GTK_HEADER_BAR(header), TRUE);
    gtk_window_set_titlebar(GTK_WINDOW(win), header);

    GtkWidget *root = gtk_vbox_new(FALSE, 12);
    gtk_widget_set_margin_start(root, 18);
    gtk_widget_set_margin_end(root, 18);
    gtk_widget_set_margin_top(root, 14);
    gtk_widget_set_margin_bottom(root, 12);
    gtk_container_add(GTK_CONTAINER(win), root);

    /* EventBox with arrows */
    GtkWidget *eb = gtk_event_box_new();
    gtk_event_box_set_visible_window(GTK_EVENT_BOX(eb), TRUE);
    GtkWidget *ebrow = gtk_hbox_new(FALSE, 12);
    gtk_widget_set_margin_start(ebrow, 10); gtk_widget_set_margin_end(ebrow, 10);
    gtk_widget_set_margin_top(ebrow, 8); gtk_widget_set_margin_bottom(ebrow, 8);
    GtkWidget *eblabel = gtk_label_new("GtkEventBox 可见窗口 + GtkArrow：");
    gtk_box_pack_start(GTK_BOX(ebrow), eblabel, FALSE, FALSE, 0);
    gtk_box_pack_start(GTK_BOX(ebrow), gtk_arrow_new(GTK_ARROW_LEFT, GTK_SHADOW_NONE), FALSE, FALSE, 0);
    gtk_box_pack_start(GTK_BOX(ebrow), gtk_arrow_new(GTK_ARROW_UP, GTK_SHADOW_NONE), FALSE, FALSE, 0);
    gtk_box_pack_start(GTK_BOX(ebrow), gtk_arrow_new(GTK_ARROW_DOWN, GTK_SHADOW_NONE), FALSE, FALSE, 0);
    gtk_box_pack_start(GTK_BOX(ebrow), gtk_arrow_new(GTK_ARROW_RIGHT, GTK_SHADOW_NONE), FALSE, FALSE, 0);
    gtk_box_pack_start(GTK_BOX(ebrow), gtk_label_new("← ↑ ↓ →"), FALSE, FALSE, 0);
    gtk_container_add(GTK_CONTAINER(eb), ebrow);
    gtk_box_pack_start(GTK_BOX(root), eb, FALSE, FALSE, 0);

    /* Viewport */
    GtkWidget *vp = gtk_viewport_new(NULL, NULL);
    gtk_viewport_set_shadow_type(GTK_VIEWPORT(vp), GTK_SHADOW_IN);
    GtkWidget *vplabel = gtk_label_new("GtkViewport（带内阴影边框，子控件填满视口）");
    gtk_widget_set_halign(vplabel, GTK_ALIGN_START);
    gtk_container_add(GTK_CONTAINER(vp), vplabel);
    gtk_box_pack_start(GTK_BOX(root), vp, FALSE, FALSE, 0);

    /* SizeGroup buttons */
    GtkWidget *sgrow = gtk_hbox_new(FALSE, 8);
    GtkWidget *sg = gtk_label_new("GtkSizeGroup 等宽按钮：");
    gtk_box_pack_start(GTK_BOX(sgrow), sg, FALSE, FALSE, 0);
    GtkSizeGroup *group = gtk_size_group_new(GTK_SIZE_GROUP_HORIZONTAL);
    GtkWidget *sb1 = gtk_button_new_with_label("确定");
    GtkWidget *sb2 = gtk_button_new_with_label("更长的操作按钮");
    GtkWidget *sb3 = gtk_button_new_with_label("取消");
    gtk_size_group_add_widget(group, sb1);
    gtk_size_group_add_widget(group, sb2);
    gtk_size_group_add_widget(group, sb3);
    gtk_box_pack_start(GTK_BOX(sgrow), sb1, FALSE, FALSE, 0);
    gtk_box_pack_start(GTK_BOX(sgrow), sb2, FALSE, FALSE, 0);
    gtk_box_pack_start(GTK_BOX(sgrow), sb3, FALSE, FALSE, 0);
    gtk_box_pack_start(GTK_BOX(root), sgrow, FALSE, FALSE, 0);

    /* ScaleButton and VolumeButton */
    GtkWidget *scrow = gtk_hbox_new(FALSE, 14);
    GtkWidget *sb = gtk_scale_button_new(GTK_ICON_SIZE_BUTTON, 0.0, 100.0, 10.0, NULL);
    gtk_scale_button_set_value(GTK_SCALE_BUTTON(sb), 50.0);
    g_signal_connect(sb, "value-changed", G_CALLBACK(on_scale_changed), NULL);
    GtkWidget *vb = gtk_volume_button_new();
    g_signal_connect(vb, "value-changed", G_CALLBACK(on_scale_changed), NULL);
    gtk_box_pack_start(GTK_BOX(scrow), gtk_label_new("ScaleButton："), FALSE, FALSE, 0);
    gtk_box_pack_start(GTK_BOX(scrow), sb, FALSE, FALSE, 0);
    gtk_box_pack_start(GTK_BOX(scrow), gtk_label_new("VolumeButton："), FALSE, FALSE, 0);
    gtk_box_pack_start(GTK_BOX(scrow), vb, FALSE, FALSE, 0);
    gtk_box_pack_start(GTK_BOX(root), scrow, FALSE, FALSE, 0);

    /* Toolbar with radio tool buttons and menu button */
    GtkWidget *tb = gtk_toolbar_new();
    GtkWidget *rt1 = gtk_radio_tool_button_new_with_label(NULL, "甲");
    GtkWidget *rt2 = gtk_radio_tool_button_new_with_label_from_widget(GTK_RADIO_TOOL_BUTTON(rt1), "乙");
    GtkWidget *rt3 = gtk_radio_tool_button_new_with_label_from_widget(GTK_RADIO_TOOL_BUTTON(rt1), "丙");
    g_signal_connect(rt1, "toggled", G_CALLBACK(on_radio_toggled), NULL);
    g_signal_connect(rt2, "toggled", G_CALLBACK(on_radio_toggled), NULL);
    g_signal_connect(rt3, "toggled", G_CALLBACK(on_radio_toggled), NULL);
    gtk_toolbar_insert(GTK_TOOLBAR(tb), GTK_TOOL_ITEM(rt1), -1);
    gtk_toolbar_insert(GTK_TOOLBAR(tb), GTK_TOOL_ITEM(rt2), -1);
    gtk_toolbar_insert(GTK_TOOLBAR(tb), GTK_TOOL_ITEM(rt3), -1);

    GtkWidget *mb = gtk_menu_button_new();
    gtk_button_set_label(GTK_BUTTON(mb), "更多菜单");
    GtkWidget *pm = gtk_popover_menu_new();
    GtkWidget *p1 = gtk_button_new_with_label("新建");
    GtkWidget *p2 = gtk_button_new_with_label("打开");
    GtkWidget *p3 = gtk_button_new_with_label("关于本程序");
    g_signal_connect(p1, "clicked", G_CALLBACK(on_popover_item), NULL);
    g_signal_connect(p2, "clicked", G_CALLBACK(on_popover_item), NULL);
    g_signal_connect(p3, "clicked", G_CALLBACK(on_popover_item), NULL);
    gtk_popover_menu_add_child(GTK_POPOVER_MENU(pm), p1, "new");
    gtk_popover_menu_add_child(GTK_POPOVER_MENU(pm), p2, "open");
    gtk_popover_menu_add_child(GTK_POPOVER_MENU(pm), p3, "about");
    gtk_menu_button_set_popover(GTK_MENU_BUTTON(mb), pm);
    /* classic menu button popup menu */
    GtkWidget *mb2 = gtk_menu_button_new();
    gtk_button_set_label(GTK_BUTTON(mb2), "下拉菜单");
    GtkWidget *menu = gtk_menu_new();
    GtkWidget *mi1 = gtk_menu_item_new_with_label("保存");
    GtkWidget *mi2 = gtk_menu_item_new_with_label("另存为");
    g_signal_connect(mi1, "activate", G_CALLBACK(on_toolbar_menu_item), NULL);
    g_signal_connect(mi2, "activate", G_CALLBACK(on_toolbar_menu_item), NULL);
    gtk_menu_shell_append(GTK_MENU_SHELL(menu), mi1);
    gtk_menu_shell_append(GTK_MENU_SHELL(menu), mi2);
    gtk_menu_button_set_popup(GTK_MENU_BUTTON(mb2), menu);
    GtkWidget *tbrow = gtk_hbox_new(FALSE, 10);
    gtk_box_pack_start(GTK_BOX(tbrow), tb, FALSE, FALSE, 0);
    gtk_box_pack_start(GTK_BOX(tbrow), mb, FALSE, FALSE, 0);
    gtk_box_pack_start(GTK_BOX(tbrow), mb2, FALSE, FALSE, 0);
    gtk_box_pack_start(GTK_BOX(root), tbrow, FALSE, FALSE, 0);

    /* About button */
    GtkWidget *aboutrow = gtk_hbox_new(FALSE, 8);
    g_about_btn = gtk_button_new_with_label("关于本程序（GtkAboutDialog）");
    g_signal_connect(g_about_btn, "clicked", G_CALLBACK(on_about_clicked), NULL);
    gtk_box_pack_start(GTK_BOX(aboutrow), g_about_btn, FALSE, FALSE, 0);
    GtkWidget *hint = gtk_label_new("GtkEntryCompletion 为数据辅助接口（配置模型列与补全开关）");
    gtk_box_pack_start(GTK_BOX(aboutrow), hint, FALSE, FALSE, 0);
    gtk_box_pack_start(GTK_BOX(root), aboutrow, FALSE, FALSE, 0);

    g_status = gtk_statusbar_new();
    g_ctx = gtk_statusbar_get_context_id(GTK_STATUSBAR(g_status), "r5");
    gtk_statusbar_push(GTK_STATUSBAR(g_status), g_ctx, "就绪：点击滑块两端/音量、工具单选、更多菜单或关于按钮");
    gtk_box_pack_end(GTK_BOX(root), g_status, FALSE, FALSE, 0);

    gtk_widget_show_all(win);
}

int main(int argc, char **argv) {
    GtkApplication *app = gtk_application_new("org.okuikit.Round5", G_APPLICATION_FLAGS_NONE);
    g_signal_connect(app, "activate", G_CALLBACK(on_activate), NULL);
    int status = g_application_run(G_APPLICATION(app), argc, argv);
    g_object_unref(app);
    return status;
}
