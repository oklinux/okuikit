#include "internal.h"

void ok_layout_vbox(OkRect area, int padding, int gap, OkWidget **widgets, int count) {
    if (!widgets || count <= 0) return;
    OkRect inner = ok_rect_inset(area, padding);
    int fixed = 0, flex = 0;
    for (int i = 0; i < count; i++) {
        if (!widgets[i]) continue;
        if (widgets[i]->rect.h > 0) fixed += widgets[i]->rect.h;
        else flex++;
    }
    int gaps = gap * (count - 1);
    int remain = inner.h - fixed - gaps;
    int flex_h = flex > 0 ? remain / flex : 0;
    if (flex_h < 0) flex_h = 0;
    int extra = flex > 0 ? remain - flex_h * flex : 0;
    int y = inner.y;
    for (int i = 0; i < count; i++) {
        OkWidget *w = widgets[i];
        if (!w) continue;
        int h = w->rect.h > 0 ? w->rect.h : flex_h;
        if (w->rect.h == 0 && extra > 0) { h++; extra--; }
        w->rect = (OkRect){ inner.x, y, inner.w, h };
        y += h + gap;
    }
}

void ok_layout_hbox(OkRect area, int padding, int gap, OkWidget **widgets, int count) {
    if (!widgets || count <= 0) return;
    OkRect inner = ok_rect_inset(area, padding);
    int fixed = 0, flex = 0;
    for (int i = 0; i < count; i++) {
        if (!widgets[i]) continue;
        if (widgets[i]->rect.w > 0) fixed += widgets[i]->rect.w;
        else flex++;
    }
    int gaps = gap * (count - 1);
    int remain = inner.w - fixed - gaps;
    int flex_w = flex > 0 ? remain / flex : 0;
    if (flex_w < 0) flex_w = 0;
    int extra = flex > 0 ? remain - flex_w * flex : 0;
    int x = inner.x;
    for (int i = 0; i < count; i++) {
        OkWidget *w = widgets[i];
        if (!w) continue;
        int ww = w->rect.w > 0 ? w->rect.w : flex_w;
        if (w->rect.w == 0 && extra > 0) { ww++; extra--; }
        w->rect = (OkRect){ x, inner.y, ww, inner.h };
        x += ww + gap;
    }
}