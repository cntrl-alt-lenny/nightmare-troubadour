#include "../game/ov020_duel.h"
#include "../game/ov020_player_fields.h"

extern int Card_IsMonster(int id);
extern u32 Card_GetType(int id);
extern int Ov020_SlotHasEffectValue(int player, int slot, int effectId, int value);

int Ov020_HasDiscardCostCards(int player, int count, int excludedCopy, int monstersOnly, int spellsOnly) {
    u32 i;
    int id;
    int usable;

    i = 0;
    if (i < gOv020_HandCounts[player & 1].value) {
        do {
            id = gOv020_Duel.players[player & 1].hand[i].id;
            usable = id > 0;
            if (excludedCopy == gOv020_Duel.players[player & 1].hand[i].player +
                    gOv020_Duel.players[player & 1].hand[i].index * 2) {
                usable = 0;
            }
            if (monstersOnly && !Card_IsMonster(id)) {
                usable = 0;
            }
            if (spellsOnly && Card_GetType(id) != 0x16) {
                usable = 0;
            }
            if (Ov020_SlotHasEffectValue(player, 11, 0x12a1,
                    gOv020_Duel.players[player & 1].hand[i].player +
                    gOv020_Duel.players[player & 1].hand[i].index * 2)) {
                usable = 0;
            }
            if (usable) {
                count--;
            }
            i++;
        } while (i < gOv020_Duel.players[player & 1].handCount);
    }
    return count <= 0;
}
