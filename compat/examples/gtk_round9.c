/* gtk_round9.c — GtkWidget state flags, visibility and utility API demo. */
#include <gtk/gtk.h>
#include <stdio.h>
#include <string.h>

static GtkWidget *g_sel_btn, *g_target, *g_child_label, *g_status;

static void show_info(const char *lead) {
    GtkStateFlags f = gtk_widget_get_state_flags(g_target);
    GtkAllocation a; gint base = 0;
    gtk_widget_get_allocated_size(g_target, &a, &base);
    GtkRequisition r;
    gtk_widget_get_preferred_size(g_target, NULL, &r);
    char buf[512];
    snprintf(buf, sizeof(buf),
             "%s｜目标：状态=%d%s%s 敏感=%d 可聚焦=%d 分配=%d×%d 自然=%d×%d 方向=%s 不透明=%.1f",
             lead, (int)gtk_widget_get_state(g_target),
             (f & GTK_STATE_FLAG_INSENSITIVE) ? " [INSENSITIVE]" : "",
             (f & GTK_STATE_FLAG_SELECTED) ? " [SELECTED]" : "",
             gtk_widget_get_sensitive(g_target), gtk_widget_get_can_focus(g_target),
             a.width, a.height, r.width, r.height,
             gtk_widget_get_direction(g_target) == GTK_TEXT_DIR_RTL ? "RTL" : "LTR",
             gtk_widget_get_opacity(g_target));
    gtk_label_set_text(GTK_LABEL(g_status), buf);
}
static void on_toggle_selected(GtkButton *b, gpointer d) {
    (void)d;
    gboolean on = (gtk_widget_get_state_flags((GtkWidget *)b) & GTK_STATE_FLAG_SELECTED) == 0;
    if (on) gtk_widget_set_state_flags((GtkWidget *)b, GTK_STATE_FLAG_SELECTED, FALSE);
    else gtk_widget_unset_state_flags((GtkWidget *)b, GTK_STATE_FLAG_SELECTED);
    gtk_button_set_label(b, on ? "切换选中（已选中）" : "切换选中（未选中）");
    show_info(on ? "已给按钮加上 SELECTED 状态标志" : "已移除 SELECTED 状态标志");
}
static void on_toggle_insensitive(GtkButton *b, gpointer d) {
    (void)b; (void)d;
    gboolean disabled = !gtk_widget_get_sensitive(g_target);
    gtk_widget_set_state_flags(g_target, GTK_STATE_FLAG_INSENSITIVE, FALSE);
    if (disabled) gtk_widget_unset_state_flags(g_target, GTK_STATE_FLAG_INSENSITIVE);
    show_info(disabled ? "目标按钮已恢复可用" : "目标按钮已通过状态标志禁用");
}
static void on_toggle_child(GtkButton *b, gpointer d) {
    (void)b; (void)d;
    gboolean vis = gtk_widget_get_visible(g_child_label);
    gtk_widget_set_child_visible(g_child_label, !vis);
    gtk_widget_set_visible(g_child_label, !vis);
    show_info(!vis ? "子项 child_visible=TRUE 并显示" : "子项 child_visible=FALSE 并隐藏");
}
static void on_refresh(GtkButton *b, gpointer d) {
    (void)b; (void)d;
    show_info("状态已刷新");
}

int main(int argc, char **argv) {
    gtk_init(&argc, &argv);
    GtkWidget *win = gtk_window_new(GTK_WINDOW_TOPLEVEL);
    gtk_window_set_title(GTK_WINDOW(win), "控件状态与工具 API 示例");
    gtk_window_set_default_size(GTK_WINDOW(win), 880, 500);
    GtkWidget *root = gtk_box_new(GTK_ORIENTATION_VERTICAL, 10);
    gtk_widget_set_margin_start(root, 16); gtk_widget_set_margin_end(root, 16);
    gtk_widget_set_margin_top(root, 14); gtk_widget_set_margin_bottom(root, 14);

    GtkWidget *title = gtk_label_new("GtkWidget 状态标志、可见性、尺寸协商与坐标 API");
    gtk_label_set_xalign(GTK_LABEL(title), 0.0f);
    gtk_box_pack_start(GTK_BOX(root), title, FALSE, FALSE, 0);
    GtkWidget *hint = gtk_label_new("选中标志、禁用标志、child_visible 均由第 9 轮 API 驱动，底部标签实时读取分配尺寸与自然尺寸。");
    gtk_label_set_xalign(GTK_LABEL(hint), 0.0f);
    gtk_box_pack_start(GTK_BOX(root), hint, FALSE, FALSE, 0);

    GtkWidget *row1 = gtk_box_new(GTK_ORIENTATION_HORIZONTAL, 8);
    g_sel_btn = gtk_button_new_with_label("切换选中（未选中）");
    g_target = gtk_button_new_with_label("目标按钮");
    gtk_widget_set_focus_on_click(g_target, TRUE);
    gtk_widget_set_tooltip_text(g_target, "目标按钮的悬停提示");
    gtk_box_pack_start(GTK_BOX(row1), g_sel_btn, FALSE, FALSE, 0);
    gtk_box_pack_start(GTK_BOX(row1), g_target, FALSE, FALSE, 0);
    gtk_box_pack_start(GTK_BOX(root), row1, FALSE, FALSE, 0);

    GtkWidget *row2 = gtk_box_new(GTK_ORIENTATION_HORIZONTAL, 8);
    GtkWidget *b_dis = gtk_button_new_with_label("禁用/恢复目标按钮");
    GtkWidget *b_child = gtk_button_new_with_label("切换可见子项");
    GtkWidget *b_ref = gtk_button_new_with_label("刷新状态");
    gtk_box_pack_start(GTK_BOX(row2), b_dis, FALSE, FALSE, 0);
    gtk_box_pack_start(GTK_BOX(row2), b_child, FALSE, FALSE, 0);
    gtk_box_pack_start(GTK_BOX(row2), b_ref, FALSE, FALSE, 0);
    gtk_box_pack_start(GTK_BOX(root), row2, FALSE, FALSE, 0);

    g_child_label = gtk_label_new("这个子项通过 gtk_widget_set_child_visible 与 set_visible 一起切换");
    gtk_label_set_xalign(GTK_LABEL(g_child_label), 0.0f);
    gtk_box_pack_start(GTK_BOX(root), g_child_label, FALSE, FALSE, 0);

    g_status = gtk_label_new("就绪：点击按钮查看状态变化");
    gtk_label_set_xalign(GTK_LABEL(g_status), 0.0f);
    gtk_box_pack_start(GTK_BOX(root), g_status, FALSE, FALSE, 0);

    g_signal_connect(g_sel_btn, "clicked", G_CALLBACK(on_toggle_selected), NULL);
    g_signal_connect(b_dis, "clicked", G_CALLBACK(on_toggle_insensitive), NULL);
    g_signal_connect(b_child, "clicked", G_CALLBACK(on_toggle_child), NULL);
    g_signal_connect(b_ref, "clicked", G_CALLBACK(on_refresh), NULL);
    g_signal_connect(win, "destroy", G_CALLBACK(gtk_main_quit), NULL);
    GtkWidget *outer = gtk_box_new(GTK_ORIENTATION_VERTICAL, 0);
    gtk_box_pack_start(GTK_BOX(outer), root, TRUE, TRUE, 0);
    gtk_container_add(GTK_CONTAINER(win), outer);
    gtk_widget_show_all(win);
    gtk_main();
    return 0;
}
