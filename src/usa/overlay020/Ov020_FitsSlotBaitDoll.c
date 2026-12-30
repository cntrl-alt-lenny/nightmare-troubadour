#include "../game/ov020_effect.h"
#include "../game/ov020_player.h"

extern int Ov020_IsTrapMonster(int player, int slot);
extern int Card_IsMonster(int id);

int Ov020_FitsSlotBaitDoll(Ov020Effect *effect, int player, int slot) {
    if (slot < 5 && Ov020_IsTrapMonster(player, slot) == 0) {
        return 0;
    }
    if (Ov020_GetSlot(player, slot)->card.id == 0) {
        return 0;
    }
    if (Ov020_GetSlot(player, slot)->faceUp != 0) {
        return 0;
    }
    if (Card_IsMonster(Ov020_GetSlot(player, slot)->card.id) != 0) {
        return 0;
    }
    return effect->copy != Ov020_GetSlot(player, slot)->card.index * 2 + Ov020_GetSlot(player, slot)->card.player;
}
