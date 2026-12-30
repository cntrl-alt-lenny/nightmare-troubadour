#include "game/animation_bank.h"
#include "game/library_objects.h"
#include "game/main_shared.h"
#include "game/ov017_shared.h"
#include "game/picture_data.h"
#include "game/scene2d.h"

typedef struct {
    int unk0;
    int unk4;
    int unk8;
} PaletteData;

extern Ov017_02260770 data_ov017_02260770;
extern const char data_ov017_022606a0[];
extern const char data_ov017_022606b8[];
extern const char data_ov017_022606d0[];
extern const char data_ov017_022606e8[];
extern HeapInfo data_02096f64;

extern void func_02036278(Ov017PaletteProxy *proxy);
extern int func_0201bf60(G2dCellBank **arg0, const char *arg1);
extern int func_0201befc(AnimationBank **arg0, const char *arg1);
extern CellAnimation *func_0201bfd4(int arg0);
extern void *func_0201be98(PictureData **out, const char *name);
extern void *func_0201be34(PaletteData **out, const char *name);
extern void func_0201bd54(void *colours, int offset, int engine, Ov017PaletteProxy *proxy, int size);
extern void func_02007320(void *p);
extern void NNS_FndFreeToExpHeap(char *o, void *p);

void func_ov017_02260368(AnimationBank **bank, G2dCellBank **cellBank, CellAnimation **animations, int imageOffset,
    int paletteOffset, int engine)
{
    PictureData *picture;
    PaletteData *palette;
    Ov017ImageProxy *image;
    Ov017PaletteProxy *proxy;
    void *file;
    int i;
    Ov017_02260770 *state = &data_ov017_02260770;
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
    func_02036278(proxy);
    func_0201bf60(cellBank, data_ov017_022606a0);
    func_0201befc(bank, data_ov017_022606b8);
    for (i = 0; i < (*bank)->count; i++) {
        animations[i] = func_0201bfd4(1);
        NNS_G2dInitCellAnimation(animations[i], NNS_G2dGetAnimSequenceByIdx(*bank, (unsigned short)i), *cellBank);
    }
    file = func_0201be98(&picture, data_ov017_022606d0);
    NNS_G2dLoadImage1DMapping(picture, imageOffset, engine, image->unk0);
    func_02007320(file);
    NNS_FndFreeToExpHeap(data_02096f64.unk2c, file);
    file = func_0201be34(&palette, data_ov017_022606e8);
    palette->unk4 = 1;
    func_0201bd54(palette, paletteOffset, engine, proxy, palette->unk8);
    func_02007320(file);
    NNS_FndFreeToExpHeap(data_02096f64.unk2c, file);
}
