#include "game/ov020_battle.h"

typedef struct {
    u16 id;
    u16 player : 1;
    u16 unk2_1 : 15;
} Ov020EffectView;

extern int func_ov020_021c0274(int player, int slot);

int Ov020_FitsSlotOwnTargetExceptStoredSlot(Ov020EffectView *effect, int player, int slot) {
    if (slot >= 5) {
        return 0;
    }
    if (effect->player != player) {
        return 0;
    }
    if (func_ov020_021c0274(player, slot) == 0) {
        return 0;
    }
    if (gOv020_Battle.other == player && gOv020_Battle.otherSlot == slot) {
        return 0;
    }
    return 1;
}
