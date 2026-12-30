#include <nnsys/g2d_load.h>
#include <nnsys/fnd_heap.h>
#include "../game/cell_animation.h"
#include "../game/main_shared.h"

extern void func_020341fc(SpritePaletteLocation *proxy);
extern void *func_0201bdb8(G2dCellBank **bank, const char *path);
extern void *func_0201bd54(AnimationBank **bank, const char *path);
extern CellAnimation *func_0201be2c(int count);
extern void *func_0201bcf0(void **picture, const char *path);
extern void func_02007244(void *block);
extern void *func_0201bc8c(void **colours, const char *path);
extern void func_0201bbac(SpritePalette *palette, int offset, int engine,
    SpritePaletteLocation *location, int size);

void func_0201b978(AnimationBank **animations, CellBank **cells, CellAnimation **sprites,
    int pictureOffset, int paletteOffset, int engine, const char *const *paths, int extended,
    int paletteSize, void **loaded) {
    void *picture;
    void *palette;
    int imageLocation[9];
    SpritePaletteLocation paletteLocation;
    void *file;
    int i;

    NNS_G2dInitImageProxy(imageLocation);
    func_020341fc(&paletteLocation);
    if (paths[0] != 0 && paths[1] != 0) {
        loaded[0] = func_0201bdb8(cells, paths[0]);
        loaded[1] = func_0201bd54(animations, paths[1]);
        for (i = 0; i < (*animations)->count; i++) {
            sprites[i] = func_0201be2c(1);
            NNS_G2dInitCellAnimation(sprites[i], NNS_G2dGetAnimSequenceByIdx(*animations, (u16)i), *cells);
        }
    }
    if (paths[2] != 0) {
        file = func_0201bcf0(&picture, paths[2]);
        NNS_G2dLoadImage1DMapping(picture, pictureOffset, engine, imageLocation);
        func_02007244(file);
        NNS_FndFreeToExpHeap(data_020956a4.unk2c, file);
    }
    if (paths[3] != 0) {
        file = func_0201bc8c(&palette, paths[3]);
        ((SpritePalette *)palette)->extended = extended;
        func_0201bbac(palette, paletteOffset, engine, &paletteLocation, paletteSize);
        func_02007244(file);
        NNS_FndFreeToExpHeap(data_020956a4.unk2c, file);
    }
}
