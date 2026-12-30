#include "../game/ov020_effect.h"
#include "../game/ov020_player.h"

extern int Ov020_CanSpecialSummon(int player);
extern int Ov020_PassesRevivalMarkCheck(Ov020CardWord *card);
extern int func_ov020_02216d08(int fusionId);
extern int Ov020_CountFreeMonsterZones(int player);
extern int Ov020_CountListableCards(int player, int card, int filter);

int func_ov020_02252c94(Ov020Effect *effect, Ov020Effect *unusedPrevious) {
    int i;
    int materialCount;

    if (Ov020_CanSpecialSummon(effect->player) == 0) {
        return 0;
    }
    for (i = 0; i <= 4; i++) {
        if (Ov020_EffectFitsSlot(effect, effect->player, i) != 0 &&
            Ov020_PassesRevivalMarkCheck(&Ov020_GetSlot(effect->player, i)->card) != 0) {
            if (((Ov020_GetSlot(effect->player, i)->flags >> 21) & 1) +
                ((Ov020_GetSlot(effect->player, i)->flags >> 22) & 1)) {
                materialCount =
                    func_ov020_02216d08((u16)Ov020_GetSlot(effect->player, i)->card.id);
                if (Ov020_CountFreeMonsterZones(effect->player) + 1 < materialCount) {
                    if (materialCount ==
                        Ov020_CountListableCards(effect->player, effect->id,
                                                 (u16)((u8)effect->player | ((u8)i << 8)))) {
                        return 1;
                    }
                }
            }
        }
    }
    return 0;
}
