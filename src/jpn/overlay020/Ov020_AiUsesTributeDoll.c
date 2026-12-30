#include "../game/ov020_effect.h"

extern int Ov020_AiFindFallbackTribute(int player, int forSummon);
extern int Ov020_GetSlotAttack(int player, int slot);

int Ov020_AiUsesTributeDoll(Ov020Effect *effect, Ov020Effect *unusedPrevious) {
    int tribute = Ov020_AiFindFallbackTribute(effect->player, 0);

    if (tribute == -1) {
        return 0;
    }
    /* The low byte is passed as player and as slot. */
    return Ov020_GetSlotAttack(tribute & 0xff, tribute & 0xff) < 2400;
}
