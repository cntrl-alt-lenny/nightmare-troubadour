#include "../game/ov020_chain_state.h"
#include "../game/ov020_event_detail.h"
#include "../game/ov020_player.h"

extern int func_ov020_021be1c0(int player, int slot);

int Ov020_FitsSlotShadowOfEyes(Ov020Effect *effect, int player, int slot) {
    u16 id = Ov020_GetSlot(player, slot)->card.id;
    u32 i;

    if (id == 0) {
        return 0;
    }
    if (player == effect->player) {
        return 0;
    }
    if (slot >= 5) {
        return 0;
    }
    if (Ov020_GetSlot(player, slot)->faceUp != 0) {
        return 0;
    }
    if (Ov020_GetSlot(player, slot)->battlePosition == 0) {
        return 0;
    }
    if (func_ov020_021be1c0(player, slot) == 0) {
        return 0;
    }
    for (i = 0; i < gOv020_Chain.eventCount; i++) {
        if (gOv020_Chain.events[i] == 8 || gOv020_Chain.events[i] == 9) {
            if (player == gOv020_Chain_EventDetails[i].player && slot == gOv020_Chain_EventDetails[i].slot &&
                !gOv020_Chain_EventDetails[i].departure.countsAsDestroyed && gOv020_Chain_EventDetails[i].departure.battlePosition) {
                return 1;
            }
        }
    }
    return 0;
}
