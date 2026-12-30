#include "../game/ov020_duel.h"
#include "../game/ov020_effect.h"
#include "../game/ov020_player_fields.h"

extern int Ov020_AiCompareBoards(int player);
extern int func_ov020_02244934(int player, int level, int cardId);

int Ov020_AiShouldReplaceHand(Ov020Effect *effect, Ov020Effect *unusedPrevious) {
    u32 i;
    u32 count;

    if (Ov020_AiCompareBoards(effect->player) >= 0) {
        return 0;
    }
    count = gOv020_HandCounts[effect->player & 1].value;
    if (count <= 3) {
        return 0;
    }
    for (i = 0; i < count; i++) {
        if (func_ov020_02244934(effect->player, 1, (u16)gOv020_Duel.players[effect->player & 1].hand[i].id) != 0) {
            return 0;
        }
        count = gOv020_Duel.players[effect->player & 1].handCount;
    }
    return 1;
}
