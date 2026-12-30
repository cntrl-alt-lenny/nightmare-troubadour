#include "../game/ov020_duel.h"
#include "../game/ov020_effect.h"
#include "../game/ov020_player_fields.h"

extern int Ov020_CanActivateSlotAgainstEffect(int player, int side, int slot, Ov020Effect *other);
extern int func_ov020_0221e5d0(int id);
extern int func_ov020_021ee00c(int player, int index, Ov020Effect *other);

int func_ov020_0221e314(Ov020Effect *effect, int player, int applyFilter) {
    int restricted = 0;
    int side, slot, id, handId;
    Ov020CardWord *card;
    u32 i;

    if (effect->category == 0 || effect->category == 3) {
        if (effect->player == player) {
            restricted = 1;
        }
    }
    for (side = 0; side < 2; side++) {
        for (slot = 0; slot <= 10; slot++) {
            id = Ov020_GetSlot(side, slot)->card.id;
            if (id != 0 && Ov020_CanActivateSlotAgainstEffect(player, side, slot, effect) != 0) {
                if (!applyFilter || !restricted || func_ov020_0221e5d0(id) != 0) {
                    return 1;
                }
            }
        }
    }
    i = 0;
    if (i < gOv020_HandCounts[player & 1].value) {
        card = gOv020_Duel.players[player & 1].hand;
        do {
            handId = card->id;

            if (func_ov020_021ee00c(player, i, effect) != 0) {
                if (!applyFilter || !restricted || func_ov020_0221e5d0(handId) != 0) {
                    return 1;
                }
            }
            i++;
            card++;
        } while (i < gOv020_Duel.players[player & 1].handCount);
    }
    return 0;
}
