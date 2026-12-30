#include "../game/ov020_effect.h"

extern int func_ov020_021bde74(int side, int slot, int id, int sourceSlot, int check);

int Ov020_CanEffectDestroySlot(Ov020Effect *card, int side, int slot, int check) {
    return func_ov020_021bde74(side, slot, card->id, card->slot, check);
}
