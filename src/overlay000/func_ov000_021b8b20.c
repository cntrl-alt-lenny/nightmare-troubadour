#include "game/memory_clear.h"
#include "game/ov000_shared.h"

typedef struct {
    short sine, cosine;
} SinCos;
extern const SinCos data_02063794[];
extern void func_ov000_021b8668(int x, int y, int z);
extern void func_ov000_021b8220(void);
extern void func_ov000_021b88e8(Ov000Work *camera);

void func_ov000_021b8b20(int arg0, int y, int distance) {
    MI_CpuClear32(&data_ov000_0225a6fc, 4);
    data_ov000_0225a6fc.view.target.y = y;
    data_ov000_0225a6fc.fovySin = data_02063794[23].sine;
    data_ov000_0225a6fc.fovyCos = data_02063794[23].cosine;
    data_ov000_0225a6fc.unk14 = 0x800;
    data_ov000_0225a6fc.aspect = 0x1555;
    data_ov000_0225a6fc.nearClip = 0x28;
    data_ov000_0225a6fc.farClip = 0x3e8000;
    data_ov000_0225a6fc.unk18 = -0x800;
    data_ov000_0225a6fc.unk20 = -0x800;
    data_ov000_0225a6fc.unk1c = 0x800;
    data_ov000_0225a6fc.view.target.x = 0;
    data_ov000_0225a6fc.view.target.z = 0;
    func_ov000_021b8668(0, 0, 0);
    data_ov000_0225a6fc.distance = distance;
    data_ov000_0225a6fc.view.position.x = 0;
    data_ov000_0225a6fc.view.position.y = 0xa000;
    data_ov000_0225a6fc.view.position.z = 0xa000;
    data_ov000_0225a6fc.mode = 0;
    data_ov000_0225a6fc.unk140_4 = arg0;
    func_ov000_021b8220();
    func_ov000_021b88e8(&data_ov000_0225a6fc);
}
