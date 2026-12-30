#include <nnsys/fnd_heap.h>
#include "../game/main_shared.h"
#include <nnsys/g2d_load.h>
#include "game/sprite_palette.h"
#include "../game/ov000_story.h"

typedef unsigned short u16;
typedef unsigned int u32;

extern void func_020341fc(SpritePaletteLocation *proxy);
extern int func_0201bb80(int layer);
extern void func_0201bbac(SpritePalette *palette, int offset, int engine,
    SpritePaletteLocation *location, int size);
extern void func_02007244(void *p);

void func_ov000_021bf840(Portrait *portrait) {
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
    func_020341fc(&palette);
    func_0201bbac(portrait->colours, portrait->paletteOffset, func_0201bb80(portrait->layer), &palette,
        portrait->paletteSize);
    file = portrait->coloursFile;
    func_02007244(file);
    NNS_FndFreeToExpHeap(data_020956a4.unk2c, file);
    portrait->coloursFile = 0;
}
