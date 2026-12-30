#include "../game/ov020_effect.h"
#include "../game/ov020_player.h"

extern int func_ov020_021bdc08(int player, int slot, int cardId);
extern int Ov020_GetEquippedSlot(int player, int slot);
extern int func_ov020_021be07c(int player, int slot);
extern int func_ov020_021ba370(int player, int slot, int targetPlayer, int targetSlot);

int Ov020_FitsSlotTailorOfTheFickle(Ov020Effect *unusedEffect, int player, int slot) {
    int i;
    int j;
    int link;
    int id;

    if (slot < 5 || slot > 10) {
        return 0;
    }
    id = Ov020_GetSlot(player, slot)->card.id;
    if (id == 0) {
        return 0;
    }
    if (func_ov020_021bdc08(player, slot, id) == 0) {
        return 0;
    }
    link = Ov020_GetEquippedSlot(player, slot);
    if (link != 0xffff) {
        for (i = 0; i < 2; i++) {
            for (j = 0; j < 5; j++) {
                if (link != (u16)((u8)i | ((u8)j << 8)) && func_ov020_021be07c(i, j) != 0 &&
                        func_ov020_021ba370(player, slot, i, j) != 0) {
                    return 1;
                }
            }
        }
    }
    return 0;
}
