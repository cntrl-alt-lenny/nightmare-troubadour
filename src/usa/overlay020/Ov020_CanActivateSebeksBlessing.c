#include "../game/ov020_battle.h"
#include "../game/ov020_effect.h"

extern int func_ov020_021be1c0(int player, int slot);

int Ov020_CanActivateSebeksBlessing(Ov020Effect *effect, Ov020Effect *unusedContext) {
    DamageEvent *event = &effect->damage;

    if (effect->event != 0xf) {
        return 0;
    }
    if (gOv020_Battle.player != effect->player) {
        return 0;
    }
    if (gOv020_Battle.direct == 0) {
        return 0;
    }
    if (func_ov020_021be1c0(gOv020_Battle.player, gOv020_Battle.slot) == 0) {
        return 0;
    }
    return event->bits.amount != 0;
}
