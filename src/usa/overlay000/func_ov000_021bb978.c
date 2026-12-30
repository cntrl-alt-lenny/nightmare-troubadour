#include "../game/ov000_object.h"

extern int func_ov000_021bbb70(Ov000TextureNode *block);

void func_ov000_021bb978(void) {
    Ov000TextureNode *block = data_ov000_022718b0.unk4;

    while (block != 0) {
        Ov000TextureNode *next = block->next;

        func_ov000_021bbb70(block);
        block = next;
    }
}
