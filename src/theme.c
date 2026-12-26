#include "internal.h"

#include <string.h>

/* Token values mirror ok-de's ui/common/okde.css and page styles. */
static const OkTheme g_okde_themes[] = {
    {
        "redflag-classic", "红旗 4.1 经典蓝",
        { 0x0d6fd9, 0x0161cf, 0x0b55b4, 0x014a9f },

        OK_HEX(0x0161cf), OK_HEX(0x337fd3), OK_HEX(0x5295df), OK_HEX(0xbfd8ec),
        OK_HEX(0xefeee9), OK_HEX(0xdedbd4), OK_HEX(0x8f8c84), OK_HEX(0x242424),
        OK_HEX(0xf4f3ef), OK_HEX(0x5e5c56),
        OK_HEX(0x1d5fa6), OK_HEX(0x4b8bd0), OK_HEX(0x74a8dc), OK_HEX(0x174d88), OK_HEX(0xffffff),
        OK_HEX(0xc0392b), OK_HEX(0x8e2a20),
        OK_HEX(0xffffff), OK_HEX(0x8d8a82), OK_HEX(0x666666), OK_HEX(0x1f4f86),
        OK_HEX(0xb9d4ee), OK_HEX(0xe8f1fb),
        OK_HEX(0xfaf9f5), OK_HEX(0xdedbd4), OK_HEX(0xffffff), OK_HEX(0xe6eef8), OK_HEX(0xcfd8e4),
        OK_HEX(0x8b887f), OK_HEX(0x6d9dcf), OK_HEX(0x222222), OK_HEX(0xe7e5df), OK_HEX(0x999999),
        OK_HEX(0xe3e0d8), OK_HEX(0xc4c0b6)
    },
    {
        "classic-blue", "经典蓝（简）",
        { 0x16749b, 0x0b5fa5, 0x0a5188, 0x08446f },

        OK_HEX(0x0b5fa5), OK_HEX(0x3f8fc4), OK_HEX(0x69a9d2), OK_HEX(0xcfe5f2),
        OK_HEX(0xefeee9), OK_HEX(0xdedbd4), OK_HEX(0x8f8c84), OK_HEX(0x242424),
        OK_HEX(0xf1f4f6), OK_HEX(0x5e5c56),
        OK_HEX(0x17647f), OK_HEX(0x3e95b1), OK_HEX(0x7dbfd2), OK_HEX(0x114b60), OK_HEX(0xffffff),
        OK_HEX(0xc0392b), OK_HEX(0x8e2a20),
        OK_HEX(0xffffff), OK_HEX(0x8d8a82), OK_HEX(0x666666), OK_HEX(0x1f4f86),
        OK_HEX(0xb9d4ee), OK_HEX(0xe8f1fb),
        OK_HEX(0xfaf9f5), OK_HEX(0xdedbd4), OK_HEX(0xffffff), OK_HEX(0xe6eef8), OK_HEX(0xcfd8e4),
        OK_HEX(0x8b887f), OK_HEX(0x6d9dcf), OK_HEX(0x222222), OK_HEX(0xe7e5df), OK_HEX(0x999999),
        OK_HEX(0xe3e0d8), OK_HEX(0xc4c0b6)
    }
};

int ok_theme_count(void) {
    return (int)(sizeof(g_okde_themes) / sizeof(g_okde_themes[0]));
}

const OkTheme *ok_theme_at(int index) {
    if (index < 0 || index >= ok_theme_count()) return NULL;
    return &g_okde_themes[index];
}

const OkTheme *ok_theme_by_name(const char *name) {
    if (!name) return NULL;
    for (int i = 0; i < ok_theme_count(); i++)
        if (strcmp(g_okde_themes[i].name, name) == 0) return &g_okde_themes[i];
    return NULL;
}

const OkTheme *ok_theme_default(void) {
    return &g_okde_themes[0]; /* redflag-classic */
}