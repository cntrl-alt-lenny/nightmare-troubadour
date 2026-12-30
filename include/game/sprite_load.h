#ifndef GAME_SPRITE_LOAD_H_
#define GAME_SPRITE_LOAD_H_

#include "game/animation_bank.h"
#include "game/scene2d.h"

extern void func_0201bb2c(AnimationBank **animations, CellBank **cells, CellAnimation **sprites,
    int pictureOffset, int paletteOffset, int engine, const SpriteFiles *files, int extended,
    int paletteSize, void **loaded);
extern void *func_0201bf60(CellBank **bank, const char *path);
extern void *func_0201befc(AnimationBank **bank, const char *path);
extern void *func_0201be98(void **picture, const char *path);
extern void *func_0201be34(void **colours, const char *path);

#endif
