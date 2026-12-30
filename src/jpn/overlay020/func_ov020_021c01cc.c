#include "../game/ov020_player.h"

extern int Ov020_SlotHasEffect(int player, int slot, int effectId);
extern int func_ov020_021c0b98(int cardId);
extern int Ov020_SlotHasEffectKind(int player, int slot, int effectId, int kind);
extern int func_ov020_021bac48(int player, int slot, int sourceId);

int func_ov020_021c01cc(int player, int slot) {
    /* The original makes these two calls and ignores their results. */
    Ov020_GetSlot(player, slot);
    Ov020_GetSlot(player, slot);
    if (((Ov020_GetSlot(player, slot)->flags >> 21) & 1) == 0) {
        return 0;
    }
    if (Ov020_SlotHasEffect(player, 11, 0x15ff) != 0) {
        return 0;
    }
    if (((Ov020_GetSlot(player, slot)->flags >> 22) & 1) == 0) {
        if ((~((Ov020_GetSlot(player, slot)->flags >> 1) & 1) &
             (Ov020_GetSlot(player, slot)->faceUp &
              ~((Ov020_GetSlot(player, slot)->flags >> 5) & 1))) != 0) {
            switch (Ov020_GetSlot(player, slot)->card.id) {
            case 0x174f:
                if (func_ov020_021c0b98(0x10f4) == 0) {
                    break;
                }
                /* fall through */
            case 0x1411:
            case 0x170a:
            case 0x1723:
                return 0;
            }
        }
        if (Ov020_SlotHasEffectKind(player, slot, 0x16cb, 4) != 0) {
            return 0;
        }
        if (func_ov020_021bac48(player, slot, 0x1661) != 0) {
            return 0;
        }
        if (Ov020_SlotHasEffect(player, slot, 0x18cb) != 0) {
            return 0;
        }
    }
    return 1;
}
