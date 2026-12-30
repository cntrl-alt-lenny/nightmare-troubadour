#include "../game/ov000_object.h"
#include "../game/library_objects.h"

extern int func_ov000_021b7008(Ov000Texture *texture);
extern void func_02034aa0(G3dModel *model);
extern void func_02034884(G3dModel *model);
extern void DC_StoreAll(void);
extern int func_02034b08(G3dModel *model, G3dTex *tex, u32 listIndex, u32 texIndex);
extern int func_020348dc(void *obj, void *texture, int, int);

void func_ov000_021b7e5c(Ov000Object *model, Ov000Texture *texture)
{
    void *obj = model->unk54;

    func_ov000_021b7008(texture);
    func_02034aa0(obj);
    func_02034884(obj);
    DC_StoreAll();
    func_02034b08(obj, texture->unk0, 0, 0);
    func_020348dc(obj, texture->unk0, 0, 0);
    model->unk58 = texture;
    model->unkB4_1 = 1;
}
