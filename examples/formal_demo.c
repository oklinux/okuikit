/* formal_demo.c — 正式 API 演示：主题令牌 + 布局 + 内置控件 + 自定义窗口
 *
 * 与早期的 okde_demo.c 不同，这里的内容控件全部由 okuikit 的
 * ok_ui_add_widget() 创建、由 ok_ui_render() 按当前 OkTheme 令牌绘制，
 * 事件走 ok_ui_pointer_* / ok_ui_key_*；自定义绘制只保留桌面壁纸、
 * 任务栏、窗口外框、标题栏按钮和左侧预览表。
 */
#include "okuikit.h"

#include <math.h>
#include <stdarg.h>
#include <stdint.h>
#include <stdio.h>
#include <string.h>
#include <time.h>

#define FONT_REG  "/usr/share/fonts/opentype/noto/NotoSansCJK-Regular.ttc"
#define FONT_BOLD "/usr/share/fonts/opentype/noto/NotoSansCJK-Bold.ttc"

static OkUiContext *g_ctx;
static OkFont *g_font, *g_font_bold, *g_font_small, *g_font_brand;
static int g_theme_idx = 0;
static int g_show_status = 1;
static char g_title[128] = "okuikit 设置";
static char g_status[256] = "就绪 · 主题 redflag-classic · 内置控件 + ok-de 主题令牌";
static OkRect g_win = { 110, 80, 804, 520 };
static OkRect g_left_rect = { 0, 0, 1, 1 }, g_right_rect = { 0, 0, 1, 1 };

static OkWidget *hdr_appearance, *hdr_controls, *lbl_theme, *btn_theme;
static OkWidget *lbl_title, *entry_title, *lbl_title_hint, *preview;
static OkWidget *btn_apply, *btn_close, *btn_disabled;
static OkWidget *chk_status, *chk_auto, *lbl_launcher;
static OkWidget *radio_classic, *radio_compact, *radio_large;
static OkWidget *switch_anim;
static OkWidget *lbl_volume, *slider_volume, *lbl_volume_val;
static OkWidget *lbl_progress, *progress;
static OkWidget *lbl_tip, *close_win;
static OkWidget *g_radios[3];

static const OkTheme *theme(void) {
    return (g_ctx && g_ctx->theme) ? g_ctx->theme : ok_theme_default();
}

static uint32_t rgb24(OkColor c) {
    return ((uint32_t)c.r << 16) | ((uint32_t)c.g << 8) | c.b;
}

static uint32_t mix_rgb(uint32_t a, uint32_t b, float t) {
    if (t < 0) t = 0;
    if (t > 1) t = 1;
    int ar = (int)((a >> 16) & 255), ag = (int)((a >> 8) & 255), ab = (int)(a & 255);
    int br = (int)((b >> 16) & 255), bg = (int)((b >> 8) & 255), bb = (int)(b & 255);
    int r = ar + (int)((float)(br - ar) * t + 0.5f);
    int g = ag + (int)((float)(bg - ag) * t + 0.5f);
    int bl = ab + (int)((float)(bb - ab) * t + 0.5f);
    if (r < 0) r = 0;
    if (r > 255) r = 255;
    if (g < 0) g = 0;
    if (g > 255) g = 255;
    if (bl < 0) bl = 0;
    if (bl > 255) bl = 255;
    return ((uint32_t)r << 16) | ((uint32_t)g << 8) | (uint32_t)bl;
}

static void set_status(const char *fmt, ...) {
    va_list ap;
    va_start(ap, fmt);
    vsnprintf(g_status, sizeof(g_status), fmt, ap);
    va_end(ap);
}

/* ------------------------------------------------------------------ */
/* Desktop wallpaper / icons / taskbar                                 */
/* ------------------------------------------------------------------ */
static void draw_wallpaper(OkSurface *s) {
    const OkTheme *t = theme();
    int W = s->w, H = s->h;
    uint32_t glow_a = mix_rgb(rgb24(t->rf_highlight), rgb24(t->rf_light), 0.35f);
    uint32_t glow_b = mix_rgb(rgb24(t->rf_mid), rgb24(t->rf_deep), 0.35f);
    for (int y = 0; y < H; y++) {
        for (int x = 0; x < W; x++) {
            float tt = 0.28f * (float)x / (float)W + 0.72f * (float)y / (float)H;
            if (tt > 1) tt = 1;
            uint32_t base;
            if (tt < 0.38f) base = mix_rgb(t->wall[0], t->wall[1], tt / 0.38f);
            else if (tt < 0.72f) base = mix_rgb(t->wall[1], t->wall[2], (tt - 0.38f) / 0.34f);
            else base = mix_rgb(t->wall[2], t->wall[3], (tt - 0.72f) / 0.28f);
            float gx = ((float)x - 0.24f * W) / (0.55f * W);
            float gy = ((float)y - 0.18f * H) / (0.45f * H);
            float d = gx * gx + gy * gy;
            if (d < 1.0f) {
                float a = (1.0f - d) * (1.0f - d) * 0.46f;
                base = mix_rgb(base, glow_a, a);
            }
            gx = ((float)x - 0.78f * W) / (0.65f * W);
            gy = ((float)y - 0.84f * H) / (0.50f * H);
            d = gx * gx + gy * gy;
            if (d < 1.0f) {
                float a = (1.0f - d) * (1.0f - d) * 0.35f;
                base = mix_rgb(base, glow_b, a);
            }
            s->px[y * W + x] = base;
        }
    }
}

static void text_center_shadow(OkSurface *s, OkFont *f, int cx, int baseline,
                               const char *txt) {
    if (!f) return;
    int tw = ok_font_text_width(f, txt);
    ok_font_draw_text(s, f, cx - tw / 2 + 1, baseline + 1, txt, OK_COLOR(0, 0, 0, 150));
    ok_font_draw_text(s, f, cx - tw / 2, baseline, txt, OK_RGB(255, 255, 255));
}

static void draw_desktop_icon(OkSurface *s, int cx, int cy, int kind, const char *label) {
    OkRect box = { cx - 23, cy, 46, 46 };
    if (kind == 0) {
        ok_surface_fill_round(s, box.x, box.y, box.w, box.h, 3, OK_COLOR(1, 72, 160, 90));
        ok_surface_fill(s, box.x + 9, box.y + 13, 28, 20, OK_HEX(0xf6d46b));
        ok_surface_frame(s, box.x + 9, box.y + 13, 28, 20, OK_HEX(0x9a7a1f));
        ok_surface_hline(s, box.x + 11, box.y + 15, 24, OK_HEX(0xffe9a6));
        ok_surface_fill(s, box.x + 15, box.y + 19, 16, 8, OK_HEX(0xd9e6f5));
    } else if (kind == 1) {
        ok_surface_fill_round(s, box.x, box.y, box.w, box.h, 3, OK_COLOR(1, 72, 160, 90));
        ok_surface_fill_circle(s, cx, cy + 23, 16, OK_HEX(0x5f6b76));
        ok_surface_fill_circle(s, cx, cy + 23, 13, OK_HEX(0xb8c0c8));
        ok_surface_fill_circle(s, cx, cy + 23, 7, OK_HEX(0x7d8a96));
        ok_surface_fill_circle(s, cx, cy + 23, 3, OK_HEX(0x2f353b));
    } else {
        ok_surface_fill_round(s, box.x, box.y, box.w, box.h, 3, OK_COLOR(1, 72, 160, 90));
        ok_surface_fill_round(s, box.x + 6, box.y + 6, 34, 34, 3, OK_HEX(0x1e1e1e));
        ok_surface_frame(s, box.x + 6, box.y + 6, 34, 34, OK_HEX(0x5b5b5b));
        if (g_font_bold) ok_font_draw_text(s, g_font_bold, box.x + 13, box.y + 29, ">_", OK_RGB(255, 255, 255));
    }
    text_center_shadow(s, g_font_small, cx, cy + 64, label);
}

static void draw_desktop(OkSurface *s) {
    draw_desktop_icon(s, 68, 26, 0, "我的电脑");
    draw_desktop_icon(s, 68, 118, 1, "控制中心");
    draw_desktop_icon(s, 68, 210, 2, "终端");
    if (g_font_brand) {
        const char *brand = "okuikit";
        int tw = ok_font_text_width(g_font_brand, brand);
        ok_font_draw_text(s, g_font_brand, s->w - 30 - tw, s->h - 32 - 26,
                          brand, OK_COLOR(230, 241, 255, 95));
    }
}

static void draw_taskbar(OkSurface *s) {
    int W = s->w, H = s->h;
    int y = H - 32;
    OkRect bar = { 0, y, W, 32 };
    ok_surface_gradient_v3(s, bar.x, bar.y, bar.w, bar.h,
                           OK_HEX(0xf7f6f2), OK_HEX(0xe6e4dd), 0.45f, OK_HEX(0xd8d5cd));
    ok_surface_hline(s, 0, y, W, OK_HEX(0xffffff));
    ok_surface_hline(s, 0, y + bar.h - 1, W, OK_HEX(0x8f8c84));

    /* start button */
    OkRect sb = { 5, y + 3, 60, 26 };
    ok_surface_fill_round(s, sb.x, sb.y, sb.w, sb.h, 2, OK_HEX(0xe8d190));
    ok_surface_gradient_v(s, sb.x + 1, sb.y + 1, sb.w - 2, sb.h - 2,
                          OK_HEX(0xfff7da), OK_HEX(0xe8d190));
    ok_surface_frame(s, sb.x, sb.y, sb.w, sb.h, OK_HEX(0x8c5a18));
    ok_surface_hline(s, sb.x + 2, sb.y + 1, sb.w - 4, OK_HEX(0xfff1c9));
    ok_surface_fill_round(s, sb.x + 5, sb.y + 4, 18, 18, 3, OK_HEX(0xd64538));
    if (g_font_small) ok_font_draw_text(s, g_font_small, sb.x + 8, sb.y + 17, "ok", OK_RGB(255, 255, 255));
    if (g_font_bold) ok_font_draw_text(s, g_font_bold, sb.x + 28, sb.y + 18, "开始", OK_HEX(0x222222));
    ok_surface_vline(s, 69, y + 6, 20, OK_HEX(0xbab6ad));
    ok_surface_vline(s, 70, y + 6, 20, OK_HEX(0xffffff));

    /* quick icons */
    ok_surface_fill(s, 78, y + 10, 18, 14, OK_HEX(0xf6d46b));
    ok_surface_frame(s, 78, y + 10, 18, 14, OK_HEX(0x9a7a1f));
    ok_surface_fill(s, 79, y + 8, 7, 4, OK_HEX(0xf6d46b));
    ok_surface_fill(s, 104, y + 8, 20, 18, OK_HEX(0x242424));
    ok_surface_frame(s, 104, y + 8, 20, 18, OK_HEX(0x666666));
    if (g_font_small) ok_font_draw_text(s, g_font_small, 108, y + 21, ">_", OK_RGB(255, 255, 255));

    /* active task button */
    OkRect tb = { 136, y + 4, 220, 24 };
    ok_surface_gradient_v(s, tb.x, tb.y, tb.w, tb.h, OK_HEX(0xd4e3f4), OK_HEX(0xb8d0ea));
    ok_surface_frame(s, tb.x, tb.y, tb.w, tb.h, OK_HEX(0x5d89ba));
    if (g_font_bold) {
        char task[220];
        snprintf(task, sizeof(task), "%s — ok-de", g_title[0] ? g_title : "okuikit 设置");
        ok_font_draw_text(s, g_font_bold, tb.x + 8, tb.y + 17, task, OK_HEX(0x1b2f47));
    }
    ok_surface_hline(s, tb.x + tb.w - 18, tb.y + 8, 8, OK_HEX(0x555555));
    ok_surface_hline(s, tb.x + tb.w - 18, tb.y + 9, 8, OK_HEX(0x555555));

    /* workspace + clock on the right */
    time_t now = time(NULL);
    struct tm tm;
    localtime_r(&now, &tm);
    static const char *wday[] = { "日", "一", "二", "三", "四", "五", "六" };
    char c1[16], c2[32];
    snprintf(c1, sizeof(c1), "%02d:%02d", tm.tm_hour, tm.tm_min);
    snprintf(c2, sizeof(c2), "%02d-%02d 周%s", tm.tm_mon + 1, tm.tm_mday, wday[tm.tm_wday % 7]);
    if (g_font_small) {
        ok_font_draw_text(s, g_font_small, W - 78, y + 13, c1, OK_HEX(0x222222));
        ok_font_draw_text(s, g_font_small, W - 78, y + 25, c2, OK_HEX(0x444444));
    }
    OkRect ws = { W - 108, y + 6, 20, 20 };
    ok_surface_fill_round(s, ws.x, ws.y, ws.w, ws.h, 2, OK_HEX(0x4d86c5));
    ok_surface_frame(s, ws.x, ws.y, ws.w, ws.h, OK_HEX(0x2e5f95));
    if (g_font_bold) ok_font_draw_text(s, g_font_bold, ws.x + 7, ws.y + 15, "1", OK_RGB(255, 255, 255));
    ok_surface_vline(s, ws.x - 10, y + 7, 18, OK_HEX(0xbab6ad));
    ok_surface_vline(s, ws.x - 9, y + 7, 18, OK_HEX(0xffffff));
}

/* ------------------------------------------------------------------ */
/* Window chrome and themed group panels                               */
/* ------------------------------------------------------------------ */
static void draw_window_chrome(OkSurface *s) {
    const OkTheme *t = theme();
    int x = g_win.x, y = g_win.y, w = g_win.w, h = g_win.h;
    ok_surface_fill(s, x + 3, y + 3, w, h, OK_COLOR(0, 0, 0, 80));
    ok_surface_fill(s, x, y, w, h, t->window_bg);
    ok_surface_frame(s, x, y, w, h, t->window_border);
    ok_surface_gradient_h3(s, x + 1, y + 1, w - 2, 27,
                           t->title_from, t->title_mid, 0.55f, t->title_to);
    ok_surface_hline(s, x + 1, y + 28, w - 2, t->title_bottom);

    if (g_font_bold) {
        char title[192];
        snprintf(title, sizeof(title), "%s — ok-de", g_title[0] ? g_title : "okuikit 设置");
        ok_font_draw_text(s, g_font_bold, x + 10, y + 20, title, OK_COLOR(0, 0, 0, 95));
        ok_font_draw_text(s, g_font_bold, x + 9, y + 19, title, t->title_text);
    }

    /* content group panels */
    ok_surface_fill(s, g_left_rect.x, g_left_rect.y, g_left_rect.w, g_left_rect.h, t->panel_bg);
    ok_surface_frame(s, g_left_rect.x, g_left_rect.y, g_left_rect.w, g_left_rect.h, t->panel_border);
    ok_surface_fill(s, g_right_rect.x, g_right_rect.y, g_right_rect.w, g_right_rect.h, t->panel_bg);
    ok_surface_frame(s, g_right_rect.x, g_right_rect.y, g_right_rect.w, g_right_rect.h, t->panel_border);

    if (g_show_status) {
        int sx = x + 8, sy = y + h - 8 - 22, sw = w - 16, sh = 22;
        ok_surface_fill(s, sx, sy, sw, sh, t->status_bg);
        ok_surface_frame(s, sx, sy, sw, sh, t->status_border);
        if (g_font_small)
            ok_font_draw_text(s, g_font_small, sx + 8, sy + 15, g_status, OK_HEX(0x444444));
    }
}

/* ------------------------------------------------------------------ */
/* Callbacks                                                           */
/* ------------------------------------------------------------------ */
static void on_theme_click(OkWidget *w) {
    g_theme_idx = (g_theme_idx + 1) % ok_theme_count();
    ok_ui_set_theme(g_ctx, ok_theme_at(g_theme_idx));
    if (w) ok_ui_set_text(w, theme()->label);
    set_status("主题已切换：%s · 内置控件与桌面已即时重绘", theme()->name);
}

static void on_title_changed(OkWidget *w) {
    if (!w) return;
    strncpy(g_title, w->text, sizeof(g_title) - 1);
    g_title[sizeof(g_title) - 1] = 0;
    set_status("窗口标题已更新：%s", g_title[0] ? g_title : "(空)");
}

static void on_apply_click(OkWidget *w) {
    (void)w;
    const char *style = "经典";
    for (int i = 0; i < 3; i++)
        if (g_radios[i] && g_radios[i]->checked) style = g_radios[i]->text;
    set_status("设置已应用 · 主题 %s · 音量 %d%% · 启动器风格：%s",
               theme()->name, (int)(slider_volume ? slider_volume->value : 0), style);
}

static void on_close_click(OkWidget *w) {
    (void)w;
    if (g_ctx) g_ctx->running = 0;
}

static void on_check_status(OkWidget *w) {
    g_show_status = w ? w->checked : 1;
    set_status("底部状态栏：%s", g_show_status ? "显示" : "隐藏");
}

static void on_check_auto(OkWidget *w) {
    set_status("自动保存设置：%s", (w && w->checked) ? "开" : "关");
}

static void on_radio_toggle(OkWidget *w) {
    set_status("启动器风格：%s（单选组互斥）", w ? w->text : "");
}

static void on_switch_toggle(OkWidget *w) {
    set_status("界面动画：%s", (w && w->checked) ? "开启" : "关闭");
}

static void on_volume_changed(OkWidget *w) {
    if (!w) return;
    int v = (int)(w->value + 0.5);
    char txt[16];
    snprintf(txt, sizeof(txt), "%d%%", v);
    if (lbl_volume_val) ok_ui_set_text(lbl_volume_val, txt);
    if (progress) ok_ui_set_value(progress, w->value);
    set_status("音量已调整：%d%%（滑块回调驱动进度条）", v);
}

/* ------------------------------------------------------------------ */
/* Custom drawn widgets: headers, hints, preview, title close button   */
/* ------------------------------------------------------------------ */
static void draw_header(OkWidget *w, OkUiContext *ctx, OkSurface *s) {
    (void)ctx;
    const OkTheme *t = theme();
    OkRect r = w->rect;
    ok_surface_fill(s, r.x, r.y + 5, 3, r.h - 10, t->rf_mid);
    if (g_font_bold)
        ok_font_draw_text(s, g_font_bold, r.x + 9, r.y + r.h / 2 + 5, w->text, t->header_text);
}

static void draw_hint(OkWidget *w, OkUiContext *ctx, OkSurface *s) {
    (void)ctx;
    if (!g_font_small) return;
    ok_font_draw_text(s, g_font_small, w->rect.x + 2, w->rect.y + 16, w->text, theme()->text_muted);
}

static void draw_preview(OkWidget *w, OkUiContext *ctx, OkSurface *s) {
    (void)ctx;
    const OkTheme *t = theme();
    OkRect r = w->rect;
    if (r.h < 60) return;
    ok_surface_fill(s, r.x, r.y, r.w, r.h, OK_HEX(0xffffff));
    ok_surface_frame(s, r.x, r.y, r.w, r.h, t->panel_border);
    ok_surface_gradient_v(s, r.x + 1, r.y + 1, r.w - 2, 22, t->panel_bg, t->panel_bg2);
    ok_surface_hline(s, r.x + 1, r.y + 23, r.w - 2, t->panel_border);
    if (g_font_bold) {
        ok_font_draw_text(s, g_font_bold, r.x + 8, r.y + 17, "项目", OK_HEX(0x222222));
        ok_font_draw_text(s, g_font_bold, r.x + 132, r.y + 17, "当前值", OK_HEX(0x222222));
    }
    const char *names[4] = { "窗口背景", "选中行", "悬停行", "标题栏" };
    uint32_t swatches[4] = { rgb24(t->window_bg), rgb24(t->selection_bg),
                             rgb24(t->hover_bg), 0 };
    int row_h = 23;
    for (int i = 0; i < 4; i++) {
        int ry = r.y + 24 + i * row_h;
        if (ry + row_h > r.y + r.h) break;
        OkColor rowbg = (i == 1) ? t->selection_bg : (i == 2) ? t->hover_bg : OK_RGB(255, 255, 255);
        ok_surface_fill(s, r.x + 1, ry, r.w - 2, row_h, rowbg);
        ok_surface_hline(s, r.x + 1, ry + row_h - 1, r.w - 2, OK_HEX(0xeeece6));
        if (g_font_small) {
            ok_font_draw_text(s, g_font_small, r.x + 8, ry + 16, names[i], OK_HEX(0x111111));
            char val[48];
            if (i == 3) {
                ok_font_draw_text(s, g_font_small, r.x + 104, ry + 16, "蓝渐变",
                                  OK_HEX(0x111111));
                ok_surface_gradient_h(s, r.x + 152, ry + 5, 92, 13,
                                      t->title_from, t->title_to);
                ok_surface_frame(s, r.x + 152, ry + 5, 92, 13, t->title_bottom);
            } else {
                snprintf(val, sizeof(val), "#%06x", swatches[i]);
                ok_font_draw_text(s, g_font_small, r.x + 132, ry + 16, val, OK_HEX(0x111111));
            }
        }
    }
}

static void draw_title_close(OkWidget *w, OkUiContext *ctx, OkSurface *s) {
    (void)ctx;
    OkRect r = w->rect;
    OkColor top, bot;
    if (w->pressed) { top = OK_HEX(0xd77b72); bot = OK_HEX(0x993127); }
    else if (w->hovered) { top = OK_HEX(0xf4a79e); bot = OK_HEX(0xc8473b); }
    else { top = OK_HEX(0xe28a80); bot = OK_HEX(0xb03a2e); }
    ok_surface_fill_round(s, r.x, r.y, r.w, r.h, 2, bot);
    ok_surface_gradient_v(s, r.x + 1, r.y + 1, r.w - 2, r.h - 2, top, bot);
    ok_surface_hline(s, r.x + 2, r.y, r.w - 4, OK_HEX(0xffffff));
    ok_surface_frame(s, r.x, r.y, r.w, r.h, OK_HEX(0xeef0ff));
    int cx = r.x + r.w / 2, cy = r.y + r.h / 2;
    for (int i = -4; i <= 4; i++) {
        ok_surface_fill(s, cx + i, cy + i, 2, 2, OK_RGB(255, 255, 255));
        ok_surface_fill(s, cx + i, cy - i, 2, 2, OK_RGB(255, 255, 255));
    }
}

/* ------------------------------------------------------------------ */
/* Layout                                                              */
/* ------------------------------------------------------------------ */
static void layout_demo(OkUiContext *ctx) {
    int W = ctx->width, H = ctx->height;
    int ww = W - 220;
    if (ww > 820) ww = 820;
    if (ww < 640) ww = W - 40;
    int wh = H - 220;
    if (wh > 540) wh = 540;
    if (wh < 420) wh = H - 100;
    g_win = (OkRect){ (W - ww) / 2, (H - wh) / 2 - 12, ww, wh };
    if (g_win.x < 10) g_win.x = 10;
    if (g_win.y < 10) g_win.y = 10;
    int wx = g_win.x, wy = g_win.y;
    int content_y = wy + 44;
    int content_h = wh - 44 - 36;
    if (content_h < 260) content_h = wh - 78;
    OkRect content = { wx + 12, content_y, ww - 24, content_h };
    int left_w = (ww >= 760) ? 304 : (content.w - 24) / 2;
    g_left_rect = (OkRect){ content.x, content.y, left_w + 16, content.h };
    int right_x = content.x + left_w + 32;
    g_right_rect = (OkRect){ right_x - 12, content.y, content.x + content.w - (right_x - 12), content.h };

    if (close_win) close_win->rect = (OkRect){ wx + ww - 26, wy + 4, 20, 20 };

    int lx = content.x + 8, ly = content.y + 8, lw = g_left_rect.w - 16;
    int y = ly + 4;
    if (hdr_appearance) hdr_appearance->rect = (OkRect){ lx, y, lw, 24 };
    y += 32;
    if (lbl_theme) lbl_theme->rect = (OkRect){ lx, y, 70, 26 };
    if (btn_theme) btn_theme->rect = (OkRect){ lx + 74, y, 172, 26 };
    y += 36;
    if (lbl_title) lbl_title->rect = (OkRect){ lx, y, 84, 26 };
    if (entry_title) entry_title->rect = (OkRect){ lx + 88, y, lw - 88, 26 };
    y += 38;
    if (lbl_title_hint) lbl_title_hint->rect = (OkRect){ lx, y, lw, 20 };
    y += 26;
    int buttons_y = ly + (g_left_rect.h - 16) - 36;
    if (preview) {
        int ph = buttons_y - y - 10;
        if (ph > 150) ph = 150;
        preview->rect = (OkRect){ lx, y + 4, lw, ph };
        preview->visible = ph >= 80;
    }
    OkWidget *btns[3] = { btn_apply, btn_close, btn_disabled };
    for (int i = 0; i < 3; i++) {
        btns[i]->rect.w = 86;
        btns[i]->rect.h = 30;
    }
    OkRect b_area = { lx, buttons_y, lw, 30 };
    ok_layout_hbox(b_area, 0, 8, btns, 3);

    int rx = g_right_rect.x + 14, ry = content.y + 8 + 4, rw = g_right_rect.w - 28;
    if (hdr_controls) hdr_controls->rect = (OkRect){ rx, ry, rw, 24 };
    ry += 32;
    OkWidget *checks[2] = { chk_status, chk_auto };
    chk_status->rect.h = 24;
    chk_auto->rect.h = 24;
    ok_layout_vbox((OkRect){ rx, ry, rw, 54 }, 0, 6, checks, 2);
    ry += 60;
    if (lbl_launcher) lbl_launcher->rect = (OkRect){ rx, ry, rw, 20 };
    ry += 24;
    for (int i = 0; i < 3; i++) {
        g_radios[i]->rect.w = 0;
        g_radios[i]->rect.h = 26;
    }
    ok_layout_hbox((OkRect){ rx, ry, rw, 26 }, 0, 6, g_radios, 3);
    ry += 36;
    if (switch_anim) switch_anim->rect = (OkRect){ rx, ry, rw, 26 };
    ry += 38;

    lbl_volume->rect.w = 56; lbl_volume->rect.h = 28;
    slider_volume->rect.w = 0; slider_volume->rect.h = 28;
    lbl_volume_val->rect.w = 56; lbl_volume_val->rect.h = 28;
    OkWidget *srow[3] = { lbl_volume, slider_volume, lbl_volume_val };
    ok_layout_hbox((OkRect){ rx, ry, rw, 28 }, 0, 8, srow, 3);
    ry += 38;

    lbl_progress->rect.w = 56; lbl_progress->rect.h = 22;
    progress->rect.w = 0; progress->rect.h = 22;
    OkWidget *prow[2] = { lbl_progress, progress };
    ok_layout_hbox((OkRect){ rx, ry, rw, 22 }, 0, 8, prow, 2);
    ry += 34;

    if (lbl_tip) lbl_tip->rect = (OkRect){ rx, ry, rw, 24 };
    /* keep custom widget order: labels with custom draw are drawn in list order */
    (void)ctx;
}

static void on_resize(OkUiContext *ctx) {
    layout_demo(ctx);
}

static void on_render(OkUiContext *ctx) {
    OkSurface *s = &ctx->surface;
    draw_wallpaper(s);
    draw_desktop(s);
    draw_taskbar(s);
    draw_window_chrome(s);
}

static OkWidget *add_text(OkUiContext *ctx, OkWidgetType type, OkRect r,
                          const char *text) {
    OkWidget *w = ok_ui_add_widget(ctx, type, r);
    if (text) ok_ui_set_text(w, text);
    return w;
}

static OkWidget *add_label(OkUiContext *ctx, OkRect r, const char *text,
                           int align, void (*draw)(OkWidget *, OkUiContext *, OkSurface *)) {
    OkWidget *w = add_text(ctx, OK_WIDGET_LABEL, r, text);
    w->text_align = align;
    if (draw) w->draw = draw;
    return w;
}

int main(int argc, char **argv) {
    (void)argc; (void)argv;
    g_font = ok_font_load(FONT_REG, 2, 13);
    g_font_bold = ok_font_load(FONT_BOLD, 2, 13);
    g_font_small = ok_font_load(FONT_REG, 2, 12);
    g_font_brand = ok_font_load(FONT_BOLD, 2, 34);
    if (!g_font) { fprintf(stderr, "无法加载字体：%s\n", FONT_REG); return 1; }

    OkUiContext ctx;
    ok_ui_init_theme(&ctx, g_font, ok_theme_at(g_theme_idx));
    g_ctx = &ctx;
    ctx.on_resize = on_resize;
    ctx.on_render = on_render;

    hdr_appearance = add_label(&ctx, (OkRect){0,0,10,10}, "外观", OK_ALIGN_LEFT, draw_header);
    lbl_theme = add_label(&ctx, (OkRect){0,0,10,10}, "主题：", OK_ALIGN_LEFT, NULL);
    btn_theme = add_text(&ctx, OK_WIDGET_BUTTON, (OkRect){0,0,10,10}, theme()->label);
    btn_theme->on_click = on_theme_click;
    lbl_title = add_label(&ctx, (OkRect){0,0,10,10}, "窗口标题：", OK_ALIGN_LEFT, NULL);
    entry_title = add_text(&ctx, OK_WIDGET_ENTRY, (OkRect){0,0,10,10}, g_title);
    entry_title->on_changed = on_title_changed;
    lbl_title_hint = add_label(&ctx, (OkRect){0,0,10,10}, "输入文字可实时修改标题栏", OK_ALIGN_LEFT, draw_hint);

    preview = ok_ui_add_widget(&ctx, OK_WIDGET_LABEL, (OkRect){0,0,10,10});
    preview->draw = draw_preview;
    preview->focusable = 0;

    btn_apply = add_text(&ctx, OK_WIDGET_BUTTON, (OkRect){0,0,10,10}, "应用");
    btn_apply->on_click = on_apply_click;
    btn_close = add_text(&ctx, OK_WIDGET_BUTTON, (OkRect){0,0,10,10}, "关闭");
    btn_close->on_click = on_close_click;
    btn_disabled = add_text(&ctx, OK_WIDGET_BUTTON, (OkRect){0,0,10,10}, "重置");
    btn_disabled->enabled = 0;

    hdr_controls = add_label(&ctx, (OkRect){0,0,10,10}, "控件状态", OK_ALIGN_LEFT, draw_header);
    chk_status = add_text(&ctx, OK_WIDGET_CHECKBOX, (OkRect){0,0,10,10}, "显示底部状态栏");
    chk_status->checked = 1;
    chk_status->on_toggle = on_check_status;
    chk_auto = add_text(&ctx, OK_WIDGET_CHECKBOX, (OkRect){0,0,10,10}, "自动保存设置");
    chk_auto->on_toggle = on_check_auto;
    lbl_launcher = add_label(&ctx, (OkRect){0,0,10,10}, "启动器样式（单选组）", OK_ALIGN_LEFT, NULL);

    radio_classic = add_text(&ctx, OK_WIDGET_RADIO, (OkRect){0,0,0,26}, "经典");
    radio_compact = add_text(&ctx, OK_WIDGET_RADIO, (OkRect){0,0,0,26}, "紧凑");
    radio_large = add_text(&ctx, OK_WIDGET_RADIO, (OkRect){0,0,0,26}, "大图标");
    g_radios[0] = radio_classic; g_radios[1] = radio_compact; g_radios[2] = radio_large;
    for (int i = 0; i < 3; i++) {
        g_radios[i]->group = 1;
        g_radios[i]->on_toggle = on_radio_toggle;
    }
    radio_classic->checked = 1;

    switch_anim = add_text(&ctx, OK_WIDGET_SWITCH, (OkRect){0,0,10,26}, "界面动画");
    switch_anim->checked = 1;
    switch_anim->on_toggle = on_switch_toggle;

    lbl_volume = add_label(&ctx, (OkRect){0,0,10,10}, "音量", OK_ALIGN_LEFT, NULL);
    slider_volume = ok_ui_add_widget(&ctx, OK_WIDGET_SLIDER, (OkRect){0,0,0,28});
    slider_volume->min_value = 0;
    slider_volume->max_value = 100;
    slider_volume->step = 5;
    slider_volume->value = 60;
    slider_volume->on_value_changed = on_volume_changed;
    lbl_volume_val = add_label(&ctx, (OkRect){0,0,10,10}, "60%", OK_ALIGN_RIGHT, NULL);

    lbl_progress = add_label(&ctx, (OkRect){0,0,10,10}, "进度", OK_ALIGN_LEFT, NULL);
    progress = ok_ui_add_widget(&ctx, OK_WIDGET_PROGRESS, (OkRect){0,0,0,22});
    progress->min_value = 0;
    progress->max_value = 100;
    progress->value = 60;

    lbl_tip = add_label(&ctx, (OkRect){0,0,10,10}, "内置控件由主题令牌绘制，切换主题即时生效",
                        OK_ALIGN_LEFT, draw_hint);

    close_win = ok_ui_add_widget(&ctx, OK_WIDGET_BUTTON, (OkRect){0,0,20,20});
    close_win->draw = draw_title_close;
    close_win->on_click = on_close_click;

    OkWindow *win = ok_window_open_ex(&ctx, 1024, 768, "okuikit 正式演示", 1);
    if (!win) return 1;
    layout_demo(&ctx);
    ok_ui_render(&ctx);
    ok_window_run(win);
    ok_window_destroy(win);
    ok_font_free(g_font);
    ok_font_free(g_font_bold);
    ok_font_free(g_font_small);
    ok_font_free(g_font_brand);
    g_font = g_font_bold = g_font_small = g_font_brand = NULL;
    return 0;
}