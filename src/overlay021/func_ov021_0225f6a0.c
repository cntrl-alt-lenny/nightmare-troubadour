#include "game/library_objects.h"
#include "nitro/vec.h"
#include "game/ov000_shared.h"

typedef struct {
    int unk0;
    int unk4;
} Ov000ObjView;

typedef struct {
    char pad0[4];
    u16 unk4;
} Unk_0225f6a0_8;

typedef struct {
    int unk0;
    int unk4;
    Unk_0225f6a0_8 *unk8;
} Unk_0225f6a0_20;

typedef struct {
    int unk0;
    char pad4[0xc];
    Ov000ObjView unk10;
    char pad18[8];
    Unk_0225f6a0_20 *unk20;
} Unk_0225f6a0;

extern const Vec3 data_ov021_022620c0;
extern G3dGlobal gG3dGlobal;
extern int gG3dGlobal_ModelRotation[];

struct MtxFx33;
extern void func_020421a0(struct MtxFx33 *mtx, int sin, int cos);
extern void func_02037754(Vec3 *);
extern void func_0203777c(Vec3 *);
extern void NNS_G3dGlbFlushP(void);
extern void func_0203a024(Ov000Obj *obj);

void func_ov021_0225f6a0(Unk_0225f6a0 *arg0, int x, int y, int frame, int flipped)
{
    if (arg0->unk0 == 0) {
        return;
    }
    arg0->unk20->unk0 = (frame << 12) % (arg0->unk20->unk8->unk4 << 12);
    {
        Vec3 scale = data_ov021_022620c0;
        Vec3 pos = {0, 0, 0};
        int rotation[9];

        pos.x = x << 12;
        pos.y = y << 12;
        func_020421a0((struct MtxFx33 *)rotation, 0, flipped ? -0x1000 : 0x1000);
        MI_Copy36B((const void *)rotation, (void *)gG3dGlobal_ModelRotation);
        gG3dGlobal.flags &= ~0xa4;
        func_02037754(&scale);
        func_0203777c(&pos);
        NNS_G3dGlbFlushP();
        func_0203a024((Ov000Obj *)&arg0->unk10);
    }
}
