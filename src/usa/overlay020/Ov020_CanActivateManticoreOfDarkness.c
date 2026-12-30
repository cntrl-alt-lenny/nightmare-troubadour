#include "../game/ov020_duel.h"
#include "../game/ov020_effect.h"
#include "../game/ov020_player_fields.h"

extern int Ov020_CanSpecialSummon(int player);
extern int Ov020_FindInGrave(int player, int idx);
extern int Ov020_CountActiveCards(int id);
extern int Card_IsToken(int id);
extern u32 Card_GetType(int id);

int Ov020_CanActivateManticoreOfDarkness(Ov020Effect *effect, Ov020Effect *unusedContext) {
    int i;
    int id;

    if (Ov020_CanSpecialSummon(effect->player) == 0) {
        return 0;
    }
    if (Ov020_FindInGrave(effect->player, effect->copy) < 0) {
        return 0;
    }
    if (Ov020_CountActiveCards(0x1332) > 0) {
        return 0;
    }
    for (i = 0; i <= 4; i++) {
        id = Ov020_GetSlot(effect->player, i)->card.id;
        if (Card_IsToken(id) != 0) {
            return 0;
        }
        switch (Card_GetType(id)) {
        case 11:
        case 12:
        case 16:
            return 1;
        }
    }
    i = 0;
    if (i < gOv020_HandCounts[effect->player & 1].value) {
        do {
            id = gOv020_Duel.players[effect->player & 1].hand[i].id;
            if (Card_IsToken(id) != 0) {
                return 0;
            }
            switch (Card_GetType(id)) {
            case 11:
            case 12:
            case 16:
                return 1;
            }
            i++;
        } while (i < gOv020_Duel.players[effect->player & 1].handCount);
    }
    return 0;
}
