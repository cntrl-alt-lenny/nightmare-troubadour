#include "game/ov020_shared.h"

typedef struct {
    u16 id;
    u16 player : 1;
    u16 slot : 5;
    u16 event : 6;
    u16 unk2_12 : 4;
    u16 unk4_0 : 5;
    u16 copy : 8;
    u16 unk4_13 : 3;
} Ov020EffectView;

typedef struct {
    int player;
    int other;
    int direct;
    int padC[4];
    int slot;
    int otherSlot;
    u8 pad24[0xa0 - 0x24];
    Ov020_021bc960 saved[2];
} Ov020Battle;

extern Ov020Battle gOv020_Battle;
extern Ov020_021bc960 *func_ov020_021ca8b8(int player, int slot);

int func_ov020_021f5c1c(Ov020EffectView *effect) {
    if (effect->copy == func_ov020_021ca8b8(effect->player, effect->slot)->copyLow
            + func_ov020_021ca8b8(effect->player, effect->slot)->copyHigh * 2) {
        if (func_ov020_021ca8b8(effect->player, effect->slot)->unkC != 0
                && func_ov020_021ca8b8(effect->player, effect->slot)->unk8 != 0) {
            return 1;
        }
        return 0;
    }
    if (effect->player == gOv020_Battle.other && effect->slot == gOv020_Battle.otherSlot
            && gOv020_Battle.saved[1].unk8 != 0
            && effect->copy == gOv020_Battle.saved[1].copyLow + gOv020_Battle.saved[1].copyHigh * 2) {
        return 1;
    }
    return 0;
}
