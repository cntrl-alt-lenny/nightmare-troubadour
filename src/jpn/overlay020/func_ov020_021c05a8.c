#include "../game/ov020_duel_info.h"
#include "../game/ov020_player.h"
#include "../game/ov020_turn_view.h"

extern int func_ov020_021be250(int player, int slot);
extern int Ov020_SlotHasEffect(int player, int slot, int effectId);
extern int func_ov020_021bac78(int player, int slot, int sourceId);
extern int Ov020_CountActiveCards(int id);
extern int func_ov020_021c4a50(int player, int slot);
extern int Ov020_IsSlotProhibited(int player, int slot);
extern int func_ov020_021c23c8(int player, int cardId);
extern int func_ov020_021bac48(int player, int slot, int sourceId);

int func_ov020_021c05a8(int player, int slot) {
    int immunity = func_ov020_021be250(player, slot);

    if (Ov020_GetSlot(player, slot)->card.id == 0) {
        return 0;
    }
    if ((Ov020_GetSlot(player, slot)->flags >> 20) & 1) {
        if (player == gOv020_DuelInfo.localPlayer) {
            data_ov020_0227f9cc.actionBlockReason = 3;
        }
        return 0;
    }
    if (Ov020_SlotHasEffect(player, 11, 0x12ce) == 0 &&
            Ov020_SlotHasEffect(player, 11, 0x131e) == 0 &&
            func_ov020_021bac78(player, slot, 0x1103) == 0 &&
            func_ov020_021bac78(player, slot, 0x1243) == 0 &&
            func_ov020_021bac78(player, slot, 0x14b2) == 0 &&
            func_ov020_021bac78(player, slot, 0x1743) == 0 &&
            Ov020_CountActiveCards(0x1284) -
                    (Ov020_GetSlot(player, slot)->card.id == 0x1284) <= 0 &&
            Ov020_SlotHasEffect(player, slot, 0x17b3) == 0 &&
            !(Ov020_CountActiveCards(0x10ef) != 0 &&
                    Ov020_GetSlot(player, slot)->faceUp != 0 &&
                    func_ov020_021c4a50(player, slot) == 1) &&
            !(Ov020_CountActiveCards(0x15fb) != 0 &&
                    Ov020_GetSlot(player, slot)->faceUp != 0)) {
        if (Ov020_IsSlotProhibited(player, slot) != 0) {
            if (player == gOv020_DuelInfo.localPlayer) {
                data_ov020_0227f9cc.actionBlockReason = 0x10;
            }
            return 0;
        }
        if ((~((Ov020_GetSlot(player, slot)->flags >> 1) & 1) &
                    (Ov020_GetSlot(player, slot)->faceUp &
                     ~((Ov020_GetSlot(player, slot)->flags >> 5) & 1))) == 0 ||
                Ov020_SlotHasEffect(player, slot, 0x1419) == 0) {
            if ((immunity & 2) != 0 ||
                    (func_ov020_021c23c8(1 - player, 0x165e) == 0 &&
                     func_ov020_021c23c8(1 - player, 0x187c) == 0)) {
                if (func_ov020_021bac48(player, slot, 0x1842) == 0) {
                    return 1;
                }
            }
        }
    }
    if (player == gOv020_DuelInfo.localPlayer) {
        data_ov020_0227f9cc.actionBlockReason = 0x12;
    }
    return 0;
}
