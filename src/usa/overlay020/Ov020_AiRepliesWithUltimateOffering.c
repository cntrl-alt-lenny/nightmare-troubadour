#include "../game/ov020_duel.h"
#include "../game/ov020_effect.h"
#include "../game/ov020_player_fields.h"

extern int Ov020_CountMonsters(int player);
extern int Card_GetFlipKind(int id);

int Ov020_AiRepliesWithUltimateOffering(Ov020Effect *effect, Ov020Effect *previous) {
    u32 i;
    u32 count;

    if (previous != 0) {
        return 0;
    }
    switch (effect->event) {
    case 0x12:
    case 0x13:
        if (Ov020_CountMonsters(effect->player) == 0) {
            return 1;
        }
        break;
    case 0x17:
        count = gOv020_HandCounts[effect->player & 1].value;
        for (i = 0; i < count; i++) {
            if (Card_GetFlipKind(gOv020_Duel.players[effect->player & 1].hand[i].id) != 0) {
                return 1;
            }
            count = gOv020_Duel.players[effect->player & 1].handCount;
        }
        break;
    }
    return 0;
}
