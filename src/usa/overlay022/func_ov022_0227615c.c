#include <nitro/fx_mtx.h>
#include <nitro/mi.h>
#include "../game/model_globals.h"
#include "../game/model_resources.h"
#include "../game/model_matrices.h"
#include <nitro/vec.h>

extern const Vec3 data_ov022_0227ea24;
extern const Vec3 data_ov022_0227ea30;

extern void func_02041500(struct MtxFx33 *, int, int);
extern void func_02035608(const Vec3 *src);
extern void func_02035630(const Vec3 *src);
extern void NNS_G3dGlbFlushP(void);
extern void func_02037ed8(G3dRenderObj *obj);

void func_ov022_0227615c(Ov022_0225f320 *arg0, int x, int y, u32 frame)
{
    if (arg0->unk0 == 0) {
        return;
    }
    arg0->unk10.jntAnm->unk00 = (frame << 12) % (arg0->unk10.jntAnm->data->frameCount << 12);
    {
        Vec3 scale = data_ov022_0227ea24;
        Vec3 pos = data_ov022_0227ea30;
        struct MtxFx33 rotation;

        pos.x = x << 12;
        pos.y = y << 12;
        func_02041500(&rotation, 0x1000, 0);
        MI_Copy36B(&rotation, &gG3dGlobal_ModelRotation);
        gG3dGlobal.flags &= ~0xa4;
        func_02035608(&scale);
        func_02035630(&pos);
        NNS_G3dGlbFlushP();
        func_02037ed8(&arg0->unk10);
    }
}
