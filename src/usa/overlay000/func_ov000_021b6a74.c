#include <nitro/mi.h>
#include "../game/ov000_shared.h"

typedef struct {
    short sine, cosine;
} SinCos;
extern const SinCos data_02062b5c[];
extern void func_ov000_021b65bc(int x, int y, int z);
extern void func_ov000_021b6174(void);
extern void func_ov000_021b683c(Ov000Work *camera);

void func_ov000_021b6a74(int arg0, int y, int distance) {
    MI_CpuClear32(&data_ov000_0227175c, 4);
    data_ov000_0227175c.view.target.y = y;
    data_ov000_0227175c.fovySin = data_02062b5c[23].sine;
    data_ov000_0227175c.fovyCos = data_02062b5c[23].cosine;
    data_ov000_0227175c.unk14 = 0x800;
    data_ov000_0227175c.aspect = 0x1555;
    data_ov000_0227175c.nearClip = 0x28;
    data_ov000_0227175c.farClip = 0x3e8000;
    data_ov000_0227175c.unk18 = -0x800;
    data_ov000_0227175c.unk20 = -0x800;
    data_ov000_0227175c.unk1c = 0x800;
    data_ov000_0227175c.view.target.x = 0;
    data_ov000_0227175c.view.target.z = 0;
    func_ov000_021b65bc(0, 0, 0);
    data_ov000_0227175c.distance = distance;
    data_ov000_0227175c.view.position.x = 0;
    data_ov000_0227175c.view.position.y = 0xa000;
    data_ov000_0227175c.view.position.z = 0xa000;
    data_ov000_0227175c.mode = 0;
    data_ov000_0227175c.unk140_4 = arg0;
    func_ov000_021b6174();
    func_ov000_021b683c(&data_ov000_0227175c);
}
