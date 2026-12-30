#include "game/ov020_effect.h"

typedef struct {
    u16 id;
    u16 player : 1;
    u16 slot : 5;
    u16 event : 6;
    u16 category : 2;
    u16 swapPlayer : 1;
    u16 startOK : 1;
    u16 unk4_0 : 5;
    u16 copy : 8;
    u16 unk4_13 : 3;
} Ov020EffectView;

typedef struct {
    u32 id : 13;
    u32 player : 1;
    u32 unk0_14 : 8;
    u32 index : 7;
    u32 unk0_29 : 3;
    u32 pad4[2];
    int unkC;
    u32 pad10;
    u32 unk14;
} Unk_021ca8b8;

extern Unk_021ca8b8 *func_ov020_021ca8b8(int player, int slot);
extern int Ov020_ReturnSlotToHand(Ov020Effect *effect, int player, int slot);
extern int Ov020_ResolveApplyOpposingPlayerEffectByTurn(Ov020Effect *effect);
extern int Ov020_ResolveDrawCards(Ov020Effect *effect, Ov020Effect *unusedPrevious);
extern int Ov020_ResolveChangeFittingTargetPosition(Ov020Effect *effect);
extern int Ov020_ResolveLifePointChanges(Ov020Effect *effect, Ov020Effect *unusedPrevious);
extern int Ov020_ResolveDestroyFittingSlots(Ov020Effect *effect, Ov020Effect *unusedPrevious);
extern int Ov020_ResolveSetTargetFaceDownDefence(Ov020Effect *effect, Ov020Effect *unusedPrevious);

int Ov020_ResolveSpiritReturnOrEffect(Ov020EffectView *effect, Ov020EffectView *previous) {
    if (effect->category == 1 && effect->event == 5) {
        if (effect->copy != func_ov020_021ca8b8(effect->player, effect->slot)->player +
                                (func_ov020_021ca8b8(effect->player, effect->slot)->index << 1)) {
            return 0;
        }
        Ov020_ReturnSlotToHand((Ov020Effect *)effect, effect->player, effect->slot);
        return 0;
    }
    switch (effect->id) {
    case 0x14ff:
        return Ov020_ResolveApplyOpposingPlayerEffectByTurn((Ov020Effect *)effect);
    case 0x1501:
        return Ov020_ResolveDrawCards((Ov020Effect *)effect, (Ov020Effect *)previous);
    case 0x1503:
        return Ov020_ResolveChangeFittingTargetPosition((Ov020Effect *)effect);
    case 0x1506:
        return Ov020_ResolveLifePointChanges((Ov020Effect *)effect, (Ov020Effect *)previous);
    case 0x1526:
        return Ov020_ResolveDestroyFittingSlots((Ov020Effect *)effect, (Ov020Effect *)previous);
    case 0x1694:
        return Ov020_ResolveSetTargetFaceDownDefence((Ov020Effect *)effect, (Ov020Effect *)previous);
    }
    return 0;
}
