#include "../game/ov020_duel.h"

u16 Ov020_GetCaptureSource(int player, int slot) {
    u16 index = Ov020_GetSlot(player, slot)->chain;

    while (index != 0) {
        Ov020Node *node = &data_ov020_0227fb74[index];

        index = node->next;
        if (node->kind == 13) {
            return node->pair;
        }
    }
    return 0xffff;
}
