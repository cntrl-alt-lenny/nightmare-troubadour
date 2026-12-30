#include "../game/ov020_chain_state.h"
#include "../game/ov020_event_detail.h"
#include "../game/ov020_player.h"

extern int func_ov020_021be07c(int player, int slot);
extern int Ov020_GetSlotAttack(int player, int slot);
extern int Ov020_CountInDeck(int player, int cardId);

int Ov020_AiRepliesWithChainDestruction(Ov020Effect *effect, Ov020Effect *unusedPrevious) {
    u32 i;

    for (i = 0; i < gOv020_Chain.eventCount; i++) {
        switch (gOv020_Chain.events[i]) {
        case 6:
        case 7:
        case 8:
            if (effect->player != gOv020_Chain_EventDetails[i].player &&
                Ov020_GetSlot(gOv020_Chain_EventDetails[i].player, gOv020_Chain_EventDetails[i].slot)->faceUp != 0 &&
                func_ov020_021be07c(gOv020_Chain_EventDetails[i].player, gOv020_Chain_EventDetails[i].slot) != 0 &&
                Ov020_GetSlotAttack(gOv020_Chain_EventDetails[i].player, gOv020_Chain_EventDetails[i].slot) <= 2000 &&
                Ov020_CountInDeck(gOv020_Chain_EventDetails[i].player,
                    (u16)Ov020_GetSlot(gOv020_Chain_EventDetails[i].player, gOv020_Chain_EventDetails[i].slot)->card.id) != 0) {
                return 1;
            }
            break;
        }
    }
    return 0;
}
