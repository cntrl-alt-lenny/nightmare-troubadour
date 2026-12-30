#include "../game/ov020_duel.h"

extern void Ov020_DeleteEffectNode(int index);

void func_ov020_021bb34c(void) {
    u16 index;
    u16 next;
    int player;
    int slot;

    for (player = 0; player < 2; player++) {
        for (slot = 0; slot <= 11; slot++) {
            if (slot == 11 || Ov020_GetSlot(player, slot)->card.id != 0) {
                index = Ov020_GetSlot(player, slot)->chain;
                while (index != 0) {
                    Ov020Node *node = &data_ov020_0227fe14[index];

                    next = node->next;
                    switch (node->kind) {
                    case 0:
                        Ov020_DeleteEffectNode(index);
                        break;
                    case 1:
                    case 2:
                        if (node->parameter != 0) {
                            node->parameter = (u16)(node->parameter - 1);
                        } else {
                            Ov020_DeleteEffectNode(index);
                        }
                        break;
                    }
                    index = next;
                }
            }
        }
    }
}
