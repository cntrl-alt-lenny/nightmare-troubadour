#include "../game/ov020_slot_stats.h"
#include "../game/ov020_chain_state.h"
#include "../game/ov020_effect_steps.h"
#include "../game/ov020_player.h"

extern int Ov020_TryDestroySlot(Ov020Effect *effect, int player, int slot);
extern void Ov020_QueueMoveSlot(u16 source, u16 destination);

int Ov020_ResolveMysticBox(Ov020Effect *effect, Ov020Effect *unusedPrevious) {
    int first, second;
    int player0, slot0, player1, slot1;

    if (effect->effectNegated) {
        return 0;
    }
    if (effect->choiceCount == 2) {
        first = Ov020_GetTargetSlot(effect, 0);
        second = Ov020_GetTargetSlot(effect, 1);
        player0 = (u8)first;
        slot0 = (u8)((u16)first >> 8);
        player1 = (u8)second;
        slot1 = (u8)((u16)second >> 8);
        switch (gOv020_Chain.resolveResult) {
        case 0x80:
            if (Ov020_IsTargetStillThere(effect, 0, 0) && Ov020_IsTargetStillThere(effect, 1, 0) &&
                player0 != effect->player && player1 == effect->player) {
                Ov020_TryDestroySlot(effect, player0, slot0);
                return 0x7f;
            }
            return 0;
        case 0x7f:
            Ov020_QueueAddSlotEffect(player1, slot1, effect->id, 5, player0);
            if (Ov020_IsSlotUnaffectedByEffect(effect, player1, slot1) == 0) {
                if (Ov020_GetSlot(player0, slot0)->card.id != 0) {
                    slot0 = Ov020_FindFreeMonsterZone(player0);
                }
                if (slot0 >= 0) {
                    Ov020_QueueMoveSlot(second, (u8)player0 | ((u8)slot0 << 8));
                }
            }
            return 0;
        }
    }
    return 0;
}
