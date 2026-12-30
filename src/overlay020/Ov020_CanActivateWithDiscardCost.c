#include "game/ov020_effect.h"

typedef struct {
    u16 id;
    u16 player : 1;
    u16 unk2_1 : 15;
    u16 unk4_0 : 5;
    u16 unk4_5 : 8;
    u16 unk4_13 : 3;
} Unk_Effect;

extern int func_ov020_021ed83c(Unk_Effect *effect);
extern int Ov020_HasDiscardCostCards(int player, int count, int excludedCopy, int unk3, int unk4);

int Ov020_CanActivateWithDiscardCost(Ov020Effect *record, Ov020Effect *previous) {
    Unk_Effect *effect = (Unk_Effect *)record;
    int count = func_ov020_021ed83c(effect);

    return Ov020_HasDiscardCostCards(effect->player, count, effect->unk4_5, 0, 0) != 0;
}
