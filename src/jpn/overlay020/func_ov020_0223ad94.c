#include "../game/ov020_player.h"

extern int func_ov020_0223aedc(int card);
extern int Ov020_CanSpecialSummon(int player);
extern int func_ov020_021c7b34(int player);
extern int Ov020_SlotHasEffect(int player, int slot, int effectId);
extern int func_ov020_021c4a50(int player, int slot);
extern u32 Card_GetAttribute(int id);
extern int func_ov020_021c41d4(int a, int b, int c);
extern int Ov020_CountFreeMonsterZones(int player);
extern int Ov020_CountListableCards(int player, int card, int filter);

int func_ov020_0223ad94(int player, int card) {
    int remaining = func_ov020_0223aedc(card);
    int useField = Ov020_SlotHasEffect(player, 11, 0x14a0);
    int i;
    int matches;

    if (Ov020_CanSpecialSummon(player) == 0) {
        return 0;
    }
    if (func_ov020_021c7b34(player) == 0) {
        return 0;
    }
    if (Ov020_CountFreeMonsterZones(player) == 0 && useField == 0) {
        return 0;
    }
    if (useField != 0) {
        for (i = 0; i < 5; i++) {
            if (Ov020_GetSlot(player, i)->card.id != 0) {
                if (card == 0x1466) {
                    matches = func_ov020_021c4a50(player, i) == 3;
                } else {
                    matches = func_ov020_021c41d4(player, i, Card_GetAttribute(card));
                }
                if (matches != 0) {
                    if (--remaining == 0) {
                        return 1;
                    }
                }
            }
        }
        return 0;
    }
    return Ov020_CountListableCards(player, card, 0) >= remaining;
}
