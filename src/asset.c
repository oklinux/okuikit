#include "internal.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>

typedef struct OkAssetEntry {
    char name[32];
    uint32_t x, y, w, h;
    int32_t sl, st, sr, sb;
    int32_t pl, pt, pr, pb;
    uint32_t flags;
} OkAssetEntry;

struct OkAssetPack {
    int w, h, count;
    OkAssetEntry *entries;
    uint8_t *atlas; /* RGBA8 */
};

static const OkAssetEntry *find_entry(const OkAssetPack *p, const char *name) {
    if (!p) return NULL;
    for (int i = 0; i < p->count; i++)
        if (strcmp(p->entries[i].name, name) == 0) return &p->entries[i];
    return NULL;
}

OkAssetPack *ok_asset_pack_load(const char *path) {
    FILE *f = fopen(path, "rb");
    if (!f) { perror(path); return NULL; }
    char magic[4];
    uint32_t ver, w, h, count;
    if (fread(magic, 1, 4, f) != 4 || memcmp(magic, "OKUI", 4) != 0 ||
        fread(&ver, 4, 1, f) != 1 || ver != 1 ||
        fread(&w, 4, 1, f) != 1 || fread(&h, 4, 1, f) != 1 ||
        fread(&count, 4, 1, f) != 1) {
        fprintf(stderr, "bad okui pack: %s\n", path);
        fclose(f);
        return NULL;
    }
    OkAssetPack *p = calloc(1, sizeof(*p));
    if (!p) { fclose(f); return NULL; }
    p->w = (int)w;
    p->h = (int)h;
    p->count = (int)count;
    p->entries = calloc(count, sizeof(OkAssetEntry));
    if (!p->entries) goto fail;
    for (uint32_t i = 0; i < count; i++) {
        OkAssetEntry *e = &p->entries[i];
        if (fread(e->name, 1, 32, f) != 32) goto fail;
        e->name[31] = 0;
        uint32_t ints[4];
        int32_t margins[8];
        if (fread(ints, 4, 4, f) != 4 || fread(margins, 4, 8, f) != 8 ||
            fread(&e->flags, 4, 1, f) != 1) goto fail;
        e->x = ints[0]; e->y = ints[1]; e->w = ints[2]; e->h = ints[3];
        e->sl = margins[0]; e->st = margins[1]; e->sr = margins[2]; e->sb = margins[3];
        e->pl = margins[4]; e->pt = margins[5]; e->pr = margins[6]; e->pb = margins[7];
    }
    size_t n = (size_t)w * h * 4;
    p->atlas = malloc(n);
    if (!p->atlas || fread(p->atlas, 1, n, f) != n) goto fail;
    fclose(f);
    return p;
fail:
    fprintf(stderr, "truncated okui pack: %s\n", path);
    fclose(f);
    ok_asset_pack_free(p);
    return NULL;
}

void ok_asset_pack_free(OkAssetPack *p) {
    if (!p) return;
    free(p->entries);
    free(p->atlas);
    free(p);
}

static void sample_bilinear(const OkAssetPack *p, float ux, float uy,
                            float *r, float *g, float *b, float *a) {
    if (ux < 0) ux = 0;
    if (uy < 0) uy = 0;
    if (ux > p->w - 1) ux = (float)(p->w - 1);
    if (uy > p->h - 1) uy = (float)(p->h - 1);
    int x0 = (int)floorf(ux), y0 = (int)floorf(uy);
    int x1 = x0 + 1 < p->w ? x0 + 1 : x0;
    int y1 = y0 + 1 < p->h ? y0 + 1 : y0;
    float fx = ux - x0, fy = uy - y0;
    const uint8_t *a0 = p->atlas + ((size_t)y0 * p->w + x0) * 4;
    const uint8_t *a1 = p->atlas + ((size_t)y0 * p->w + x1) * 4;
    const uint8_t *a2 = p->atlas + ((size_t)y1 * p->w + x0) * 4;
    const uint8_t *a3 = p->atlas + ((size_t)y1 * p->w + x1) * 4;
    float w00 = (1 - fx) * (1 - fy), w10 = fx * (1 - fy);
    float w01 = (1 - fx) * fy, w11 = fx * fy;
    float pr = a0[0] * a0[3] * w00 + a1[0] * a1[3] * w10 + a2[0] * a2[3] * w01 + a3[0] * a3[3] * w11;
    float pg = a0[1] * a0[3] * w00 + a1[1] * a1[3] * w10 + a2[1] * a2[3] * w01 + a3[1] * a3[3] * w11;
    float pb = a0[2] * a0[3] * w00 + a1[2] * a1[3] * w10 + a2[2] * a2[3] * w01 + a3[2] * a3[3] * w11;
    float pa = a0[3] * w00 + a1[3] * w10 + a2[3] * w01 + a3[3] * w11;
    if (pa > 0.001f) {
        *r = pr / pa / 255.0f;
        *g = pg / pa / 255.0f;
        *b = pb / pa / 255.0f;
    } else {
        *r = *g = *b = 0;
    }
    *a = pa / 255.0f;
}

static void blit_rect(OkSurface *s, const OkAssetPack *p,
                      int sx, int sy, int sw, int sh,
                      int dx, int dy, int dw, int dh, OkColor tint) {
    if (sw <= 0 || sh <= 0 || dw <= 0 || dh <= 0) return;
    for (int yy = 0; yy < dh; yy++) {
        int ty = dy + yy;
        if (ty < 0 || ty >= s->h) continue;
        float vf = (sh == dh) ? (float)sy + yy : (float)sy + (yy + 0.5f) * sh / dh - 0.5f;
        for (int xx = 0; xx < dw; xx++) {
            int tx = dx + xx;
            if (tx < 0 || tx >= s->w) continue;
            float r, g, b, a;
            if (sw == dw && sh == dh) {
                const uint8_t *c = p->atlas + ((size_t)(sy + yy) * p->w + (sx + xx)) * 4;
                r = c[0] / 255.0f;
                g = c[1] / 255.0f;
                b = c[2] / 255.0f;
                a = c[3] / 255.0f;
            } else {
                float uf = (sw == dw) ? (float)sx + xx : (float)sx + (xx + 0.5f) * sw / dw - 0.5f;
                sample_bilinear(p, uf, vf, &r, &g, &b, &a);
            }
            OkColor c = { (uint8_t)(r * 255 * tint.r / 255),
                          (uint8_t)(g * 255 * tint.g / 255),
                          (uint8_t)(b * 255 * tint.b / 255),
                          (uint8_t)(a * 255 * tint.a / 255) };
            ok__put_pixel(s, tx, ty, c);
        }
    }
}

void ok_asset_draw_9slice(OkSurface *s, OkAssetPack *pack, const char *name,
                          int dx, int dy, int dw, int dh, OkColor tint) {
    const OkAssetEntry *e = find_entry(pack, name);
    if (!e || dw <= 0 || dh <= 0) return;
    int sx = (int)e->x, sy = (int)e->y, sw = (int)e->w, sh = (int)e->h;
    if (!(e->flags & 1)) {
        blit_rect(s, pack, sx, sy, sw, sh, dx, dy, dw, dh, tint);
        return;
    }
    int l = e->sl, r = e->sr, t = e->st, b = e->sb;
    if (l + r >= sw || t + b >= sh || l + r > dw || t + b > dh) {
        blit_rect(s, pack, sx, sy, sw, sh, dx, dy, dw, dh, tint);
        return;
    }
    int cw = sw - l - r, ch = sh - t - b;
    blit_rect(s, pack, sx, sy, l, t, dx, dy, l, t, tint);
    blit_rect(s, pack, sx + sw - r, sy, r, t, dx + dw - r, dy, r, t, tint);
    blit_rect(s, pack, sx, sy + sh - b, l, b, dx, dy + dh - b, l, b, tint);
    blit_rect(s, pack, sx + sw - r, sy + sh - b, r, b, dx + dw - r, dy + dh - b, r, b, tint);
    blit_rect(s, pack, sx + l, sy, cw, t, dx + l, dy, dw - l - r, t, tint);
    blit_rect(s, pack, sx + l, sy + sh - b, cw, b, dx + l, dy + dh - b, dw - l - r, b, tint);
    blit_rect(s, pack, sx, sy + t, l, ch, dx, dy + t, l, dh - t - b, tint);
    blit_rect(s, pack, sx + sw - r, sy + t, r, ch, dx + dw - r, dy + t, r, dh - t - b, tint);
    blit_rect(s, pack, sx + l, sy + t, cw, ch, dx + l, dy + t, dw - l - r, dh - t - b, tint);
}