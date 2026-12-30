#include "game/ov020_effect.h"

extern u32 Card_GetType(int id);
extern int Card_IsMonster(int id);
extern int func_ov020_021c0420(int a, int b, int c);

int Ov020_IsSlotUnaffectedByEffect(Ov020Effect *effect, int player, int slot) {
    if (Card_GetType(effect->id) == 0x16 ||
            (slot >= 5 && slot < 10 && Card_IsMonster(effect->id) != 0)) {
        return func_ov020_021c0420(player, slot, player != effect->player);
    }
    return 0;
}
