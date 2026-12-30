#include "game/ov000_story.h"

typedef unsigned short u16;
typedef unsigned int u32;

typedef struct CellAnimation CellAnimation;
typedef struct SpritePalette SpritePalette;

extern void func_ov000_021c1af0(Portrait *portrait);
extern void Ov000_SetPortraitPosition(Portrait *portrait, int x, int y);

int func_ov000_021c29d0(void) {
    Portrait *portrait = data_ov000_0225d094;
    int i;

    for (i = 0; i < 2; i++) {
        if (portrait[i].coloursFile != 0) {
            return 0;
        }
    }
    for (i = 0; i < 2; portrait++, i++) {
        if (portrait->loaded[0] != 0) {
            func_ov000_021c1894(portrait);
        }
        func_ov000_021c1af0(portrait);
        portrait->pictureOffset = 0x1880 + i * 0xf000;
        portrait->paletteOffset = (i + 4) << 9;
        portrait->extendedPalette = 1;
        portrait->layer = 9;
        portrait->priority = 2;
        Ov000_SetPortraitPosition(portrait, (i ? -256 : 256) << 12, 0);
        portrait->separateColours = 1;
    }
    return 1;
}
