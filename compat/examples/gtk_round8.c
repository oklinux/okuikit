/* gtk_round8.c — clipboard, selection data, URI list and image demo. */
#include <gtk/gtk.h>
#include <stdio.h>
#include <string.h>

static GtkWidget *g_src_entry;
static GtkWidget *g_dst_entry;
static GtkWidget *g_status;

static GtkClipboard *clip(void) {
    return gtk_clipboard_get(GDK_SELECTION_CLIPBOARD);
}
static void set_status(const char *s) {
    gtk_label_set_text(GTK_LABEL(g_status), s);
}
static void on_copy_text(GtkButton *b, gpointer d) {
    (void)b; (void)d;
    const char *t = gtk_entry_get_text(GTK_ENTRY(g_src_entry));
    gtk_clipboard_set_text(clip(), t, -1);
    char buf[256];
    snprintf(buf, sizeof(buf), "已复制文本到 CLIPBOARD：%s", t);
    set_status(buf);
}
static void on_paste_text(GtkButton *b, gpointer d) {
    (void)b; (void)d;
    gchar *t = gtk_clipboard_wait_for_text(clip());
    if (!t) set_status("剪贴板中没有可用文本");
    else {
        gtk_entry_set_text(GTK_ENTRY(g_dst_entry), t);
        set_status("已从剪贴板粘贴文本");
        g_free(t);
    }
}
static void uri_get_func(GtkClipboard *cb, GtkSelectionData *sd, guint info, gpointer ud) {
    (void)cb; (void)ud;
    if (info == 1) {
        gchar *uris[] = { "file:///tmp/okuikit-demo.txt", "file:///tmp/second.txt", NULL };
        gtk_selection_data_set_uris(sd, uris);
    } else {
        gtk_selection_data_set_text(sd, "由 get_func 按需提供的文本", -1);
    }
}
static void on_copy_uris(GtkButton *b, gpointer d) {
    (void)b; (void)d;
    GtkTargetEntry targets[] = { { "text/uri-list", 0, 1 }, { "UTF8_STRING", 0, 2 } };
    gtk_clipboard_set_with_data(clip(), targets, 2, uri_get_func, NULL, NULL);
    set_status("已发布自定义数据：text/uri-list + UTF8_STRING");
}
static void on_paste_uris(GtkButton *b, gpointer d) {
    (void)b; (void)d;
    gchar **uris = gtk_clipboard_wait_for_uris(clip());
    if (!uris) set_status("剪贴板中没有 URI 列表");
    else {
        char buf[512] = "URI：";
        for (int i = 0; uris[i]; i++) {
            if (i) strncat(buf, "  ", sizeof(buf) - strlen(buf) - 1);
            strncat(buf, uris[i], sizeof(buf) - strlen(buf) - 1);
            g_free(uris[i]);
        }
        g_free(uris);
        set_status(buf);
    }
}
static void on_copy_image(GtkButton *b, gpointer d) {
    (void)b; (void)d;
    GdkPixbuf *pb = gdk_pixbuf_new(GDK_COLORSPACE_RGB, TRUE, 8, 32, 24);
    guchar *px = gdk_pixbuf_get_pixels(pb);
    int stride = gdk_pixbuf_get_rowstride(pb);
    for (int y = 0; y < 24; y++) for (int x = 0; x < 32; x++) {
        guchar *p = px + y * stride + x * 4;
        p[0] = (guchar)(x * 8); p[1] = (guchar)(y * 10); p[2] = 160; p[3] = 255;
    }
    gtk_clipboard_set_image(clip(), pb);
    gdk_pixbuf_unref(pb);
    set_status("已复制 32×24 ARGB 图像到剪贴板");
}
static void on_paste_image(GtkButton *b, gpointer d) {
    (void)b; (void)d;
    GdkPixbuf *pb = gtk_clipboard_wait_for_image(clip());
    if (!pb) set_status("剪贴板中没有图像");
    else {
        guchar *px = gdk_pixbuf_get_pixels(pb);
        char buf[256];
        snprintf(buf, sizeof(buf), "图像：%d×%d，通道 %d，首像素 (%d,%d,%d,%d)",
                 gdk_pixbuf_get_width(pb), gdk_pixbuf_get_height(pb), gdk_pixbuf_get_n_channels(pb),
                 px[0], px[1], px[2], px[3]);
        set_status(buf);
        gdk_pixbuf_unref(pb);
    }
}
static void on_query_targets(GtkButton *b, gpointer d) {
    (void)b; (void)d;
    GdkAtom *targets = NULL; gint n = 0;
    if (!gtk_clipboard_wait_for_targets(clip(), &targets, &n)) {
        set_status("剪贴板为空");
        return;
    }
    char buf[512] = "可用目标：";
    for (gint i = 0; i < n && i < 8; i++) {
        if (i) strncat(buf, ", ", sizeof(buf) - strlen(buf) - 1);
        strncat(buf, (const char *)targets[i], sizeof(buf) - strlen(buf) - 1);
    }
    g_free(targets);
    set_status(buf);
}
static void on_clear(GtkButton *b, gpointer d) {
    (void)b; (void)d;
    gtk_clipboard_clear(clip());
    gtk_entry_set_text(GTK_ENTRY(g_dst_entry), "");
    set_status("剪贴板已清空");
}

int main(int argc, char **argv) {
    gtk_init(&argc, &argv);
    GtkWidget *win = gtk_window_new(GTK_WINDOW_TOPLEVEL);
    gtk_window_set_title(GTK_WINDOW(win), "剪贴板与选区示例");
    gtk_window_set_default_size(GTK_WINDOW(win), 880, 560);
    GtkWidget *box = gtk_box_new(GTK_ORIENTATION_VERTICAL, 10);
    gtk_widget_set_margin_start(box, 16); gtk_widget_set_margin_end(box, 16);
    gtk_widget_set_margin_top(box, 14); gtk_widget_set_margin_bottom(box, 14);

    GtkWidget *title = gtk_label_new("GtkClipboard / GtkSelectionData / GtkTargetList / GdkPixbuf");
    gtk_label_set_xalign(GTK_LABEL(title), 0.0f);
    gtk_box_pack_start(GTK_BOX(box), title, FALSE, FALSE, 0);
    GtkWidget *hint = gtk_label_new("文本、URI 列表和图像都保存在进程内剪贴板；自定义数据由 get_func 按目标类型实时生成。");
    gtk_label_set_xalign(GTK_LABEL(hint), 0.0f);
    gtk_box_pack_start(GTK_BOX(box), hint, FALSE, FALSE, 0);

    g_src_entry = gtk_entry_new();
    gtk_entry_set_text(GTK_ENTRY(g_src_entry), "okuikit 剪贴板文本");
    gtk_box_pack_start(GTK_BOX(box), g_src_entry, FALSE, FALSE, 0);

    GtkWidget *row1 = gtk_box_new(GTK_ORIENTATION_HORIZONTAL, 8);
    GtkWidget *b_copy = gtk_button_new_with_label("复制文本");
    GtkWidget *b_paste = gtk_button_new_with_label("粘贴文本");
    gtk_box_pack_start(GTK_BOX(row1), b_copy, FALSE, FALSE, 0);
    gtk_box_pack_start(GTK_BOX(row1), b_paste, FALSE, FALSE, 0);
    gtk_box_pack_start(GTK_BOX(box), row1, FALSE, FALSE, 0);

    g_dst_entry = gtk_entry_new();
    gtk_entry_set_placeholder_text(GTK_ENTRY(g_dst_entry), "粘贴结果显示在这里");
    gtk_box_pack_start(GTK_BOX(box), g_dst_entry, FALSE, FALSE, 0);

    GtkWidget *row2 = gtk_box_new(GTK_ORIENTATION_HORIZONTAL, 8);
    GtkWidget *b_curi = gtk_button_new_with_label("发布 URI 列表");
    GtkWidget *b_puri = gtk_button_new_with_label("读取 URI 列表");
    gtk_box_pack_start(GTK_BOX(row2), b_curi, FALSE, FALSE, 0);
    gtk_box_pack_start(GTK_BOX(row2), b_puri, FALSE, FALSE, 0);
    gtk_box_pack_start(GTK_BOX(box), row2, FALSE, FALSE, 0);

    GtkWidget *row3 = gtk_box_new(GTK_ORIENTATION_HORIZONTAL, 8);
    GtkWidget *b_cimg = gtk_button_new_with_label("复制图像");
    GtkWidget *b_pimg = gtk_button_new_with_label("读取图像");
    GtkWidget *b_query = gtk_button_new_with_label("查询可用目标");
    GtkWidget *b_clear = gtk_button_new_with_label("清空剪贴板");
    gtk_box_pack_start(GTK_BOX(row3), b_cimg, FALSE, FALSE, 0);
    gtk_box_pack_start(GTK_BOX(row3), b_pimg, FALSE, FALSE, 0);
    gtk_box_pack_start(GTK_BOX(row3), b_query, FALSE, FALSE, 0);
    gtk_box_pack_start(GTK_BOX(row3), b_clear, FALSE, FALSE, 0);
    gtk_box_pack_start(GTK_BOX(box), row3, FALSE, FALSE, 0);

    g_status = gtk_label_new("就绪");
    gtk_label_set_xalign(GTK_LABEL(g_status), 0.0f);
    gtk_box_pack_start(GTK_BOX(box), g_status, FALSE, FALSE, 0);

    g_signal_connect(b_copy, "clicked", G_CALLBACK(on_copy_text), NULL);
    g_signal_connect(b_paste, "clicked", G_CALLBACK(on_paste_text), NULL);
    g_signal_connect(b_curi, "clicked", G_CALLBACK(on_copy_uris), NULL);
    g_signal_connect(b_puri, "clicked", G_CALLBACK(on_paste_uris), NULL);
    g_signal_connect(b_cimg, "clicked", G_CALLBACK(on_copy_image), NULL);
    g_signal_connect(b_pimg, "clicked", G_CALLBACK(on_paste_image), NULL);
    g_signal_connect(b_query, "clicked", G_CALLBACK(on_query_targets), NULL);
    g_signal_connect(b_clear, "clicked", G_CALLBACK(on_clear), NULL);
    g_signal_connect(win, "destroy", G_CALLBACK(gtk_main_quit), NULL);

    GtkWidget *outer = gtk_box_new(GTK_ORIENTATION_VERTICAL, 0);
    gtk_box_pack_start(GTK_BOX(outer), box, TRUE, TRUE, 0);
    gtk_container_add(GTK_CONTAINER(win), outer);
    gtk_widget_show_all(win);
    gtk_main();
    return 0;
}
