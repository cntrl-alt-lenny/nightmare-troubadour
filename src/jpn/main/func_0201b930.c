#include "../game/sprite_load.h"
#include <nnsys/g2d_load.h>
#include <nnsys/fnd_heap.h>
#include "../game/cell_animation.h"
#include "../game/main_shared.h"

extern void func_020341bc(SpritePaletteLocation *proxy);
extern CellAnimation *func_0201bde4(int count);
extern void func_02007214(void *block);
extern void func_0201bb64(SpritePalette *palette, int offset, int engine,
    SpritePaletteLocation *location, int size);

void func_0201b930(AnimationBank **animations, CellBank **cells, CellAnimation **sprites,
    int pictureOffset, int paletteOffset, int engine, const SpriteFiles *files, int extended,
    int paletteSize, void **loaded) {
    void *picture;
    void *palette;
    int imageLocation[9];
    SpritePaletteLocation paletteLocation;
    void *file;
    int i;

    NNS_G2dInitImageProxy(imageLocation);
    func_020341bc(&paletteLocation);
    if (files->cells != 0 && files->animations != 0) {
        loaded[0] = func_0201bd70(cells, files->cells);
        loaded[1] = func_0201bd0c(animations, files->animations);
        for (i = 0; i < (*animations)->count; i++) {
            sprites[i] = func_0201bde4(1);
            NNS_G2dInitCellAnimation(sprites[i], NNS_G2dGetAnimSequenceByIdx(*animations, (u16)i), *cells);
        }
    }
    if (files->picture != 0) {
        file = func_0201bca8(&picture, files->picture);
        NNS_G2dLoadImage1DMapping(picture, pictureOffset, engine, imageLocation);
        func_02007214(file);
        NNS_FndFreeToExpHeap(data_02095644.unk2c, file);
    }
    if (files->palette != 0) {
        file = func_0201bc44(&palette, files->palette);
        ((SpritePalette *)palette)->extended = extended;
        func_0201bb64(palette, paletteOffset, engine, &paletteLocation, paletteSize);
        func_02007214(file);
        NNS_FndFreeToExpHeap(data_02095644.unk2c, file);
    }
}
