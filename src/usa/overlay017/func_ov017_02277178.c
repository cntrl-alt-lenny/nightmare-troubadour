#include <nnsys/g2d_load.h>
#include <nnsys/fnd_heap.h>
#include "game/animation_bank.h"
#include "../game/library_objects.h"
#include "../game/main_shared.h"
#include "../game/ov017_shared.h"
#include "game/picture_data.h"
#include "../game/scene2d.h"
#include "game/sprite_palette.h"

extern const char data_ov017_022773e0[];
extern const char data_ov017_022773f8[];
extern const char data_ov017_02277410[];
extern const char data_ov017_02277428[];

extern void func_020341fc(SpritePaletteLocation *proxy);
extern void *func_0201bdb8(G2dCellBank **out, const char *path);
extern void *func_0201bd54(AnimationBank **out, const char *path);
extern CellAnimation *func_0201be2c(int arg0);
extern void *func_0201bcf0(void **out, const char *path);
extern void *func_0201bc8c(void **out, const char *path);
extern void func_0201bbac(SpritePalette *palette, int offset, int engine,
    SpritePaletteLocation *location, int size);
extern void func_02007244(void *p);

void func_ov017_02277178(AnimationBank **bank, CellBank **cellBank, CellAnimation **animations, int imageOffset,
    int paletteOffset, int engine)
{
    PictureData *picture;
    SpritePalette *palette;
    Ov017ImageProxy *image;
    SpritePaletteLocation *proxy;
    void *file;
    int i;
    Ov017_02260770 *state = &data_ov017_022774b0;
    int index = 0;

    switch (engine) {
    case 1:
        break;
    case 2:
        index = 1;
        break;
    }
    image = &state->unk0[index];
    proxy = &state->unk48[index];
    NNS_G2dInitImageProxy(image->unk0);
    func_020341fc(proxy);
    func_0201bdb8(cellBank, data_ov017_022773e0);
    func_0201bd54(bank, data_ov017_022773f8);
    for (i = 0; i < (*bank)->count; i++) {
        animations[i] = func_0201be2c(1);
        NNS_G2dInitCellAnimation(animations[i], NNS_G2dGetAnimSequenceByIdx(*bank, (unsigned short)i), *cellBank);
    }
    file = func_0201bcf0((void **)&picture, data_ov017_02277410);
    NNS_G2dLoadImage1DMapping(picture, imageOffset, engine, image->unk0);
    func_02007244(file);
    NNS_FndFreeToExpHeap(data_020956a4.unk2c, file);
    file = func_0201bc8c((void **)&palette, data_ov017_02277428);
    palette->extended = 1;
    func_0201bbac(palette, paletteOffset, engine, proxy, palette->unk08);
    func_02007244(file);
    NNS_FndFreeToExpHeap(data_020956a4.unk2c, file);
}
