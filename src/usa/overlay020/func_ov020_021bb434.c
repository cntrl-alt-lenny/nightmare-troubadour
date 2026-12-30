#include "../game/ov020_card_word.h"
#include "../game/ov020_duel.h"

extern void Ov020_DeleteEffectNode(int index);

void func_ov020_021bb434(Ov020CardWord *card) {
    int player;
    int slot;
    int index;
    int next;
    int copy = card->index * 2 + card->player;

    for (player = 0; player < 2; player++) {
        for (slot = 5; slot <= 10; slot++) {
            if (Ov020_GetSlot(player, slot)->card.id == 0x1368) {
                Ov020Slot *a = Ov020_GetSlot(player, slot);
                Ov020Slot *b = Ov020_GetSlot(player, slot);

                if (~((a->flags >> 1) & 1) & (b->faceUp & ~((Ov020_GetSlot(player, slot)->flags >> 5) & 1))) {
                    index = Ov020_GetSlot(player, slot)->chain;
                    while (index != 0) {
                        Ov020Node *node = &data_ov020_0227fe14[index];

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
