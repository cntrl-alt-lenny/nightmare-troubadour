#include "game/library_objects.h"
#include "game/ov000_shared.h"
#include "nitro/vec.h"
#include "game/model_matrices.h"

typedef struct {
    int unk0;
    int unk4;
} Ov000ObjView;

typedef struct {
    int unk0;
    char pad4[8];
    Ov000Unk *unkC;
    char pad10[4];
    Ov000Unk *unk14;
    char pad18[4];
    Ov000ObjView unk1C;
} Unk_0225f8ec;

extern const Vec3 data_ov019_0225fdfc;
extern const Vec3 data_ov019_0225fe14;
extern G3dGlobal gG3dGlobal;

extern void func_ov000_021b8c98(Ov000Unk *obj, unsigned int value);
extern void func_ov000_021b8c80(Ov000Unk *obj, u32 value);
extern void func_ov000_021b8cec(Ov000Unk *obj);
struct MtxFx33;
extern void MTX_Identity33_(struct MtxFx33 *mtx);
extern void func_02037754(Vec3 *);
extern void func_0203777c(Vec3 *);
extern void NNS_G3dGlbFlushP(void);
extern void func_0203a024(Ov000Obj *obj);

void func_ov019_0225f8ec(Unk_0225f8ec *arg0, int unused2, int unused3, int unused4)
{
    if (arg0->unk0 == 0) {
        return;
    }
    func_ov000_021b8c98(arg0->unkC, 1);
    func_ov000_021b8c80(arg0->unkC, 1);
    func_ov000_021b8cec(arg0->unkC);
    func_ov000_021b8c98(arg0->unk14, 1);
    func_ov000_021b8c80(arg0->unk14, 1);
    func_ov000_021b8cec(arg0->unk14);
    {
        Vec3 scale = data_ov019_0225fdfc;
        Vec3 pos = data_ov019_0225fe14;
        int rotation[9];

        MTX_Identity33_((struct MtxFx33 *)rotation);
        MI_Copy36B(rotation, &gG3dGlobal_ModelRotation);
        gG3dGlobal.flags &= ~0xa4;
        func_02037754(&scale);
        func_0203777c(&pos);
        NNS_G3dGlbFlushP();
        func_0203a024((Ov000Obj *)&arg0->unk1C);
    }
}
