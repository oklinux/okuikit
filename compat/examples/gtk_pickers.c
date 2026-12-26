/* gtk_pickers.c — standard GTK3 API demo for Round-4 widgets
 * GtkPopover, GtkCalendar, GtkColorButton, GtkFontButton, GtkLinkButton,
 * GtkButtonBox, GtkAspectFrame and legacy box/separator constructors.
 */
#include <gtk/gtk.h>

static GtkWidget *g_status;
static guint g_ctx;
static GtkWidget *g_popover;
static GtkWidget *g_cal;

static void set_status(const char *msg) {
    gtk_statusbar_push(GTK_STATUSBAR(g_status), g_ctx, msg);
}
static void on_day_selected(GtkCalendar *cal, gpointer data) {
    (void)data;
    guint y = 0, m = 0, d = 0;
    gtk_calendar_get_date(cal, &y, &m, &d);
    char buf[96];
    g_snprintf(buf, sizeof(buf), "已选择日期：%u-%02u-%02u", y, m + 1, d);
    set_status(buf);
}
static void on_month_changed(GtkCalendar *cal, gpointer data) {
    (void)cal; (void)data;
    set_status("月份已切换");
}
static void on_color_set(GtkColorButton *button, gpointer data) {
    (void)data;
    GdkRGBA c;
    gtk_color_button_get_rgba(button, &c);
    char buf[96];
    g_snprintf(buf, sizeof(buf), "颜色：rgb(%.0f, %.0f, %.0f)",
               c.red * 255.0, c.green * 255.0, c.blue * 255.0);
    set_status(buf);
}
static void on_font_set(GtkFontButton *button, gpointer data) {
    (void)data;
    char buf[96];
    g_snprintf(buf, sizeof(buf), "字体：%s", gtk_font_button_get_font_name(button));
    set_status(buf);
}
static gboolean on_activate_link(GtkLinkButton *button, const char *uri, gpointer data) {
    (void)button; (void)data;
    char buf[160];
    g_snprintf(buf, sizeof(buf), "链接被激活：%s", uri ? uri : "");
    set_status(buf);
    return TRUE;
}
static void on_open_popover(GtkButton *btn, gpointer data) {
    (void)btn; (void)data;
    gtk_popover_popup(GTK_POPOVER(g_popover));
}
static void on_close_popover(GtkButton *btn, gpointer data) {
    (void)btn; (void)data;
    gtk_popover_popdown(GTK_POPOVER(g_popover));
    set_status("浮层已关闭");
}

static void on_activate(GtkApplication *app, gpointer data) {
    (void)data;
    GtkWidget *win = gtk_application_window_new(app);
    gtk_window_set_title(GTK_WINDOW(win), "okuikit GTK3 · 选择器与日历");
    gtk_window_set_default_size(GTK_WINDOW(win), 920, 620);

    GtkWidget *header = gtk_header_bar_new();
    gtk_header_bar_set_title(GTK_HEADER_BAR(header), "选择器与日历");
    gtk_header_bar_set_subtitle(GTK_HEADER_BAR(header),
        "Popover / Calendar / ColorButton / FontButton / LinkButton / ButtonBox / AspectFrame");
    gtk_header_bar_set_show_close_button(GTK_HEADER_BAR(header), TRUE);
    gtk_window_set_titlebar(GTK_WINDOW(win), header);

    GtkWidget *root = gtk_box_new(GTK_ORIENTATION_VERTICAL, 0);
    gtk_container_add(GTK_CONTAINER(win), root);

    GtkWidget *content = gtk_hbox_new(FALSE, 24);
    gtk_widget_set_margin_start(content, 24);
    gtk_widget_set_margin_end(content, 24);
    gtk_widget_set_margin_top(content, 18);
    gtk_widget_set_margin_bottom(content, 18);
    gtk_box_pack_start(GTK_BOX(root), content, TRUE, TRUE, 0);

    /* Left: calendar */
    GtkWidget *left = gtk_vbox_new(FALSE, 8);
    GtkWidget *cal_label = gtk_label_new("日历（GtkCalendar）");
    gtk_widget_set_halign(cal_label, GTK_ALIGN_START);
    gtk_box_pack_start(GTK_BOX(left), cal_label, FALSE, FALSE, 0);
    g_cal = gtk_calendar_new();
    gtk_calendar_mark_day(GTK_CALENDAR(g_cal), 26);
    gtk_calendar_mark_day(GTK_CALENDAR(g_cal), 31);
    gtk_calendar_set_display_options(GTK_CALENDAR(g_cal),
        GTK_CALENDAR_SHOW_HEADING | GTK_CALENDAR_SHOW_DAY_NAMES);
    g_signal_connect(g_cal, "day-selected", G_CALLBACK(on_day_selected), NULL);
    g_signal_connect(g_cal, "month-changed", G_CALLBACK(on_month_changed), NULL);
    gtk_box_pack_start(GTK_BOX(left), g_cal, FALSE, FALSE, 0);
    GtkWidget *cal_hint = gtk_label_new("带圆点标记的日期：26 日、31 日");
    gtk_widget_set_halign(cal_hint, GTK_ALIGN_START);
    gtk_box_pack_start(GTK_BOX(left), cal_hint, FALSE, FALSE, 0);
    gtk_box_pack_start(GTK_BOX(content), left, FALSE, FALSE, 0);

    /* Right: pickers */
    GtkWidget *right = gtk_vbox_new(FALSE, 12);
    GtkWidget *aspect = gtk_aspect_frame_new("GtkAspectFrame（4:3 比例）", 0.5f, 0.5f, 4.0f / 3.0f, FALSE);
    gtk_widget_set_size_request(aspect, 340, 150);
    GtkWidget *ratio_label = gtk_label_new("比例约束内容区\nratio = 1.333");
    gtk_container_add(GTK_CONTAINER(aspect), ratio_label);
    gtk_box_pack_start(GTK_BOX(right), aspect, FALSE, FALSE, 0);

    GtkWidget *row1 = gtk_hbox_new(FALSE, 10);
    GtkWidget *color_btn = gtk_color_button_new_with_rgba(&(GdkRGBA){ 0.18, 0.42, 0.82, 1.0 });
    gtk_color_button_set_title(GTK_COLOR_BUTTON(color_btn), "选择主题色");
    g_signal_connect(color_btn, "color-set", G_CALLBACK(on_color_set), NULL);
    gtk_box_pack_start(GTK_BOX(row1), color_btn, FALSE, FALSE, 0);
    GtkWidget *font_btn = gtk_font_button_new_with_font("Sans 12");
    gtk_font_button_set_title(GTK_FONT_BUTTON(font_btn), "选择界面字体");
    g_signal_connect(font_btn, "font-set", G_CALLBACK(on_font_set), NULL);
    gtk_box_pack_start(GTK_BOX(row1), font_btn, FALSE, FALSE, 0);
    gtk_box_pack_start(GTK_BOX(right), row1, FALSE, FALSE, 0);

    GtkWidget *row2 = gtk_hbox_new(FALSE, 10);
    GtkWidget *link = gtk_link_button_new_with_label("https://github.com/oklinux/okuikit", "okuikit 项目主页");
    g_signal_connect(link, "activate-link", G_CALLBACK(on_activate_link), NULL);
    gtk_box_pack_start(GTK_BOX(row2), link, FALSE, FALSE, 0);
    GtkWidget *open_btn = gtk_button_new_with_label("显示浮层");
    g_signal_connect(open_btn, "clicked", G_CALLBACK(on_open_popover), NULL);
    gtk_box_pack_start(GTK_BOX(row2), open_btn, FALSE, FALSE, 0);
    gtk_box_pack_start(GTK_BOX(right), row2, FALSE, FALSE, 0);

    GtkWidget *bb = gtk_hbutton_box_new();
    gtk_button_box_set_layout(GTK_BUTTON_BOX(bb), GTK_BUTTONBOX_SPREAD);
    gtk_box_set_spacing(GTK_BOX(bb), 8);
    gtk_box_pack_start(GTK_BOX(bb), gtk_button_new_with_label("按钮一"), TRUE, TRUE, 0);
    gtk_box_pack_start(GTK_BOX(bb), gtk_button_new_with_label("按钮二"), TRUE, TRUE, 0);
    gtk_box_pack_start(GTK_BOX(bb), gtk_button_new_with_label("按钮三"), TRUE, TRUE, 0);
    gtk_box_pack_start(GTK_BOX(right), bb, FALSE, FALSE, 0);
    gtk_box_pack_start(GTK_BOX(content), right, TRUE, TRUE, 0);

    /* Popover with its own content */
    GtkWidget *pop = gtk_popover_new(open_btn);
    gtk_popover_set_position(GTK_POPOVER(pop), GTK_POS_BOTTOM);
    g_popover = pop;
    GtkWidget *pbox = gtk_vbox_new(FALSE, 8);
    gtk_widget_set_margin_start(pbox, 8); gtk_widget_set_margin_end(pbox, 8);
    gtk_widget_set_margin_top(pbox, 8); gtk_widget_set_margin_bottom(pbox, 8);
    GtkWidget *plabel = gtk_label_new("这是 GtkPopover 浮层\n可放置任意控件组合");
    gtk_box_pack_start(GTK_BOX(pbox), plabel, FALSE, FALSE, 0);
    GtkWidget *pbtn = gtk_button_new_with_label("关闭浮层");
    g_signal_connect(pbtn, "clicked", G_CALLBACK(on_close_popover), NULL);
    gtk_box_pack_start(GTK_BOX(pbox), pbtn, FALSE, FALSE, 0);
    gtk_container_add(GTK_CONTAINER(pop), pbox);

    g_status = gtk_statusbar_new();
    g_ctx = gtk_statusbar_get_context_id(GTK_STATUSBAR(g_status), "pick");
    gtk_statusbar_push(GTK_STATUSBAR(g_status), g_ctx, "就绪：点击日历、颜色、字体、链接或浮层按钮");
    gtk_box_pack_end(GTK_BOX(root), g_status, FALSE, FALSE, 0);

    gtk_widget_show_all(win);
}

int main(int argc, char **argv) {
    GtkApplication *app = gtk_application_new("org.okuikit.Pickers", G_APPLICATION_FLAGS_NONE);
    g_signal_connect(app, "activate", G_CALLBACK(on_activate), NULL);
    int status = g_application_run(G_APPLICATION(app), argc, argv);
    g_object_unref(app);
    return status;
}
