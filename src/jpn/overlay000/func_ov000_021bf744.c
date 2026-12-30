#include <nnsys/fnd_heap.h>
#include "../game/main_shared.h"
#include <nnsys/g2d_load.h>
#include "game/sprite_palette.h"
#include "../game/ov000_story.h"

typedef unsigned short u16;
typedef unsigned int u32;

extern void func_020341bc(SpritePaletteLocation *proxy);
extern int func_0201bb38(int layer);
extern void func_0201bb64(SpritePalette *palette, int offset, int engine,
    SpritePaletteLocation *location, int size);
extern void func_02007214(void *p);

void func_ov000_021bf744(Portrait *portrait) {
    int image[9];
    SpritePaletteLocation palette;
    void *file;

    if (!portrait->separateColours) {
        return;
    }
    if (portrait->coloursFile == 0) {
        return;
    }
    NNS_G2dInitImageProxy(image);
    func_020341bc(&palette);
    func_0201bb64(portrait->colours, portrait->paletteOffset, func_0201bb38(portrait->layer), &palette,
        portrait->paletteSize);
    file = portrait->coloursFile;
    func_02007214(file);
    NNS_FndFreeToExpHeap(data_02095644.unk2c, file);
    portrait->coloursFile = 0;
}
