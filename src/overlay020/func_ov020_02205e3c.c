#include "game/ov020_effect.h"

typedef struct {
    u16 id;
    u16 player : 1;
    u16 unk2_1 : 15;
    u16 unk4_0 : 2;
    u16 effectNegated : 1;
    u16 unk4_3 : 13;
    u16 targetCount : 3;
    u16 unk6_3 : 13;
} Ov020EffectView;

extern int Ov020_DestroySlots(Ov020Effect *effect, int mask);

int func_ov020_02205e3c(Ov020EffectView *effect) {
    int location;
    int mask = 0;
    int i;

    for (i = 0; i < effect->targetCount; i++) {
        if (Ov020_IsTargetStillThere((Ov020Effect *)effect, i, &location) != 0) {
            int player = location & 0xff;
            int slot = ((u16)location >> 8) & 0xff;
            if (Ov020_EffectStillFitsSlot((Ov020Effect *)effect, player, slot) != 0) {
                if (func_ov020_021c023c((Ov020Effect *)effect, player, slot, 1) != 0) {
                    mask |= 1 << (slot + (player << 4));
                }
            }
        }
    }
    Ov020_DestroySlots((Ov020Effect *)effect, mask);
    return 0;
}
