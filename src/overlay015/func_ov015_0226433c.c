#include "game/model_matrices.h"
#include "game/library_objects.h"
#include "game/ov000_shared.h"
#include "nitro/vec.h"

typedef struct {
    int unk0;
    int unk4;
    char pad8[0x4c];
} Ov000ObjView;

extern G3dGlobal gG3dGlobal;
extern Ov000Unk *data_ov015_0226b018[4];
extern Ov000ObjView data_ov015_0226a518[];

extern void func_02037754(Vec3 *);
extern void func_0203777c(Vec3 *);
extern void NNS_G3dGlbFlushP(void);
extern void func_ov000_021b8c74(Ov000Unk *obj, int value);
extern void func_ov000_021b8cc0(Ov000Object *obj);

void func_ov015_0226433c(int index, int resource, int value, Vec3 *scale, Vec3 *pos, const struct MtxFx33 *rotation) {
    func_02037754(scale);
    func_0203777c(pos);
    MI_Copy36B(rotation, &gG3dGlobal_ModelRotation);
    gG3dGlobal.flags &= ~0xa4;
    NNS_G3dGlbFlushP();
    func_ov000_021b8c74(data_ov015_0226b018[resource], value);
    func_ov000_021b8cc0((Ov000Object *)&data_ov015_0226a518[index]);
}
