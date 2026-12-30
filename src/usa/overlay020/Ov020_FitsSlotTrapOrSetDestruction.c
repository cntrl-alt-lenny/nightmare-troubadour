#include "../game/ov020_effect.h"
#include "../game/ov020_player.h"

extern int Ov020_IsTrapMonster(int player, int slot);
extern u32 Card_GetType(int id);
extern int Card_IsMonster(int id);

int Ov020_FitsSlotTrapOrSetDestruction(Ov020Effect *unusedEffect, int player, int slot) {
    u16 id = Ov020_GetSlot(player, slot)->card.id;

    if (id == 0) {
        return 0;
    }
    if (slot < 5 && Ov020_IsTrapMonster(player, slot) == 0) {
        return 0;
    }
    if (slot == 10) {
        return 0;
    }
    if (Ov020_GetSlot(player, slot)->faceUp != 0) {
        return Card_GetType(id) == 0x17;
    }
    return Card_IsMonster(id) == 0;
}
