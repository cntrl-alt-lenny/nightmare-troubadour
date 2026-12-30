#include "../game/ov020_effect.h"
#include "../game/ov020_player.h"

extern int Ov020_CanActivateWithDiscardCost(Ov020Effect *record, Ov020Effect *unusedContext);
extern int Card_IsNegationException12D3Or147E(int card);
extern u32 Card_GetType(int id);
extern int func_ov020_021c4a50(int player, int slot);

int Ov020_CanActivateTheDragonsBead(Ov020Effect *effect, Ov020Effect *previous) {
    if (Ov020_CanActivateWithDiscardCost(effect, previous) && previous && previous->targetCount == 1 &&
            !Card_IsNegationException12D3Or147E(previous->id) && Card_GetType(previous->id) == 0x17) {
        int target = Ov020_GetTargetSlot(previous, 0);
        int player = (u8)target;
        int slot = (u8)((u16)target >> 8);

        if (Ov020_GetSlot(player, slot)->faceUp != 0 && func_ov020_021c4a50(player, slot) == 1) {
            return 2;
        }
    }
    return effect->category == 0;
}
