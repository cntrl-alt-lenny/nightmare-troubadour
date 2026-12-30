#include "../game/ov000_object.h"

extern int func_ov000_021b7008(Ov000Texture *texture);
extern int func_02034b08(G3dModel *model, G3dTex *tex, u32 listIndex, u32 texIndex);
extern int func_020348dc(void *obj, void *texture, int, int);

void func_ov000_021b7f14(Ov000Object *model, Ov000Texture *texture)
{
    void *obj = model->unk54;

    func_ov000_021b7008(texture);
    func_02034b08(obj, texture->unk0, 0, 0);
    func_020348dc(obj, texture->unk0, 0, 0);
    model->unk58 = texture;
    model->unkB4_1 = 1;
}
