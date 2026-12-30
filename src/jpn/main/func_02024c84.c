#include "../game/script_objects.h"

extern void NNS_G2dTickCellAnimation(CellAnimation *animation, int step);
extern int CellAnimation_IsPlaying(CellAnimation *sprite);
extern u16 CellAnimation_GetFrameCount(CellAnimation *sprite);
extern void CellAnimation_SetFrame(CellAnimation *sprite, u16 frame);
extern void CellAnimation_SetActive(CellAnimation *sprite, int active);

int func_02024c84(ScriptSprite *sprite) {
    CellAnimation *cell;
    ScriptAnimationData *data = &sprite->animated.data;
    ScriptCellSet *set = &sprite->animated.set;
    u16 playbackFlags;
    u16 paused;
    int i;

    for (i = 0; i < SCRIPT_SPRITE_CELLS; i++) {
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
