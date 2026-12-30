#include "game/memory_clear.h"
#include "game/script_objects.h"

extern void func_0201bb2c(AnimationBank **animations, CellBank **cells, CellAnimation **sprites,
    int pictureOffset, int paletteOffset, int engine, const SpriteFiles *files, int extended,
    int paletteSize, void **loaded);
extern int func_02024c6c(ScriptSprite *sprite, int index, int on);

int func_0202502c(ScriptSprite *sprite, ScriptAnimationData *data) {
    ScriptObjectState saved;
    SpriteFiles files;
    short screen;
    ScriptCellSet *set;
    u32 planes;

    saved = sprite->state;
    screen = sprite->screen;
    MI_CpuClear32(sprite, sizeof(*sprite));
    sprite->state = saved;
    sprite->screen = screen;
    sprite->animated.data = *data;
    sprite->pos = data->pos;
    sprite->isStill = 0;
    sprite->visible = 1;
    sprite->active = 1;
    sprite->motion.slot = -1;
    sprite->motion.active = 0;
    if (sprite->screen == 0) {
        planes = (*(volatile u32 *)0x04000000 & 0x1f00) >> 8;
        *(volatile u32 *)0x04000000 = (*(volatile u32 *)0x04000000 & ~0x1f00) | ((planes | 0x10) << 8);
    } else {
        planes = (*(volatile u32 *)0x04001000 & 0x1f00) >> 8;
        *(volatile u32 *)0x04001000 = (*(volatile u32 *)0x04001000 & ~0x1f00) | ((planes | 0x10) << 8);
    }
    files.cells = data->cells;
    files.animations = data->animations;
    if (data->flags & 2) {
        files.picture = 0;
        files.palette = 0;
    } else {
        files.picture = data->picture;
        files.palette = data->palette;
    }
    set = &sprite->animated.set;
    func_0201bb2c(&set->animations, &set->cells, set->cellAnimations, data->pictureOffset,
        data->paletteOffset, sprite->screen == 0 ? 1 : 2, &files, data->flags & 1,
        data->colourMode == 1 ? 0x200 : 0x20, set->loaded);
    func_02024c6c(sprite, -1, 1);
    return 1;
}
