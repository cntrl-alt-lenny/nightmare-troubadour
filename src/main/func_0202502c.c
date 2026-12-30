#include "game/memory_clear.h"

typedef unsigned int u32;
typedef unsigned char u8;
typedef unsigned short u16;
typedef struct {
    int x, y, z;
} ScriptVec;
typedef struct {
    int unk0[26];
} ScriptObjectState;
typedef struct {
    ScriptVec from;
    short slot;
    signed char kind;
    u8 active : 1;
} ScriptMotion;

typedef struct {
    u16 count;
} AnimationBank;
typedef struct CellBank CellBank;
typedef struct {
    char pad0[0x54];
} CellAnimation;
typedef struct {
    const char *cells;
    const char *animations;
    const char *picture;
    const char *palette;
} SpriteFiles;
typedef struct {
    const char *picture;
    const char *palette;
    const char *cells;
    const char *animations;
    u8 colourMode;
    u8 animationCount;
    int pictureOffset;
    int paletteOffset;
    ScriptVec pos;
    int flags;
} ScriptAnimationData;
typedef struct {
    AnimationBank *animations;
    CellBank *cells;
    CellAnimation *sprites[32];
    void *loaded[2];
    char pad90[0x80];
    u32 unk110;
} AnimationSet;
typedef struct {
    ScriptObjectState state;
    ScriptAnimationData data;
    AnimationSet unk94;
    ScriptVec pos;
    ScriptMotion motion;
    short screen;
    char pad1c6[4];
    u16 active : 1;
    u16 visible : 1;
    u16 isStill : 1;
} ScriptSprite;

extern void func_0201bb2c(AnimationBank **animations, CellBank **cells, CellAnimation **sprites,
    int pictureOffset, int paletteOffset, int engine, const SpriteFiles *files, int extended,
    int paletteSize, void **loaded);
extern int func_02024c6c(ScriptSprite *sprite, int index, int on);

int func_0202502c(ScriptSprite *sprite, ScriptAnimationData *data) {
    ScriptObjectState saved;
    SpriteFiles files;
    short screen;
    AnimationSet *set;
    u32 planes;

    saved = sprite->state;
    screen = sprite->screen;
    MI_CpuClear32(sprite, sizeof(*sprite));
    sprite->state = saved;
    sprite->screen = screen;
    sprite->data = *data;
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
    set = &sprite->unk94;
    func_0201bb2c(&set->animations, &set->cells, set->sprites, data->pictureOffset,
        data->paletteOffset, sprite->screen == 0 ? 1 : 2, &files, data->flags & 1,
        data->colourMode == 1 ? 0x200 : 0x20, set->loaded);
    func_02024c6c(sprite, -1, 1);
    return 1;
}
