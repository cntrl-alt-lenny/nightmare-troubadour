#include "../game/ov020_duel.h"

void func_ov020_021bb048(int player, int slot, int index, int kind, int value) {
    Ov020Node *node = &data_ov020_0227fe14[index];

    if (node->kind == 0) {
        node->pair = 0;
    } else if (node->kind >= 6 && kind < 6) {
        u32 source = node->pair;
        u16 place = source;

        node->pair = Ov020_GetSlot(source & 0xff, (place >> 8) & 0xff)->card.id;
    }
    node->kind = (u16)kind;
    node->value = value;
}
