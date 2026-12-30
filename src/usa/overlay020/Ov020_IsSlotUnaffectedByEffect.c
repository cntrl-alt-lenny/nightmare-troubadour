#include "../game/ov020_effect.h"

extern u32 Card_GetType(int id);
extern int Card_IsMonster(int id);

int Ov020_IsSlotUnaffectedByEffect(Ov020Effect *effect, int player, int slot) {
    if (Card_GetType(effect->id) == 0x16 ||
            (slot >= 5 && slot < 10 && Card_IsMonster(effect->id) != 0)) {
        return Ov020_IsUnaffectedBySpell(player, slot, player != effect->player);
    }
    return 0;
}
