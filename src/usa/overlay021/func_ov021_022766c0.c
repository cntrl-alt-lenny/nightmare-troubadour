#include <nitro/mi.h>
#include "../game/model_globals.h"
#include "../game/model_matrices.h"
#include <nitro/vec.h>
#include "../game/ov021_shared.h"

extern const Vec3 data_ov021_022790e0;

extern void func_02041538(struct MtxFx33 *, int, int);
extern void func_02035608(const Vec3 *src);
extern void func_02035630(const Vec3 *src);
extern void NNS_G3dGlbFlushP(void);
extern void func_02037ed8(G3dRenderObj *obj);

void func_ov021_022766c0(Ov021_0225f894 *arg0, int x, int y, int frame, int flipped)
{
    if (arg0->unk0 == 0) {
        return;
    }
    arg0->unk10.jntAnm->unk00 = (frame << 12) % (arg0->unk10.jntAnm->data->frameCount << 12);
    {
        Vec3 scale = data_ov021_022790e0;
        Vec3 pos = {0, 0, 0};
        int rotation[9];

        pos.x = x << 12;
        pos.y = y << 12;
        func_02041538((struct MtxFx33 *)rotation, 0, flipped ? -0x1000 : 0x1000);
        MI_Copy36B(&rotation, &gG3dGlobal_ModelRotation);
        gG3dGlobal.flags &= ~0xa4;
        func_02035608(&scale);
        func_02035630(&pos);
        NNS_G3dGlbFlushP();
        func_02037ed8(&arg0->unk10);
    }
}
