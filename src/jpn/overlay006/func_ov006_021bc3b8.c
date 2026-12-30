#include <nitro/mi.h>
#include "../game/ov006_shared.h"

extern int func_ov006_021ba954(Ov006_021bb7dc *self);
extern void *func_0202d1bc(int a, int b, int c, int d);

int func_ov006_021bc3b8(Ov006_021bb7dc *self) {
    MI_CpuClear32(&data_ov006_021be1f0, sizeof(data_ov006_021be1f0));
    self->unk4 = 0;
    self->unkC = 0;
    self->unk50 = 0;
    func_ov006_021bacdc(self);
    func_ov006_021ba954(self);
    self->unk50 = 1;
    func_ov006_021bacdc(self);
    func_ov006_021ba954(self);
    func_0202d1bc(1, 1, 0, -1);
    return 1;
}
