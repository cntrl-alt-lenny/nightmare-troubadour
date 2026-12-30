#include "../game/ov000_object.h"

extern int func_ov000_021bba74(Ov000TextureNode *block);

void func_ov000_021bb87c(void) {
    Ov000TextureNode *block = data_ov000_0226f6d0.unk4;

    while (block != 0) {
        Ov000TextureNode *next = block->next;

        func_ov000_021bba74(block);
        block = next;
    }
}
