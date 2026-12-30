#include "../game/ov020_player.h"

extern int Ov020_IsUnaffectedBySpell(int a, int b, int c);
extern int Card_HasSameName(int first, int second);
extern int Ov020_SlotHasEffectValue(int player, int slot, int effectId, int value);

int Ov020_IsSlotProhibited(int player, int slot) {
    int i;
    int j;
    int id = Ov020_GetSlot(player, slot)->card.id;

    if (id == 0) {
        return 0;
    }
    for (i = 0; i < 2; i++) {
        if (Ov020_IsUnaffectedBySpell(player, slot, player != i) == 0) {
            for (j = 5; j < 10; j++) {
                if (Ov020_GetSlot(i, j)->card.id == 0x1368 &&
                        (~((Ov020_GetSlot(i, j)->flags >> 1) & 1) &
                         (Ov020_GetSlot(i, j)->faceUp &
                          ~((Ov020_GetSlot(i, j)->flags >> 5) & 1))) != 0 &&
                        Card_HasSameName(id, Ov020_GetSlot(i, j)->counter) != 0) {
                    int value = Ov020_GetSlot(player, slot)->card.player +
                            Ov020_GetSlot(player, slot)->card.index * 2;
                    if (Ov020_SlotHasEffectValue(i, j, 0x1368, value) == 0) {
                        return 1;
                    }
                }
            }
        }
    }
    return 0;
}
