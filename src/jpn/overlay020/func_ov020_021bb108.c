#include "../game/ov020_duel.h"

extern void Ov020_DeleteEffectNode(int index);

void func_ov020_021bb108(void) {
    u16 index;
    u16 next;
    int player;
    int slot;

    for (player = 0; player < 2; player++) {
        for (slot = 0; slot <= 11; slot++) {
            if (slot == 11 || Ov020_GetSlot(player, slot)->card.id != 0) {
                index = Ov020_GetSlot(player, slot)->chain;
                while (index != 0) {
                    Ov020Node *node = &data_ov020_0227fb74[index];

                    next = node->next;
                    if (node->kind == 4) {
                        Ov020_DeleteEffectNode(index);
                    } else if (node->kind >= 6) {
                        u16 source = node->pair;

                        switch (Ov020_GetSlot(source & 0xff, (source >> 8) & 0xff)->card.id) {
                        case 0x1561:
                        case 0x1852:
                            Ov020_DeleteEffectNode(index);
                            break;
                        }
                    }
                    index = next;
                }
            }
        }
    }
}
