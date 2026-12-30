#include "game/ov000_object.h"

extern int func_ov000_021b91b4(Ov000Texture *texture);
extern void func_02036c2c(void *obj);
extern void func_02036a10(void *obj);
extern void DC_StoreAll(void);
extern int func_02036c94(void *obj, void *texture, int, int);
extern int func_02036a68(void *obj, void *texture, int, int);

void func_ov000_021ba008(Ov000Object *model, Ov000Texture *texture)
{
    void *obj = model->unk54;

    func_ov000_021b91b4(texture);
    func_02036c2c(obj);
    func_02036a10(obj);
    DC_StoreAll();
    func_02036c94(obj, texture->unk0, 0, 0);
    func_02036a68(obj, texture->unk0, 0, 0);
    model->unk58 = texture;
    model->unkB4_1 = 1;
}
