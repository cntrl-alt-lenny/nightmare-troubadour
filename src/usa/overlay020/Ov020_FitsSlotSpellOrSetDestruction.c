#include "../game/ov020_effect.h"
#include "../game/ov020_player.h"

extern u32 Card_GetType(int id);

int Ov020_FitsSlotSpellOrSetDestruction(Ov020Effect *effect, int player, int slot) {
    u16 id = Ov020_GetSlot(player, slot)->card.id;

    if (id == 0) {
        return 0;
    }
    if (slot < 5 || slot > 10) {
        return 0;
    }
    if (Ov020_GetSlot(player, slot)->faceUp != 0) {
        if (Card_GetType(id) == 0x17) {
            return 0;
        }
    }
    if (effect->copy == Ov020_GetSlot(player, slot)->card.player + Ov020_GetSlot(player, slot)->card.index * 2) {
        return 0;
    }
    return 1;
}
