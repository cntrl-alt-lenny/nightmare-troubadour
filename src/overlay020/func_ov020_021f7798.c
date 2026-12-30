#include "game/ov020_battle.h"

typedef struct {
    u16 id;
    u16 player : 1;
    u16 slot : 5;
    u16 event : 6;
    u16 category : 2;
    u16 swapPlayer : 1;
    u16 startOK : 1;
} Ov020EffectView;

typedef struct {
    u32 unk0 : 13;
    u32 unk0_13 : 19;
    u32 pad4;
    int unk8;
    int unkC;
    u32 pad10;
    u32 unk14;
} Unk_021ca8b8;

extern int Ov020_SlotHasEffect(int player, int slot, int effectId);
extern Unk_021ca8b8 *func_ov020_021ca8b8(int player, int slot);

int func_ov020_021f7798(Ov020EffectView *effect) {
    if (Ov020_SlotHasEffect(effect->player, effect->slot, effect->id) != 0) {
        return 0;
    }
    if (gOv020_Battle.direct != 0) {
        return 0;
    }
    return func_ov020_021ca8b8(gOv020_Battle.other, gOv020_Battle.otherSlot)->unk8 != 0;
}
