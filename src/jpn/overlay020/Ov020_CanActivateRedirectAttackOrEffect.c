#include "../game/ov020_battle.h"

extern int Ov020_TargetsOneMonsterSlot(Ov020Effect *effect);
extern int Card_IsMonster(int id);
extern int func_ov020_021be07c(int player, int slot);
extern int Ov020_IsAlternateEffectTarget(Ov020Effect *effect, int player, int slot);

int Ov020_CanActivateRedirectAttackOrEffect(Ov020Effect *effect, Ov020Effect *previous) {
    int i;

    if (previous != 0 && Ov020_TargetsOneMonsterSlot(previous) != 0 &&
            effect->player != (previous->player ^ previous->swapPlayer) &&
            Card_IsMonster(previous->id) == 0 &&
            effect->player == (u8)Ov020_GetTargetSlot(previous, 0)) {
        int location = Ov020_GetTargetSlot(previous, 0);
        u8 slot = (u8)((u16)location >> 8);

        if (slot <= 4) {
            for (i = 0; i < 5; i++) {
                if (func_ov020_021be07c(effect->player, i) != 0 &&
                        Ov020_IsAlternateEffectTarget(previous, effect->player, i) != 0) {
                    return 2;
                }
            }
        }
    }
    if ((effect->event == 0x12 || effect->event == 0x13) && gOv020_Battle.direct == 0 &&
            gOv020_Battle.player != effect->player && gOv020_Battle.other == effect->player) {
        return 1;
    }
    return 0;
}
