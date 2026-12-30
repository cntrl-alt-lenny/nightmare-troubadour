#include "game/ov000_object.h"

extern void *func_020270d8(int id);
extern Ov000Texture *func_ov000_021b9650(int unk0, void *file);
extern int func_ov000_021b92ac(Ov000Texture *texture);
extern int func_ov000_021bdc9c(Ov000TextureNode *block);

int func_ov000_021bdad8(int id, Ov000Texture **out) {
    Ov000TextureNode *block;
    Ov000TextureNode newBlock;

    for (block = data_ov000_0225a850.unk4; block != 0; block = block->next) {
        if (block->unk4 == id) {
            block->unk6++;
            *out = block->unk0;
            return 1;
        }
    }
    newBlock.unk0 = func_ov000_021b9650(0, func_020270d8(id));
    newBlock.unk4 = id;
    func_ov000_021b92ac(newBlock.unk0);
    func_ov000_021bdc9c(&newBlock);
    *out = newBlock.unk0;
    return 0;
}
