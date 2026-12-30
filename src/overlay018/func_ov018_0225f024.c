#include "game/animation_bank.h"
#include "game/library_objects.h"
#include "game/main_shared.h"
#include "game/ov018_shared.h"
#include "game/picture_data.h"
#include "game/scene2d.h"

typedef struct {
    int unk0;
    int unk4;
    int unk8;
} PaletteData;

typedef struct {
    const char *unk0;
    const char *unk4;
    const char *unk8;
    const char *unkc;
} FileNames;

extern Ov018_022602c0 data_ov018_022602c0;
extern HeapInfo data_02096f64;

extern void func_02036278(Ov018PaletteProxy *proxy);
extern int func_0201bf60(G2dCellBank **arg0, const char *arg1);
extern int func_0201befc(AnimationBank **arg0, const char *arg1);
extern CellAnimation *func_0201bfd4(int arg0);
extern void *func_0201be98(PictureData **out, const char *name);
extern void *func_0201be34(PaletteData **out, const char *name);
extern void func_0201bd54(void *colours, int offset, int engine, Ov018PaletteProxy *proxy, int size);
extern void func_02007320(void *p);
extern void NNS_FndFreeToExpHeap(char *o, void *p);

void func_ov018_0225f024(AnimationBank **bank, G2dCellBank **cellBank, CellAnimation **animations, int imageOffset,
    int paletteOffset, int engine, FileNames *names, int format)
{
    PictureData *picture;
    PaletteData *palette;
    Ov018ImageProxy *image;
    Ov018PaletteProxy *proxy;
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
    func_0201bf60(cellBank, names->unk0);
    func_0201befc(bank, names->unk4);
    for (i = 0; i < (*bank)->count; i++) {
        animations[i] = func_0201bfd4(1);
        NNS_G2dInitCellAnimation(animations[i], NNS_G2dGetAnimSequenceByIdx(*bank, (unsigned short)i), *cellBank);
    }
    file = func_0201be98(&picture, names->unk8);
    NNS_G2dLoadImage1DMapping(picture, imageOffset, engine, image->unk0);
    func_02007320(file);
    NNS_FndFreeToExpHeap(data_02096f64.unk2c, file);
    file = func_0201be34(&palette, names->unkc);
    palette->unk4 = format;
    func_0201bd54(palette, paletteOffset, engine, proxy, palette->unk8);
    func_02007320(file);
    NNS_FndFreeToExpHeap(data_02096f64.unk2c, file);
}
