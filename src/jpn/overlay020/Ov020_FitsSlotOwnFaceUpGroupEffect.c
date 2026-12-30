#include "../game/ov020_effect.h"
#include "../game/ov020_player.h"

extern int func_ov020_021c4a50(int player, int slot);
extern int func_ov020_021c4a60(int player, int slot);
extern u32 Card_GetKind(int id);

int Ov020_FitsSlotOwnFaceUpGroupEffect(Ov020Effect *effect, int player, int slot) {
    if (player != effect->player) {
        return 0;
    }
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
    case 0x153d:
    case 0x15ae:
        return 1;
    case 0x1409:
        return func_ov020_021c4a50(player, slot) == 7 ? 1 : 0;
    case 0x14df:
        if (func_ov020_021c4a50(player, slot) == 1 && func_ov020_021c4a60(player, slot) >= 5) {
            return 1;
        }
        return 0;
    case 0x16a3:
        switch (Ov020_GetSlot(player, slot)->card.id) {
        case 0x1532:
        case 0x161e:
        case 0x1656:
        case 0x1685:
        case 0x1686:
            return 1;
        }
        break;
    case 0x17ab:
        if (Card_GetKind(Ov020_GetSlot(player, slot)->card.id) == 0 &&
                func_ov020_021c4a60(player, slot) == 2) {
            return 1;
        }
        return 0;
    case 0x17ac:
        if (Card_GetKind(Ov020_GetSlot(player, slot)->card.id) == 0 &&
                func_ov020_021c4a60(player, slot) == 1) {
            return 1;
        }
        return 0;
    case 0x1882:
        return func_ov020_021c4a50(player, slot) == 0xb ? 1 : 0;
    }
    return 0;
}
