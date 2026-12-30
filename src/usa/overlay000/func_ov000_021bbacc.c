#include "../game/ov000_object.h"

int func_ov000_021bbacc(int id) {
    Ov000TextureNode *block;

    for (block = data_ov000_022718b0.unk4; block != 0; block = block->next) {
        if (block->unk4 == id && block->unk6 != 0) {
            return 1;
        }
    }
    return 0;
}
