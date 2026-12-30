#include "../game/ov020_effect.h"
#include "../game/ov020_player_fields.h"

extern int Ov020_AiFindExchangeCard(int player);
extern int func_ov020_021c23c8(int player, int cardId);

int Ov020_AiUsesCardDestruction(Ov020Effect *effect, Ov020Effect *unusedPrevious) {
    if (gOv020_HandCounts[(1 - effect->player) & 1].value < 2) {
        return 0;
    }
    if (Ov020_AiFindExchangeCard(1 - effect->player) >= 0) {
        return 1;
    }
    return func_ov020_021c23c8(effect->player, 0x1306) != 0;
}
