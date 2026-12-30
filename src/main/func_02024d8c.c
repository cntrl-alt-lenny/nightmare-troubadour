typedef unsigned char u8;
typedef unsigned short u16;

typedef struct {
    int x;
    int y;
} Vec2;

typedef struct {
    char pad0[0x2c];
    void *unk2c;
} CellAnimation;

typedef struct {
    char pad0[0x11];
    u8 animationCount;
    char pad12[2];
    int pictureOffset;
    int paletteOffset;
    char pad1c[0x10];
} ScriptCellData;

typedef struct {
    char pad0[8];
    CellAnimation *cellAnimations[32];
    char pad88[8];
    u16 paused[32];
    u16 playbackFlags[32];
    int mask;
} ScriptCellSet;

typedef struct {
    char pad0[0x68];
    ScriptCellData data;
    ScriptCellSet set;
    Vec2 pos;
    char pad1b0[0x14];
    short screen;
    short priority;
    short order;
} ScriptSprite;

extern int func_0201c010(int arg0, void *arg1, Vec2 *arg2, int arg3, int arg4, int arg5, int arg6, int arg7, int arg8, int arg9, int arg10, int arg11);

int func_02024d8c(ScriptSprite *sprite) {
    Vec2 pos;
    ScriptCellData *data = &sprite->data;
    ScriptCellSet *set = &sprite->set;
    CellAnimation *cell;
    int i;

    pos.x = (sprite->pos.x >> 4) << 12;
    pos.y = (sprite->pos.y >> 4) << 12;
    for (i = 0; i < 32; i++) {
        if (i >= data->animationCount) {
            continue;
        }
        if (!(set->mask & (1 << i))) {
            continue;
        }
        cell = set->cellAnimations[i];
        if (cell == 0) {
            continue;
        }
        func_0201c010(sprite->screen == 0 ? 1 : 2, cell->unk2c, &pos, 0, 0, 0, sprite->order,
            sprite->priority, data->pictureOffset, data->paletteOffset, 0, 0);
    }
    return 1;
}
