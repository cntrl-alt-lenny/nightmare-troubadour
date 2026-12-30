#include "game/ov020_duel.h"

typedef struct {
    u32 unk0 : 13;
    u32 unk0_13 : 1;
    u32 unk0_14 : 8;
    u32 unk0_22 : 7;
    u32 unk0_29 : 3;
} Unk_021bd4e8;

extern void Ov020_DeleteEffectNode(int index);

void func_ov020_021bd4e8(Unk_021bd4e8 *card) {
    int player;
    int slot;
    int index;
    int next;
    int copy = card->unk0_22 * 2 + card->unk0_13;

    for (player = 0; player < 2; player++) {
        for (slot = 5; slot <= 10; slot++) {
            if (Ov020_GetSlot(player, slot)->card.id == 0x1368) {
                Ov020Slot *a = Ov020_GetSlot(player, slot);
                Ov020Slot *b = Ov020_GetSlot(player, slot);

                if (~((a->flags >> 1) & 1) & (b->faceUp & ~((Ov020_GetSlot(player, slot)->flags >> 5) & 1))) {
                    index = Ov020_GetSlot(player, slot)->chain;
                    while (index != 0) {
                        Ov020Node *node = &data_ov020_022821f4[index];

                        next = node->next;
                        if (node->kind == 3 && node->pair == 0x1368 && node->value == copy) {
                            Ov020_DeleteEffectNode(index);
                        }
                        index = next;
                    }
                }
            }
        }
    }
}
