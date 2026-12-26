/* gtk_round7.c — GtkBuilder demo: builds the whole UI from XML. */
#include <gtk/gtk.h>
#include <stdio.h>

static int g_clicks = 0;

static void update_status(GtkBuilder *b) {
    GtkWidget *status = (GtkWidget *)gtk_builder_get_object(b, "status");
    char buf[128];
    snprintf(buf, sizeof(buf), "已点击 %d 次", g_clicks);
    if (status) gtk_label_set_text(GTK_LABEL(status), buf);
}

static void on_increment(GtkButton *button, gpointer user_data) {
    (void)button;
    GtkBuilder *b = (GtkBuilder *)user_data;
    g_clicks++;
    update_status(b);
}

static void on_enable_toggled(GtkToggleButton *tb, gpointer user_data) {
    GtkBuilder *b = (GtkBuilder *)user_data;
    GtkWidget *btn = (GtkWidget *)gtk_builder_get_object(b, "inc_button");
    gtk_widget_set_sensitive(btn, gtk_toggle_button_get_active(tb));
}

int main(int argc, char **argv) {
    gtk_init(&argc, &argv);
    const char *path = argc > 1 ? argv[1] : "compat/examples/gtk_builder_demo.ui";
    GtkBuilder *b = gtk_builder_new();
    GError *err = NULL;
    if (!gtk_builder_add_from_file(b, path, &err)) {
        fprintf(stderr, "无法加载界面文件: %s\n", path);
        return 1;
    }
    GtkWidget *win = (GtkWidget *)gtk_builder_get_object(b, "window");
    GtkWidget *check = (GtkWidget *)gtk_builder_get_object(b, "enable_check");
    gtk_builder_add_callback_symbol(b, "on_increment", G_CALLBACK(on_increment));
    gtk_builder_connect_signals(b, b);
    g_signal_connect(check, "toggled", G_CALLBACK(on_enable_toggled), b);
    g_signal_connect(win, "destroy", G_CALLBACK(gtk_main_quit), NULL);
    gtk_widget_show_all(win);
    gtk_main();
    g_object_unref(b);
    return 0;
}
