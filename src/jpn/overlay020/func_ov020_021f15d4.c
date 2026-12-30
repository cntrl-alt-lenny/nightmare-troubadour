#include "../game/ov020_duel.h"
#include "../game/ov020_player_fields.h"

extern int Ov020_CountActiveCards(int id);
extern int Card_IsMonster(int id);
extern u32 Card_GetType(int id);
extern int Ov020_SlotHasEffectValue(int player, int slot, int effectId, int value);

int func_ov020_021f15d4(int player, int remaining, int excluded, int check, int kind) {
    u32 i;
    int id;
    int allowed;

    if (Ov020_CountActiveCards(0x1332) > 0) {
        return 0;
    }
    i = 0;
    if (i < gOv020_HandCounts[player & 1].value) {
        do {
            id = gOv020_Duel.players[player & 1].hand[i].id;
            allowed = id > 0;
            if (excluded == gOv020_Duel.players[player & 1].hand[i].player +
                    gOv020_Duel.players[player & 1].hand[i].index * 2) {
                allowed = 0;
            }
            if (check != 0 && Card_IsMonster(id) == 0) {
                allowed = 0;
            }
            if (kind != 0 && Card_GetType(id) != 0x16) {
                allowed = 0;
            }
            if (Ov020_SlotHasEffectValue(player, 0xb, 0x12a1,
                    gOv020_Duel.players[player & 1].hand[i].player +
                    gOv020_Duel.players[player & 1].hand[i].index * 2) != 0) {
                allowed = 0;
            }
            if (allowed) {
                remaining--;
            }
            i++;
        } while (i < gOv020_Duel.players[player & 1].handCount);
    }
    return remaining <= 0;
}
