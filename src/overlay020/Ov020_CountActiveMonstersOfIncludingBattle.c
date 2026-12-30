#include "game/ov020_battle.h"
#include "game/ov020_duel.h"

typedef struct {
    u8 pad0[0x28];
} Unk_0227f948;

extern Unk_0227f948 data_ov020_0227f948[];
extern int func_ov020_021c491c(Unk_0227f948 *side);

int Ov020_CountActiveMonstersOfIncludingBattle(int player, int cardId) {
    int slot;
    int count = 0;

    for (slot = 0; slot < 5; slot++) {
        int id = Ov020_GetSlot(player, slot)->card.id;

        if (id == cardId) {
            Ov020Slot *a = Ov020_GetSlot(player, slot);
            Ov020Slot *b = Ov020_GetSlot(player, slot);

            if (~((a->flags >> 1) & 1) & (b->faceUp & ~((Ov020_GetSlot(player, slot)->flags >> 5) & 1))) {
                if ((gOv020_Duel.leavingSlots & (1 << ((player << 4) + slot))) == 0) {
                    count++;
                }
            }
        }
    }
    if (gOv020_Duel.flags & 1) {
        if (player == gOv020_Battle.player && gOv020_Battle.savedSlots[0].card.id == cardId) {
            if (func_ov020_021c491c(&data_ov020_0227f948[gOv020_Battle.player]) != 0) {
                count++;
            }
        }
        if (player == gOv020_Battle.other && gOv020_Battle.savedSlots[1].card.id == cardId) {
            if (func_ov020_021c491c(&data_ov020_0227f948[1 - gOv020_Battle.player]) != 0) {
                count++;
            }
        }
    }
    return count;
}
