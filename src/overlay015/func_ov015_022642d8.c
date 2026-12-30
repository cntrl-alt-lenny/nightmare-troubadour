#include "game/model_matrices.h"

typedef struct {
    int x, y, z;
} Vec;

typedef struct {
    int unk0;
    int unk4;
    char pad8[0x4c];
} Ov000Obj;

typedef struct {
    char pad0[0xfc];
    unsigned unkFC;
} State;

extern State gG3dGlobal;
extern Ov000Obj data_ov015_0226a518[];
extern void func_02037754(Vec *);
extern void func_0203777c(Vec *);
extern void MI_Copy36B(const void *src, void *dst);
extern void NNS_G3dGlbFlushP(void);
extern void func_ov000_021b8cc0(Ov000Obj *obj);

void func_ov015_022642d8(int index, Vec *scale, Vec *pos, const struct MtxFx33 *rotation) {
    func_02037754(scale);
    func_0203777c(pos);
    MI_Copy36B(rotation, &gG3dGlobal_ModelRotation);
    gG3dGlobal.unkFC &= ~0xa4;
    NNS_G3dGlbFlushP();
    func_ov000_021b8cc0(&data_ov015_0226a518[index]);
}
