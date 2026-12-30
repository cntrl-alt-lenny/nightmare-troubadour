#include "game/ov000_object.h"

extern int func_ov000_021bdc1c(Ov000TextureNode *block);

void func_ov000_021bda24(void) {
    Ov000TextureNode *block = data_ov000_0225a850.unk4;

    while (block != 0) {
        Ov000TextureNode *next = block->next;

        func_ov000_021bdc1c(block);
        block = next;
    }
}
