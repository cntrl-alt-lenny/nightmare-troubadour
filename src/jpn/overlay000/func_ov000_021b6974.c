#include <nitro/mi.h>
#include "../game/ov000_shared.h"

typedef struct {
    short sine, cosine;
} SinCos;
extern const SinCos data_02062b1c[];
extern void func_ov000_021b64bc(int x, int y, int z);
extern void func_ov000_021b6074(void);
extern void func_ov000_021b673c(Ov000Work *camera);

void func_ov000_021b6974(int arg0, int y, int distance) {
    MI_CpuClear32(&data_ov000_0226f57c, 4);
    data_ov000_0226f57c.view.target.y = y;
    data_ov000_0226f57c.fovySin = data_02062b1c[23].sine;
    data_ov000_0226f57c.fovyCos = data_02062b1c[23].cosine;
    data_ov000_0226f57c.unk14 = 0x800;
    data_ov000_0226f57c.aspect = 0x1555;
    data_ov000_0226f57c.nearClip = 0x28;
    data_ov000_0226f57c.farClip = 0x3e8000;
    data_ov000_0226f57c.unk18 = -0x800;
    data_ov000_0226f57c.unk20 = -0x800;
    data_ov000_0226f57c.unk1c = 0x800;
    data_ov000_0226f57c.view.target.x = 0;
    data_ov000_0226f57c.view.target.z = 0;
    func_ov000_021b64bc(0, 0, 0);
    data_ov000_0226f57c.distance = distance;
    data_ov000_0226f57c.view.position.x = 0;
    data_ov000_0226f57c.view.position.y = 0xa000;
    data_ov000_0226f57c.view.position.z = 0xa000;
    data_ov000_0226f57c.mode = 0;
    data_ov000_0226f57c.unk140_4 = arg0;
    func_ov000_021b6074();
    func_ov000_021b673c(&data_ov000_0226f57c);
}
