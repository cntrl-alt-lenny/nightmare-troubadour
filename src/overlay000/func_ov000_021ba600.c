#include "game/ov000_shared.h"

extern Ov000_0225a844 *data_ov000_0225a844;
extern int func_ov000_021ba73c(Ov000_0225a844 *node);

void func_ov000_021ba600(void)
{
    Ov000_0225a844 *node = data_ov000_0225a844;
    Ov000_0225a844 *next;

    while (node != 0) {
        if (node->unk0(node->unk4) != 0) {
            next = node->unkC;
            func_ov000_021ba73c(node);
            node = next;
        } else {
            node = node->unkC;
        }
    }
}
