#include "../game/ov020_chain_state.h"
#include "../game/ov020_player_fields.h"

extern void Ov020_QueueSetSlotFlag(int player, int slot, int bit, int enabled);
extern void Ov020_RequestDiscard(s32 player, s32 count, s32 monstersOnly, s32 opposingEffect);

int Ov020_ResolveForcedRequisition(Ov020Effect *effect, Ov020Effect *unusedPrevious) {
    switch (gOv020_Chain.resolveResult) {
    case 0x80:
        Ov020_QueueSetSlotFlag(effect->player, effect->slot, 4, 0);
        return 0x7f;
    case 0x7f: {
        u32 discards = Ov020_GetSlot(effect->player, effect->slot)->counter + 1;
        int other = 1 - effect->player;
        u32 handCount = gOv020_HandCounts[other & 1].value;

        Ov020_RequestDiscard(other, discards < handCount ? discards : handCount, 0, 1);
        return 0;
    }
    default:
        return 0;
    }
}
