#include "../game/ov020_effect.h"

extern int func_ov020_021eb500(Ov020Effect *effect);
extern int func_ov020_021f15d4(int player, int count, int excludedCopy, int unk3, int unk4);
extern int Ov020_CountListableCards(int player, int card, int filter);

int Ov020_CanActivateSpellReproduction(Ov020Effect *effect, Ov020Effect *unusedContext) {
    if (func_ov020_021f15d4(effect->player, func_ov020_021eb500(effect), effect->copy, 0, 1) != 0) {
        return Ov020_CountListableCards(effect->player, effect->id, 0) > 0 ? 1 : 0;
    }
    return 0;
}
