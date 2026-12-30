#include <nnsys/g2d_load.h>
#include <nnsys/fnd_heap.h>
#include "game/animation_bank.h"
#include "../game/library_objects.h"
#include "../game/main_shared.h"
#include "../game/ov017_shared.h"
#include "game/picture_data.h"
#include "../game/scene2d.h"
#include "game/sprite_palette.h"

extern const char data_ov017_02275200[];
extern const char data_ov017_02275218[];
extern const char data_ov017_02275230[];
extern const char data_ov017_02275248[];

extern void func_020341bc(SpritePaletteLocation *proxy);
extern void *func_0201bd70(G2dCellBank **out, const char *path);
extern void *func_0201bd0c(AnimationBank **out, const char *path);
extern CellAnimation *func_0201bde4(int arg0);
extern void *func_0201bca8(void **out, const char *path);
extern void *func_0201bc44(void **out, const char *path);
extern void func_0201bb64(SpritePalette *palette, int offset, int engine,
    SpritePaletteLocation *location, int size);
extern void func_02007214(void *p);

void func_ov017_02274f98(AnimationBank **bank, CellBank **cellBank, CellAnimation **animations, int imageOffset,
    int paletteOffset, int engine)
{
    PictureData *picture;
    SpritePalette *palette;
    Ov017ImageProxy *image;
    SpritePaletteLocation *proxy;
    void *file;
    int i;
    Ov017_02260770 *state = &data_ov017_022752d0;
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
    func_020341bc(proxy);
    func_0201bd70(cellBank, data_ov017_02275200);
    func_0201bd0c(bank, data_ov017_02275218);
    for (i = 0; i < (*bank)->count; i++) {
        animations[i] = func_0201bde4(1);
        NNS_G2dInitCellAnimation(animations[i], NNS_G2dGetAnimSequenceByIdx(*bank, (unsigned short)i), *cellBank);
    }
    file = func_0201bca8((void **)&picture, data_ov017_02275230);
    NNS_G2dLoadImage1DMapping(picture, imageOffset, engine, image->unk0);
    func_02007214(file);
    NNS_FndFreeToExpHeap(data_02095644.unk2c, file);
    file = func_0201bc44((void **)&palette, data_ov017_02275248);
    palette->extended = 1;
    func_0201bb64(palette, paletteOffset, engine, proxy, palette->unk08);
    func_02007214(file);
    NNS_FndFreeToExpHeap(data_02095644.unk2c, file);
}
