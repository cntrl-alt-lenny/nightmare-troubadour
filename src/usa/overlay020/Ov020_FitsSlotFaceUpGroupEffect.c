#include "../game/ov020_effect.h"
#include "../game/ov020_player.h"
#include "../game/ov020_turn_view.h"

extern int func_ov020_021bc904(int player, int slot);

int Ov020_FitsSlotFaceUpGroupEffect(Ov020Effect *effect, int player, int slot) {
    if (slot >= 5) {
        return 0;
    }
    if (Ov020_GetSlot(player, slot)->card.id == 0) {
        return 0;
    }
    if (Ov020_GetSlot(player, slot)->faceUp == 0) {
        return 0;
    }
    if (Ov020_IsSlotUnaffectedByEffect(effect, player, slot) != 0) {
        return 0;
    }
    switch (effect->id) {
    case 0x12cb:
    case 0x16e1:
        return 1;
    case 0x17b6:
        return player == data_ov020_0227fc6c.turnPlayer;
    case 0x17b3:
        return func_ov020_021bc904(player, slot);
    case 0x1840:
        return Ov020_GetSlot(player, slot)->card.id == 0xfe5;
    }
    return 0;
}
