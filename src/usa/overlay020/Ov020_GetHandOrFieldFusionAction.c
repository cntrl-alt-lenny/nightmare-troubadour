#include "../game/ov020_chain_state.h"
#include "../game/ov020_duel.h"

extern int Ov020_IsSlotProhibited(int player, int slot);
extern int Ov020_IsCardProhibited(int cardId, int copy);
extern int func_ov020_02216c54(int card);
extern int func_0202a208(int id);
extern int Ov020_FindFreeMonsterZone(int player);
extern int Ov020_IsZoneUsable(int player, int slot);

int Ov020_GetHandOrFieldFusionAction(int player, int area, int index) {
    int id;
    int copy;
    int slot = area + index;
    u32 i;

    if (slot <= 4) {
        id = Ov020_GetSlot(player, slot)->card.id;
        copy = Ov020_GetSlot(player, slot)->card.player +
               Ov020_GetSlot(player, slot)->card.index * 2;
        if (Ov020_IsSlotProhibited(player, slot) != 0) {
            return 0;
        }
    } else if (area == 0xb) {
        id = gOv020_Duel.players[player & 1].hand[index].id;
        copy = gOv020_Duel.players[player & 1].hand[index].player +
               gOv020_Duel.players[player & 1].hand[index].index * 2;
        if (Ov020_IsCardProhibited(id, copy) != 0) {
            return 0;
        }
    } else {
        return 0;
    }
    if (id == 0) {
        return 0;
    }
    if (func_ov020_02216c54(id) == 0) {
        if (func_0202a208(id) == 0) {
            return 0;
        }
        if (slot <= 4 && ((Ov020_GetSlot(player, slot)->flags >> 5) & 1) != 0) {
            return 0;
        }
        if (gOv020_Chain.blockSubstitutes != 0) {
            return 0;
        }
    }
    for (i = 0; i < gOv020_Chain.index; i++) {
        if (copy == gOv020_Chain.chosenCopies[i]) {
            return 0;
        }
    }
    if (Ov020_FindFreeMonsterZone(player) < 0 && gOv020_Chain.index == 0) {
        if (slot > 4) {
            return 0;
        }
        if (Ov020_IsZoneUsable(player, slot) == 0) {
            return 0;
        }
    }
    return 0x800;
}
