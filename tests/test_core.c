#include "okuikit.h"

#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

static int g_checks = 0;
static int g_fails = 0;

#define CHECK(cond) do { \
    g_checks++; \
    if (!(cond)) { \
        g_fails++; \
        fprintf(stderr, "FAIL %s:%d: %s\n", __FILE__, __LINE__, #cond); \
    } \
} while (0)

#define CHECK_NEAR(a, b, eps) CHECK(fabs((double)(a) - (double)(b)) <= (eps))

static uint32_t px_at(OkSurface *s, int x, int y) { return s->px[y * s->w + x]; }
static OkColor hexc(uint32_t v) { return OK_HEX(v); }
static int col_eq(OkColor a, OkColor b) {
    return a.r == b.r && a.g == b.g && a.b == b.b && a.a == b.a;
}
static int rgb_eq(uint32_t px, OkColor c) { return px == (((uint32_t)c.r << 16) | ((uint32_t)c.g << 8) | c.b); }

static void test_theme(void) {
    CHECK(ok_theme_count() == 2);
    const OkTheme *t = ok_theme_default();
    CHECK(t != NULL);
    CHECK(strcmp(t->name, "redflag-classic") == 0);
    CHECK(col_eq(t->rf_deep, hexc(0x0161cf)));
    CHECK(col_eq(t->rf_mid, hexc(0x337fd3)));
    CHECK(col_eq(t->rf_light, hexc(0x5295df)));
    CHECK(col_eq(t->rf_highlight, hexc(0xbfd8ec)));
    CHECK(col_eq(t->panel_bg, hexc(0xefeee9)));
    CHECK(col_eq(t->panel_text, hexc(0x242424)));
    CHECK(col_eq(t->window_bg, hexc(0xf4f3ef)));
    CHECK(col_eq(t->window_border, hexc(0x5e5c56)));
    CHECK(col_eq(t->title_from, hexc(0x1d5fa6)));
    CHECK(col_eq(t->title_mid, hexc(0x4b8bd0)));
    CHECK(col_eq(t->title_to, hexc(0x74a8dc)));
    CHECK(col_eq(t->title_bottom, hexc(0x174d88)));
    CHECK(col_eq(t->input_bg, hexc(0xffffff)));
    CHECK(col_eq(t->entry_border, hexc(0x8d8a82)));
    CHECK(col_eq(t->accent, hexc(0xc0392b)));
    CHECK(col_eq(t->btn_top, hexc(0xfaf9f5)));
    CHECK(col_eq(t->btn_bottom, hexc(0xdedbd4)));
    CHECK(col_eq(t->btn_border, hexc(0x8b887f)));
    CHECK(col_eq(t->btn_hover_border, hexc(0x6d9dcf)));
    CHECK(t->wall[0] == 0x0d6fd9 && t->wall[3] == 0x014a9f);

    const OkTheme *b = ok_theme_by_name("classic-blue");
    CHECK(b != NULL && b == ok_theme_at(1));
    CHECK(col_eq(b->rf_deep, hexc(0x0b5fa5)));
    CHECK(col_eq(b->window_bg, hexc(0xf1f4f6)));
    CHECK(col_eq(b->title_from, hexc(0x17647f)));
    CHECK(col_eq(b->title_mid, hexc(0x3e95b1)));
    CHECK(col_eq(b->title_to, hexc(0x7dbfd2)));
    CHECK(col_eq(b->title_bottom, hexc(0x114b60)));
    CHECK(b->wall[0] == 0x16749b && b->wall[2] == 0x0a5188);
    CHECK(ok_theme_by_name("nope") == NULL);
    CHECK(ok_theme_at(-1) == NULL && ok_theme_at(2) == NULL);
}

static void test_rect_surface(void) {
    OkRect a = { 10, 10, 100, 50 };
    OkRect i = ok_rect_inset(a, 4);
    CHECK(i.x == 14 && i.y == 14 && i.w == 92 && i.h == 42);
    OkRect z = ok_rect_inset(a, 200);
    CHECK(z.w == 0 && z.h == 0);
    OkRect b = { 60, 30, 100, 50 };
    OkRect in = ok_rect_intersect(a, b);
    CHECK(in.x == 60 && in.y == 30 && in.w == 50 && in.h == 30);
    OkRect u = ok_rect_union(a, b);
    CHECK(u.x == 10 && u.y == 10 && u.w == 150 && u.h == 70);
    CHECK(ok_rect_contains(a, 10, 10) && ok_rect_contains(a, 109, 59));
    CHECK(!ok_rect_contains(a, 110, 59) && !ok_rect_contains(a, 109, 60));
    CHECK(ok_rect_empty((OkRect){0, 0, 0, 5}));
    OkRect out = ok_rect_intersect((OkRect){0, 0, 5, 5}, (OkRect){10, 10, 5, 5});
    CHECK(ok_rect_empty(out));

    OkSurface s;
    OkPixel buf[20 * 10];
    memset(buf, 0, sizeof(buf));
    ok_surface_init(&s, 20, 10, buf);
    ok_surface_fill(&s, -5, -5, 10, 10, OK_RGB(255, 0, 0));
    CHECK(px_at(&s, 0, 0) == 0xff0000);
    CHECK(px_at(&s, 5, 5) == 0x000000);
    ok_surface_fill(&s, 0, 0, 20, 10, OK_RGB(0, 0, 0));
    ok_surface_gradient_h(&s, 0, 0, 20, 10, OK_RGB(0, 0, 0), OK_RGB(200, 100, 50));
    CHECK(px_at(&s, 0, 5) == 0x000000);
    CHECK(rgb_eq(px_at(&s, 19, 5), OK_RGB(200, 100, 50)));
    ok_surface_gradient_v(&s, 0, 0, 20, 10, OK_RGB(10, 20, 30), OK_RGB(110, 120, 130));
    CHECK(px_at(&s, 0, 0) == 0x0a141e);
    CHECK(px_at(&s, 0, 9) == 0x6e7882);
    {
        OkSurface s2;
        OkPixel buf2[21 * 2];
        ok_surface_init(&s2, 21, 2, buf2);
        ok_surface_gradient_h3(&s2, 0, 0, 21, 2, OK_RGB(0, 0, 0), OK_RGB(100, 0, 0), 0.5f, OK_RGB(200, 0, 0));
        CHECK(px_at(&s2, 0, 0) == 0x000000);
        CHECK(px_at(&s2, 10, 1) == 0x640000);
        CHECK(px_at(&s2, 20, 1) == 0xc80000);
    }
    ok_surface_frame(&s, 2, 2, 6, 4, OK_RGB(1, 2, 3));
    CHECK(px_at(&s, 2, 2) == 0x010203 && px_at(&s, 7, 5) == 0x010203);
    CHECK(px_at(&s, 3, 3) != 0x010203); /* interior untouched by frame */
    ok_surface_fill(&s, 0, 0, 20, 10, OK_RGB(0, 0, 0));
    ok_surface_fill_round(&s, 2, 2, 10, 10, 4, OK_RGB(9, 9, 9));
    CHECK(px_at(&s, 2, 2) == 0x000000);       /* rounded corner kept clear */
    CHECK(px_at(&s, 7, 7) == 0x090909);       /* center painted */
    ok_surface_fill(&s, 0, 0, 20, 10, OK_RGB(0, 0, 0));
    ok_surface_fill_circle(&s, 15, 5, 3, OK_RGB(7, 7, 7));
    CHECK(px_at(&s, 15, 5) == 0x070707 && px_at(&s, 12, 5) == 0x070707 && px_at(&s, 11, 5) == 0x000000);
    OkColor m = ok_color_mix(OK_RGB(0, 0, 0), OK_RGB(100, 200, 50), 0.5f);
    CHECK(m.r == 50 && m.g == 100 && m.b == 25 && m.a == 255);
    ok_surface_fill_round(&s, 2, 2, 3, 3, 10, OK_RGB(4, 4, 4));
    CHECK(px_at(&s, 2, 2) == 0x040404);       /* radius larger than box falls back to rect */
}

static void test_layout(void) {
    OkWidget w[3];
    memset(w, 0, sizeof(w));
    OkWidget *v[3] = { &w[0], &w[1], &w[2] };
    w[0].rect.h = 30;
    w[1].rect.h = 0;
    w[2].rect.h = 30;
    ok_layout_vbox((OkRect){ 0, 0, 300, 200 }, 10, 5, v, 3);
    CHECK(w[0].rect.x == 10 && w[0].rect.y == 10 && w[0].rect.w == 280 && w[0].rect.h == 30);
    CHECK(w[1].rect.y == 45 && w[1].rect.h == 110);
    CHECK(w[2].rect.y == 160 && w[2].rect.h == 30);
    CHECK(w[2].rect.y + w[2].rect.h == 190);

    memset(w, 0, sizeof(w));
    w[0].rect.w = 80;
    w[1].rect.w = 0;
    w[2].rect.w = 60;
    ok_layout_hbox((OkRect){ 0, 0, 300, 100 }, 10, 10, v, 3);
    CHECK(w[0].rect.x == 10 && w[0].rect.w == 80 && w[0].rect.h == 80);
    CHECK(w[1].rect.x == 100 && w[1].rect.w == 120);
    CHECK(w[2].rect.x == 230 && w[2].rect.w == 60);
    CHECK(w[2].rect.x + w[2].rect.w == 290);

    /* remainder is spread across flexible widgets instead of lost */
    memset(w, 0, sizeof(w));
    w[0].rect.h = 0;
    w[1].rect.h = 0;
    ok_layout_vbox((OkRect){ 0, 0, 50, 55 }, 0, 0, v, 2);
    CHECK(w[0].rect.h == 28 && w[1].rect.h == 27 && w[1].rect.y == 28);
    CHECK(w[1].rect.y + w[1].rect.h == 55);
}

/* --------------------------- widget events --------------------------- */
static int g_click, g_toggle, g_change, g_last_id;

static void on_btn(OkWidget *w) { g_click++; g_last_id = w->id; }
static void on_tog(OkWidget *w) { g_toggle++; g_last_id = w->id; }
static void on_val(OkWidget *w) { g_change++; g_last_id = w->id; (void)w; }
static void custom_draw(OkWidget *w, OkUiContext *ctx, OkSurface *s) {
    ok_surface_fill(s, w->rect.x + 40, w->rect.y + 20, 60, 40, OK_RGB(1, 2, 3));
    (void)ctx;
}

static void test_widgets(void) {
    OkPixel buf[400 * 300];
    OkUiContext ui;
    ok_ui_init_theme(&ui, NULL, ok_theme_default());
    ok_surface_init(&ui.surface, 400, 300, buf);
    ui.width = 400; ui.height = 300;

    OkWidget *panel = ok_ui_add_widget(&ui, OK_WIDGET_PANEL, (OkRect){ 0, 0, 400, 300 });
    CHECK(panel != NULL && !panel->interactive && !panel->focusable);
    OkWidget *btn = ok_ui_add_widget(&ui, OK_WIDGET_BUTTON, (OkRect){ 10, 10, 100, 30 });
    OkWidget *disabled = ok_ui_add_widget(&ui, OK_WIDGET_BUTTON, (OkRect){ 10, 50, 100, 30 });
    disabled->enabled = 0;
    OkWidget *entry = ok_ui_add_widget(&ui, OK_WIDGET_ENTRY, (OkRect){ 10, 90, 160, 28 });
    OkWidget *cb = ok_ui_add_widget(&ui, OK_WIDGET_CHECKBOX, (OkRect){ 10, 130, 150, 24 });
    OkWidget *r1 = ok_ui_add_widget(&ui, OK_WIDGET_RADIO, (OkRect){ 10, 160, 120, 24 });
    OkWidget *r2 = ok_ui_add_widget(&ui, OK_WIDGET_RADIO, (OkRect){ 10, 190, 120, 24 });
    OkWidget *r3 = ok_ui_add_widget(&ui, OK_WIDGET_RADIO, (OkRect){ 10, 220, 120, 24 });
    OkWidget *sw = ok_ui_add_widget(&ui, OK_WIDGET_SWITCH, (OkRect){ 200, 10, 140, 26 });
    OkWidget *slider = ok_ui_add_widget(&ui, OK_WIDGET_SLIDER, (OkRect){ 200, 60, 160, 28 });
    OkWidget *progress = ok_ui_add_widget(&ui, OK_WIDGET_PROGRESS, (OkRect){ 200, 110, 160, 18 });
    CHECK(btn && disabled && entry && cb && r1 && r2 && r3 && sw && slider && progress);
    CHECK(!progress->interactive && btn->interactive && entry->interactive && cb->interactive);
    CHECK(btn->focusable && !panel->focusable && !progress->focusable);

    ok_ui_set_text(btn, "OK");
    ok_ui_set_text(cb, "启用");
    ok_ui_set_text(sw, "开关");
    btn->on_click = on_btn;
    disabled->on_click = on_btn;
    cb->on_toggle = on_tog; cb->on_click = on_btn;
    r1->group = 1; r2->group = 1; r3->group = 2;
    r1->on_toggle = on_tog; r2->on_toggle = on_tog; r3->on_toggle = on_tog;
    sw->on_toggle = on_tog;

    /* button click + press/release mismatch + disabled */
    g_click = g_toggle = g_change = 0;
    ok_ui_pointer_down(&ui, 30, 20);
    CHECK(btn->pressed == 1 && ui.pressed_widget == btn && ui.focused == btn);
    ok_ui_pointer_up(&ui, 30, 20);
    CHECK(g_click == 1 && btn->pressed == 0 && g_last_id == btn->id);
    ok_ui_pointer_down(&ui, 30, 20);
    ok_ui_pointer_up(&ui, 300, 250);
    CHECK(g_click == 1);
    ok_ui_pointer_down(&ui, 30, 60);
    ok_ui_pointer_up(&ui, 30, 60);
    CHECK(g_click == 1); /* disabled button ignored */
    CHECK(ui.focused == btn); /* disabled widget cannot grab focus */

    /* entry: focus + typing + UTF-8 + backspace */
    ok_ui_pointer_down(&ui, 30, 100);
    ok_ui_pointer_up(&ui, 30, 100);
    CHECK(ui.focused == entry);
    ok_ui_key_char(&ui, 'a');
    ok_ui_key_char(&ui, 'b');
    CHECK(strcmp(entry->text, "ab") == 0 && entry->text_len == 2);
    ok_ui_key_char(&ui, 0x4E2D);
    CHECK(entry->text_len == 5 && (unsigned char)entry->text[2] == 0xE4 &&
          (unsigned char)entry->text[4] == 0xAD);
    ok_ui_set_text(entry, "ab");
    ok_ui_key_backspace(&ui);
    CHECK(strcmp(entry->text, "a") == 0 && entry->text_len == 1);

    /* checkbox / switch toggle and callbacks */
    ok_ui_pointer_down(&ui, 20, 140);
    ok_ui_pointer_up(&ui, 20, 140);
    CHECK(cb->checked == 1 && g_toggle == 1 && g_click == 2);
    ok_ui_pointer_down(&ui, 20, 140);
    ok_ui_pointer_up(&ui, 20, 140);
    CHECK(cb->checked == 0 && g_toggle == 2 && g_click == 3);
    ok_ui_set_checked(cb, 1);
    CHECK(cb->checked == 1);
    ok_ui_pointer_down(&ui, 210, 20);
    ok_ui_pointer_up(&ui, 210, 20);
    CHECK(sw->checked == 1 && g_toggle == 3);
    ok_ui_pointer_down(&ui, 210, 20);
    ok_ui_pointer_up(&ui, 210, 20);
    CHECK(sw->checked == 0 && g_toggle == 4);

    /* radio groups are mutually exclusive inside a group only */
    ok_ui_pointer_down(&ui, 20, 170);
    ok_ui_pointer_up(&ui, 20, 170);
    CHECK(r1->checked == 1 && r2->checked == 0);
    ok_ui_pointer_down(&ui, 20, 200);
    ok_ui_pointer_up(&ui, 20, 200);
    CHECK(r1->checked == 0 && r2->checked == 1);
    ok_ui_pointer_down(&ui, 20, 230);
    ok_ui_pointer_up(&ui, 20, 230);
    CHECK(r2->checked == 1 && r3->checked == 1);
    CHECK(g_toggle == 7);
    ok_ui_set_checked(r1, 1);
    CHECK(r1->checked == 1 && r2->checked == 0 && r3->checked == 1);

    /* slider: capture drag, step snapping, callback, outside release */
    slider->step = 10;
    slider->on_value_changed = on_val;
    g_change = 0;
    /* rect x=200,w=160 -> track x=206..354, usable thumb travel = 148 */
    ok_ui_pointer_down(&ui, 280, 74);
    CHECK(ui.capture == slider && slider->pressed == 1);
    CHECK_NEAR(slider->value, 50.0, 0.001);
    ok_ui_pointer_motion(&ui, 500, 74); /* outside on purpose, capture keeps tracking */
    CHECK(ui.capture == slider && slider->value == 100.0);
    int changes = g_change;
    CHECK(changes >= 1 && g_last_id == slider->id);
    ok_ui_pointer_up(&ui, 500, 74);
    CHECK(ui.capture == NULL && slider->pressed == 0);
    ok_ui_pointer_motion(&ui, 500, 74); /* no more tracking after release */
    CHECK(slider->value == 100.0);
    ok_ui_set_value(slider, 37);
    CHECK(slider->value == 37.0);
    ok_ui_set_value(slider, 999);
    CHECK(slider->value == 100.0);
    ok_ui_set_value(slider, -5);
    CHECK(slider->value == 0.0);
    ok_ui_pointer_down(&ui, 206, 74); /* left edge -> 0 */
    ok_ui_pointer_up(&ui, 206, 74);
    CHECK(slider->value == 0.0);
    /* click inside at 1/4 snaps to 20 (travel x=354-206=148 -> 37 -> 36.5 -> step 40?) */
    ok_ui_pointer_down(&ui, 243, 74);
    ok_ui_pointer_up(&ui, 243, 74);
    CHECK(fabs(slider->value - 30.0) < 0.001 || fabs(slider->value - 20.0) < 0.001);
    (void)progress;

    /* focus traversal: skips disabled/invisible/non-focusable */
    OkUiContext ui2;
    ok_ui_init_theme(&ui2, NULL, NULL);
    OkWidget *b1 = ok_ui_add_widget(&ui2, OK_WIDGET_BUTTON, (OkRect){ 0, 0, 10, 10 });
    OkWidget *b2 = ok_ui_add_widget(&ui2, OK_WIDGET_BUTTON, (OkRect){ 0, 20, 10, 10 });
    b2->enabled = 0;
    OkWidget *b3 = ok_ui_add_widget(&ui2, OK_WIDGET_BUTTON, (OkRect){ 0, 40, 10, 10 });
    OkWidget *b4 = ok_ui_add_widget(&ui2, OK_WIDGET_BUTTON, (OkRect){ 0, 60, 10, 10 });
    b4->visible = 0;
    ok_ui_add_widget(&ui2, OK_WIDGET_LABEL, (OkRect){ 0, 80, 10, 10 });
    ok_ui_key_tab(&ui2, 0);
    CHECK(ui2.focused == b1);
    ok_ui_key_tab(&ui2, 0);
    CHECK(ui2.focused == b3);
    ok_ui_key_tab(&ui2, 0);
    CHECK(ui2.focused == b1);
    ok_ui_key_tab(&ui2, 1);
    CHECK(ui2.focused == b3);
    ok_ui_key_tab(&ui2, 1);
    CHECK(ui2.focused == b1);

    /* Enter/Space equivalent: key_activate on focused button */
    g_click = 0;
    b1->on_click = on_btn;
    ok_ui_key_activate(&ui2);
    CHECK(g_click == 1 && g_last_id == b1->id);
    b1->enabled = 0;
    ok_ui_key_activate(&ui2);
    CHECK(g_click == 1);

    /* focus set by clicking on b3; activating a radio via keyboard checks it */
    OkUiContext ui3;
    ok_ui_init_theme(&ui3, NULL, NULL);
    OkWidget *ra = ok_ui_add_widget(&ui3, OK_WIDGET_RADIO, (OkRect){ 0, 0, 50, 20 });
    OkWidget *rb = ok_ui_add_widget(&ui3, OK_WIDGET_RADIO, (OkRect){ 0, 30, 50, 20 });
    ra->group = 5; rb->group = 5;
    ok_ui_pointer_down(&ui3, 5, 5);
    ok_ui_pointer_up(&ui3, 5, 5);
    CHECK(ui3.focused == ra && ra->checked == 1);
    ok_ui_pointer_down(&ui3, 5, 35);
    ok_ui_pointer_up(&ui3, 5, 35);
    CHECK(ui3.focused == rb && rb->checked == 1 && ra->checked == 0);
    ok_ui_key_activate(&ui3);
    CHECK(rb->checked == 1 && ra->checked == 0);
}

static int g_select, g_activate_count, g_select_id;

static void on_select_cb(OkWidget *w) { g_select++; g_select_id = w->id; }
static void on_activate_cb(OkWidget *w) { g_activate_count++; g_select_id = w->id; (void)w; }

static void test_stage2_widgets(void) {
    OkPixel buf[500 * 400];
    OkUiContext ui;
    ok_ui_init_theme(&ui, NULL, ok_theme_default());
    ok_surface_init(&ui.surface, 500, 400, buf);
    ui.width = 500; ui.height = 400;

    OkWidget *frame = ok_ui_add_widget(&ui, OK_WIDGET_FRAME, (OkRect){ 0, 0, 200, 60 });
    ok_ui_set_text(frame, "分组");
    OkWidget *sep = ok_ui_add_widget(&ui, OK_WIDGET_SEPARATOR, (OkRect){ 0, 70, 200, 4 });
    OkWidget *vsep = ok_ui_add_widget(&ui, OK_WIDGET_SEPARATOR, (OkRect){ 210, 0, 4, 60 });
    vsep->vertical = 1;
    CHECK(frame && sep && vsep);
    CHECK(!frame->interactive && !frame->focusable && !sep->interactive && !vsep->interactive);

    /* notebook tab switching */
    const char *tabs[] = { "常规", "高级", "关于" };
    OkWidget *nb = ok_ui_add_widget(&ui, OK_WIDGET_NOTEBOOK, (OkRect){ 10, 130, 220, 120 });
    ok_ui_set_options(nb, tabs, 3);
    nb->on_select = on_select_cb;
    CHECK(nb->option_count == 3 && nb->active == 0 && nb->interactive && nb->focusable);
    g_select = 0;
    ok_ui_pointer_down(&ui, 84, 140);
    ok_ui_pointer_up(&ui, 84, 140);
    CHECK(nb->active == 1 && g_select == 1 && g_select_id == nb->id);
    ok_ui_pointer_down(&ui, 20, 140); /* first 64px tab */
    ok_ui_pointer_up(&ui, 20, 140);
    CHECK(nb->active == 0 && g_select == 2);
    ok_ui_pointer_up(&ui, 20, 140); /* no pressed widget now */
    CHECK(g_select == 2);
    ok_ui_set_active(nb, 99);
    CHECK(nb->active == 2);
    ok_ui_set_active(nb, -5);
    CHECK(nb->active == 0);

    /* list selection, hover and wheel scrolling */
    const char *rows[] = { "r0", "r1", "r2", "r3", "r4", "r5", "r6", "r7", "r8", "r9" };
    OkWidget *list = ok_ui_add_widget(&ui, OK_WIDGET_LIST, (OkRect){ 250, 20, 200, 120 });
    ok_ui_set_text(list, "文件");
    ok_ui_set_options(list, rows, 10);
    list->on_select = on_select_cb;
    CHECK(list->interactive && list->focusable && list->option_count == 10 && list->selected == -1);
    g_select = 0;
    ok_ui_pointer_motion(&ui, 260, 52);
    CHECK(list->hover_index == 0);
    ok_ui_pointer_down(&ui, 260, 52);
    ok_ui_pointer_up(&ui, 260, 52);
    CHECK(list->selected == 0 && g_select == 1 && g_select_id == list->id);
    ok_ui_pointer_down(&ui, 260, 74);
    ok_ui_pointer_up(&ui, 260, 74);
    CHECK(list->selected == 1 && g_select == 2);
    CHECK(ok_ui_wheel(&ui, 260, 60, 3) == 1);
    CHECK(list->scroll == 3);
    CHECK(ok_ui_wheel(&ui, 260, 60, 100) == 1);
    CHECK(list->scroll == 6); /* 10 rows - 4 visible rows */
    CHECK(ok_ui_wheel(&ui, 260, 60, -2) == 1 && list->scroll == 4);
    ok_ui_pointer_motion(&ui, 260, 52); /* top visible row is now row 4 */
    CHECK(list->hover_index == 4);
    ok_ui_pointer_down(&ui, 260, 52);
    ok_ui_pointer_up(&ui, 260, 52);
    CHECK(list->selected == 4 && g_select == 3);
    CHECK(ok_ui_wheel(&ui, 5, 5, 1) == 0); /* outside list ignored */
    ok_ui_set_selected(list, 99);
    CHECK(list->selected == 9);

    /* combo popup open, hover, choose, dismiss */
    const char *opts[] = { "红旗经典", "经典蓝", "高对比" };
    OkWidget *combo = ok_ui_add_widget(&ui, OK_WIDGET_COMBO, (OkRect){ 250, 200, 160, 26 });
    ok_ui_set_options(combo, opts, 3);
    combo->on_select = on_select_cb;
    CHECK(combo->interactive && combo->focusable && combo->option_count == 3 && combo->active == 0);
    g_select = 0;
    ok_ui_pointer_down(&ui, 260, 210);
    CHECK(ok_ui_popup_open(&ui) && ui.popup == combo && ui.pressed_widget == NULL);
    ok_ui_pointer_up(&ui, 260, 210);
    CHECK(ok_ui_popup_open(&ui)); /* releasing on combo does not close/select */
    /* popup is below rect (y=226); second row spans y=248..269 */
    ok_ui_pointer_motion(&ui, 260, 250);
    CHECK(combo->hover_index == 1);
    ok_ui_wheel(&ui, 260, 250, 1);
    CHECK(combo->hover_index == 2);
    ok_ui_pointer_down(&ui, 260, 250); /* y=250 is row index 1 regardless of hover */
    CHECK(!ok_ui_popup_open(&ui));
    CHECK(combo->active == 1 && combo->selected == 1 && g_select == 1 && g_select_id == combo->id);
    ok_ui_pointer_up(&ui, 260, 250);
    CHECK(g_select == 1);
    /* clicking outside dismisses and swallows the click */
    ok_ui_pointer_down(&ui, 260, 210);
    CHECK(ok_ui_popup_open(&ui));
    ok_ui_pointer_down(&ui, 450, 350);
    CHECK(!ok_ui_popup_open(&ui) && ui.pressed_widget == NULL);
    ok_ui_pointer_up(&ui, 450, 350);
    CHECK(ui.focused == combo);
    ok_ui_pointer_down(&ui, 260, 210);
    CHECK(ok_ui_popup_open(&ui));
    ok_ui_close_popup(&ui);
    CHECK(!ok_ui_popup_open(&ui));

    /* entry activate via Enter-equivalent */
    OkWidget *entry = ok_ui_add_widget(&ui, OK_WIDGET_ENTRY, (OkRect){ 10, 270, 150, 26 });
    entry->on_activate = on_activate_cb;
    ok_ui_pointer_down(&ui, 20, 280);
    ok_ui_pointer_up(&ui, 20, 280);
    CHECK(ui.focused == entry);
    g_activate_count = 0;
    ok_ui_key_activate(&ui);
    CHECK(g_activate_count == 1 && g_select_id == entry->id);

    /* option clamping */
    const char *many[20];
    char manybuf[20][8];
    for (int i = 0; i < 20; i++) { snprintf(manybuf[i], 8, "o%d", i); many[i] = manybuf[i]; }
    ok_ui_set_options(list, many, 20);
    CHECK(list->option_count == 16);
    ok_ui_set_selected(list, 99);
    CHECK(list->selected == 15);
    ok_ui_set_options(combo, NULL, 0);
    CHECK(combo->option_count == 0 && combo->active == 0);

    /* popup + stage-2 render smoke */
    ok_ui_set_options(combo, opts, 3);
    combo->active = 1; combo->selected = 1;
    ok_ui_pointer_down(&ui, 260, 210);
    CHECK(ok_ui_popup_open(&ui));
    ok_ui_render(&ui);
    CHECK(rgb_eq(px_at(&ui.surface, 250, 226), ok_theme_default()->panel_border));
    CHECK(rgb_eq(px_at(&ui.surface, 252, 258), ok_theme_default()->selection_bg)); /* active row 1 inside popup */
    CHECK(rgb_eq(px_at(&ui.surface, 252, 236), ok_theme_default()->input_bg)); /* row 0 stays white */
    /* dismiss and render stage-2 widgets without popup */
    ok_ui_close_popup(&ui);
    ok_ui_render(&ui);
    CHECK(1);
}

static void test_render(void) {
    OkPixel buf[400 * 300];
    OkUiContext ui;
    ok_ui_init_theme(&ui, NULL, ok_theme_default());
    ok_surface_init(&ui.surface, 400, 300, buf);
    ui.width = 400; ui.height = 300;

    OkWidget *panel = ok_ui_add_widget(&ui, OK_WIDGET_PANEL, (OkRect){ 0, 0, 400, 300 });
    (void)panel;
    ok_ui_add_widget(&ui, OK_WIDGET_LABEL, (OkRect){ 20, 10, 120, 24 });
    OkWidget *btn = ok_ui_add_widget(&ui, OK_WIDGET_BUTTON, (OkRect){ 20, 40, 100, 28 });
    btn->hovered = 1;
    OkWidget *entry = ok_ui_add_widget(&ui, OK_WIDGET_ENTRY, (OkRect){ 20, 80, 150, 26 });
    entry->focused = 1; ui.focused = entry;
    OkWidget *cb = ok_ui_add_widget(&ui, OK_WIDGET_CHECKBOX, (OkRect){ 20, 120, 150, 24 });
    cb->checked = 1;
    OkWidget *rd = ok_ui_add_widget(&ui, OK_WIDGET_RADIO, (OkRect){ 20, 150, 150, 24 });
    rd->checked = 1;
    OkWidget *sw = ok_ui_add_widget(&ui, OK_WIDGET_SWITCH, (OkRect){ 20, 180, 150, 26 });
    sw->checked = 1;
    OkWidget *pr = ok_ui_add_widget(&ui, OK_WIDGET_PROGRESS, (OkRect){ 200, 40, 160, 18 });
    ok_ui_set_value(pr, 50);
    OkWidget *sl = ok_ui_add_widget(&ui, OK_WIDGET_SLIDER, (OkRect){ 200, 80, 160, 28 });
    ok_ui_set_value(sl, 50);
    sl->focused = 1;
    ok_ui_render(&ui);

    /* background from theme */
    CHECK(rgb_eq(px_at(&ui.surface, 390, 290), ok_theme_default()->window_bg));
    /* entry interior uses input_bg */
    CHECK(rgb_eq(px_at(&ui.surface, 60, 93), ok_theme_default()->input_bg));
    /* hovered button uses hover border at its right edge */
    CHECK(rgb_eq(px_at(&ui.surface, 119, 54), ok_theme_default()->btn_hover_border));
    /* checked checkbox uses rf_deep inside the 13x13 box */
    int found_deep = 0;
    for (int y = 126; y < 140 && !found_deep; y++)
        for (int x = 20; x < 36; x++)
            if (rgb_eq(px_at(&ui.surface, x, y), ok_theme_default()->rf_deep)) { found_deep = 1; break; }
    CHECK(found_deep);
    /* progress fill uses the rf_mid -> rf_light gradient on the left half;
       right half remains the empty status track */
    CHECK(rgb_eq(px_at(&ui.surface, 202, 49), ok_theme_default()->rf_mid));
    CHECK(rgb_eq(px_at(&ui.surface, 350, 49), ok_theme_default()->status_bg));

    /* disabling a button draws disabled text/bg instead of crash */
    btn->enabled = 0;
    ok_ui_render(&ui);
    CHECK(rgb_eq(px_at(&ui.surface, 60, 54), ok_theme_default()->btn_disabled_bg));

    /* live theme switch changes canvas */
    ok_ui_set_theme(&ui, ok_theme_by_name("classic-blue"));
    ok_ui_render(&ui);
    CHECK(rgb_eq(px_at(&ui.surface, 390, 290), ok_theme_by_name("classic-blue")->window_bg));
    CHECK(strcmp(ui.theme->name, "classic-blue") == 0);

    /* custom draw callback takes precedence and sees the surface */
    OkUiContext ui4;
    ok_ui_init_theme(&ui4, NULL, NULL);
    ok_surface_init(&ui4.surface, 140, 80, buf);
    OkWidget *custom = ok_ui_add_widget(&ui4, OK_WIDGET_BUTTON, (OkRect){ 0, 0, 140, 80 });
    custom->draw = custom_draw;
    ok_ui_render(&ui4);
    CHECK(rgb_eq(px_at(&ui4.surface, 70, 40), OK_RGB(1, 2, 3)));

    /* theme NULL + NULL assets: old legacy path must not crash */
    OkUiContext legacy;
    ok_ui_init(&legacy, NULL, NULL);
    ok_surface_init(&legacy.surface, 140, 80, buf);
    ok_ui_add_widget(&legacy, OK_WIDGET_BUTTON, (OkRect){ 10, 10, 100, 30 });
    ok_ui_add_widget(&legacy, OK_WIDGET_ENTRY, (OkRect){ 10, 50, 120, 24 });
    ok_ui_render(&legacy);
    CHECK(px_at(&legacy.surface, 5, 5) == 0x262a31);
}

static void test_font_null_safety(void) {
    CHECK(ok_font_px(NULL) == 0);
    CHECK(ok_font_text_width(NULL, "abc") == 0);
    OkFont *f = NULL;
    ok_font_free(f);
    ok_font_draw_text(NULL, NULL, 0, 0, "abc", OK_RGB(255, 255, 255));
    CHECK(1);
}

int main(void) {
    test_theme();
    test_rect_surface();
    test_layout();
    test_widgets();
    test_stage2_widgets();
    test_render();
    test_font_null_safety();
    if (g_fails) {
        printf("test_core: %d checks, %d FAILED\n", g_checks, g_fails);
        return 1;
    }
    printf("test_core: %d checks passed\n", g_checks);
    return 0;
}