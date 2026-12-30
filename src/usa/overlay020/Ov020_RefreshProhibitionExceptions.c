#include "../game/ov020_slot_effects.h"
#include "../game/ov020_duel.h"
#include "../game/ov020_effect_steps.h"

extern void Ov020_QueueRemoveSlotEffect(int player, int slot, int effectId, int value);
extern int Card_HasSameName(int first, int second);

void Ov020_RefreshProhibitionExceptions(int player, int slot) {
    int side, otherSlot, declaredId;
    int copy;
    Ov020CardWord *deckCard;
    Ov020Player *row;
    int deckIndex, deckPlayer;

    if (Ov020_GetSlot(player, slot)->card.id != 0x1368) {
        return;
    }
    declaredId = Ov020_GetSlot(player, slot)->counter;
    Ov020_QueueRemoveSlotEffect(player, slot, 0x1368, 1);
    for (side = 0; side < 2; side++) {
        for (otherSlot = 0; otherSlot <= 10; otherSlot++) {
            if (Card_HasSameName(Ov020_GetSlot(side, otherSlot)->card.id, declaredId) != 0) {
                Ov020_QueueAddSlotEffect(player, slot, 0x1368, 3,
                        (u16)(Ov020_GetSlot(side, otherSlot)->card.player +
                              Ov020_GetSlot(side, otherSlot)->card.index * 2));
            }
        }
    }
    if (declaredId != 0x12a1) {
        return;
    }
    for (deckPlayer = 0; deckPlayer < 2; deckPlayer++) {
        row = &gOv020_Duel.players[deckPlayer & 1];
        deckIndex = 0;
        if (deckIndex < row->deckCount) {
            deckCard = row->deck;
            do {
                copy = deckCard->player + deckCard->index * 2;
                if (Ov020_SlotHasEffectValue(deckPlayer, 11, 0x12a1, copy) != 0) {
                    Ov020_QueueAddSlotEffect(player, slot, 0x1368, 3, (u16)copy);
                }
                deckCard++;
                deckIndex++;
            } while (deckIndex < row->deckCount);
        }
    }
}
