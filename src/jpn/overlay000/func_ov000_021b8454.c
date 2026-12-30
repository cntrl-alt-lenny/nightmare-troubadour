#include "../game/ov000_shared.h"

extern int func_ov000_021b8590(Ov000_0225a844 *node);

void func_ov000_021b8454(void)
{
    Ov000_0225a844 *node = data_ov000_0226f6c4;
    Ov000_0225a844 *next;

    while (node != 0) {
        if (node->unk0(node->unk4) != 0) {
            next = node->unkC;
            func_ov000_021b8590(node);
            node = next;
        } else {
            node = node->unkC;
        }
    }
}
