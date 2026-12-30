#include "../game/ov020_duel.h"

void func_ov020_021baf80(int oldSource, u16 newSource) {
    int oldPlayer = oldSource & 0xff;
    int oldSlot = (oldSource >> 8) & 0xff;
    int player;
    int slot;
    u16 index;

    for (player = 0; player < 2; player++) {
        for (slot = 0; slot <= 10; slot++) {
            if (Ov020_GetSlot(player, slot)->card.id != 0) {
                index = Ov020_GetSlot(player, slot)->chain;
                while (index != 0) {
                    Ov020Node *node = &data_ov020_0227fe14[index];

                    index = node->next;
                    if (node->kind >= 6) {
                        u32 source = node->pair;
                        u16 place = source;
                        int sourcePlayer = source & 0xff;
                        int sourceSlot = (place >> 8) & 0xff;

                        if (sourcePlayer == oldPlayer && sourceSlot == oldSlot) {
                            node->pair = newSource;
                        }
                    }
                }
            }
        }
    }
}
