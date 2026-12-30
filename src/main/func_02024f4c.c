#include "game/main_shared.h"
#include "game/script_objects.h"

extern void func_02007320(void *p);
extern void NNS_FndFreeToExpHeap(void *heap, void *block);
extern void func_02006d70(void *arg0);

int func_02024f4c(ScriptSprite *sprite) {
    ScriptCellSet *set = &sprite->animated.set;
    u8 *motionFlags;
    int i;

    for (i = 0; i < SCRIPT_SPRITE_CELLS; i++) {
        if (set->cellAnimations[i] != 0) {
            CellAnimation *cell = set->cellAnimations[i];

            func_02007320(cell);
            NNS_FndFreeToExpHeap(data_02096f64.unk2c, cell);
            set->cellAnimations[i] = 0;
        }
    }
    for (i = 0; i < 2; i++) {
        if (set->loaded[i] != 0) {
            func_02006d70(set->loaded[i]);
            set->loaded[i] = 0;
        }
    }
    motionFlags = &sprite->motion.flags;
    if (sprite->motion.slot >= 0) {
        Script_FreeMotionSlot(sprite->motion.slot);
        sprite->motion.slot = -1;
        *motionFlags &= ~1;
    }
    sprite->active = 0;
    return 1;
}
