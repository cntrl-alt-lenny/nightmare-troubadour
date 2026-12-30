#include "../game/ov020_player.h"

extern int Ov020_CanSpecialSummon(int player);
extern int func_ov020_021c7c78(int player);
extern int Ov020_SlotHasEffect(int player, int slot, int effectId);
extern int func_ov020_021c43b8(int player, int slot);
extern int Ov020_CountFreeMonsterZones(int player);
extern int Ov020_CountListableCards(int player, int card, int filter);

int func_ov020_0223aef0(int player, int card) {
    int i;
    int hasLight;
    int hasDark;
    int count;
    int result;

    if (Ov020_CanSpecialSummon(player) == 0) {
        return 0;
    }
    if (func_ov020_021c7c78(player) == 0) {
        return 0;
    }
    if (Ov020_SlotHasEffect(player, 11, 0x14a0) != 0) {
        hasLight = 0;
        hasDark = 0;
        for (i = 0; i < 5; i++) {
            if (Ov020_GetSlot(player, i)->card.id != 0) {
                switch (func_ov020_021c43b8(player, i)) {
                case 1:
                    hasLight = 1;
                    break;
                case 2:
                    hasDark = 1;
                    break;
                }
            }
        }
        if (hasLight != 0 && hasDark != 0) {
            return 1;
        }
        return 0;
    }
    if (Ov020_CountFreeMonsterZones(player) == 0) {
        return 0;
    }
    result = 0;
    count = Ov020_CountListableCards(player, card, 0);
    if (count > 0 && Ov020_CountListableCards(player, card, 1) > 0) {
        result = 1;
    }
    return result;
}
