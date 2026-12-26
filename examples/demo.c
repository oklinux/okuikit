#include "okuikit.h"

#include <stdio.h>
#include <string.h>

static OkWidget *g_panel, *g_title, *g_sub, *g_btn_inc, *g_btn_tab, *g_entry, *g_echo, *g_footer;
static int g_clicks = 0;

static void layout(OkUiContext *ctx) {
    int W = ctx->width, H = ctx->height;
    int px = 40, py = 40, pw = W - 80, ph = H - 80;
    if (pw < 640) { px = 16; pw = W - 32; }
    if (ph < 480) { py = 16; ph = H - 32; }
    int x = px + 40, y = py + 34;

    g_panel->rect = (OkRect){px, py, pw, ph};
    g_title->rect = (OkRect){x, y, pw - 80, 32};
    g_sub->rect = (OkRect){x, y + 34, pw - 80, 26};
    g_btn_inc->rect = (OkRect){x, y + 96, 260, 64};
    g_btn_tab->rect = (OkRect){x + 280, y + 96, 220, 64};
    g_entry->rect = (OkRect){x, y + 190, 460, 64};
    g_echo->rect = (OkRect){x, y + 272, pw - 80, 30};
    g_footer->rect = (OkRect){x, py + ph - 44, pw - 80, 26};
}

static void update_echo(void) {
    char buf[300];
    if (g_entry->text[0]) snprintf(buf, sizeof(buf), "输入内容：%s", g_entry->text);
    else snprintf(buf, sizeof(buf), "输入内容：（空）");
    ok_ui_set_text(g_echo, buf);
}

static void on_inc_click(OkWidget *w) {
    g_clicks++;
    char buf[128];
    snprintf(buf, sizeof(buf), "点击计数：%d", g_clicks);
    ok_ui_set_text(w, buf);
    snprintf(buf, sizeof(buf), "按钮回调已触发 %d 次", g_clicks);
    ok_ui_set_text(g_echo, buf);
}

static void on_tab_click(OkWidget *w) {
    ok_ui_set_text(g_echo, "按钮回调：切换焦点");
    ok_ui_key_tab(w->ctx, 0);
}

static void on_entry_changed(OkWidget *w) {
    (void)w;
    update_echo();
}

int main(int argc, char **argv) {
    const char *pack_path = (argc > 1) ? argv[1] : "assets/okuikit.okui";
    const char *font_path = (argc > 2) ? argv[2]
        : "/usr/share/fonts/opentype/noto/NotoSansCJK-Regular.ttc";

    OkAssetPack *assets = ok_asset_pack_load(pack_path);
    if (!assets) return 1;
    OkFont *font = ok_font_load(font_path, 2, 18);
    if (!font) return 1;

    OkUiContext ctx;
    ok_ui_init(&ctx, assets, font);

    g_panel = ok_ui_add_widget(&ctx, OK_WIDGET_PANEL, (OkRect){0, 0, 10, 10});
    g_title = ok_ui_add_widget(&ctx, OK_WIDGET_LABEL, (OkRect){0, 0, 10, 10});
    ok_ui_set_text(g_title, "okuikit 最小闭环实验");
    g_title->text_color = OK_RGB(70, 44, 34);

    g_sub = ok_ui_add_widget(&ctx, OK_WIDGET_LABEL, (OkRect){0, 0, 10, 10});
    ok_ui_set_text(g_sub, "AI 素材 · 9-slice 合成 · FreeType 中文 · 事件路由");
    g_sub->text_color = OK_RGB(110, 92, 80);

    g_btn_inc = ok_ui_add_widget(&ctx, OK_WIDGET_BUTTON, (OkRect){0, 0, 10, 10});
    ok_ui_set_text(g_btn_inc, "点击计数：0");
    g_btn_inc->on_click = on_inc_click;

    g_btn_tab = ok_ui_add_widget(&ctx, OK_WIDGET_BUTTON, (OkRect){0, 0, 10, 10});
    ok_ui_set_text(g_btn_tab, "切换焦点");
    g_btn_tab->on_click = on_tab_click;

    g_entry = ok_ui_add_widget(&ctx, OK_WIDGET_ENTRY, (OkRect){0, 0, 10, 10});
    g_entry->on_changed = on_entry_changed;

    g_echo = ok_ui_add_widget(&ctx, OK_WIDGET_LABEL, (OkRect){0, 0, 10, 10});
    g_echo->text_color = OK_RGB(60, 50, 44);
    update_echo();

    g_footer = ok_ui_add_widget(&ctx, OK_WIDGET_LABEL, (OkRect){0, 0, 10, 10});
    ok_ui_set_text(g_footer, "点击按钮 / 在输入框输入 / Tab 切换焦点 / Esc 退出");
    g_footer->text_color = OK_RGB(120, 100, 88);

    ctx.on_resize = layout;
    OkWindow *win = ok_window_open(&ctx, 960, 640, "okuikit minimal loop");
    if (!win) return 1;
    layout(&ctx);
    ok_window_run(win);
    ok_window_destroy(win);
    ok_font_free(font);
    ok_asset_pack_free(assets);
    return 0;
}