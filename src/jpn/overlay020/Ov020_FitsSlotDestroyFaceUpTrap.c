#include "../game/ov020_effect.h"
#include "../game/ov020_player.h"

extern int Ov020_IsTrapMonster(int player, int slot);
extern u32 Card_GetType(int id);

int Ov020_FitsSlotDestroyFaceUpTrap(Ov020Effect *unusedEffect, int player, int slot) {
    u16 id = Ov020_GetSlot(player, slot)->card.id;

    if (slot < 5) {
        if (Ov020_IsTrapMonster(player, slot) == 0) {
            return 0;
        }
    }
    if (id == 0) {
        return 0;
    }
    if (Ov020_GetSlot(player, slot)->faceUp == 0) {
        return 0;
    }
    return Card_GetType(id) == 0x17;
}
