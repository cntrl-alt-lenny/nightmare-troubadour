#include "game/library_objects.h"
#include "game/ov000_shared.h"

typedef struct {
    int x, y, z;
} Vec;

extern Ov000_0225dcc4 data_ov000_0225dcc4;
extern const Vec data_ov000_0225a428;
extern G3dGlobal gG3dGlobal;
extern int gG3dGlobal_ModelRotation[];

extern void func_ov000_021b8c98(Ov000Unk *obj, unsigned int value);
extern void func_ov000_021b8c80(Ov000Unk *obj, u32 value);
extern void func_ov000_021b8cec(Ov000Unk *obj);
extern void func_02042168(int *, int, int);
extern void func_02037754(Vec *);
extern void func_0203777c(Vec *);
extern void NNS_G3dGlbFlushP(void);
extern void func_0203a024(Ov000Obj *obj);

void func_ov000_021c7654(Ov000_021c7654 *arg0, int x, int y, int unused) {
    Ov000_0225dcc4 *state = &data_ov000_0225dcc4;
    int index;

    if (arg0->unk0 == 0) {
        return;
    }
    index = state->unk48;
    func_ov000_021b8c98(arg0->unkC[index], 1);
    func_ov000_021b8c80(arg0->unkC[index], 1);
    func_ov000_021b8cec(arg0->unkC[index]);
    func_ov000_021b8c98(arg0->unk14, 1);
    func_ov000_021b8c80(arg0->unk14, 1);
    func_ov000_021b8cec(arg0->unk14);
    {
        Vec scale = data_ov000_0225a428;
        Vec pos = {0, 0, 0};
        int rotation[9];

        pos.x = x << 12;
        pos.y = y << 12;
        func_02042168(rotation, 0xfc2, -0x2c7);
        MI_Copy36B(rotation, gG3dGlobal_ModelRotation);
        gG3dGlobal.flags &= ~0xa4;
        func_02037754(&scale);
        func_0203777c(&pos);
        NNS_G3dGlbFlushP();
        func_0203a024(&arg0->unk1C);
    }
}
