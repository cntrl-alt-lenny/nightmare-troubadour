#include "game/ov020_effect.h"

typedef struct {
    u16 id;
    u16 player : 1;
    u16 slot : 5;
    u16 event : 6;
    u16 category : 2;
    u16 unk2_14 : 2;
    u16 unk4_0 : 5;
    u16 copy : 8;
    u16 targetCount : 3;
} Ov020EffectView;

typedef struct {
    u32 id : 13;
    u32 unk0_13 : 19;
    u32 pad4[2];
    int unkC;
    u32 pad10;
} Unk_021ca8b8;

extern int Ov020_CanActivateWithDiscardCost(Ov020Effect *effect, Ov020Effect *previous);
extern int Card_IsNegationException12D3Or147E(int card);
extern u32 Card_GetType(int id);
extern Unk_021ca8b8 *func_ov020_021ca8b8(int player, int slot);
extern int func_ov020_021c6c50(int player, int slot);

int Ov020_CanActivateTheDragonsBead(Ov020Effect *record, Ov020Effect *previousArg) {
    Ov020EffectView *previous = (Ov020EffectView *)previousArg;
    Ov020EffectView *effect = (Ov020EffectView *)record;
    if (Ov020_CanActivateWithDiscardCost((Ov020Effect *)effect, (Ov020Effect *)previous) && previous && previous->targetCount == 1 &&
            !Card_IsNegationException12D3Or147E(previous->id) && Card_GetType(previous->id) == 0x17) {
        int target = Ov020_GetTargetSlot((Ov020Effect *)previous, 0);
        int player = (u8)target;
        int slot = (u8)((u16)target >> 8);

        if (func_ov020_021ca8b8(player, slot)->unkC != 0 && func_ov020_021c6c50(player, slot) == 1) {
            return 2;
        }
    }
    return effect->category == 0;
}
