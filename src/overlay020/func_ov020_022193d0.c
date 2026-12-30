#include "game/ov020_effect.h"

extern void Ov020_QueueShowCardEffect(int player, int cardId);

int func_ov020_022193d0(Ov020Effect *effect) {
    Ov020_QueueShowCardEffect(effect->player, effect->id);
    return 1;
}
