#include "../game/ov000_object.h"

extern int func_ov000_021bba74(Ov000TextureNode *block);

void func_ov000_021bb8b4(int id) {
    Ov000TextureNode *block;

    for (block = data_ov000_0226f6d0.unk4; block != 0; block = block->next) {
        if (block->unk4 == id) {
            block->unk6--;
            if (block->unk6 == 0) {
                func_ov000_021bba74(block);
            }
            return;
        }
    }
}
