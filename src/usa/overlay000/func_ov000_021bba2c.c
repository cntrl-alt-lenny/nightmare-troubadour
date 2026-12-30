#include "../game/ov000_object.h"

extern void *func_02026f30(int id);
extern int func_ov000_021b7200(Ov000Texture *texture);

int func_ov000_021bba2c(int id, Ov000Texture **out) {
    Ov000TextureNode *block;
    Ov000TextureNode newBlock;

    for (block = data_ov000_022718b0.unk4; block != 0; block = block->next) {
        if (block->unk4 == id) {
            block->unk6++;
            *out = block->unk0;
            return 1;
        }
    }
    newBlock.unk0 = func_ov000_021b75a4(0, func_02026f30(id));
    newBlock.unk4 = id;
    func_ov000_021b7200(newBlock.unk0);
    func_ov000_021bbbf0(&newBlock);
    *out = newBlock.unk0;
    return 0;
}
