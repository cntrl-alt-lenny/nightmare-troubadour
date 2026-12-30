#include "../game/ov020_chain_state.h"
#include "../game/ov020_event_detail.h"
#include "../game/ov020_player.h"

extern int func_ov020_021be1c0(int player, int slot);
extern int Ov020_GetSlotAttack(int player, int slot);

int Ov020_FitsSlotLowAtkSummonOrMachine(Ov020Effect *unusedEffect, int player, int slot) {
    u32 i;

    if (Ov020_GetSlot(player, slot)->card.id == 0) {
        return 0;
    }
    if (slot >= 5) {
        return 0;
    }
    if (Ov020_GetSlot(player, slot)->faceUp == 0) {
        return 0;
    }
    if (func_ov020_021be1c0(player, slot) == 0) {
        return 0;
    }
    for (i = 0; i < gOv020_Chain.eventCount; i++) {
        switch (gOv020_Chain.events[i]) {
        case 6:
        case 7:
        case 8:
            if (player == gOv020_Chain_EventDetails[i].player && slot == gOv020_Chain_EventDetails[i].slot) {
                return Ov020_GetSlotAttack(player, slot) <= 2000;
            }
            break;
        }
    }
    return 0;
}
