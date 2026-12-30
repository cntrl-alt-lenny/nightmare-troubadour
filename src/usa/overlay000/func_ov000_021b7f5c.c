#include "../game/ov000_object.h"
#include "../game/library_objects.h"

extern int func_ov000_021b7108(Ov000Texture *texture);
extern void func_02034ae0(G3dModel *model);
extern void func_020348c4(G3dModel *model);
extern void DC_StoreAll(void);
extern int func_02034b48(G3dModel *model, G3dTex *tex, u32 listIndex, u32 texIndex);
extern int func_0203491c(void *obj, void *texture, int, int);

void func_ov000_021b7f5c(Ov000Object *model, Ov000Texture *texture)
{
    void *obj = model->unk54;

    func_ov000_021b7108(texture);
    func_02034ae0(obj);
    func_020348c4(obj);
    DC_StoreAll();
    func_02034b48(obj, texture->unk0, 0, 0);
    func_0203491c(obj, texture->unk0, 0, 0);
    model->unk58 = texture;
    model->unkB4_1 = 1;
}
