#include <nitro/mi.h>
#include "../game/ov006_shared.h"

extern int func_ov006_021bab68(Ov006_021bb7dc *self);
extern void *func_0202d1fc(int a, int b, int c, int d);

int func_ov006_021bc5cc(Ov006_021bb7dc *self) {
    MI_CpuClear32(&data_ov006_021be3f0, sizeof(data_ov006_021be3f0));
    self->unk4 = 0;
    self->unkC = 0;
    self->unk50 = 0;
    func_ov006_021baef0(self);
    func_ov006_021bab68(self);
    self->unk50 = 1;
    func_ov006_021baef0(self);
    func_ov006_021bab68(self);
    func_0202d1fc(1, 1, 0, -1);
    return 1;
}
