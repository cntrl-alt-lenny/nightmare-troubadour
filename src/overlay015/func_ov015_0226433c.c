#include "game/model_matrices.h"

typedef struct {
    int x, y, z;
} Vec;

typedef struct {
    int unk0;
} UnkData;

typedef struct {
    UnkData *unk0;
    unsigned int unk4_0 : 1;
    unsigned int unk4_1 : 2;
    unsigned int unk4_3 : 1;
    int unk8;
} Ov000Unk;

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
extern Ov000Unk *data_ov015_0226b018[4];
extern Ov000Obj data_ov015_0226a518[];

extern void func_02037754(Vec *);
extern void func_0203777c(Vec *);
extern void MI_Copy36B(const void *src, void *dst);
extern void NNS_G3dGlbFlushP(void);
extern void func_ov000_021b8c74(Ov000Unk *obj, int value);
extern void func_ov000_021b8cc0(Ov000Obj *obj);

void func_ov015_0226433c(int index, int resource, int value, Vec *scale, Vec *pos, const struct MtxFx33 *rotation) {
    func_02037754(scale);
    func_0203777c(pos);
    MI_Copy36B(rotation, &gG3dGlobal_ModelRotation);
    gG3dGlobal.unkFC &= ~0xa4;
    NNS_G3dGlbFlushP();
    func_ov000_021b8c74(data_ov015_0226b018[resource], value);
    func_ov000_021b8cc0(&data_ov015_0226a518[index]);
}
