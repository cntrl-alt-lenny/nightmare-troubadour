#include "../game/ov020_chain_state.h"
#include "../game/ov020_player.h"

extern int Ov020_ChooseEquipTarget(Ov020Effect *effect, Ov020Effect *previous);
extern int Card_IsToken(int id);
extern int func_ov020_021bc85c(int player, int slot);
extern int Ov020_TributeOwnSlot(int player, int slot);
extern void Ov020_QueueSetSlotCounter(int player, int slot, int value);

int Ov020_ChooseSwordOfTheSoulEater(Ov020Effect *effect, Ov020Effect *previous) {
    int slot;
    int count;
    int target;
    int targetSlot;

    if (gOv020_Chain.choiceState != 10) {
        if (Ov020_ChooseEquipTarget(effect, previous) != 0) {
            gOv020_Chain.choiceState = 10;
        }
        return 0;
    }
    target = Ov020_GetTargetSlot(effect, 0);
    targetSlot = (u8)((u16)target >> 8);
    count = 0;
    for (slot = 0; slot <= 4; slot++) {
        int id = Ov020_GetSlot(effect->player, slot)->card.id;

        if (slot != targetSlot && id != 0 && Card_IsToken(id) == 0 &&
                func_ov020_021bc85c(effect->player, slot) != 0 &&
                Ov020_IsSlotUnaffectedByEffect(effect, effect->player, slot) == 0) {
            Ov020_TributeOwnSlot(effect->player, slot);
            count++;
        }
    }
    Ov020_QueueSetSlotCounter(effect->player, effect->slot, count);
    return 1;
}
