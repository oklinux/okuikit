#include "internal.h"

#include <ft2build.h>
#include FT_FREETYPE_H
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct OkGlyph {
    uint32_t cp;
    int w, h, left, top, advance;
    uint8_t *cov;
} OkGlyph;

struct OkFont {
    FT_Library lib;
    FT_Face face;
    int px;
    OkGlyph *glyphs;
    int count, capacity;
};

OkFont *ok_font_load(const char *path, int face_index, int px_size) {
    OkFont *f = calloc(1, sizeof(*f));
    if (!f) return NULL;
    if (FT_Init_FreeType(&f->lib) != 0) { free(f); return NULL; }
    if (FT_New_Face(f->lib, path, face_index, &f->face) != 0) {
        fprintf(stderr, "cannot open font: %s\n", path);
        FT_Done_FreeType(f->lib);
        free(f);
        return NULL;
    }
    FT_Select_Charmap(f->face, FT_ENCODING_UNICODE);
    FT_Set_Pixel_Sizes(f->face, 0, (FT_UInt)px_size);
    f->px = px_size;
    f->capacity = 512;
    f->glyphs = calloc((size_t)f->capacity, sizeof(OkGlyph));
    if (!f->glyphs) {
        FT_Done_Face(f->face);
        FT_Done_FreeType(f->lib);
        free(f);
        return NULL;
    }
    return f;
}

void ok_font_free(OkFont *f) {
    if (!f) return;
    for (int i = 0; i < f->count; i++) free(f->glyphs[i].cov);
    free(f->glyphs);
    FT_Done_Face(f->face);
    FT_Done_FreeType(f->lib);
    free(f);
}

int ok_font_px(OkFont *font) {
    return font ? font->px : 0;
}

static uint32_t utf8_next(const char **ps) {
    const unsigned char *s = (const unsigned char *)*ps;
    if (!*s) return 0;
    uint32_t cp;
    if (s[0] < 0x80) { cp = s[0]; *ps += 1; }
    else if ((s[0] & 0xE0) == 0xC0 && s[1]) {
        cp = ((uint32_t)(s[0] & 0x1F) << 6) | (s[1] & 0x3F);
        *ps += 2;
    } else if ((s[0] & 0xF0) == 0xE0 && s[1] && s[2]) {
        cp = ((uint32_t)(s[0] & 0x0F) << 12) | ((uint32_t)(s[1] & 0x3F) << 6) | (s[2] & 0x3F);
        *ps += 3;
    } else if ((s[0] & 0xF8) == 0xF0 && s[1] && s[2] && s[3]) {
        cp = ((uint32_t)(s[0] & 0x07) << 18) | ((uint32_t)(s[1] & 0x3F) << 12) |
             ((uint32_t)(s[2] & 0x3F) << 6) | (s[3] & 0x3F);
        *ps += 4;
    } else {
        cp = '?';
        *ps += 1;
    }
    return cp;
}

static OkGlyph *get_glyph(OkFont *f, uint32_t cp) {
    for (int i = 0; i < f->count; i++)
        if (f->glyphs[i].cp == cp) return &f->glyphs[i];
    if (f->count == f->capacity) {
        f->capacity *= 2;
        OkGlyph *ng = realloc(f->glyphs, (size_t)f->capacity * sizeof(OkGlyph));
        if (!ng) return &f->glyphs[f->count - 1]; /* last resort, shouldn't happen */
        f->glyphs = ng;
    }
    OkGlyph *g = &f->glyphs[f->count++];
    memset(g, 0, sizeof(*g));
    g->cp = cp;
    if (FT_Load_Char(f->face, cp, FT_LOAD_RENDER | FT_LOAD_TARGET_LIGHT) != 0) return g;
    FT_GlyphSlot slot = f->face->glyph;
    g->w = (int)slot->bitmap.width;
    g->h = (int)slot->bitmap.rows;
    g->left = slot->bitmap_left;
    g->top = slot->bitmap_top;
    g->advance = (int)(slot->advance.x >> 6);
    if (g->w > 0 && g->h > 0) {
        g->cov = malloc((size_t)g->w * g->h);
        if (g->cov) {
            for (int y = 0; y < g->h; y++)
                memcpy(g->cov + (size_t)y * g->w,
                       slot->bitmap.buffer + (size_t)y * slot->bitmap.pitch,
                       (size_t)g->w);
        }
    }
    return g;
}

int ok_font_text_width(OkFont *f, const char *utf8) {
    if (!f || !utf8) return 0;
    int w = 0;
    const char *p = utf8;
    while (*p) {
        uint32_t cp = utf8_next(&p);
        if (cp == '\n') continue;
        w += get_glyph(f, cp)->advance;
    }
    return w;
}

void ok__font_draw_clipped(OkSurface *s, OkFont *f, int x, int baseline,
                           const char *utf8, OkColor color,
                           int cx, int cy, int cw, int ch) {
    if (!f || !utf8) return;
    int cur_x = x, cur_y = baseline;
    const char *p = utf8;
    while (*p) {
        uint32_t cp = utf8_next(&p);
        if (cp == '\n') {
            cur_x = x;
            cur_y += f->px + 4;
            continue;
        }
        OkGlyph *g = get_glyph(f, cp);
        if (!g->cov) { cur_x += g->advance; continue; }
        int gx = cur_x + g->left;
        int gy = cur_y - g->top;
        for (int yy = 0; yy < g->h; yy++) {
            int py = gy + yy;
            if (py < cy || py >= cy + ch) continue;
            for (int xx = 0; xx < g->w; xx++) {
                int px = gx + xx;
                if (px < cx || px >= cx + cw) continue;
                uint8_t cov = g->cov[(size_t)yy * g->w + xx];
                if (!cov) continue;
                OkColor c = color;
                c.a = (uint8_t)((unsigned)color.a * cov / 255);
                ok__put_pixel(s, px, py, c);
            }
        }
        cur_x += g->advance;
    }
}

void ok_font_draw_text(OkSurface *s, OkFont *font, int x, int baseline_y,
                       const char *utf8, OkColor color) {
    if (!s) return;
    ok__font_draw_clipped(s, font, x, baseline_y, utf8, color, 0, 0, s->w, s->h);
}