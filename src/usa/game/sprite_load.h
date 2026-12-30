#ifndef GAME_SPRITE_LOAD_H_
#define GAME_SPRITE_LOAD_H_

#include "game/animation_bank.h"
#include "../game/scene2d.h"

extern void func_0201b978(AnimationBank **animations, CellBank **cells, CellAnimation **sprites,
    int pictureOffset, int paletteOffset, int engine, const SpriteFiles *files, int extended,
    int paletteSize, void **loaded);
extern void *func_0201bdb8(CellBank **bank, const char *path);
extern void *func_0201bd54(AnimationBank **bank, const char *path);
extern void *func_0201bcf0(void **picture, const char *path);
extern void *func_0201bc8c(void **colours, const char *path);

#endif
