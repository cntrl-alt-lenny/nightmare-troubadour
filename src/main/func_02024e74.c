typedef unsigned char u8;
typedef unsigned short u16;

typedef struct CellAnimation CellAnimation;

typedef struct {
    char pad0[0x11];
    u8 animationCount;
    char pad12[0x1a];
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
} ScriptSprite;

extern void NNS_G2dTickCellAnimation(CellAnimation *animation, int step);
extern int CellAnimation_IsPlaying(CellAnimation *sprite);
extern u16 CellAnimation_GetFrameCount(CellAnimation *sprite);
extern void CellAnimation_SetFrame(CellAnimation *sprite, u16 frame);
extern void CellAnimation_SetActive(CellAnimation *sprite, int active);

int func_02024e74(ScriptSprite *sprite) {
    CellAnimation *cell;
    ScriptCellData *data = &sprite->data;
    ScriptCellSet *set = &sprite->set;
    u16 playbackFlags;
    u16 paused;
    int i;

    for (i = 0; i < 32; i++) {
        if (i >= data->animationCount) {
            continue;
        }
        if (!(set->mask & (1 << i))) {
            continue;
        }
        cell = set->cellAnimations[i];
        paused = set->paused[i];
        playbackFlags = set->playbackFlags[i];
        if (cell == 0) {
            continue;
        }
        if (paused != 0) {
            continue;
        }
        NNS_G2dTickCellAnimation(cell, 0x1000);
        if (CellAnimation_IsPlaying(cell) != 0) {
            continue;
        }
        if (playbackFlags & 1) {
            CellAnimation_SetFrame(cell, 0);
            CellAnimation_SetActive(cell, 1);
        } else {
            CellAnimation_SetFrame(cell, CellAnimation_GetFrameCount(cell) - 1);
        }
    }
    return 1;
}
