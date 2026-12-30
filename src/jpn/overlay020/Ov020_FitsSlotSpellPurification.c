#include "../game/ov020_effect.h"
#include "../game/ov020_player.h"

extern u32 Card_GetType(int id);
extern u32 Card_GetIcon(int id);

int Ov020_FitsSlotSpellPurification(Ov020Effect *unusedEffect, int player, int slot) {
    int id = Ov020_GetSlot(player, slot)->card.id;

    if (Card_GetType(id) != 0x16) {
        return 0;
    }
    if (Card_GetIcon(id) != 4) {
        return 0;
    }
    return Ov020_GetSlot(player, slot)->faceUp != 0;
}
