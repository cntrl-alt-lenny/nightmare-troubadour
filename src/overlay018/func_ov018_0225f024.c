#include "game/sprite_load.h"
#include <nnsys/g2d_load.h>
#include <nnsys/fnd_heap.h>
#include "game/library_objects.h"
#include "game/main_shared.h"
#include "game/ov018_shared.h"
#include "game/picture_data.h"
#include "game/sprite_palette.h"

extern void func_02036278(SpritePaletteLocation *proxy);
extern CellAnimation *func_0201bfd4(int arg0);
extern void func_0201bd54(SpritePalette *palette, int offset, int engine,
    SpritePaletteLocation *location, int size);
extern void func_02007320(void *p);

void func_ov018_0225f024(AnimationBank **bank, CellBank **cellBank, CellAnimation **animations, int imageOffset,
    int paletteOffset, int engine, SpriteFiles *names, int format)
{
    PictureData *picture;
    SpritePalette *palette;
    Ov018ImageProxy *image;
    SpritePaletteLocation *proxy;
    void *file;
    int i;
    Ov018_022602c0 *state = &data_ov018_022602c0;
    int index = 0;

    switch (engine) {
    case 1:
        break;
    case 2:
        index = 1;
        break;
    }
    image = &state->unk0[index];
    proxy = &state->unk6c[index];
    NNS_G2dInitImageProxy(image->unk0);
    func_02036278(proxy);
    func_0201bf60(cellBank, names->cells);
    func_0201befc(bank, names->animations);
    for (i = 0; i < (*bank)->count; i++) {
        animations[i] = func_0201bfd4(1);
        NNS_G2dInitCellAnimation(animations[i], NNS_G2dGetAnimSequenceByIdx(*bank, (unsigned short)i), *cellBank);
    }
    file = func_0201be98((void **)&picture, names->picture);
    NNS_G2dLoadImage1DMapping(picture, imageOffset, engine, image->unk0);
    func_02007320(file);
    NNS_FndFreeToExpHeap(data_02096f64.unk2c, file);
    file = func_0201be34((void **)&palette, names->palette);
    palette->extended = format;
    func_0201bd54(palette, paletteOffset, engine, proxy, palette->unk08);
    func_02007320(file);
    NNS_FndFreeToExpHeap(data_02096f64.unk2c, file);
}
