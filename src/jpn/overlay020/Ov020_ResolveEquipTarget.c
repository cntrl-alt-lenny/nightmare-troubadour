#include "../game/ov020_effect.h"
#include "../game/ov020_player.h"

extern int func_ov020_021e560c(Ov020Effect *effect, int player, int slot);
extern u32 Card_GetType(int id);
extern void Ov020_QueueEquipLink(int player, u16 equip, u16 target);
extern void Ov020_QueueSetSlotCounter(int player, int slot, int value);

int Ov020_ResolveEquipTarget(Ov020Effect *effect, Ov020Effect *unusedContext) {
    int target;

    if (effect->copy != Ov020_GetSlot(effect->player, effect->slot)->card.player +
            (Ov020_GetSlot(effect->player, effect->slot)->card.index << 1)) {
        return 0;
    }
    if (Ov020_IsTargetStillThere(effect, 0, &target) == 0 ||
            func_ov020_021e560c(effect, target & 0xff, ((u16)target >> 8) & 0xff) == 0) {
        effect->sendToGrave = 1;
        return 0;
    }
    if (Card_GetType(effect->id) == 0x17 && effect->effectNegated) {
        effect->sendToGrave = 1;
        return 0;
    }
    Ov020_QueueEquipLink(effect->player, (u16)((u8)effect->player | ((u8)effect->slot << 8)), (u16)target);
    if (effect->id == 0x12c6 || effect->id == 0x145b) {
        Ov020_QueueSetSlotCounter(effect->player, effect->slot, effect->targets[1]);
    }
    return 0;
}
