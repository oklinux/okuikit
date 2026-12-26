/* gtk_round10.c — GtkStyleContext, GtkWidgetPath, GtkBorder and GtkCssProvider demo. */
#include <gtk/gtk.h>
#include <stdio.h>
#include <string.h>

static GtkWidget *g_target, *g_status;
static GtkStyleContext *g_ctx;
static GtkCssProvider *g_provider;

static void show_info(const char *lead) {
    GtkStateFlags st = gtk_style_context_get_state(g_ctx);
    GdkRGBA fg, bg;
    gtk_style_context_get_color(g_ctx, st, &fg);
    gtk_style_context_get_background_color(g_ctx, st, &bg);
    GtkBorder pad;
    gtk_style_context_get_padding(g_ctx, st, &pad);
    char *ts = gtk_style_context_to_string(g_ctx, GTK_STYLE_CONTEXT_PRINT_NONE);
    const GtkWidgetPath *wp = gtk_style_context_get_path(g_ctx);
    char buf[1024];
    snprintf(buf, sizeof(buf),
             "%s｜状态=%s%s 类=%d 前景=%.2f,%.2f,%.2f 背景=%.2f,%.2f,%.2f 内边距=%d/%d/%d/%d 路径=%d 级 %s",
             lead,
             (st & GTK_STATE_FLAG_INSENSITIVE) ? "INSENSITIVE " : "",
             (st & GTK_STATE_FLAG_PRELIGHT) ? "PRELIGHT" : "NORMAL",
             g_list_length(gtk_style_context_list_classes(g_ctx)),
             fg.red, fg.green, fg.blue, bg.red, bg.green, bg.blue,
             pad.left, pad.top, pad.right, pad.bottom,
             wp ? gtk_widget_path_length(wp) : -1, ts ? ts : "");
    gtk_label_set_text(GTK_LABEL(g_status), buf);
    g_free(ts);
}
static void on_toggle(GtkButton *b, gpointer d) {
    (void)b; (void)d;
    GtkStateFlags st = gtk_style_context_get_state(g_ctx);
    if (st & GTK_STATE_FLAG_INSENSITIVE)
        gtk_style_context_set_state(g_ctx, GTK_STATE_FLAG_PRELIGHT | GTK_STATE_FLAG_FOCUSED);
    else
        gtk_style_context_set_state(g_ctx, GTK_STATE_FLAG_INSENSITIVE);
    show_info((gtk_style_context_get_state(g_ctx) & GTK_STATE_FLAG_INSENSITIVE) ? "已切换为禁用状态" : "已切换为高亮+焦点状态");
}
static void on_class(GtkButton *b, gpointer d) {
    (void)b; (void)d;
    if (gtk_style_context_has_class(g_ctx, "suggested-action")) {
        gtk_style_context_remove_class(g_ctx, "suggested-action");
        gtk_button_set_label(GTK_BUTTON(g_target), "普通按钮");
        show_info("已移除类 suggested-action");
    } else {
        gtk_style_context_add_class(g_ctx, "suggested-action");
        gtk_button_set_label(GTK_BUTTON(g_target), "推荐操作（已加类）");
        show_info("已添加类 suggested-action");
    }
}
static void on_save(GtkButton *b, gpointer d) {
    (void)b; (void)d;
    gtk_style_context_save(g_ctx);
    gtk_style_context_add_class(g_ctx, "temporary-dir");
    gtk_style_context_set_scale(g_ctx, 2);
    GtkWidgetPath *wp = gtk_widget_path_new();
    gtk_widget_path_append_type(wp, GTK_TYPE_WINDOW);
    gtk_widget_path_append_type(wp, GTK_TYPE_BOX);
    gtk_widget_path_iter_add_class(wp, -1, "linked");
    gtk_widget_path_iter_add_region(wp, -1, "primary", GTK_REGION_FIRST);
    gtk_style_context_set_path(g_ctx, wp);
    gtk_widget_path_unref(wp);
    show_info("已 save 并临时加类/缩放 2/设置路径");
}
static void on_restore(GtkButton *b, gpointer d) {
    (void)b; (void)d;
    gtk_style_context_restore(g_ctx);
    show_info("已 restore 恢复类/缩放/状态");
}
static void on_color(GtkButton *b, gpointer d) {
    (void)b; (void)d;
    GdkRGBA c = {0,0,0,0};
    gboolean ok = gtk_style_context_lookup_color(g_ctx, "theme_selected_bg_color", &c);
    char buf[256];
    if (ok) {
        snprintf(buf, sizeof(buf), "主题色 theme_selected_bg_color = {%.2f, %.2f, %.2f, %.2f}, CSS 文本 %d 字节",
                 c.red, c.green, c.blue, c.alpha, (int)strlen(gtk_css_provider_to_string(g_provider)));
    } else {
        snprintf(buf, sizeof(buf), "查询主题色失败");
    }
    gtk_label_set_text(GTK_LABEL(g_status), buf);
}
static void on_hex(GtkButton *b, gpointer d) {
    (void)b; (void)d;
    GdkRGBA c = {0,0,0,0};
    gtk_style_context_lookup_color(g_ctx, "#336699", &c);
    char buf[256];
    snprintf(buf, sizeof(buf), "#336699 解析为 {%.3f, %.3f, %.3f, %.2f}", c.red, c.green, c.blue, c.alpha);
    gtk_label_set_text(GTK_LABEL(g_status), buf);
}

int main(int argc, char **argv) {
    gtk_init(&argc, &argv);
    GtkWidget *win = gtk_window_new(GTK_WINDOW_TOPLEVEL);
    gtk_window_set_title(GTK_WINDOW(win), "样式上下文与控件路径示例");
    gtk_window_set_default_size(GTK_WINDOW(win), 900, 520);
    GtkWidget *root = gtk_box_new(GTK_ORIENTATION_VERTICAL, 10);
    gtk_widget_set_margin_start(root, 16); gtk_widget_set_margin_end(root, 16);
    gtk_widget_set_margin_top(root, 14); gtk_widget_set_margin_bottom(root, 14);
    gtk_container_add(GTK_CONTAINER(win), root);

    GtkWidget *title = gtk_label_new("GtkStyleContext / GtkWidgetPath / GtkBorder / GtkCssProvider");
    gtk_box_pack_start(GTK_BOX(root), title, FALSE, FALSE, 0);

    GtkWidget *row = gtk_box_new(GTK_ORIENTATION_HORIZONTAL, 8);
    gtk_box_pack_start(GTK_BOX(root), row, FALSE, FALSE, 0);
    g_target = gtk_button_new_with_label("普通按钮");
    gtk_style_context_add_class(gtk_widget_get_style_context(g_target), "flat");
    gtk_box_pack_start(GTK_BOX(row), g_target, FALSE, FALSE, 0);
    g_ctx = gtk_widget_get_style_context(g_target);
    g_provider = gtk_css_provider_new();
    gtk_css_provider_load_from_data(g_provider, "button.flat { background: #f4f4f4; border: 1px solid #bebebe; padding: 4px 6px; }", -1, NULL);
    gtk_style_context_add_provider(g_ctx, (GtkStyleProvider *)g_provider, 800);

    GtkWidget *grid = gtk_grid_new();
    gtk_grid_set_column_spacing(GTK_GRID(grid), 8);
    gtk_grid_set_row_spacing(GTK_GRID(grid), 8);
    gtk_box_pack_start(GTK_BOX(root), grid, FALSE, FALSE, 0);
    const char *labels[] = {"切换状态（高亮/禁用）", "添加/移除 suggested-action 类", "save + 临时加类/缩放/路径", "restore 恢复", "查询主题色", "解析十六进制 #336699"};
    void (*cbs[])(GtkButton *, gpointer) = {on_toggle, on_class, on_save, on_restore, on_color, on_hex};
    for (int i = 0; i < 6; i++) {
        GtkWidget *bt = gtk_button_new_with_label(labels[i]);
        gtk_grid_attach(GTK_GRID(grid), bt, i % 2, i / 2, 1, 1);
        g_signal_connect(bt, "clicked", G_CALLBACK(cbs[i]), NULL);
    }

    GtkWidget *box = gtk_box_new(GTK_ORIENTATION_VERTICAL, 6);
    gtk_widget_set_margin_top(box, 8);
    gtk_box_pack_start(GTK_BOX(root), box, TRUE, TRUE, 0);
    GtkWidget *hint = gtk_label_new("初始：普通按钮，类 flat；下方面板显示样式上下文实时状态。");
    gtk_box_pack_start(GTK_BOX(box), hint, FALSE, FALSE, 0);
    g_status = gtk_label_new("尚未操作");
    gtk_label_set_line_wrap(GTK_LABEL(g_status), TRUE);
    gtk_box_pack_start(GTK_BOX(box), g_status, FALSE, FALSE, 0);
    GtkWidget *pathinfo = gtk_label_new("GtkWidgetPath 示例：GtkWindow > GtkBox.linked:primary");
    gtk_box_pack_start(GTK_BOX(box), pathinfo, FALSE, FALSE, 0);

    gtk_widget_show_all(win);
    show_info("初始状态");
    g_signal_connect(win, "destroy", G_CALLBACK(gtk_main_quit), NULL);
    gtk_main();
    return 0;
}
