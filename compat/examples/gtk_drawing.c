/* gtk_drawing.c — standard GTK3 API demo for Round-3 GtkDrawingArea + Cairo + Gdk events */
#include <gtk/gtk.h>
#include <math.h>

static GtkWidget *g_area;
static GtkWidget *g_status;
static guint g_ctx;
static double g_points[512][2];
static int g_n_points;
static int g_dragging;
static int g_hover_valid;
static int g_hover_x, g_hover_y;
static double g_radius = 10.0;
static int g_color = 0; /* 0 blue, 1 red, 2 green */
static char g_last[160] = "就绪：在画布上按住拖动绘制，滚轮调整笔刷，按 1/2/3 换色，C 或 Esc 清空";
static int g_configure_w, g_configure_h;

static void set_status(const char *msg) {
    g_snprintf(g_last, sizeof(g_last), "%s", msg);
    if (g_status) gtk_statusbar_push(GTK_STATUSBAR(g_status), g_ctx, g_last);
}

static void pick_color(cairo_t *cr, double alpha) {
    if (g_color == 1) cairo_set_source_rgba(cr, 0.80, 0.18, 0.18, alpha);
    else if (g_color == 2) cairo_set_source_rgba(cr, 0.16, 0.62, 0.30, alpha);
    else cairo_set_source_rgba(cr, 0.13, 0.40, 0.78, alpha);
}

static gboolean on_configure(GtkWidget *w, GdkEvent *event, gpointer data) {
    (void)w; (void)data;
    g_configure_w = event->configure.width;
    g_configure_h = event->configure.height;
    return FALSE;
}

static gboolean on_draw(GtkWidget *widget, cairo_t *cr, gpointer data) {
    (void)data;
    int w = gtk_widget_get_allocated_width(widget);
    int h = gtk_widget_get_allocated_height(widget);
    /* background */
    cairo_set_source_rgb(cr, 0.97, 0.97, 0.95);
    cairo_rectangle(cr, 0, 0, w, h);
    cairo_fill(cr);
    /* grid */
    cairo_set_source_rgba(cr, 0.82, 0.86, 0.90, 1.0);
    cairo_set_line_width(cr, 1);
    for (int x = 40; x < w; x += 40) {
        cairo_new_path(cr);
        cairo_move_to(cr, x, 0);
        cairo_line_to(cr, x, h);
        cairo_stroke(cr);
    }
    for (int y = 40; y < h; y += 40) {
        cairo_new_path(cr);
        cairo_move_to(cr, 0, y);
        cairo_line_to(cr, w, y);
        cairo_stroke(cr);
    }
    /* header band and title */
    cairo_set_source_rgb(cr, 0.12, 0.36, 0.70);
    cairo_rectangle(cr, 0, 0, w, 44);
    cairo_fill(cr);
    cairo_set_source_rgb(cr, 1.0, 1.0, 1.0);
    cairo_select_font_face(cr, "sans", CAIRO_FONT_SLANT_NORMAL, CAIRO_FONT_WEIGHT_BOLD);
    cairo_set_font_size(cr, 17);
    cairo_move_to(cr, 16, 28);
    cairo_show_text(cr, "GtkDrawingArea · Cairo 绘制与 Gdk 事件");
    /* sine wave across the board */
    for (int layer = 0; layer < 2; layer++) {
        cairo_set_source_rgba(cr, layer ? 0.80 : 0.20, layer ? 0.45 : 0.62, layer ? 0.15 : 0.86, 0.55);
        cairo_set_line_width(cr, layer ? 2.0 : 3.0);
        int started = 0;
        for (int x = 20; x < w - 20; x += 4) {
            double t = (double)(x - 20) / 90.0 + layer * 0.9;
            int y = 160 + (int)(52.0 * sin(t)) + layer * 82;
            if (!started) { cairo_move_to(cr, x, y); started = 1; }
            else cairo_line_to(cr, x, y);
        }
        cairo_stroke(cr);
    }
    /* filled chart bars at bottom-left */
    for (int i = 0; i < 8; i++) {
        int bh = 24 + ((i * 37) % 70);
        int bx = 48 + i * 34;
        int by = h - 96 - bh;
        cairo_set_source_rgba(cr, 0.22 + i * 0.045, 0.48 + i * 0.02, 0.78 - i * 0.03, 0.95);
        cairo_rectangle(cr, bx, by, 22, bh);
        cairo_fill(cr);
    }
    /* decorative circles on the right */
    cairo_set_source_rgba(cr, 0.92, 0.56, 0.18, 0.9);
    cairo_arc(cr, w - 95, 140, 34, 0, 6.2831853);
    cairo_fill(cr);
    cairo_set_source_rgba(cr, 0.46, 0.30, 0.76, 0.85);
    cairo_arc(cr, w - 160, 178, 22, 0, 6.2831853);
    cairo_fill(cr);
    /* brush stroke path */
    if (g_n_points > 1) {
        pick_color(cr, 0.9);
        cairo_set_line_width(cr, g_radius * 1.4);
        cairo_new_path(cr);
        cairo_move_to(cr, g_points[0][0], g_points[0][1]);
        for (int i = 1; i < g_n_points; i++)
            cairo_line_to(cr, g_points[i][0], g_points[i][1]);
        cairo_stroke(cr);
    }
    /* hover marker */
    if (g_hover_valid) {
        cairo_set_source_rgba(cr, 0.10, 0.10, 0.10, 0.9);
        cairo_set_line_width(cr, 1.5);
        cairo_new_path(cr);
        cairo_arc(cr, g_hover_x, g_hover_y, g_radius, 0, 6.2831853);
        cairo_stroke(cr);
        cairo_new_path(cr);
        cairo_move_to(cr, g_hover_x - 8, g_hover_y);
        cairo_line_to(cr, g_hover_x + 8, g_hover_y);
        cairo_stroke(cr);
        cairo_new_path(cr);
        cairo_move_to(cr, g_hover_x, g_hover_y - 8);
        cairo_line_to(cr, g_hover_x, g_hover_y + 8);
        cairo_stroke(cr);
    }
    /* state text */
    cairo_select_font_face(cr, "monospace", CAIRO_FONT_SLANT_NORMAL, CAIRO_FONT_WEIGHT_NORMAL);
    cairo_set_font_size(cr, 13);
    cairo_set_source_rgb(cr, 0.16, 0.18, 0.22);
    char buf[200];
    g_snprintf(buf, sizeof(buf), "画布 %dx%d · 笔刷 %.0fpx · 路径点 %d · 滚轮调笔刷 · 1/2/3 换色 · C 清空",
               w, h, g_radius, g_n_points);
    cairo_move_to(cr, 16, h - 46);
    cairo_show_text(cr, buf);
    g_snprintf(buf, sizeof(buf), "configure %dx%d   %s", g_configure_w, g_configure_h, g_last);
    cairo_move_to(cr, 16, h - 22);
    cairo_show_text(cr, buf);
    return TRUE;
}

static void add_point(double x, double y) {
    if (g_n_points < (int)(sizeof(g_points) / sizeof(g_points[0]))) {
        g_points[g_n_points][0] = x;
        g_points[g_n_points][1] = y;
        g_n_points++;
    }
}

static gboolean on_press(GtkWidget *w, GdkEvent *event, gpointer data) {
    (void)w; (void)data;
    g_dragging = 1;
    double x = event->button.x, y = event->button.y;
    add_point(x, y);
    char buf[128];
    g_snprintf(buf, sizeof(buf), "按下：button=%u 位置=(%.0f, %.0f)", event->button.button, x, y);
    set_status(buf);
    gtk_widget_queue_draw(w);
    return TRUE;
}

static gboolean on_release(GtkWidget *w, GdkEvent *event, gpointer data) {
    (void)data;
    g_dragging = 0;
    char buf[128];
    g_snprintf(buf, sizeof(buf), "抬起：位置=(%.0f, %.0f)，路径共 %d 点",
               event->button.x, event->button.y, g_n_points);
    set_status(buf);
    gtk_widget_queue_draw(w);
    return TRUE;
}

static void set_hover(GtkWidget *w, double x, double y) {
    g_hover_valid = 1;
    g_hover_x = (int)x; g_hover_y = (int)y;
    char buf[128];
    g_snprintf(buf, sizeof(buf), "移动：位置=(%.0f, %.0f)%s", x, y, g_dragging ? "（拖动中）" : "");
    set_status(buf);
    gtk_widget_queue_draw(w);
}

static gboolean on_motion(GtkWidget *w, GdkEvent *event, gpointer data) {
    (void)data;
    double x = event->motion.x, y = event->motion.y;
    if (g_dragging || (event->motion.state & GDK_BUTTON1_MASK)) add_point(x, y);
    set_hover(w, x, y);
    return TRUE;
}

static gboolean on_scroll(GtkWidget *w, GdkEvent *event, gpointer data) {
    (void)data;
    if (event->scroll.direction == GDK_SCROLL_UP) g_radius += 2.0;
    else if (event->scroll.direction == GDK_SCROLL_DOWN) g_radius -= 2.0;
    if (g_radius < 3.0) g_radius = 3.0;
    if (g_radius > 30.0) g_radius = 30.0;
    char buf[128];
    g_snprintf(buf, sizeof(buf), "滚轮：笔刷半径调整为 %.0fpx", g_radius);
    set_status(buf);
    gtk_widget_queue_draw(w);
    return TRUE;
}

static gboolean on_key(GtkWidget *w, GdkEvent *event, gpointer data) {
    (void)data;
    guint k = event->key.keyval;
    if (k == '1' || k == '2' || k == '3') {
        g_color = (int)(k - '1');
        set_status(g_color == 0 ? "按键 1：画笔切换为蓝色" :
                   g_color == 1 ? "按键 2：画笔切换为红色" : "按键 3：画笔切换为绿色");
    } else if (k == 'c' || k == 'C' || k == GDK_KEY_Escape) {
        g_n_points = 0;
        set_status("按键 C/Esc：已清空画布路径");
    } else {
        char buf[64];
        g_snprintf(buf, sizeof(buf), "按键：keyval=0x%x", k);
        set_status(buf);
    }
    gtk_widget_queue_draw(w);
    return TRUE;
}

static void on_activate(GtkApplication *app, gpointer data) {
    (void)data;
    GtkWidget *win = gtk_application_window_new(app);
    gtk_window_set_title(GTK_WINDOW(win), "okuikit GTK3 · 绘图与事件");
    gtk_window_set_default_size(GTK_WINDOW(win), 900, 560);
    GtkWidget *root = gtk_box_new(GTK_ORIENTATION_VERTICAL, 0);
    GtkWidget *hint = gtk_label_new("GtkDrawingArea · Cairo 子集 · button/motion/key/scroll/configure 事件");
    gtk_widget_set_margin_start(hint, 12);
    gtk_widget_set_margin_top(hint, 8);
    gtk_widget_set_margin_bottom(hint, 8);
    gtk_widget_set_halign(hint, GTK_ALIGN_START);
    gtk_box_pack_start(GTK_BOX(root), hint, FALSE, FALSE, 0);
    g_area = gtk_drawing_area_new();
    gtk_widget_set_can_focus(g_area, TRUE);
    gtk_widget_set_hexpand(g_area, TRUE);
    gtk_widget_set_vexpand(g_area, TRUE);
    gtk_widget_set_size_request(g_area, 360, 280);
    g_signal_connect(g_area, "draw", G_CALLBACK(on_draw), NULL);
    g_signal_connect(g_area, "configure-event", G_CALLBACK(on_configure), NULL);
    g_signal_connect(g_area, "button-press-event", G_CALLBACK(on_press), NULL);
    g_signal_connect(g_area, "button-release-event", G_CALLBACK(on_release), NULL);
    g_signal_connect(g_area, "motion-notify-event", G_CALLBACK(on_motion), NULL);
    g_signal_connect(g_area, "scroll-event", G_CALLBACK(on_scroll), NULL);
    g_signal_connect(g_area, "key-press-event", G_CALLBACK(on_key), NULL);
    gtk_box_pack_start(GTK_BOX(root), g_area, TRUE, TRUE, 0);
    g_status = gtk_statusbar_new();
    g_ctx = gtk_statusbar_get_context_id(GTK_STATUSBAR(g_status), "draw-demo");
    gtk_statusbar_push(GTK_STATUSBAR(g_status), g_ctx, g_last);
    gtk_box_pack_end(GTK_BOX(root), g_status, FALSE, FALSE, 0);
    gtk_container_add(GTK_CONTAINER(win), root);
    gtk_widget_show_all(win);
}

int main(int argc, char **argv) {
    GtkApplication *app = gtk_application_new("org.okuikit.gtk.drawing", G_APPLICATION_FLAGS_NONE);
    g_signal_connect(app, "activate", G_CALLBACK(on_activate), NULL);
    int status = g_application_run(G_APPLICATION(app), argc, argv);
    g_object_unref(app);
    return status;
}
