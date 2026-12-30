#ifndef GAME_SPRITE_LOAD_H_
#define GAME_SPRITE_LOAD_H_

#include "game/animation_bank.h"
#include "../game/scene2d.h"

extern void func_0201b930(AnimationBank **animations, CellBank **cells, CellAnimation **sprites,
    int pictureOffset, int paletteOffset, int engine, const SpriteFiles *files, int extended,
    int paletteSize, void **loaded);
extern void *func_0201bd70(CellBank **bank, const char *path);
extern void *func_0201bd0c(AnimationBank **bank, const char *path);
extern void *func_0201bca8(void **picture, const char *path);
extern void *func_0201bc44(void **colours, const char *path);

#endif
