#include "../game/ov000_object.h"
#include "../game/library_objects.h"

extern int func_ov000_021b7108(Ov000Texture *texture);
extern void func_02034ae0(G3dModel *model);
extern int func_02034b48(G3dModel *model, G3dTex *tex, u32 listIndex, u32 texIndex);

void func_ov000_021b7fc8(Ov000Object *model, Ov000Texture *texture)
{
    void *obj = model->unk54;

    func_ov000_021b7108(texture);
    func_02034ae0(obj);
    func_02034b48(obj, texture->unk0, 0, 0);
    model->unk58 = texture;
    model->unkB4_1 = 1;
}
