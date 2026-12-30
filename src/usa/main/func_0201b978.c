#include "../game/sprite_load.h"
#include <nnsys/g2d_load.h>
#include <nnsys/fnd_heap.h>
#include "../game/cell_animation.h"
#include "../game/main_shared.h"

extern void func_020341fc(SpritePaletteLocation *proxy);
extern CellAnimation *func_0201be2c(int count);
extern void func_02007244(void *block);
extern void func_0201bbac(SpritePalette *palette, int offset, int engine,
    SpritePaletteLocation *location, int size);

void func_0201b978(AnimationBank **animations, CellBank **cells, CellAnimation **sprites,
    int pictureOffset, int paletteOffset, int engine, const SpriteFiles *files, int extended,
    int paletteSize, void **loaded) {
    void *picture;
    void *palette;
    int imageLocation[9];
    SpritePaletteLocation paletteLocation;
    void *file;
    int i;

    NNS_G2dInitImageProxy(imageLocation);
    func_020341fc(&paletteLocation);
    if (files->cells != 0 && files->animations != 0) {
        loaded[0] = func_0201bdb8(cells, files->cells);
        loaded[1] = func_0201bd54(animations, files->animations);
        for (i = 0; i < (*animations)->count; i++) {
            sprites[i] = func_0201be2c(1);
            NNS_G2dInitCellAnimation(sprites[i], NNS_G2dGetAnimSequenceByIdx(*animations, (u16)i), *cells);
        }
    }
    if (files->picture != 0) {
        file = func_0201bcf0(&picture, files->picture);
        NNS_G2dLoadImage1DMapping(picture, pictureOffset, engine, imageLocation);
        func_02007244(file);
        NNS_FndFreeToExpHeap(data_020956a4.unk2c, file);
    }
    if (files->palette != 0) {
        file = func_0201bc8c(&palette, files->palette);
        ((SpritePalette *)palette)->extended = extended;
        func_0201bbac(palette, paletteOffset, engine, &paletteLocation, paletteSize);
        func_02007244(file);
        NNS_FndFreeToExpHeap(data_020956a4.unk2c, file);
    }
}
