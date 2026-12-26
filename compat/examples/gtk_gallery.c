/* gtk_gallery.c — standard GTK3 API demo for HeaderBar / Stack / Expander / SpinButton / Revealer */
#include <gtk/gtk.h>

typedef struct {
    GtkWidget *window;
    GtkWidget *status;
    GtkWidget *stack;
    GtkWidget *spin;
    GtkWidget *revealer;
    GtkWidget *reveal_btn;
    GtkWidget *expander;
} App;

static void set_status(App *app, const char *text) {
    gtk_label_set_text(GTK_LABEL(app->status), text);
}

static void on_scale_changed(GtkSpinButton *spin, gpointer data) {
    App *app = data;
    char buf[64];
    g_snprintf(buf, sizeof(buf), "缩放比例已调整为 %.0f%%", gtk_spin_button_get_value(spin));
    set_status(app, buf);
}

static void on_header_back(GtkButton *btn, gpointer data) {
    App *app = data;
    (void)btn;
    set_status(app, "点击了标题栏「返回」");
}

static void on_header_about(GtkButton *btn, gpointer data) {
    App *app = data;
    (void)btn;
    GtkWidget *dlg = gtk_message_dialog_new(GTK_WINDOW(app->window), GTK_DIALOG_MODAL,
                                            GTK_MESSAGE_INFO, GTK_BUTTONS_OK,
                                            "okuikit GTK3 新控件演示\n\n"
                                            "本窗口使用标准 GTK3 API 编写，\n"
                                            "包含 HeaderBar、Stack、StackSwitcher、\n"
                                            "Expander、SpinButton 与 Revealer。");
    gtk_dialog_run(GTK_DIALOG(dlg));
    gtk_widget_destroy(dlg);
    set_status(app, "已关闭关于对话框");
}

static void on_reveal_toggled(GtkToggleButton *btn, gpointer data) {
    App *app = data;
    gboolean reveal = gtk_toggle_button_get_active(btn);
    gtk_revealer_set_reveal_child(GTK_REVEALER(app->revealer), reveal);
    gtk_button_set_label(GTK_BUTTON(app->reveal_btn), reveal ? "收起更多信息" : "显示更多信息");
    set_status(app, reveal ? "Revealer 已展开" : "Revealer 已收起");
}

static void on_expander(GtkExpander *exp, gpointer data) {
    App *app = data;
    set_status(app, gtk_expander_get_expanded(exp) ? "高级选项已展开" : "高级选项已折叠");
}

static void on_stack_changed(GObject *obj, GParamSpec *pspec, gpointer data) {
    App *app = data;
    (void)obj; (void)pspec;
    const char *name = gtk_stack_get_visible_child_name(GTK_STACK(app->stack));
    char buf[96];
    g_snprintf(buf, sizeof(buf), "当前页面：%s", name ? name : "");
    set_status(app, buf);
}

static void on_apply(GtkButton *btn, gpointer data) {
    App *app = data;
    (void)btn;
    char buf[96];
    g_snprintf(buf, sizeof(buf), "已应用：缩放 %.0f%%", gtk_spin_button_get_value(GTK_SPIN_BUTTON(app->spin)));
    set_status(app, buf);
}

static void on_activate(GtkApplication *gapp, gpointer data) {
    App *app = data;
    (void)gapp;

    app->window = gtk_application_window_new(gapp);
    gtk_window_set_title(GTK_WINDOW(app->window), "okuikit GTK3 · 新控件演示");
    gtk_window_set_default_size(GTK_WINDOW(app->window), 840, 560);

    /* HeaderBar */
    GtkWidget *header = gtk_header_bar_new();
    gtk_header_bar_set_title(GTK_HEADER_BAR(header), "新控件演示");
    gtk_header_bar_set_subtitle(GTK_HEADER_BAR(header), "Stack / Expander / SpinButton / Revealer");
    gtk_header_bar_set_show_close_button(GTK_HEADER_BAR(header), TRUE);
    GtkWidget *back = gtk_button_new_with_label("返回");
    GtkWidget *about = gtk_button_new_with_label("关于…");
    gtk_header_bar_pack_start(GTK_HEADER_BAR(header), back);
    gtk_header_bar_pack_end(GTK_HEADER_BAR(header), about);
    gtk_window_set_titlebar(GTK_WINDOW(app->window), header);
    g_signal_connect(back, "clicked", G_CALLBACK(on_header_back), app);
    g_signal_connect(about, "clicked", G_CALLBACK(on_header_about), app);

    /* Main layout */
    GtkWidget *root = gtk_box_new(GTK_ORIENTATION_VERTICAL, 10);
    gtk_container_set_border_width(GTK_CONTAINER(root), 14);
    gtk_container_add(GTK_CONTAINER(app->window), root);

    GtkWidget *topbar = gtk_box_new(GTK_ORIENTATION_HORIZONTAL, 8);
    app->stack = gtk_stack_new();
    GtkWidget *switcher = gtk_stack_switcher_new();
    gtk_stack_switcher_set_stack(GTK_STACK_SWITCHER(switcher), GTK_STACK(app->stack));
    gtk_box_pack_start(GTK_BOX(topbar), switcher, FALSE, FALSE, 0);
    gtk_box_pack_start(GTK_BOX(root), topbar, FALSE, FALSE, 0);

    /* Page 1: overview */
    GtkWidget *page1 = gtk_box_new(GTK_ORIENTATION_VERTICAL, 10);

    GtkWidget *card = gtk_box_new(GTK_ORIENTATION_VERTICAL, 10);
    gtk_container_set_border_width(GTK_CONTAINER(card), 12);

    GtkWidget *row = gtk_box_new(GTK_ORIENTATION_HORIZONTAL, 10);
    GtkWidget *scale_label = gtk_label_new("界面缩放比例");
    app->spin = gtk_spin_button_new_with_range(50, 200, 10);
    gtk_spin_button_set_value(GTK_SPIN_BUTTON(app->spin), 100);
    gtk_spin_button_set_width_chars(GTK_SPIN_BUTTON(app->spin), 6);
    GtkWidget *percent = gtk_label_new("%");
    gtk_box_pack_start(GTK_BOX(row), scale_label, FALSE, FALSE, 0);
    gtk_box_pack_start(GTK_BOX(row), app->spin, FALSE, FALSE, 0);
    gtk_box_pack_start(GTK_BOX(row), percent, FALSE, FALSE, 0);
    gtk_box_pack_start(GTK_BOX(card), row, FALSE, FALSE, 0);
    g_signal_connect(app->spin, "value-changed", G_CALLBACK(on_scale_changed), app);

    /* Expander with advanced options */
    app->expander = gtk_expander_new("高级选项");
    gtk_expander_set_expanded(GTK_EXPANDER(app->expander), TRUE);
    GtkWidget *adv = gtk_box_new(GTK_ORIENTATION_VERTICAL, 8);
    gtk_container_set_border_width(GTK_CONTAINER(adv), 6);
    GtkWidget *log_switch_row = gtk_box_new(GTK_ORIENTATION_HORIZONTAL, 10);
    GtkWidget *log_label = gtk_label_new("启用调试日志");
    GtkWidget *log_switch = gtk_switch_new();
    gtk_box_pack_start(GTK_BOX(log_switch_row), log_label, FALSE, FALSE, 0);
    gtk_box_pack_start(GTK_BOX(log_switch_row), log_switch, FALSE, FALSE, 0);
    GtkWidget *dir_row = gtk_box_new(GTK_ORIENTATION_HORIZONTAL, 10);
    GtkWidget *dir_label = gtk_label_new("日志目录");
    GtkWidget *dir_entry = gtk_entry_new();
    gtk_entry_set_placeholder_text(GTK_ENTRY(dir_entry), "/var/log/okuikit");
    gtk_box_pack_start(GTK_BOX(dir_row), dir_label, FALSE, FALSE, 0);
    gtk_box_pack_start(GTK_BOX(dir_row), dir_entry, TRUE, TRUE, 0);
    gtk_box_pack_start(GTK_BOX(adv), log_switch_row, FALSE, FALSE, 0);
    gtk_box_pack_start(GTK_BOX(adv), dir_row, FALSE, FALSE, 0);
    gtk_container_add(GTK_CONTAINER(app->expander), adv);
    g_signal_connect(app->expander, "activate", G_CALLBACK(on_expander), app);
    gtk_box_pack_start(GTK_BOX(card), app->expander, FALSE, FALSE, 0);

    gtk_box_pack_start(GTK_BOX(page1), card, FALSE, FALSE, 0);

    /* Revealer */
    GtkWidget *reveal_bar = gtk_box_new(GTK_ORIENTATION_HORIZONTAL, 8);
    app->reveal_btn = gtk_toggle_button_new_with_label("显示更多信息");
    gtk_box_pack_start(GTK_BOX(reveal_bar), app->reveal_btn, FALSE, FALSE, 0);
    app->revealer = gtk_revealer_new();
    GtkWidget *reveal_label = gtk_label_new("GtkRevealer 默认隐藏，点击按钮后立即展开子控件（兼容层不播放动画）。");
    gtk_container_set_border_width(GTK_CONTAINER(reveal_label), 8);
    gtk_container_add(GTK_CONTAINER(app->revealer), reveal_label);
    gtk_box_pack_start(GTK_BOX(page1), reveal_bar, FALSE, FALSE, 0);
    gtk_box_pack_start(GTK_BOX(page1), app->revealer, FALSE, FALSE, 0);
    g_signal_connect(app->reveal_btn, "toggled", G_CALLBACK(on_reveal_toggled), app);

    /* Page 2: stack */
    GtkWidget *page2 = gtk_box_new(GTK_ORIENTATION_VERTICAL, 8);
    gtk_container_set_border_width(GTK_CONTAINER(page2), 10);
    GtkWidget *p2title = gtk_label_new("GtkStack 页面二");
    GtkWidget *p2desc = gtk_label_new("通过 GtkStackSwitcher 切换页面；页面内容由独立子控件树组成。");
    GtkWidget *apply = gtk_button_new_with_label("应用缩放设置");
    gtk_box_pack_start(GTK_BOX(page2), p2title, FALSE, FALSE, 0);
    gtk_box_pack_start(GTK_BOX(page2), p2desc, FALSE, FALSE, 0);
    gtk_box_pack_start(GTK_BOX(page2), apply, FALSE, FALSE, 0);
    g_signal_connect(apply, "clicked", G_CALLBACK(on_apply), app);

    gtk_stack_add_titled(GTK_STACK(app->stack), page1, "overview", "常规");
    gtk_stack_add_titled(GTK_STACK(app->stack), page2, "pages", "Stack 页面");
    g_signal_connect(app->stack, "notify::visible-child", G_CALLBACK(on_stack_changed), app);

    gtk_box_pack_start(GTK_BOX(root), app->stack, TRUE, TRUE, 0);

    GtkWidget *sep = gtk_separator_new(GTK_ORIENTATION_HORIZONTAL);
    app->status = gtk_label_new("就绪");
    gtk_box_pack_start(GTK_BOX(root), sep, FALSE, FALSE, 0);
    gtk_box_pack_start(GTK_BOX(root), app->status, FALSE, FALSE, 0);

    gtk_widget_show_all(app->window);
}

int main(int argc, char **argv) {
    App app;
    for (unsigned i = 0; i < sizeof(app); i++) ((char *)&app)[i] = 0;
    GtkApplication *gapp = gtk_application_new("org.okuikit.Gallery", G_APPLICATION_FLAGS_NONE);
    g_signal_connect(gapp, "activate", G_CALLBACK(on_activate), &app);
    int status = g_application_run(G_APPLICATION(gapp), argc, argv);
    g_object_unref(gapp);
    return status;
}
