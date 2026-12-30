#include "../game/ov020_duel.h"
#include "../game/ov020_player_fields.h"

typedef struct Ov020Effect Ov020Effect;
extern int Ov020_CanActivateSlotAgainstEffect(int player, int side, int slot, Ov020Effect *other);
extern int func_ov020_021ede14(int player, int index, Ov020Effect *other);
extern int func_ov020_0221e368(int player, int id);

int func_ov020_0221e20c(int player, int applyFilter) {
    int side;
    int slot;
    int id;
    Ov020CardWord *card;
    Ov020Player *row;
    u32 i;

    for (side = 0; side < 2; side++) {
        for (slot = 0; slot <= 10; slot++) {
            id = Ov020_GetSlot(side, slot)->card.id;
            if (id && Ov020_CanActivateSlotAgainstEffect(player, side, slot, 0)) {
                if (!applyFilter || func_ov020_0221e368(player, id)) {
                    return 1;
                }
            }
        }
    }
    i = 0;
    /* The count is loaded by its byte offset, which the row then shares. */
    if (i < *(u32 *)((char *)gOv020_HandCounts + (player & 1) * sizeof(Ov020Player))) {
        row = &gOv020_Duel.players[player & 1];
        card = row->hand;
        do {
            id = card->id;
            if (func_ov020_021ede14(player, i, 0)) {
                if (!applyFilter || func_ov020_0221e368(player, id)) {
                    return 1;
                }
            }
            i++;
            card++;
        } while (i < row->handCount);
    }
    return 0;
}
