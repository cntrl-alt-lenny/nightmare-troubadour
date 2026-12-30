#include "game/scene2d.h"
#include "game/animation_bank.h"
#include "game/ov000_story.h"

typedef unsigned short u16;
typedef unsigned int u32;

typedef struct CellAnimation CellAnimation;

extern void func_0201c2f8(void);
extern int func_0201bd28(int layer);
/* The four paths are filled by index. Named SpriteFiles assignments change the loop. */
extern void func_0201bb2c(AnimationBank **animations, CellBank **cells, CellAnimation **sprites,
    int pictureOffset, int paletteOffset, int engine, char **files, int extended,
    int paletteSize, void **loaded);
extern void *func_0201be34(SpritePalette **colours, const char *path);

void func_ov000_021c197c(Portrait *portrait, char **paths, int paletteSize) {
    char *files[4];
    int i;

    if (portrait->loaded[0] != 0) {
        func_ov000_021c1894(portrait);
    }
    for (i = 0; i < 4; i++) {
        files[i] = paths[i];
    }
    if (portrait->separateColours) {
        files[3] = 0;
    }
    portrait->paletteSize = paletteSize;
    func_0201c2f8();
    func_0201bb2c(&portrait->animations, &portrait->cells, portrait->sprites, portrait->pictureOffset,
        portrait->paletteOffset, func_0201bd28(portrait->layer), files, portrait->extendedPalette,
        paletteSize, portrait->loaded);
    if (portrait->separateColours) {
        portrait->coloursFile = func_0201be34(&portrait->colours, paths[3]);
        portrait->colours->extended = portrait->extendedPalette;
    }
}
