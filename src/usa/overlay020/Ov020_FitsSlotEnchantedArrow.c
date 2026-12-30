#include "../game/ov020_effect.h"
#include "../game/ov020_player.h"

extern u32 Card_GetType(int id);
extern int func_ov020_021be1c0(int player, int slot);

int Ov020_FitsSlotEnchantedArrow(Ov020Effect *effect, int player, int slot) {
    int id = Ov020_GetSlot(player, slot)->card.id;

    if (id == 0) {
        return 0;
    }
    if (player == effect->player) {
        return 0;
    }
    if (slot < 5 || slot > 10) {
        return 0;
    }
    if (Card_GetType(id) == 0x17) {
        return 0;
    }
    if (Ov020_GetSlot(player, slot)->faceUp == 0) {
        return 0;
    }
    return func_ov020_021be1c0(player, slot) != 0;
}
