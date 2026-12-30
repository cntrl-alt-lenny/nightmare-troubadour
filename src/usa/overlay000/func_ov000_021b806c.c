#include "../game/ov000_object.h"
#include "../game/library_objects.h"
#include "../game/model_matrices.h"
#include "../game/ov000_shared.h"
#include "../game/model_globals.h"

extern void func_02035608(const Vec3 *);
extern void func_02035630(const Vec3 *);
extern void MI_Copy36B(const void *, void *);
extern void NNS_G3dGlbFlushP(void);
extern void NNS_G3dGeFlushBuffer(void);

void func_ov000_021b806c(Ov000Object *obj)
{
    Vec3 scale, pos;
    if (!obj->unkB4_1)
        return;
    scale.x = obj->unk5c;
    scale.y = obj->unk60;
    scale.z = 0x1000;
    pos.x = obj->unk64 - 0x80000;
    pos.y = -(obj->unk68 - 0x60000);
    pos.z = obj->unk6c;
    func_02035608(&scale);
    func_02035630(&pos);
    MI_Copy36B(obj->unk70, &gG3dGlobal_ModelRotation);
    gG3dGlobal.flags &= ~0xa4;
    NNS_G3dGlbFlushP();
    NNS_G3dGeFlushBuffer();
    func_ov000_021b6c14(&obj->render);
}
