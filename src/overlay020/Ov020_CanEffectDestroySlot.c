#include "game/ov020_effect.h"

extern int func_ov020_021c006c(int side, int slot, int id, int sourceSlot, int check);

int Ov020_CanEffectDestroySlot(Ov020Effect *card, int side, int slot, int check) {
    return func_ov020_021c006c(side, slot, card->id, card->slot, check);
}
