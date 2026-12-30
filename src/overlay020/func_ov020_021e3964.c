#include "game/ov020_battle.h"
#include "game/ov020_shared.h"

typedef struct {
    u16 id;
    u16 player : 1;
    u16 unk2_1 : 15;
} Ov020EffectView;

extern Ov020_021bc960 *func_ov020_021ca8b8(int player, int slot);
extern int func_ov020_021c0274(int player, int slot);

int func_ov020_021e3964(Ov020EffectView *effect, int player, int slot) {
    if (slot >= 5) {
        return 0;
    }
    if (effect->player != player) {
        return 0;
    }
    if (func_ov020_021ca8b8(player, slot)->id != 0x13c7) {
        return 0;
    }
    if (func_ov020_021c0274(player, slot) == 0) {
        return 0;
    }
    if (gOv020_Battle.other == player && gOv020_Battle.otherSlot == slot) {
        return 0;
    }
    return func_ov020_021ca8b8(player, slot)->unkC != 0;
}
