#ifndef OKUIKIT_INTERNAL_H
#define OKUIKIT_INTERNAL_H

#include "okuikit.h"

void ok__put_pixel(OkSurface *s, int x, int y, OkColor c);
void ok__font_draw_clipped(OkSurface *s, OkFont *f, int x, int baseline,
                           const char *utf8, OkColor color,
                           int cx, int cy, int cw, int ch);
uint32_t ok__rgb32(OkColor c);

#endif