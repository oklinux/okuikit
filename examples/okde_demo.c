#include "okuikit.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdint.h>
#include <math.h>

#define HEX(v) ((OkColor){ (uint8_t)(((v) >> 16) & 255), \
                           (uint8_t)(((v) >> 8) & 255), \
                           (uint8_t)((v) & 255), 255 })

typedef struct Theme {
    const char *label;
    const char *id;
    uint32_t wall[4];
    OkColor rf_deep, rf_mid, rf_light, rf_highlight;
    OkColor panel_bg, panel_bg2, panel_border, panel_text;
    OkColor window_bg, window_border;
    OkColor title_from, title_mid, title_to, title_bottom;
    OkColor accent, accent_dark;
    OkColor input_bg;
} Theme;

static const Theme g_themes[2] = {
    {
        "红旗 4.1 经典蓝", "redflag-classic",
        { 0x0d6fd9, 0x0161cf, 0x0b55b4, 0x014a9f },
        HEX(0x0161cf), HEX(0x337fd3), HEX(0x5295df), HEX(0xbfd8ec),
        HEX(0xefeee9), HEX(0xdedbd4), HEX(0x8f8c84), HEX(0x242424),
        HEX(0xf4f3ef), HEX(0x5e5c56),
        HEX(0x1d5fa6), HEX(0x4b8bd0), HEX(0x74a8dc), HEX(0x174d88),
        HEX(0xc0392b), HEX(0x8e2a20), HEX(0xffffff)
    },
    {
        "经典蓝（简）", "classic-blue",
        { 0x16749b, 0x0b5fa5, 0x0a5188, 0x08446f },
        HEX(0x0b5fa5), HEX(0x3f8fc4), HEX(0x69a9d2), HEX(0xcfe5f2),
        HEX(0xefeee9), HEX(0xdedbd4), HEX(0x8f8c84), HEX(0x242424),
        HEX(0xf1f4f6), HEX(0x5e5c56),
        HEX(0x17647f), HEX(0x3e95b1), HEX(0x7dbfd2), HEX(0x114b60),
        HEX(0xc0392b), HEX(0x8e2a20), HEX(0xffffff)
    }
};

static OkUiContext *g_ctx;
static int g_theme_idx = 0;

static Theme *theme(void) { return (Theme *)&g_themes[g_theme_idx]; }

static OkFont *g_font;        /* 13px regular */
static OkFont *g_font_bold;   /* 13px bold */
static OkFont *g_font_small;  /* 12px regular */
static OkFont *g_font_brand;  /* 34px bold */
static OkWidget *g_btn_theme;
static OkWidget *g_entry;
static OkWidget *g_btn_apply;
static OkWidget *g_btn_close;
static char g_title[128] = "okuikit 设置";
static char g_status[256] = "就绪 · 主题 redflag-classic · 13px 字体";

/* Window geometry on the 1024x768 desktop mock. */
static int win_x(void) { return 140; }
static int win_y(void) { return 92; }
static int win_w(void) { return 744; }
static int win_h(void) { return 440; }

/* ------------------------------------------------------------------ */
/* Basic drawing helpers                                               */
/* ------------------------------------------------------------------ */
static uint32_t mix32(uint32_t a, uint32_t b, float t) {
    if (t < 0) t = 0;
    if (t > 1) t = 1;
    int ar = (int)((a >> 16) & 255), ag = (int)((a >> 8) & 255), ab = (int)(a & 255);
    int br = (int)((b >> 16) & 255), bg = (int)((b >> 8) & 255), bb = (int)(b & 255);
    uint32_t r = (uint32_t)(ar + (br - ar) * t + 0.5f);
    uint32_t g = (uint32_t)(ag + (bg - ag) * t + 0.5f);
    uint32_t bl = (uint32_t)(ab + (bb - ab) * t + 0.5f);
    return (r << 16) | (g << 8) | bl;
}

static uint32_t mixc(OkColor a, OkColor b, float t) {
    return mix32(((uint32_t)a.r << 16) | ((uint32_t)a.g << 8) | a.b,
                 ((uint32_t)b.r << 16) | ((uint32_t)b.g << 8) | b.b, t);
}

static void fill_round2(OkSurface *s, int x, int y, int w, int h, OkColor c) {
    for (int yy = 0; yy < h; yy++) {
        int inset = (yy == 0 || yy == h - 1) ? 1 : 0;
        ok_surface_fill(s, x + inset, y + yy, w - inset * 2, 1, c);
    }
}

static void grad_round2_v(OkSurface *s, int x, int y, int w, int h,
                          OkColor top, OkColor bot) {
    for (int yy = 0; yy < h; yy++) {
        int inset = (yy == 0 || yy == h - 1) ? 1 : 0;
        float t = (h == 1) ? 0.0f : (float)yy / (float)(h - 1);
        uint32_t rgb = mixc(top, bot, t);
        ok_surface_fill(s, x + inset, y + yy, w - inset * 2, 1,
                        HEX(rgb));
    }
}

static void grad_v3(OkSurface *s, int x, int y, int w, int h,
                    OkColor c0, OkColor mid, float mid_pos, OkColor c1) {
    for (int yy = 0; yy < h; yy++) {
        float t = (h <= 1) ? 0.0f : (float)yy / (float)(h - 1);
        uint32_t rgb;
        if (t <= mid_pos) rgb = mixc(c0, mid, mid_pos > 0 ? t / mid_pos : 0);
        else rgb = mixc(mid, c1, mid_pos < 1 ? (t - mid_pos) / (1 - mid_pos) : 0);
        ok_surface_fill(s, x, y + yy, w, 1, HEX(rgb));
    }
}

static void grad_h3(OkSurface *s, int x, int y, int w, int h,
                    OkColor c0, OkColor mid, float mid_pos, OkColor c1) {
    for (int xx = 0; xx < w; xx++) {
        float t = (w <= 1) ? 0.0f : (float)xx / (float)(w - 1);
        uint32_t rgb;
        if (t <= mid_pos) rgb = mixc(c0, mid, mid_pos > 0 ? t / mid_pos : 0);
        else rgb = mixc(mid, c1, mid_pos < 1 ? (t - mid_pos) / (1 - mid_pos) : 0);
        ok_surface_fill(s, x + xx, y, 1, h, HEX(rgb));
    }
}

static void fill_circle(OkSurface *s, int cx, int cy, int r, OkColor c) {
    for (int yy = -r; yy <= r; yy++) {
        int half = (int)sqrtf((float)(r * r - yy * yy));
        ok_surface_fill(s, cx - half, cy + yy, half * 2 + 1, 1, c);
    }
}

static void frame1(OkSurface *s, int x, int y, int w, int h, OkColor c) {
    ok_surface_hline(s, x, y, w, c);
    ok_surface_hline(s, x, y + h - 1, w, c);
    ok_surface_vline(s, x, y, h, c);
    ok_surface_vline(s, x + w - 1, y, h, c);
}

static void dotted_frame(OkSurface *s, int x, int y, int w, int h, OkColor c) {
    for (int i = 0; i < w; i += 2) {
        ok_surface_fill(s, x + i, y, 1, 1, c);
        ok_surface_fill(s, x + i, y + h - 1, 1, 1, c);
    }
    for (int i = 0; i < h; i += 2) {
        ok_surface_fill(s, x, y + i, 1, 1, c);
        ok_surface_fill(s, x + w - 1, y + i, 1, 1, c);
    }
}

static void text_shadow(OkSurface *s, OkFont *f, int x, int baseline,
                        const char *txt, OkColor color, OkColor shadow) {
    ok_font_draw_text(s, f, x + 1, baseline + 1, txt, shadow);
    ok_font_draw_text(s, f, x, baseline, txt, color);
}

static void text_center(OkSurface *s, OkFont *f, OkRect r, const char *txt,
                        OkColor color, int yoff) {
    int tw = ok_font_text_width(f, txt);
    int tx = r.x + (r.w - tw) / 2;
    int baseline = r.y + r.h / 2 + yoff;
    ok_font_draw_text(s, f, tx, baseline, txt, color);
}

/* ------------------------------------------------------------------ */
/* Wallpaper + desktop icons                                           */
/* ------------------------------------------------------------------ */
static void draw_wallpaper(OkSurface *s) {
    Theme *t = theme();
    int W = s->w, H = s->h;
    for (int y = 0; y < H; y++) {
        for (int x = 0; x < W; x++) {
            float tt = (0.28f * x / W + 0.72f * y / H);
            if (tt > 1) tt = 1;
            uint32_t base;
            if (tt < 0.38f) base = mix32(t->wall[0], t->wall[1], tt / 0.38f);
            else if (tt < 0.72f) base = mix32(t->wall[1], t->wall[2], (tt - 0.38f) / 0.34f);
            else base = mix32(t->wall[2], t->wall[3], (tt - 0.72f) / 0.28f);
            /* top-left soft glow */
            float gx = (x - 0.24f * W) / (0.55f * W);
            float gy = (y - 0.18f * H) / (0.45f * H);
            float d = gx * gx + gy * gy;
            if (d < 1.0f) {
                float a = (1.0f - d) * (1.0f - d) * 0.46f;
                base = mix32(base, mixc(t->rf_highlight, t->rf_light, 0.35f), a);
            }
            /* bottom-right blue glow */
            gx = (x - 0.78f * W) / (0.65f * W);
            gy = (y - 0.84f * H) / (0.50f * H);
            d = gx * gx + gy * gy;
            if (d < 1.0f) {
                float a = (1.0f - d) * (1.0f - d) * 0.35f;
                base = mix32(base, mixc(t->rf_mid, t->rf_deep, 0.35f), a);
            }
            s->px[y * W + x] = base;
        }
    }
}

static void draw_desk_icon(OkSurface *s, int cx, int cy, int kind,
                           const char *label, int selected) {
    if (selected) {
        ok_surface_fill(s, cx - 43, cy - 4, 86, 76, OK_COLOR(1, 72, 160, 115));
        frame1(s, cx - 43, cy - 4, 86, 76, HEX(0xbfd8ec));
    }
    int ix = cx - 24, iy = cy;
    if (kind == 0) {
        /* folder / computer */
        ok_surface_fill(s, ix + 6, iy + 11, 20, 8, HEX(0xf6d46b));
        ok_surface_hline(s, ix + 6, iy + 11, 20, HEX(0x9a7a1f));
        ok_surface_vline(s, ix + 6, iy + 11, 8, HEX(0x9a7a1f));
        ok_surface_fill(s, ix + 4, iy + 18, 40, 24, HEX(0xf6d46b));
        frame1(s, ix + 4, iy + 18, 40, 24, HEX(0x9a7a1f));
        ok_surface_hline(s, ix + 6, iy + 20, 36, HEX(0xffe9a6));
        ok_surface_fill(s, ix + 12, iy + 25, 24, 10, HEX(0xd9e6f5));
        frame1(s, ix + 12, iy + 25, 24, 10, HEX(0x56718e));
    } else if (kind == 1) {
        /* gear / control center */
        fill_circle(s, cx, cy + 24, 22, HEX(0x5f6b76));
        fill_circle(s, cx, cy + 24, 19, HEX(0xb8c0c8));
        for (int i = 0; i < 8; i++) {
            float ang = i * 3.14159265f / 4.0f;
            int tx = cx + (int)(cosf(ang) * 20) - 3;
            int ty = cy + 24 + (int)(sinf(ang) * 20) - 3;
            ok_surface_fill(s, tx, ty, 6, 6, HEX(0x8c97a2));
        }
        fill_circle(s, cx, cy + 24, 12, HEX(0x7d8a96));
        fill_circle(s, cx, cy + 24, 7, HEX(0x2f353b));
        fill_circle(s, cx - 4, cy + 18, 5, OK_COLOR(255, 255, 255, 90));
    } else if (kind == 2) {
        /* terminal */
        fill_round2(s, ix + 2, iy + 1, 44, 44, HEX(0x1e1e1e));
        frame1(s, ix + 2, iy + 1, 44, 44, HEX(0x5b5b5b));
        text_center(s, g_font_bold, (OkRect){ix + 2, iy + 1, 44, 44}, ">_", HEX(0xffffff), 5);
    } else {
        /* launcher: 2x2 grid */
        for (int gy = 0; gy < 2; gy++) {
            for (int gx = 0; gx < 2; gx++) {
                OkRect r = { ix + 3 + gx * 23, iy + 3 + gy * 23, 19, 19 };
                grad_round2_v(s, r.x, r.y, r.w, r.h, HEX(0xe8eff8), HEX(0x7d9fc6));
                frame1(s, r.x, r.y, r.w, r.h, HEX(0x3f628b));
            }
        }
    }
    int tw = ok_font_text_width(g_font_small, label);
    text_shadow(s, g_font_small, cx - tw / 2, cy + 68, label,
                HEX(0xffffff), OK_COLOR(0, 0, 0, 170));
}

static void draw_desktop_icons(OkSurface *s) {
    draw_desk_icon(s, 68, 26, 0, "我的电脑", 0);
    draw_desk_icon(s, 68, 122, 1, "控制中心", 0);
    draw_desk_icon(s, 68, 218, 2, "终端", 1);
    draw_desk_icon(s, 68, 314, 3, "启动器", 0);
    int tw = ok_font_text_width(g_font_brand, "ok-de");
    text_shadow(s, g_font_brand, s->w - 34 - tw, s->h - 30 - 54 - 8,
                "ok-de", OK_COLOR(230, 241, 255, 100), OK_COLOR(0, 0, 0, 40));
}

/* ------------------------------------------------------------------ */
/* Taskbar                                                             */
/* ------------------------------------------------------------------ */
static void draw_taskbar(OkSurface *s) {
    Theme *t = theme();
    int W = s->w, H = s->h;
    int y = H - 30;
    grad_v3(s, 0, y, W, 30, HEX(0xf7f6f2), HEX(0xe6e4dd), 0.45f, HEX(0xd8d5cd));
    ok_surface_hline(s, 0, y, W, HEX(0xffffff));
    ok_surface_hline(s, 0, y + 29, W, HEX(0x8f8c84));

    /* start button */
    OkRect sb = { 4, y + 2, 58, 26 };
    grad_round2_v(s, sb.x, sb.y, sb.w, sb.h, HEX(0xfff7da), HEX(0xe8d190));
    ok_surface_hline(s, sb.x + 1, sb.y, sb.w - 2, HEX(0xfff1c9));
    ok_surface_hline(s, sb.x + 1, sb.y + sb.h - 1, sb.w - 2, HEX(0x8c5a18));
    ok_surface_vline(s, sb.x, sb.y + 1, sb.h - 2, HEX(0xfff1c9));
    ok_surface_vline(s, sb.x + sb.w - 1, sb.y + 1, sb.h - 2, HEX(0x8c5a18));
    grad_v3(s, sb.x + 5, sb.y + 4, 18, 18, HEX(0xe05648), HEX(0xa92d21), 0.5f, HEX(0xa92d21));
    fill_round2(s, sb.x + 5, sb.y + 4, 18, 18, HEX(0xd64538));
    /* red badge on top of the rounded rect */
    grad_v3(s, sb.x + 6, sb.y + 5, 16, 16, HEX(0xe05648), HEX(0xa92d21), 0.5f, HEX(0xa92d21));
    int ow = ok_font_text_width(g_font_small, "ok");
    ok_font_draw_text(s, g_font_small, sb.x + 5 + (18 - ow) / 2, sb.y + 17,
                      "ok", HEX(0xffffff));
    ok_font_draw_text(s, g_font_bold, sb.x + 27, sb.y + 18, "开始", HEX(0x222222));

    /* start separator */
    ok_surface_vline(s, 66, y + 6, 18, HEX(0xbab6ad));
    ok_surface_vline(s, 67, y + 6, 18, HEX(0xffffff));

    /* quick icons */
    ok_surface_fill(s, 75, y + 8, 18, 14, HEX(0xf6d46b));
    frame1(s, 75, y + 8, 18, 14, HEX(0x9a7a1f));
    ok_surface_fill(s, 78, y + 6, 7, 4, HEX(0xf6d46b));
    ok_surface_fill(s, 105, y + 6, 20, 18, HEX(0x242424));
    frame1(s, 105, y + 6, 20, 18, HEX(0x666666));
    ok_font_draw_text(s, g_font_small, 109, y + 19, ">_", HEX(0xffffff));

    /* active task button */
    OkRect tb = { 136, y + 3, 178, 24 };
    grad_round2_v(s, tb.x, tb.y, tb.w, tb.h, HEX(0xd4e3f4), HEX(0xb8d0ea));
    frame1(s, tb.x, tb.y, tb.w, tb.h, HEX(0x5d89ba));
    char task[196];
    snprintf(task, sizeof(task), "%s — ok-de", g_title);
    ok_font_draw_text(s, g_font_bold, tb.x + 7, tb.y + 16, task, HEX(0x1b2f47));
    ok_surface_hline(s, tb.x + tb.w - 18, tb.y + 7, 8, HEX(0x555555));
    ok_surface_hline(s, tb.x + tb.w - 18, tb.y + 8, 8, HEX(0x555555));

    /* right side: workspace, speaker, clock */
    int rx = W - 4;
    OkRect clock = { rx - 62, y + 2, 62, 26 };
    ok_font_draw_text(s, g_font_bold, clock.x + 6, y + 13, "21:21", HEX(0x222222));
    ok_font_draw_text(s, g_font_small, clock.x + 6, y + 25, "12-22 周二", HEX(0x444444));

    OkRect ws = { clock.x - 26, y + 5, 20, 20 };
    fill_round2(s, ws.x, ws.y, ws.w, ws.h, HEX(0x4d86c5));
    frame1(s, ws.x, ws.y, ws.w, ws.h, HEX(0x2e5f95));
    text_center(s, g_font_bold, ws, "1", HEX(0xffffff), 5);

    int sx = ws.x - 26, sy = y + 7;
    ok_surface_fill(s, sx + 2, sy + 6, 6, 8, HEX(0x2e5f95));
    ok_surface_fill(s, sx + 8, sy + 4, 4, 12, HEX(0x4d86c5));
    for (int i = 0; i < 3; i++)
        ok_surface_fill(s, sx + 14 + i * 2, sy + 5 - i, 1, 10 + i * 2, HEX(0x4d86c5));

    ok_surface_vline(s, ws.x - 10, y + 6, 18, HEX(0xbab6ad));
    ok_surface_vline(s, ws.x - 9, y + 6, 18, HEX(0xffffff));
    (void)t;
}

/* ------------------------------------------------------------------ */
/* ok-de style window chrome                                           */
/* ------------------------------------------------------------------ */
static void draw_window_chrome(OkSurface *s) {
    Theme *t = theme();
    int x = win_x(), y = win_y(), w = win_w(), h = win_h();
    ok_surface_fill(s, x + 2, y + 2, w, h, OK_COLOR(0, 0, 0, 90));
    ok_surface_fill(s, x, y, w, h, t->window_bg);
    frame1(s, x, y, w, h, t->window_border);

    /* titlebar: 28px total including bottom border */
    grad_h3(s, x + 1, y + 1, w - 2, 27, t->title_from, t->title_mid, 0.55f, t->title_to);
    ok_surface_hline(s, x + 1, y + 28, w - 2, t->title_bottom);

    char title[196];
    snprintf(title, sizeof(title), "%s — ok-de", g_title[0] ? g_title : "okuikit 设置");
    text_shadow(s, g_font_bold, x + 9, y + 19, title,
                HEX(0xffffff), OK_COLOR(0, 0, 0, 95));

    /* section 1 */
    int cx = x + 12;
    ok_font_draw_text(s, g_font_bold, cx, y + 50, "界面风格", HEX(0x1f4f86));
    ok_surface_hline(s, cx, y + 56, w - 24, HEX(0xc8d6e6));
    ok_font_draw_text(s, g_font, cx + 2, y + 78, "主题：", HEX(0x222222));
    ok_font_draw_text(s, g_font, cx + 2, y + 116, "窗口标题：", HEX(0x222222));
    ok_font_draw_text(s, g_font, cx + 2, y + 154, "强调色：", HEX(0x222222));
    ok_font_draw_text(s, g_font, cx + 158, y + 154,
                      "深红 #c0392b（关闭按钮 / 危险操作）", HEX(0x444444));

    /* section 2 */
    ok_font_draw_text(s, g_font_bold, cx, y + 194, "控件状态与列表预览", HEX(0x1f4f86));
    ok_surface_hline(s, cx, y + 200, w - 24, HEX(0xc8d6e6));

    /* file table preview */
    int tx = x + 12, ty = y + 208, tw = w - 24, th = 120;
    ok_surface_fill(s, tx, ty, tw, th, HEX(0xffffff));
    frame1(s, tx, ty, tw, th, HEX(0x9a968d));
    grad_v3(s, tx + 1, ty + 1, tw - 2, 22, HEX(0xf6f5f0), HEX(0xdcd9d1), 0.5f, HEX(0xdcd9d1));
    ok_surface_hline(s, tx + 1, ty + 22, tw - 2, HEX(0xaaa69d));
    int cols[3] = { tx + 10, tx + 160, tx + 410 };
    ok_font_draw_text(s, g_font_bold, cols[0], ty + 16, "项目", HEX(0x222222));
    ok_font_draw_text(s, g_font_bold, cols[1], ty + 16, "色值", HEX(0x222222));
    ok_font_draw_text(s, g_font_bold, cols[2], ty + 16, "用途", HEX(0x222222));
    ok_surface_vline(s, tx + 150, ty + 1, 21, HEX(0xc4c0b6));
    ok_surface_vline(s, tx + 400, ty + 1, 21, HEX(0xc4c0b6));

    const char *rows[4][3] = {
        { "窗口背景", "#f4f3ef", "window-bg" },
        { "选中行", "#b9d4ee", "列表 / 输入选区" },
        { "悬停行", "#e8f1fb", "列表悬停（演示态）" },
        { "标题栏", "#1d5fa6 → #74a8dc", "蓝色三段渐变" }
    };
    uint32_t rowbg[4] = { 0xffffff, 0xb9d4ee, 0xe8f1fb, 0xffffff };
    for (int i = 0; i < 4; i++) {
        int ry = ty + 23 + i * 24;
        ok_surface_fill(s, tx + 1, ry, tw - 2, 24, HEX(rowbg[i]));
        ok_surface_hline(s, tx + 1, ry + 23, tw - 2, HEX(0xeeece6));
        ok_font_draw_text(s, g_font, cols[0], ry + 17, rows[i][0], HEX(0x111111));
        ok_font_draw_text(s, g_font, cols[1], ry + 17, rows[i][1], HEX(0x111111));
        ok_font_draw_text(s, g_font, cols[2], ry + 17, rows[i][2], HEX(0x111111));
    }

    /* hint text */
    ok_font_draw_text(s, g_font_small, x + 296, y + 384,
                      "点击“主题”按钮可切换 classic-blue，输入标题后即时更新",
                      HEX(0x666666));

    /* statusbar */
    int sx = x + 8, sy = y + h - 8 - 22, sw = w - 16, sh = 22;
    ok_surface_fill(s, sx, sy, sw, sh, HEX(0xe3e0d8));
    frame1(s, sx, sy, sw, sh, HEX(0xc4c0b6));
    ok_font_draw_text(s, g_font_small, sx + 7, sy + 15, g_status, HEX(0x444444));
}

/* ------------------------------------------------------------------ */
/* Widget renderers                                                    */
/* ------------------------------------------------------------------ */
static void draw_title_button(OkWidget *w, OkUiContext *ctx, OkSurface *s) {
    (void)ctx;
    int kind = (int)(intptr_t)w->user_data; /* 0 min, 1 max, 2 close */
    OkRect r = w->rect;
    OkColor top, bot;
    if (kind == 2) {
        if (w->pressed) { top = HEX(0xd77b72); bot = HEX(0x993127); }
        else if (w->hovered) { top = HEX(0xf4a79e); bot = HEX(0xc8473b); }
        else { top = HEX(0xe28a80); bot = HEX(0xb03a2e); }
    } else {
        if (w->pressed) { top = HEX(0x7fa3cd); bot = HEX(0x3b6ea3); }
        else if (w->hovered) { top = HEX(0xc7d9ee); bot = HEX(0x6f9dce); }
        else { top = HEX(0x9cbce0); bot = HEX(0x4d82bb); }
    }
    grad_round2_v(s, r.x, r.y, r.w, r.h, top, bot);
    ok_surface_hline(s, r.x + 1, r.y, r.w - 2, HEX(0xffffff));
    ok_surface_vline(s, r.x, r.y + 1, r.h - 2, HEX(0xffffff));
    ok_surface_hline(s, r.x + 1, r.y + r.h - 1, r.w - 2, HEX(0xeef0ff));
    ok_surface_vline(s, r.x + r.w - 1, r.y + 1, r.h - 2, HEX(0xeef0ff));

    int cx = r.x + r.w / 2, cy = r.y + r.h / 2;
    if (kind == 2) {
        for (int i = -4; i <= 4; i++) {
            ok_surface_fill(s, cx + i, cy + i, 2, 2, HEX(0xffffff));
            ok_surface_fill(s, cx + i, cy - i, 2, 2, HEX(0xffffff));
        }
    } else if (kind == 1) {
        frame1(s, cx - 5, cy - 5, 10, 10, HEX(0xffffff));
        ok_surface_hline(s, cx - 5, cy - 5, 10, HEX(0xffffff));
    } else {
        ok_surface_fill(s, cx - 4, cy + 3, 9, 2, HEX(0xffffff));
    }
}

static void draw_bevel(OkWidget *w, OkUiContext *ctx, OkSurface *s) {
    (void)ctx;
    OkRect r = w->rect;
    OkColor top = HEX(0xfaf9f5), bot = HEX(0xdedbd4);
    OkColor border = HEX(0x8b887f), text = HEX(0x222222);
    int pressed = w->pressed;
    if (!w->enabled) {
        top = bot = HEX(0xe7e5df); border = HEX(0xa8a59c); text = HEX(0x999999);
    } else if (pressed) {
        top = bot = HEX(0xcfd8e4);
    } else if (w->hovered) {
        top = HEX(0xffffff); bot = HEX(0xe6eef8); border = HEX(0x6d9dcf);
    }
    if (pressed) {
        fill_round2(s, r.x, r.y, r.w, r.h, top);
        ok_surface_hline(s, r.x + 1, r.y, r.w - 2, border);
        ok_surface_vline(s, r.x, r.y + 1, r.h - 2, border);
        ok_surface_hline(s, r.x + 1, r.y + r.h - 1, r.w - 2, HEX(0xffffff));
        ok_surface_vline(s, r.x + r.w - 1, r.y + 1, r.h - 2, HEX(0xffffff));
    } else if (w->hovered) {
        grad_round2_v(s, r.x, r.y, r.w, r.h, top, bot);
        frame1(s, r.x, r.y, r.w, r.h, border);
    } else {
        grad_round2_v(s, r.x, r.y, r.w, r.h, top, bot);
        /* default: white top/left, gray bottom/right */
        ok_surface_hline(s, r.x + 1, r.y, r.w - 2, HEX(0xffffff));
        ok_surface_vline(s, r.x, r.y + 1, r.h - 2, HEX(0xffffff));
        ok_surface_hline(s, r.x + 1, r.y + r.h - 1, r.w - 2, border);
        ok_surface_vline(s, r.x + r.w - 1, r.y + 1, r.h - 2, border);
    }
    text_center(s, g_font, r, w->text, text, 5);
    if (w->focused && w->enabled) {
        dotted_frame(s, r.x + 4, r.y + 4, r.w - 8, r.h - 8, HEX(0x2f6fb3));
    }
}

static void draw_entry(OkWidget *w, OkUiContext *ctx, OkSurface *s) {
    (void)ctx;
    Theme *t = theme();
    OkRect r = w->rect;
    ok_surface_fill(s, r.x, r.y, r.w, r.h, t->input_bg);
    OkColor bc = w->focused ? t->rf_mid : HEX(0x8d8a82);
    frame1(s, r.x, r.y, r.w, r.h, bc);
    int baseline = r.y + r.h / 2 + 5;
    ok_font_draw_text(s, g_font, r.x + 7, baseline, w->text, HEX(0x111111));
    if (w->focused) {
        int tw = ok_font_text_width(g_font, w->text);
        int xx = r.x + 7 + tw + 1;
        if (xx < r.x + r.w - 4)
            ok_surface_vline(s, xx, r.y + 6, r.h - 12, HEX(0x222222));
    }
}

/* ------------------------------------------------------------------ */
/* Callbacks                                                           */
/* ------------------------------------------------------------------ */
static void trim_entry(OkWidget *w) {
    int maxw = w->rect.w - 18;
    while (w->text_len > 0 && ok_font_text_width(g_font, w->text) > maxw) {
        size_t i = w->text_len - 1;
        while (i > 0 && ((unsigned char)w->text[i] & 0xC0) == 0x80) i--;
        w->text_len = i;
        w->text[i] = 0;
    }
}

static void on_entry_changed(OkWidget *w) {
    trim_entry(w);
    snprintf(g_title, sizeof(g_title), "%.120s", w->text[0] ? w->text : "okuikit 设置");
    snprintf(g_status, sizeof(g_status), "窗口标题已更新为：%.190s", g_title);
}

static void update_theme_status(const char *prefix) {
    Theme *t = theme();
    snprintf(g_status, sizeof(g_status), "%s · 主题 %s · 13px 字体", prefix, t->id);
    if (g_btn_theme) ok_ui_set_text(g_btn_theme, t->label);
}

static void on_theme_click(OkWidget *w) {
    (void)w;
    g_theme_idx = (g_theme_idx + 1) % 2;
    update_theme_status("主题已切换");
}

static void on_apply_click(OkWidget *w) {
    (void)w;
    update_theme_status("设置已应用");
}

static void on_close_click(OkWidget *w) {
    (void)w;
    if (g_ctx) g_ctx->running = 0;
}

/* ------------------------------------------------------------------ */
/* Layout + main                                                       */
/* ------------------------------------------------------------------ */
static void layout_widgets(OkUiContext *ctx) {
    (void)ctx;
    int x = win_x(), y = win_y();
    if (g_btn_theme) g_btn_theme->rect = (OkRect){ x + 170, y + 58, 250, 26 };
    if (g_entry) g_entry->rect = (OkRect){ x + 170, y + 96, 280, 26 };
    if (g_btn_apply) g_btn_apply->rect = (OkRect){ x + 12, y + 368, 80, 26 };
    if (g_btn_close) g_btn_close->rect = (OkRect){ x + 100, y + 368, 80, 26 };
}

static void draw_custom_chrome(OkSurface *s) {
    draw_wallpaper(s);
    draw_desktop_icons(s);
    draw_window_chrome(s);
    draw_taskbar(s);
}

static void on_render(OkUiContext *ctx) {
    draw_custom_chrome(&ctx->surface);
}

int main(int argc, char **argv) {
    (void)argc; (void)argv;
    const char *font_regular = "/usr/share/fonts/opentype/noto/NotoSansCJK-Regular.ttc";
    const char *font_bold = "/usr/share/fonts/opentype/noto/NotoSansCJK-Bold.ttc";
    g_font = ok_font_load(font_regular, 2, 13);
    g_font_bold = ok_font_load(font_bold, 2, 13);
    g_font_small = ok_font_load(font_regular, 2, 12);
    g_font_brand = ok_font_load(font_bold, 2, 34);
    if (!g_font || !g_font_bold || !g_font_small || !g_font_brand) return 1;

    OkUiContext ctx;
    ok_ui_init(&ctx, NULL, g_font);
    g_ctx = &ctx;
    ctx.on_render = on_render;

    /* titlebar buttons: min, max, close */
    int bx = win_x() + win_w() - 4 - 69;
    int by = win_y() + 5;
    for (int i = 0; i < 3; i++) {
        OkWidget *b = ok_ui_add_widget(&ctx, OK_WIDGET_BUTTON,
                                       (OkRect){ bx + i * 24, by, 21, 19 });
        b->draw = draw_title_button;
        b->user_data = (void *)(intptr_t)i;
        b->focusable = 0;
        b->interactive = 1;
        if (i == 2) b->on_click = on_close_click;
    }

    g_btn_theme = ok_ui_add_widget(&ctx, OK_WIDGET_BUTTON, (OkRect){0, 0, 10, 10});
    g_btn_theme->draw = draw_bevel;
    g_btn_theme->on_click = on_theme_click;
    ok_ui_set_text(g_btn_theme, theme()->label);

    g_entry = ok_ui_add_widget(&ctx, OK_WIDGET_ENTRY, (OkRect){0, 0, 10, 10});
    g_entry->draw = draw_entry;
    g_entry->on_changed = on_entry_changed;
    ok_ui_set_text(g_entry, "okuikit 设置");
    g_entry->text_len = strlen(g_entry->text);

    g_btn_apply = ok_ui_add_widget(&ctx, OK_WIDGET_BUTTON, (OkRect){0, 0, 10, 10});
    g_btn_apply->draw = draw_bevel;
    g_btn_apply->on_click = on_apply_click;
    ok_ui_set_text(g_btn_apply, "应用");

    g_btn_close = ok_ui_add_widget(&ctx, OK_WIDGET_BUTTON, (OkRect){0, 0, 10, 10});
    g_btn_close->draw = draw_bevel;
    g_btn_close->on_click = on_close_click;
    ok_ui_set_text(g_btn_close, "关闭");

    OkWidget *disabled = ok_ui_add_widget(&ctx, OK_WIDGET_BUTTON,
                                          (OkRect){ win_x() + 188, win_y() + 368, 90, 26 });
    disabled->draw = draw_bevel;
    disabled->enabled = 0;
    disabled->focusable = 0;
    disabled->interactive = 0;
    ok_ui_set_text(disabled, "禁用状态");

    layout_widgets(&ctx);
    ctx.on_resize = layout_widgets;

    OkWindow *win = ok_window_open_ex(&ctx, 1024, 768, "okuikit ok-de theme", 1);
    if (!win) return 1;
    ok_window_run(win);
    ok_window_destroy(win);
    ok_font_free(g_font);
    ok_font_free(g_font_bold);
    ok_font_free(g_font_small);
    ok_font_free(g_font_brand);
    return 0;
}