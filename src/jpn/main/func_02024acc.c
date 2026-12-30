#include "../game/script_objects.h"

extern void CellAnimation_SetFrame(CellAnimation *sprite, u16 frame);
extern void CellAnimation_SetActive(CellAnimation *sprite, int active);

int func_02024acc(ScriptSprite *sprite, int paused, int playbackFlags, int index, int frame) {
    CellAnimation *cell;
    ScriptAnimationData *data = &sprite->animated.data;
    ScriptCellSet *set = &sprite->animated.set;
    int i;

    if (index < 0) {
        for (i = 0; i < data->animationCount; i++) {
            cell = set->cellAnimations[i];
            CellAnimation_SetFrame(cell, frame);
            CellAnimation_SetActive(cell, 1);
            set->paused[i] = paused;
            set->playbackFlags[i] = playbackFlags;
        }
    } else {
        cell = set->cellAnimations[index];
        CellAnimation_SetFrame(cell, frame);
        CellAnimation_SetActive(cell, 1);
        set->paused[index] = paused;
        set->playbackFlags[index] = playbackFlags;
    }
    return 1;
}
