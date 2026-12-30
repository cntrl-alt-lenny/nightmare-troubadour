#include <nitro/fx_mtx.h>
#include <nitro/mi.h>
#include "../game/model_globals.h"
#include "../game/model_resources.h"
#include "../game/model_matrices.h"
#include <nitro/vec.h>

extern const Vec3 data_ov022_0227c824;
extern const Vec3 data_ov022_0227c830;

extern void func_020414c0(struct MtxFx33 *, int, int);
extern void func_020355c8(const Vec3 *src);
extern void func_020355f0(const Vec3 *src);
extern void NNS_G3dGlbFlushP(void);
extern void func_02037e98(G3dRenderObj *obj);

void func_ov022_02273f54(Ov022_0225f320 *arg0, int x, int y, u32 frame)
{
    if (arg0->unk0 == 0) {
        return;
    }
    arg0->unk10.jntAnm->unk00 = (frame << 12) % (arg0->unk10.jntAnm->data->frameCount << 12);
    {
        Vec3 scale = data_ov022_0227c824;
        Vec3 pos = data_ov022_0227c830;
        struct MtxFx33 rotation;

        pos.x = x << 12;
        pos.y = y << 12;
        func_020414c0(&rotation, 0x1000, 0);
        MI_Copy36B(&rotation, &gG3dGlobal_ModelRotation);
        gG3dGlobal.flags &= ~0xa4;
        func_020355c8(&scale);
        func_020355f0(&pos);
        NNS_G3dGlbFlushP();
        func_02037e98(&arg0->unk10);
    }
}
